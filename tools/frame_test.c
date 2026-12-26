/* frame_test.c - every run shows one whole frame, in the buffer it was given.
 *
 * Lends the core a software framebuffer that is marked all over, with a
 * guard around it, and checks after each retro_run that
 *
 *   - the core has shown exactly one frame,
 *   - a frame in the lent buffer has the size the buffer was asked for,
 *   - it has written every pixel of it, and
 *   - it has written nothing around it.
 *
 * What a frame leaves unwritten is whatever the frontend had there before,
 * and the end of the last line is the end of the frontend's memory.  It says
 * as well how many frames did not come in the buffer lent for them.  The
 * first one cannot, nor the first and the last of a run of frames that get
 * wider on the way; others should.
 *
 * Core options can follow the number of frames.  With no-read first among
 * them, no buffer is lent to a core that says it will read from it, as some
 * of RetroArch's drivers do.
 *
 *   cc -O2 -Ilibretro/libretro-common/include -o frame_test \
 *      tools/frame_test.c -ldl
 *   ./frame_test ./snes9x2010_libretro.so framehash_test.sfc \
 *      [frames [no-read] [option=value ...]] */

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "libretro.h"

/* No pixel of the core's: it leaves the lowest bit of green clear */
#define MARK   0xF83F
#define GUARD  2048
#define PIXELS (1024 * 1024)

#define SYM(name) \
	*(void **) &p_##name = dlsym(core, #name); \
	if (!p_##name) { printf("frame_test: no %s\n", #name); return 1; }

static void (*p_retro_set_environment) (retro_environment_t);
static void (*p_retro_set_video_refresh) (retro_video_refresh_t);
static void (*p_retro_set_audio_sample) (retro_audio_sample_t);
static void (*p_retro_set_audio_sample_batch) (retro_audio_sample_batch_t);
static void (*p_retro_set_input_poll) (retro_input_poll_t);
static void (*p_retro_set_input_state) (retro_input_state_t);
static void (*p_retro_init) (void);
static bool (*p_retro_load_game) (const struct retro_game_info *);
static void (*p_retro_run) (void);

static uint16_t memory[GUARD + PIXELS + GUARD];
static uint16_t *const buffer = memory + GUARD;
static size_t   lent;
static unsigned lent_width, lent_height;
static int      frame, shown, elsewhere, unwritten, outside, resized;
static int      no_read;
static char   **options;

static bool environment(unsigned cmd, void *data)
{
	size_t i;

	if (cmd == RETRO_ENVIRONMENT_SET_PIXEL_FORMAT)
		return true;
	if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE)
	{
		struct retro_variable *var = (struct retro_variable *) data;
		size_t n = strlen(var->key);
		char **o;
		var->value = NULL;
		for (o = options; o && *o; o++)
			if (!strncmp(*o, var->key, n) && (*o)[n] == '=')
				var->value = *o + n + 1;
		return var->value != NULL;
	}
	if (cmd == RETRO_ENVIRONMENT_GET_CURRENT_SOFTWARE_FRAMEBUFFER)
	{
		struct retro_framebuffer *fb = (struct retro_framebuffer *) data;
		if (no_read && (fb->access_flags & RETRO_MEMORY_ACCESS_READ))
			return false;
		fb->data         = buffer;
		fb->pitch        = fb->width * sizeof(uint16_t);
		fb->format       = RETRO_PIXEL_FORMAT_RGB565;
		fb->memory_flags = no_read ? 0 : RETRO_MEMORY_TYPE_CACHED;
		lent_width       = fb->width;
		lent_height      = fb->height;
		lent             = (size_t) fb->width * fb->height;
		for (i = 0; i < GUARD + lent + GUARD; i++)
			memory[i] = MARK;
		return true;
	}
	return false;
}

static void video(const void *data, unsigned width, unsigned height, size_t pitch)
{
	size_t i;

	shown++;
	if (data != buffer)
	{
		elsewhere++;
		return;
	}
	if (width != lent_width || height != lent_height || pitch != width * sizeof(uint16_t))
	{
		resized++;
		return;
	}
	for (i = 0; i < (size_t) width * height; i++)
		unwritten += buffer[i] == MARK;
	for (i = 0; i < GUARD; i++)
		outside += (memory[i] != MARK) + (buffer[lent + i] != MARK);
}

static void sample(int16_t l, int16_t r) { (void) l; (void) r; }
static size_t batch(const int16_t *d, size_t n) { (void) d; return n; }
static void poll(void) { }
static int16_t input(unsigned p, unsigned d, unsigned i, unsigned id)
{
	(void) d; (void) i;
	return !p && id == RETRO_DEVICE_ID_JOYPAD_START && frame % 90 < 8;
}

int main(int argc, char **argv)
{
	struct retro_game_info game;
	int frames = argc > 3 ? atoi(argv[3]) : 1800;
	void *core, *rom;
	FILE *f;
	long len;

	if (argc < 3)
	{
		printf("usage: frame_test core rom [frames [no-read] [option=value ...]]\n");
		return 2;
	}
	if (argc > 4)
	{
		no_read = !strcmp(argv[4], "no-read");
		options = argv + 4 + no_read;
	}
	if (!(core = dlopen(argv[1], RTLD_NOW)))
	{
		printf("frame_test: %s\n", dlerror());
		return 1;
	}
	SYM(retro_set_environment) SYM(retro_set_video_refresh) SYM(retro_set_audio_sample)
	SYM(retro_set_audio_sample_batch) SYM(retro_set_input_poll) SYM(retro_set_input_state)
	SYM(retro_init) SYM(retro_load_game) SYM(retro_run)

	if (!(f = fopen(argv[2], "rb")))
	{
		printf("frame_test: cannot read %s\n", argv[2]);
		return 1;
	}
	fseek(f, 0, SEEK_END);
	len = ftell(f);
	rewind(f);
	if (!(rom = malloc(len)) || fread(rom, 1, len, f) != (size_t) len)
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
		printf("frame_test: core refused %s\n", argv[2]);
		return 1;
	}

	for (frame = 0; frame < frames; frame++)
	{
		shown = 0;
		p_retro_run();
		if (shown != 1 || unwritten || outside || resized)
		{
			printf("run %d: %d frames shown, %d pixels unwritten, %d written outside%s\n",
					frame, shown, unwritten, outside,
					resized ? ", not the size that was lent" : "");
			return 1;
		}
	}

	printf("%d frames ok, %d not in the buffer lent\n", frames, elsewhere);
	free(rom);
	return 0;
}
