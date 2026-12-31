/* vram_read_test.c - what $2139 and $213A give.
 *
 * The PPU reads a word of VRAM ahead when the address is set, and again before
 * each step that a read makes.  A read gives that word, whatever has been written
 * to VRAM since, by the CPU or by DMA.
 *
 * This makes ROMs that set the address, read and write in any order, with each
 * size of step and each remapping, and reads by DMA as well.  What they read goes
 * to RAM, and is compared with a model of the above.  A state is taken and loaded
 * between all of the frames, some of which end in the middle of it.
 *
 *   cc -O2 -Ilibretro/libretro-common/include -o vram_read_test \
 *      tools/vram_read_test.c -ldl
 *   ./vram_read_test ./snes9x2010_libretro.so [ROMs] */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#define RTLD_NOW           0
#define dlopen(name, how)  ((void *) LoadLibraryA(name))
#define dlsym(core, name)  ((void *) GetProcAddress((HMODULE) (core), name))
#define dlerror()          "cannot be loaded"
#else
#include <dlfcn.h>
#endif

#include "libretro.h"

#define ROM_BYTES  0x20000
#define CODE_END   0x7E00
#define RESULTS    0x2000  /* in RAM */
#define DONE       0x1F00
#define FRAMES     40

static unsigned char  rom[ROM_BYTES], vram[0x10000], want[0x8000];
static unsigned       at, got;
static unsigned       rng = 0x6C078965u;

/* the model */
static unsigned       vmain, address, ahead;

static unsigned rnd (unsigned n)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return (rng >> 3) % n;
}

static unsigned where (void)
{
	const unsigned a = address & 0x7FFF;

	switch ((vmain >> 2) & 3)
	{
		case 1:  return (a & 0x7F00) | ((a << 3) & 0x00F8) | ((a >> 5) & 7);
		case 2:  return (a & 0x7E00) | ((a << 3) & 0x01F8) | ((a >> 6) & 7);
		case 3:  return (a & 0x7C00) | ((a << 3) & 0x03F8) | ((a >> 7) & 7);
		default: return a;
	}
}

static void read_ahead (void)
{
	ahead = vram[where() * 2] | vram[where() * 2 + 1] << 8;
}

static void step (void)
{
	static const unsigned steps[4] = { 1, 32, 128, 128 };
	address = (address + steps[vmain & 3]) & 0xFFFF;
}

static unsigned model_read (int high)
{
	const unsigned byte = high ? ahead >> 8 : ahead & 0xFF;

	if (high == (int) (vmain >> 7))
	{
		read_ahead();
		step();
	}
	return byte;
}

static void model_write (int high, unsigned byte)
{
	vram[where() * 2 + high] = (unsigned char) byte;
	if (high == (int) (vmain >> 7))
		step();
}

static void model_set (int reg, unsigned byte)
{
	switch (reg)
	{
		case 0x2115: vmain = byte; break;
		case 0x2116: address = (address & 0xFF00) | byte;      read_ahead(); break;
		case 0x2117: address = (address & 0x00FF) | byte << 8; read_ahead(); break;
		default:     model_write(reg == 0x2119, byte); break;
	}
}

static void e (unsigned b) { rom[at++] = (unsigned char) b; }

static void store (unsigned byte, unsigned reg)
{
	e(0xA9); e(byte);               /* LDA #byte */
	e(0x8D); e(reg); e(reg >> 8);   /* STA reg */
}

static void set (unsigned reg, unsigned byte)
{
	store(byte, reg);
	model_set((int) reg, byte);
}

static void read_one (int high)
{
	e(0xAD); e(0x39 + high); e(0x21);                       /* LDA $2139 or $213A */
	e(0x8F); e(RESULTS + got); e((RESULTS + got) >> 8); e(0x7E); /* STA $7Exxxx */
	want[got++] = (unsigned char) model_read(high);
}

