/* dsp_run_test.c - runs the S-DSP on random input against a known digest.
 *
 * Games keep to a small part of what the DSP can do.  This gives it random
 * registers, samples and directories, with the echo buffer anywhere in RAM
 * (over the samples, over the directory, over the boot ROM), all rates,
 * pitch modulation and noise, voices going silent and coming back, and
 * each interpolation mode.  The state is saved and compared as it goes, and
 * loaded back now and then.
 *
 * The digests are those of the DSP run clock by clock.
 *
 * Build and run from the top of the tree, with the core's own objects:
 *
 *   make -f Makefile.libretro
 *   cc -O2 -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o dsp_run_test tools/dsp_run_test.c
 *
 * It includes apu.c, and needs nothing else of the core. */

#include <stdio.h>

#include "../src/apu.c"

#ifndef DSP_RUN
#define DSP_RUN( samples )	dsp_run( samples )
#endif

#define ROUNDS		400
#define STEPS		600

struct SSettings Settings;
struct SCPUState CPU;

void S9xMessage (S9xMessagePriority a, S9xMessageCategory b, const char *c) { (void) a; (void) b; (void) c; }

static uint32_t rng;
static uint8_t  state [2] [SPC_SAVE_STATE_BLOCK_SIZE];

static uint32_t rnd (uint32_t n)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return (rng >> 3) % n;
}

static uint32_t digest (uint32_t h, const void *data, size_t n)
{
	const uint8_t *p = (const uint8_t *) data;
	while (n--)
		h = (h ^ *p++) * 16777619u;
	return h;
}

/* Low byte first, whatever the host has. */
static uint32_t digest_sound (uint32_t h, const short *out, int count)
{
	for (; count > 0; count--, out++)
	{
		uint8_t b [2];
		b [0] = (uint8_t) *out;
		b [1] = (uint8_t) (*out >> 8);
		h     = digest( h, b, 2 );
	}
	return h;
}

static void poke (int addr, int data)
{
	m.smp_regs [0] [R_DSPADDR] = (uint8_t) addr;
	spc_dsp_write( (uint8_t) data );
}

static uint32_t run (int mode)
{
	uint32_t h = 2166136261u;
	int round, step, i, a, b;

	rng             = 0x2545F491u + mode;
	dsp_interp_mode = mode;
	S9xInitAPU();
	S9xResetAPU();

	for (round = 0; round < ROUNDS; round++)
	{
		int filter0 = rnd(3);

		/* New samples.  Many blocks end one, so that voices loop, and
		 * some rounds have no filter 0 at all. */
		for (i = 0; i < 0x10000; i++)
			m.ram.ram [i] = (uint8_t) rnd(256);
		for (i = 0; i < 0x10000; i += BRR_BLOCK_SIZE)
		{
			b  = rnd(13) << 4;
			b |= rnd(4) << 2;
			if (!rnd(6))
				b |= 1 + 2 * rnd(2);
			if (filter0 && !rnd(filter0 * 2))
				b &= ~0x0C;
			if (!rnd(40))
				b |= 0xD0;
			m.ram.ram [i] = (uint8_t) b;
		}
		spc_enable_rom( rnd(2) );

		for (i = 0; i < REGISTER_COUNT; i++)
			poke( i, rnd(256) );
		poke( R_FLG, rnd(4) ? rnd(32) : rnd(128) );
		poke( R_NON,  rnd(3) ? 0 : rnd(256) );
		poke( R_PMON, rnd(3) ? 0 : rnd(256) );
		poke( R_KOFF, 0 );
		poke( R_ESA, rnd(4) ? rnd(256) : 0xFF );
		poke( R_KON, rnd(256) );

		for (step = 0; step < STEPS; step++)
		{
			int n = 1 + (rnd(3) ? 0 : rnd(12));
			DSP_RUN( n );

			/* One draw to a statement: the order within one is open. */
			a = rnd(256);
			b = rnd(256);
			switch (rnd(12))
			{
				case 0: poke( R_KON, a & b ); break;
				case 1: poke( R_KOFF, a & b & (a >> 3) ); break;
				case 2: poke( a & 0x7F, b ); break;
				case 3: poke( a & 0x77, b ); break;
				case 4: poke( R_KOFF, a & 1 ? 0 : 0xFF ); break;
				case 5: poke( R_FLG, a < 200 ? b & 31 : b ); break;
				case 6: m.ram.ram [a << 8 | b] = (uint8_t) rnd(256); break;
				case 7: poke( (a & 0x70) + R_FIR, b & 1 ? 0x80 : 0x7F ); break;
				default: break;
			}

			h = digest( h, dsp_m.regs, REGISTER_COUNT );
			if (!rnd(150))
			{
				S9xAPUSaveState( state [0] );
				h = digest( h, state [0], sizeof state [0] );
				if (rnd(2))
				{
					int count;
					const short *out = S9xDrainAudio( &count );
					h = digest_sound( h, out, count );
					S9xAPULoadState( state [0] );
					S9xAPUSaveState( state [1] );
					if (memcmp( state [0], state [1], sizeof state [0] ))
					{
						printf( "a state does not load back as it was\n" );
						return 0;
					}
				}
			}
			if (!(step & 63))
			{
				int count;
				const short *out = S9xDrainAudio( &count );
				h = digest_sound( h, out, count );
			}
		}
	}
	return h;
}

int main (void)
{
	static const uint32_t expected [3] = { 0x44741F6Cu, 0x3C6784EEu, 0xEC79E26Fu };
	static const char *const names [3] = { "gaussian", "cubic", "sinc" };
	int i, bad = 0;

	for (i = 0; i < 3; i++)
	{
		uint32_t h = run( i );
		int ok     = h == expected [i];
		printf( "%-8s %08lx %s\n", names [i], (unsigned long) h, ok ? "ok" : "FAILED" );
		bad |= !ok;
	}
	return bad;
}
