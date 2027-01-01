/* event_fuzz.c - thousands of the programs of gen_event_rom in two cores.
 *
 * Both run each program side by side.  After every frame RAM, the sound and
 * the picture have to be the same, and every few frames the state as well.
 * A fault in how the core skips waits can take 50,000 programs to show, which
 * is too many to do with a process for each.
 *
 *   cc -O2 -Ilibretro/libretro-common/include -o event_fuzz \
 *      tools/event_fuzz.c -ldl
 *   ./event_fuzz ref.so new.so loops 0 30000
 *   ./event_fuzz ref.so new.so loops 0 30000 load
 *
 * The cores have to be two files.  For the waits, the first is a build that
 * never sets IDLE_PROBE_FLAG.  The kinds of programs are those of
 * gen_event_rom: all, waits, loops and any.
 *
 * With "load" the second core loads the state of the first every 7 frames,
 * while the first just goes on: what a state lacks shows then.  "fast" is the
 * same, with the states of run-ahead.  The first picture after a load can be
 * different, if it was being drawn already: a state has no pixels.  Those are
 * counted, and are not faults. */

#include <dlfcn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "libretro.h"

#define main	gen_event_rom
#include "gen_event_rom.c"
#undef main

#define FRAMES		40
#define MAX_FAULTS	10
#define MAX_SOUND	8192
#define MAX_PIXELS	(1024 * 512)

struct core
{
	bool	(*load_game) (const struct retro_game_info *);
	void	(*unload_game) (void);
	void	(*run) (void);
	size_t	(*serialize_size) (void);
	bool	(*serialize) (void *, size_t);
	bool	(*unserialize) (const void *, size_t);
	void	*(*get_memory_data) (unsigned);

	uint16_t	picture[MAX_PIXELS];
	unsigned	width, height;
	int16_t		sound[MAX_SOUND];
	size_t		samples;
	uint8_t		*state;
};

static struct core	cores[2], *running;
static int		fast;

static bool environment (unsigned cmd, void *data)
{
	if (cmd == RETRO_ENVIRONMENT_GET_SAVESTATE_CONTEXT && fast)
	{
		*(int *) data = RETRO_SAVESTATE_CONTEXT_RUNAHEAD_SAME_INSTANCE;
		return true;
	}
	if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE)
		((struct retro_variable *) data)->value = NULL;
	return cmd == RETRO_ENVIRONMENT_SET_PIXEL_FORMAT;
}

static void video (const void *data, unsigned width, unsigned height, size_t pitch)
{
	unsigned	y;

	if (!data || width * height > MAX_PIXELS)
		return;
	running->width  = width;
	running->height = height;
	for (y = 0; y < height; y++)
		memcpy(running->picture + y * width, (const char *) data + y * pitch, width * 2);
}

static size_t audio_batch (const int16_t *data, size_t frames)
{
	if (running->samples + frames * 2 <= MAX_SOUND)
	{
		memcpy(running->sound + running->samples, data, frames * 4);
		running->samples += frames * 2;
	}
	return frames;
}

static void audio (int16_t left, int16_t right)
{
	int16_t	both[2];

	both[0] = left;
	both[1] = right;
	audio_batch(both, 1);
}

static void input_poll (void)
{
}

static int16_t input_state (unsigned port, unsigned device, unsigned index, unsigned id)
{
	(void) port; (void) device; (void) index; (void) id;
	return 0;
}

static void *symbol (void *lib, const char *name)
{
	void	*sym = dlsym(lib, name);

	if (!sym)
	{
		printf("event_fuzz: no %s\n", name);
		exit(2);
	}
	return sym;
}

static void open_core (struct core *c, const char *path)
{
	void	(*set_environment) (retro_environment_t);
	void	(*set_video) (retro_video_refresh_t);
	void	(*set_audio) (retro_audio_sample_t);
	void	(*set_audio_batch) (retro_audio_sample_batch_t);
	void	(*set_poll) (retro_input_poll_t);
	void	(*set_input) (retro_input_state_t);
	void	(*init) (void);
	void	*lib = dlopen(path, RTLD_NOW | RTLD_LOCAL);

	if (!lib)
	{
		printf("event_fuzz: %s\n", dlerror());
		exit(2);
	}
	*(void **) &c->load_game       = symbol(lib, "retro_load_game");
	*(void **) &c->unload_game     = symbol(lib, "retro_unload_game");
	*(void **) &c->run             = symbol(lib, "retro_run");
	*(void **) &c->serialize_size  = symbol(lib, "retro_serialize_size");
	*(void **) &c->serialize       = symbol(lib, "retro_serialize");
	*(void **) &c->unserialize     = symbol(lib, "retro_unserialize");
	*(void **) &c->get_memory_data = symbol(lib, "retro_get_memory_data");

	*(void **) &set_environment = symbol(lib, "retro_set_environment");
	*(void **) &set_video       = symbol(lib, "retro_set_video_refresh");
	*(void **) &set_audio       = symbol(lib, "retro_set_audio_sample");
	*(void **) &set_audio_batch = symbol(lib, "retro_set_audio_sample_batch");
	*(void **) &set_poll        = symbol(lib, "retro_set_input_poll");
	*(void **) &set_input       = symbol(lib, "retro_set_input_state");
	*(void **) &init            = symbol(lib, "retro_init");

	running = c;
	set_environment(environment);
	set_video(video);
	set_audio(audio);
	set_audio_batch(audio_batch);
	set_poll(input_poll);
	set_input(input_state);
	init();
}

