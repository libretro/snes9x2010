/* state_test.c - save states: damaged ones, and run-ahead.
 *
 * Damaged states are refused and change nothing.
 *
 * Runs a ROM in a core, takes a state, and hands it back cut short at many
 * lengths and with its block headers damaged.  Each has to be refused, and
 * the state taken after that has to be the one from before.  The buffers
 * are exactly as long as the core is told, so an AddressSanitizer build of
 * the core and of this shows any read past the end.  Then the whole state
 * has to load, and save as it was.
 *
 * Then the same frames twice from one state: once plainly, and once the way
 * run-ahead does it, saving after every frame, running on, and loading.
 * And that with states that are taken as run-ahead's and as any others.
 * It runs up to five frames on: a tile the next frame writes again anyway
 * would not show that it was left stale.  The core keeps what it can over
 * such a load, decoded tiles above all, and both have to show and play the
 * same, and be in the same state.
 *
 * And once more with most frames not drawn, as a frontend has it for those it
 * will not show.  The others have to look as they do when all are, and the
 * state has to be the same after every one.
 *
 *   cc -O2 -Ilibretro/libretro-common/include -o state_test \
 *      tools/state_test.c -ldl
 *   ./state_test ./snes9x2010_libretro.so framehash_test.sfc
 *
 * and once with the ROM that gen_framehash_rom writes with --states, and with
 * those of gen_event_rom.
 *
 * Core options can follow, as key=value: what a state lacks may only be used
 * with one of them. */

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libretro.h"

#define SYM(name) \
	*(void **) &p_##name = dlsym(core, #name); \
	if (!p_##name) { printf("state_test: no %s\n", #name); return 1; }

static void (*p_retro_set_environment) (retro_environment_t);
static void (*p_retro_set_video_refresh) (retro_video_refresh_t);
static void (*p_retro_set_audio_sample) (retro_audio_sample_t);
static void (*p_retro_set_audio_sample_batch) (retro_audio_sample_batch_t);
static void (*p_retro_set_input_poll) (retro_input_poll_t);
static void (*p_retro_set_input_state) (retro_input_state_t);
static void (*p_retro_init) (void);
static void (*p_retro_deinit) (void);
static bool (*p_retro_load_game) (const struct retro_game_info *);
static void (*p_retro_unload_game) (void);
static void (*p_retro_run) (void);
static size_t (*p_retro_serialize_size) (void);
static bool (*p_retro_serialize) (void *, size_t);
static bool (*p_retro_unserialize) (const void *, size_t);

static int      context = RETRO_SAVESTATE_CONTEXT_NORMAL;
static int      listening;
static int      drawing = 1;
/* Of everything, and of what there is as well if not every frame is drawn */
static uint32_t heard, heard_some;

static void digest(uint32_t *to, const void *data, size_t n)
{
	const unsigned char *p = (const unsigned char *) data;
	uint32_t h = *to;
	while (n--)
		h = (h ^ *p++) * 16777619u;
	*to = h;
}

/* key=value, with a zero in the place of the = */
static char **options;
static int option_count;

static bool environment(unsigned cmd, void *data)
{
	if (cmd == RETRO_ENVIRONMENT_GET_SAVESTATE_CONTEXT)
	{
		*(int *) data = context;
		return true;
	}
	if (cmd == RETRO_ENVIRONMENT_GET_AUDIO_VIDEO_ENABLE)
	{
		*(int *) data = RETRO_AV_ENABLE_AUDIO | (drawing ? RETRO_AV_ENABLE_VIDEO : 0);
		return true;
	}
	if (cmd == RETRO_ENVIRONMENT_SET_PIXEL_FORMAT)
		return true;
	if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE)
	{
		struct retro_variable *var = (struct retro_variable *) data;
		int i;

		var->value = NULL;
		for (i = 0; i < option_count; i++)
			if (!strcmp(options[i], var->key))
				var->value = options[i] + strlen(options[i]) + 1;
		return var->value != NULL;
	}
	return false;
}

static int frame;
static void video(const void *d, unsigned w, unsigned h, size_t p)
{
	unsigned y;
	if (listening && d)
		for (y = 0; y < h; y++)
		{
			digest(&heard, (const char *) d + y * p, w * 2);
			if (!(frame % 3))
				digest(&heard_some, (const char *) d + y * p, w * 2);
		}
}
static void sample(int16_t l, int16_t r) { (void) l; (void) r; }
static size_t batch(const int16_t *d, size_t n)
{
	if (listening)
	{
		digest(&heard, d, n * 4);
		digest(&heard_some, d, n * 4);
	}
	return n;
}
static void poll(void) { }
static int16_t input(unsigned p, unsigned d, unsigned i, unsigned id)
{
	(void) d; (void) i;
	return !p && id == RETRO_DEVICE_ID_JOYPAD_START && frame % 90 < 8;
}

