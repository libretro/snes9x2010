/* dsp_state_test.c - the DSP-1 to DSP-4 on random commands and random states.
 *
 * Every byte a program can send is one these chips have to take, and a save
 * state can hold anything.  Sends random commands, first from a reset and
 * then from chips filled with random bytes and passed through what a load
 * does to them, and reads back what they return.  Nothing may be read or
 * written outside a buffer, which UBSan's bounds check and AddressSanitizer
 * see; the buffers are members of a struct, so it takes both.
 *
 * Also reads the data ROM through DSP-1 command 1F, twice with another
 * command in between, and stops the DSP-3 anywhere in a command to go on
 * from a copy of what a save state has.
 *
 * Build and run from the top of the tree:
 *
 *   cc -O1 -g -fsanitize=address,undefined -fno-sanitize-recover=all \
 *      -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o dsp_state_test tools/dsp_state_test.c
 *   ./dsp_state_test
 *
 * It includes dsp.c, and needs nothing else of the core. */

#include <stdio.h>

#include "../src/dsp.c"

#define STATES		3000
#define ACCESSES	3000

uint8_t (*GetDSP) (uint16_t);
void (*SetDSP) (uint8_t, uint16_t);
struct SDSP0	DSP0;
struct SDSP1	DSP1;
struct SDSP2	DSP2;
struct SDSP3	DSP3;
struct SDSP4	DSP4;

static uint32_t rng = 1;

static uint32_t rnd (uint32_t n)
{
	rng = rng * 1664525 + 1013904223;
	return (rng >> 16) % n;
}

static void fill (void *p, size_t n)
{
	uint8_t *b = (uint8_t *) p;
	while (n--)
		*b++ = (uint8_t) rnd(256);
}

/* A state that a game was in, with a few bytes of it gone bad */
static void spoil (void *p, size_t n)
{
	int i;
	for (i = 0; i < 6; i++)
		((uint8_t *) p) [rnd((uint32_t) n)] = (uint8_t) rnd(256);
}

static uint8_t value (void)
{
	static const uint8_t few [] = { 0x00, 0x01, 0x05, 0x06, 0x0d, 0x1f, 0x7f, 0x80, 0xff, 0x0a, 0x1a };
	return rnd(3) ? (uint8_t) rnd(256) : few [rnd(sizeof(few))];
}

/* The data register of each chip is at $8000 as they are mapped here. */
static void use (int chip, int accesses)
{
	int run = 0, reading = 0;

	while (accesses--)
	{
		if (!run--)
		{
			run     = (int) rnd(rnd(8) ? 24 : 700);
			reading = !reading;
		}
		if (chip == 1)
		{
			if (reading) DSP1GetByte(0x8000); else DSP1SetByte(value(), 0x8000);
		}
		else if (chip == 2)
		{
			if (reading) DSP2GetByte(0x8000); else DSP2SetByte(value(), 0x8000);
		}
		else if (chip == 3)
		{
			if (reading) DSP3GetByte(0x8000 + rnd(2)); else DSP3SetByte(value(), 0x8000);
		}
		else
		{
			/* its commands are sixteen bits wide, and few */
			if (reading) DSP4GetByte(0x8000);
			else if (DSP4.waiting4command && rnd(8))
				DSP4SetByte((uint8_t) (DSP4.half_command ? 0 : rnd(0x12)), 0x8000);
			else DSP4SetByte(value(), 0x8000);
		}
	}
}

static int read_rom (void)
{
	int i, bad = 0;

	DSP1SetByte(0x1f, 0x8000);
	DSP1SetByte(0, 0x8000);
	DSP1SetByte(0, 0x8000);
	for (i = 0; i < 1024; i++)
	{
		int w = DSP1GetByte(0x8000);
		w |= DSP1GetByte(0x8000) << 8;
		bad += w != DSP1ROM [i];
	}
	bad += DSP1GetByte(0x8000) != 0x80; /* and it is over */
	return bad;
}

/* What the DSP-3 answers to n accesses */
static uint32_t answers (int n)
{
	uint32_t h = 2166136261U;
	int i;

	for (i = 0; i < n; i++)
	{
		if (rnd(4))
			DSP3SetByte(value(), 0x8000);
		else
			h = (h ^ DSP3GetByte(0x8000)) * 16777619U;
		h = (h ^ DSP3.DR ^ DSP3.SR) * 16777619U;
	}
	return h;
}

static int dsp3_state (void)
{
	static struct SDSP3 saved;
	int i, bad = 0;

	for (i = 0; i < STATES; i++)
	{
		uint32_t seed, first;

		S9xResetDSP();
		answers((int) rnd(400));
		S9xDSP3PreSaveState();
		saved = DSP3;
		seed  = rng;
		first = answers(200);

		S9xResetDSP();
		DSP3 = saved;
		S9xDSP3PostLoadState();
		rng  = seed;
		bad += answers(200) != first;
	}
	return bad;
}

int main (void)
{
	int chip, i, pass, bad, bad3;

	DSP0.boundary = 0xc000;

	S9xResetDSP();
	bad  = read_rom();
	DSP1SetByte(0x00, 0x8000);
	for (i = 0; i < 4; i++)
		DSP1SetByte(0x40, 0x8000);
	bad += DSP1GetByte(0x8000) != (0x4040 * 0x4040 >> 15 & 0xff);
	bad += DSP1GetByte(0x8000) != (0x4040 * 0x4040 >> 23);
	bad += read_rom();
	printf("data ROM: %s\n", bad ? "FAILED" : "ok");
	bad3 = dsp3_state();
	printf("DSP-3 from a state: %s\n", bad3 ? "FAILED" : "ok");

	for (pass = 0; pass < 3; pass++)
	{
		static const char *const from [] = { "reset", "random state", "damaged state" };

		for (chip = 1; chip <= 4; chip++)
		{
			for (i = 0; i < STATES; i++)
			{
				S9xResetDSP();
				if (pass == 2)
					use(chip, 200);
				if (pass)
				{
					void *p  = chip == 1 ? (void *) &DSP1 : chip == 2 ? (void *) &DSP2 : chip == 3 ? (void *) &DSP3 : (void *) &DSP4;
					size_t n = chip == 1 ? sizeof(DSP1) : chip == 2 ? sizeof(DSP2) : chip == 3 ? sizeof(DSP3) : sizeof(DSP4);

					if (chip == 3)
						S9xDSP3PreSaveState();
					if (pass == 1) fill(p, n); else spoil(p, n);
					S9xDSPPostLoadState();
					if (chip == 3)
						S9xDSP3PostLoadState();
				}
				use(chip, pass ? ACCESSES / 4 : ACCESSES);
			}
			printf("DSP-%d from a %s: ok\n", chip, from [pass]);
			fflush(stdout);
		}
	}
	return bad || bad3;
}