/* Channel 0: to VRAM from the ROM, or from VRAM to the results */
static void dma (int from_vram)
{
	const unsigned count = 1 + rnd(24), mode = rnd(2);
	const unsigned reg   = mode ? 0 : rnd(2);
	const unsigned a     = from_vram ? RESULTS + got : 0x8000 + rnd(0x4000);
	unsigned i;

	store((from_vram ? 0x80 : 0) | mode, 0x4300);
	store((from_vram ? 0x39 : 0x18) + reg, 0x4301);
	store(a & 0xFF, 0x4302);
	store(a >> 8, 0x4303);
	store(from_vram ? 0x7E : 0x01, 0x4304);
	store(count, 0x4305);
	store(0, 0x4306);
	store(1, 0x420B);
	for (i = 0; i < count; i++)
	{
		const int high = (int) (mode ? i & 1 : reg);
		if (from_vram)
			want[got++] = (unsigned char) model_read(high);
		else
			model_write(high, rom[0x8000 + a - 0x8000 + i]);
	}
}

static void make_rom (void)
{
	unsigned i, sum = 0, loop;

	memset(rom, 0, sizeof rom);
	memset(vram, 0, sizeof vram);
	for (i = 0x8000; i < 0x10000; i++)
		rom[i] = (unsigned char) rnd(256);
	at    = 0;
	got   = 0;
	vmain = address = ahead = 0;

	e(0x78); e(0x18); e(0xFB);              /* SEI, CLC, XCE */
	e(0xE2); e(0x30);                       /* SEP #$30 */
	store(0x80, 0x2100);                    /* blank */
	store(0, 0x4200);
	store(0, 0x420C);
	set(0x2115, 0x80);
	set(0x2116, 0);
	set(0x2117, 0);
	/* all of the 64 KiB of VRAM, with bank 1 twice: 2 x 0x8000 bytes */
	for (i = 0; i < 2; i++)
	{
		unsigned k;
		store(1, 0x4300);
		store(0x18, 0x4301);
		store(0x00, 0x4302);
		store(0x80, 0x4303);
		store(0x01, 0x4304);
		store(0x00, 0x4305);
		store(0x80, 0x4306);
		store(1, 0x420B);
		for (k = 0; k < 0x8000; k++)
			model_write((int) (k & 1), rom[0x8000 + k]);
	}

	while (at < CODE_END && got < sizeof want - 64)
		switch (rnd(12))
		{
			case 0: set(0x2115, rnd(3) ? rnd(2) << 7 : rnd(256) & 0x8F); break;
			case 1: set(0x2116, rnd(256)); break;
			case 2: set(0x2117, rnd(256)); break;
			case 3: set(0x2116, rnd(256)); set(0x2117, rnd(256)); break;
			case 4: set(0x2118 + rnd(2), rnd(256)); break;
			case 5: dma(0); break;
			case 6: dma(1); break;
			default: read_one((int) rnd(2)); break;
		}

	store(0xA5, DONE);
	loop = 0x8000 + at;
	e(0x4C); e(loop); e(loop >> 8);         /* JMP to itself */

	memcpy(&rom[0x7FC0], "VRAM READ TEST       ", 21);
	rom[0x7FD5] = 0x20;                     /* LoROM */
	rom[0x7FD7] = 0x07;                     /* 128 KiB */
	rom[0x7FD9] = 0x01;
	rom[0x7FFC] = 0x00;                     /* reset: $8000 */
	rom[0x7FFD] = 0x80;
	rom[0x7FDC] = rom[0x7FDD] = 0xFF;
	for (i = 0; i < ROM_BYTES; i++)
		sum += rom[i];
	rom[0x7FDE] = (unsigned char) sum;
	rom[0x7FDF] = (unsigned char) (sum >> 8);
	rom[0x7FDC] = (unsigned char) ~sum;
	rom[0x7FDD] = (unsigned char) (~sum >> 8);
}