static unsigned char *before, *after;
static size_t size;

/* Loads n bytes, which must fail and leave the machine alone. */
static int refused(const unsigned char *data, size_t n, const char *what, size_t at)
{
	unsigned char *copy = (unsigned char *) malloc(n ? n : 1);
	bool loaded;

	memcpy(copy, data, n);
	loaded = p_retro_unserialize(copy, n);
	free(copy);

	if (loaded)
	{
		printf("%s at %lu was loaded\n", what, (unsigned long) at);
		return 0;
	}
	if (!p_retro_serialize(after, size) || memcmp(before, after, size))
	{
		printf("%s at %lu was refused, but changed the game\n", what, (unsigned long) at);
		return 0;
	}
	return 1;
}

static uint32_t rng = 1;
static uint32_t rnd(uint32_t n)
{
	rng = rng * 1664525 + 1013904223;
	return (rng >> 8) % n;
}

/* Loads states with a few bytes changed and runs on from each.  They are
 * whole, so they are loaded; what the game does then is its own affair, but
 * the core has to stay inside its memory.  Memory blocks hold anything
 * anyway: the bytes are taken from the others. */
static void damaged(int rounds)
{
	static const char *const memory[] = { "VRA", "RAM", "SRA", "FIL", "CX4", "OBM" };
	size_t starts[32], lens[32], pos, len;
	unsigned char *copy = (unsigned char *) malloc(size);
	int n = 0, i, j, k;

	for (pos = 14; pos < size && n < 32; pos += len + 11)
	{
		len = (size_t) atoi((const char *) before + pos + 4);
		for (i = 0; i < 6; i++)
			if (!memcmp(before + pos, memory[i], 3))
				break;
		if (i < 6)
			continue;
		starts[n]  = pos + 11;
		lens[n++]  = len;
	}
	for (i = 0; i < rounds; i++)
	{
		memcpy(copy, before, size);
		for (j = 1 + (int) rnd(8); j; j--)
		{
			static const unsigned char few[] = { 0x00, 0x01, 0x7f, 0x80, 0xff };
			k = (int) rnd((uint32_t) n);
			copy[starts[k] + rnd((uint32_t) lens[k])] =
				(unsigned char) (rnd(2) ? rnd(256) : few[rnd(5)]);
		}
		context = i & 1 ? RETRO_SAVESTATE_CONTEXT_RUNAHEAD_SAME_INSTANCE : RETRO_SAVESTATE_CONTEXT_NORMAL;
		if (getenv("STATE_TEST_ROUND"))
			fprintf(stderr, "round %d\n", i);
		if (p_retro_unserialize(copy, size))
			for (j = 0; j < 3; j++)
				p_retro_run();
	}
	context = RETRO_SAVESTATE_CONTEXT_NORMAL;
	free(copy);
	printf("%d damaged states: ok\n", rounds);
}