/* What is different, or NULL */
static const char *compare (int picture, int state)
{
	struct core	*a = &cores[0], *b = &cores[1];

	if (memcmp(a->get_memory_data(RETRO_MEMORY_SYSTEM_RAM),
			b->get_memory_data(RETRO_MEMORY_SYSTEM_RAM), 0x20000))
		return "RAM";
	if (a->samples != b->samples || memcmp(a->sound, b->sound, a->samples * 2))
		return "sound";
	if (picture && (a->width != b->width || a->height != b->height
			|| memcmp(a->picture, b->picture, a->width * a->height * 2)))
		return "picture";
	if (state)
	{
		size_t	size = a->serialize_size();

		if (size != b->serialize_size())
			return "state size";
		if (!a->serialize(a->state, size) || !b->serialize(b->state, size))
			return "saving";
		if (memcmp(a->state, b->state, size))
			return "state";
	}
	return NULL;
}

int main (int argc, char **argv)
{
	static uint8_t	game[sizeof(rom)];
	struct retro_game_info	info;
	char		path[48], number[24];
	char		*args[5];
	long		seed, last;
	int		loading, i, faults = 0, first_pictures = 0;

	if (argc < 6)
	{
		printf("usage: %s ref.so new.so all|waits|loops|any first last [load|fast]\n", argv[0]);
		return 2;
	}
	last    = atol(argv[5]);
	loading = argc > 6;
	fast    = loading && !strcmp(argv[6], "fast");
	sprintf(path, "event_fuzz_%ld.sfc", (long) getpid());

	open_core(&cores[0], argv[1]);
	open_core(&cores[1], argv[2]);

	args[0] = argv[0];
	args[1] = number;
	args[2] = path;
	args[3] = (char *) "EVENT TEST";
	args[4] = argv[3];

	for (seed = atol(argv[4]); seed < last; seed++)
	{
		FILE	*f;
		int	frame;

		sprintf(number, "%ld", seed);
		memset(rom, 0, sizeof(rom));
		at = 0;
		if (gen_event_rom(5, args) || !(f = fopen(path, "rb")))
			return 2;
		memset(&info, 0, sizeof(info));
		info.size = fread(game, 1, sizeof(game), f);
		info.data = game;
		info.path = path;
		fclose(f);

		for (i = 0; i < 2; i++)
		{
			size_t	size;

			running = &cores[i];
			if (!running->load_game(&info))
			{
				printf("event_fuzz: %ld does not load\n", seed);
				return 2;
			}
			size = running->serialize_size();
			running->state = (uint8_t *) malloc(size);
			if (!running->state)
				return 2;
		}

		for (frame = 0; frame < FRAMES; frame++)
		{
			const char	*what;
			int		after_load = loading && frame % 7 == 6;

			for (i = 0; i < 2; i++)
			{
				running = &cores[i];
				running->samples = 0;
				running->run();
			}
			what = compare(!after_load, frame % 4 == 3 || frame == FRAMES - 1);
			if (!what && after_load && compare(1, 0))
				first_pictures++;

			if (!what && loading && frame % 7 == 5)
			{
				size_t	size = cores[0].serialize_size();

				if (!cores[0].serialize(cores[0].state, size)
						|| !cores[1].unserialize(cores[0].state, size))
					what = "loading";
			}
			if (what)
			{
				printf("%s %ld: frame %d, %s\n", argv[3], seed, frame, what);
				fflush(stdout);
				faults++;
				break;
			}
		}

		for (i = 0; i < 2; i++)
		{
			cores[i].unload_game();
			free(cores[i].state);
		}
		if (faults >= MAX_FAULTS)
			break;
	}
	remove(path);

	printf("%s from %s to %ld: %d faults", argv[3], argv[4], seed, faults);
	if (loading)
		printf(", %d pictures a state was loaded in", first_pictures);
	printf("\n");
	return faults != 0;
}