static bool environment (unsigned cmd, void *data)
{
	if (cmd == RETRO_ENVIRONMENT_GET_VARIABLE)
		((struct retro_variable *) data)->value = NULL;
	return cmd == RETRO_ENVIRONMENT_SET_PIXEL_FORMAT;
}
static void video (const void *d, unsigned w, unsigned h, size_t p) { (void) d; (void) w; (void) h; (void) p; }
static void sample (int16_t l, int16_t r) { (void) l; (void) r; }
static size_t batch (const int16_t *d, size_t n) { (void) d; return n; }
static void poll (void) { }
static int16_t input (unsigned p, unsigned d, unsigned i, unsigned id) { (void) p; (void) d; (void) i; (void) id; return 0; }

#define SYM(name) \
	*(void **) &p_##name = dlsym(core, #name); \
	if (!p_##name) { printf("vram_read_test: no %s\n", #name); return 1; }

int main (int argc, char **argv)
{
	void (*p_retro_set_environment) (retro_environment_t);
	void (*p_retro_set_video_refresh) (retro_video_refresh_t);
	void (*p_retro_set_audio_sample) (retro_audio_sample_t);
	void (*p_retro_set_audio_sample_batch) (retro_audio_sample_batch_t);
	void (*p_retro_set_input_poll) (retro_input_poll_t);
	void (*p_retro_set_input_state) (retro_input_state_t);
	void (*p_retro_init) (void);
	bool (*p_retro_load_game) (const struct retro_game_info *);
	void (*p_retro_unload_game) (void);
	void (*p_retro_run) (void);
	void *(*p_retro_get_memory_data) (unsigned);
	size_t (*p_retro_serialize_size) (void);
	bool (*p_retro_serialize) (void *, size_t);
	bool (*p_retro_unserialize) (const void *, size_t);
	const int roms = argc > 2 ? atoi(argv[2]) : 60;
	void *core;
	int n;

	if (argc < 2)
	{
		printf("usage: vram_read_test core [ROMs]\n");
		return 1;
	}
	core = dlopen(argv[1], RTLD_NOW);
	if (!core)
	{
		printf("vram_read_test: %s\n", dlerror());
		return 1;
	}
	SYM(retro_set_environment)
	SYM(retro_set_video_refresh)
	SYM(retro_set_audio_sample)
	SYM(retro_set_audio_sample_batch)
	SYM(retro_set_input_poll)
	SYM(retro_set_input_state)
	SYM(retro_init)
	SYM(retro_load_game)
	SYM(retro_unload_game)
	SYM(retro_run)
	SYM(retro_get_memory_data)
	SYM(retro_serialize_size)
	SYM(retro_serialize)
	SYM(retro_unserialize)

	p_retro_set_environment(environment);
	p_retro_set_video_refresh(video);
	p_retro_set_audio_sample(sample);
	p_retro_set_audio_sample_batch(batch);
	p_retro_set_input_poll(poll);
	p_retro_set_input_state(input);
	p_retro_init();

	for (n = 0; n < roms; n++)
	{
		struct retro_game_info game;
		const unsigned char *ram;
		void *state;
		size_t size;
		unsigned i;
		int frame;

		make_rom();
		memset(&game, 0, sizeof game);
		game.path = "vram_read_test.sfc";
		game.data = rom;
		game.size = sizeof rom;
		if (!p_retro_load_game(&game))
		{
			printf("vram_read_test: the ROM does not load\n");
			return 1;
		}
		ram   = (const unsigned char *) p_retro_get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
		size  = p_retro_serialize_size();
		state = malloc(size);
		for (frame = 0; frame < FRAMES && ram[DONE] != 0xA5; frame++)
		{
			p_retro_run();
			/* one frame on and back */
			if (!p_retro_serialize(state, size))
				return 1;
			p_retro_run();
			if (!p_retro_unserialize(state, size))
				return 1;
		}
		free(state);
		if (ram[DONE] != 0xA5)
		{
			printf("vram_read_test: ROM %d does not end\n", n);
			return 1;
		}
		for (i = 0; i < got; i++)
			if (ram[RESULTS + i] != want[i])
			{
				printf("FAIL ROM %d, read %u of %u: %02x, not %02x\n", n, i, got, ram[RESULTS + i], want[i]);
				return 1;
			}
		p_retro_unload_game();
	}
	printf("ok: %d ROMs\n", roms);
	return 0;
}