int main(int argc, char **argv)
{
	struct retro_game_info game;
	unsigned char *rom, *bad;
	void *core;
	FILE *f;
	long len;
	size_t pos;
	int i, pass, blocks = 0, cuts = 0;
	uint32_t shown[4], some[4];

	if (argc < 3)
	{
		printf("usage: state_test core rom [damaged states] [key=value ...]\n");
		return 2;
	}
	options = argv + ((argc > 3 && !strchr(argv[3], '=')) ? 4 : 3);
	for (; options + option_count < argv + argc; option_count++)
	{
		char *value = strchr(options[option_count], '=');

		if (!value)
		{
			printf("state_test: not an option: %s\n", options[option_count]);
			return 2;
		}
		*value = 0;
	}
	if (!(core = dlopen(argv[1], RTLD_NOW)))
	{
		printf("state_test: %s\n", dlerror());
		return 1;
	}
	SYM(retro_set_environment) SYM(retro_set_video_refresh) SYM(retro_set_audio_sample)
	SYM(retro_set_audio_sample_batch) SYM(retro_set_input_poll) SYM(retro_set_input_state)
	SYM(retro_init) SYM(retro_deinit) SYM(retro_load_game) SYM(retro_unload_game) SYM(retro_run)
	SYM(retro_serialize_size) SYM(retro_serialize) SYM(retro_unserialize)

	if (!(f = fopen(argv[2], "rb")))
	{
		printf("state_test: cannot read %s\n", argv[2]);
		return 1;
	}
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	rewind(f);
	rom = (unsigned char *) malloc(len);
	if (fread(rom, 1, len, f) != (size_t) len)
		return 1;
	fclose(f);

	p_retro_set_environment(environment);
	p_retro_set_video_refresh(video);
	p_retro_set_audio_sample(sample);
	p_retro_set_audio_sample_batch(batch);
	p_retro_set_input_poll(poll);
	p_retro_set_input_state(input);
	p_retro_init();
	memset(&game, 0, sizeof(game));
	game.path = argv[2];
	game.data = rom;
	game.size = len;
	if (!p_retro_load_game(&game))
	{
		printf("state_test: core refused %s\n", argv[2]);
		return 1;
	}
	for (i = 0; i < 200; i++)
		p_retro_run();

	size   = p_retro_serialize_size();
	before = (unsigned char *) malloc(size);
	after  = (unsigned char *) malloc(size);
	bad    = (unsigned char *) malloc(size);
	if (!p_retro_serialize(before, size))
	{
		printf("the state does not fit the size the core gave\n");
		return 1;
	}
	if (p_retro_serialize(after, size - 1))
	{
		printf("a buffer that is too small was accepted\n");
		return 1;
	}

	/* The magic line, then block after block to the end. */
	for (pos = 14; pos < size; blocks++)
	{
		size_t next = pos + 11 + (size_t) atoi((const char *) before + pos + 4);
		size_t cut[5];

		cut[0] = pos;
		cut[1] = pos + 5;
		cut[2] = pos + 11;
		cut[3] = pos + 12;
		cut[4] = next - 1;
		for (i = 0; i < 5; i++, cuts++)
			if (cut[i] < next && !refused(before, cut[i], "a state cut short", cut[i]))
				return 1;

		memcpy(bad, before, size);
		bad[pos] ^= 0x20;
		if (!refused(bad, size, "a wrong name", pos))
			return 1;
		memcpy(bad, before, size);
		memcpy(bad + pos + 4, "999999", 6);
		if (!refused(bad, size, "a length past the end", pos))
			return 1;
		memcpy(bad, before, size);
		memcpy(bad + pos + 4, "--\377\377\377\377", 6);
		if (!refused(bad, size, "a negative length", pos))
			return 1;
		pos = next;
	}
	if (pos != size)
	{
		printf("the blocks end at %lu, the state at %lu\n", (unsigned long) pos, (unsigned long) size);
		return 1;
	}

	for (i = 0; i < 50; i++)
		p_retro_run();
	if (!p_retro_unserialize(before, size) || !p_retro_serialize(after, size) ||
			memcmp(before, after, size))
	{
		printf("the state does not load back as it was\n");
		return 1;
	}

	printf("%d blocks, %d cuts: ok\n", blocks, cuts);

	for (pass = 0; pass < 4; pass++)
	{
		frame   = 0;
		context = RETRO_SAVESTATE_CONTEXT_NORMAL;
		p_retro_unserialize(before, size);
		p_retro_run(); /* a state has no picture; begin with a new one */
		context = (pass == 2) ? RETRO_SAVESTATE_CONTEXT_NORMAL : RETRO_SAVESTATE_CONTEXT_RUNAHEAD_SAME_INSTANCE;
		heard   = heard_some = 2166136261u;
		for (i = 0; i < 1200; i++)
		{
			int ahead;
			frame     = i;
			drawing   = pass != 3 || !(i % 3);
			listening = 1;
			p_retro_run();
			listening = 0;
			if (!p_retro_serialize(after, size))
				return 1;
			digest(&heard, after, size);
			digest(&heard_some, after, size);
			if (pass)
			{
				for (ahead = i % 5; ahead >= 0; ahead--, frame++)
				{
					drawing = pass != 3 || !ahead;
					p_retro_run();
				}
				if (!p_retro_unserialize(after, size))
					return 1;
			}
		}
		shown[pass] = heard;
		some[pass]  = heard_some;
	}
	drawing = 1;
	if (shown[0] != shown[1] || shown[0] != shown[2])
	{
		printf("run-ahead is somewhere else than running is\n");
		return 1;
	}
	printf("run-ahead: ok\n");
	if (some[0] != some[3])
	{
		printf("frames that are not drawn end somewhere else\n");
		return 1;
	}
	printf("frames that are not drawn: ok\n");
	if (options > argv + 3)
		damaged(atoi(argv[3]));
	p_retro_unload_game();
	p_retro_deinit();
	free(before);
	free(after);
	free(bad);
	free(rom);
	return 0;
}
