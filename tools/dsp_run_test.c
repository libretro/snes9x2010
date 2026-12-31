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
 * Those runs are short.  Then there are long ones, in which each voice goes
 * through many samples at once, and which have to give what the same number of
 * samples does one by one.
 *
 * Last are voices that are silent and go round the loop of their sample, which is
 * not decoded again if it is the same as before.  Now and then a loop changes: in
 * one of its bytes, or in how long it is.  It has to come to the same as if every
 * group was decoded at once.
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
#define LONG_ROUNDS	4000
#define SILENT_ROUNDS	1500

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

/* One after the other, and each by itself: sound, registers and state */
static int long_runs (int mode)
{
	static uint8_t ram [SPC_SAVE_STATE_BLOCK_SIZE];
	static short sound [2] [8192];
	int round, i, way;

	rng             = 0x9E3779B9u + mode;
	dsp_interp_mode = mode;
	S9xInitAPU();

	for (round = 0; round < LONG_ROUNDS; round++)
	{
		const int plain = rnd(3);
		int count [2];
		uint32_t seed;

		S9xResetAPU();
		for (i = 0; i < 0x10000; i++)
			m.ram.ram [i] = (uint8_t) rnd(256);
		for (i = 0; i < 0x10000; i += BRR_BLOCK_SIZE)
			m.ram.ram [i] = (uint8_t) (rnd(13) << 4 | rnd(4) << 2 | (rnd(plain ? 30 : 5) ? 0 : 1 + 2 * rnd(8)));
		spc_enable_rom( rnd(2) );
		for (i = 0; i < REGISTER_COUNT; i++)
			poke( i, rnd(256) );
		for (i = 0; i < REGISTER_COUNT; i += 0x10)
		{
			if (plain)
				poke( i + V_PITCHH, rnd(0x20) );
			if (rnd(3))
				poke( i + V_ADSR0, 0x80 | rnd(128) );
			if (!rnd(6))
				poke( i + V_VOLL, 0x80 );
		}
		poke( R_FLG, rnd(8) ? rnd(64) : rnd(256) );
		poke( R_NON,  rnd(3) ? 0 : rnd(256) );
		poke( R_PMON, rnd(3) ? 0 : rnd(256) );
		poke( R_KOFF, rnd(3) ? 0 : rnd(256) );
		poke( R_EDL, rnd(4) );
		poke( R_KON, 255 );
		dsp_m.counter = rnd(COUNTER_RANGE);
		DSP_RUN( 1 + rnd(4) );
		S9xAPUSaveState( state [0] );
		seed = rng;

		for (way = 0; way < 2; way++)
		{
			const short *out;
			int step;

			rng = seed;
			S9xAPULoadState( state [0] );
			for (step = 0; step < 12; step++)
			{
				int n = 1 + rnd(rnd(2) ? 20 : 400);

				if (way)
					while (n--)
						DSP_RUN( 1 );
				else
					DSP_RUN( n );

				i = rnd(256);
				switch (rnd(8))
				{
					case 0: poke( R_KON, i & rnd(256) ); break;
					case 1: poke( R_KOFF, i & rnd(256) ); break;
					case 2: case 3: poke( rnd(128), i ); break;
					case 4: poke( rnd(8) * 0x10 + V_ADSR0 + rnd(3), i ); break;
					default: break;
				}
			}
			out = S9xDrainAudio( &count [way] );
			memcpy( sound [way], out, count [way] * sizeof *out );
			if (!way)
				S9xAPUSaveState( state [1] );
			else
			{
				S9xAPUSaveState( ram );
				if (count [0] != count [1] || memcmp( sound [0], sound [1], count [0] * sizeof *out )
						|| memcmp( ram, state [1], sizeof state [1] ))
				{
					for (i = 0; i < count [0] && sound [0] [i] == sound [1] [i]; i++)
						;
					printf( "long runs FAILED: mode %d, round %d, sample %d of %d\n", mode, round, i / 2, count [0] / 2 );
					return 1;
				}
			}
		}
	}
	return 0;
}

/* Silent voices in loops without a filter 0, with what they owe kept and settled
 * at each sample */
static int silent_loops (void)
{
	static uint8_t end [2] [SPC_SAVE_STATE_BLOCK_SIZE];
	int round, i, way, step;

	rng             = 0x51ED270Bu;
	dsp_interp_mode = DSP_INTERP_GAUSSIAN;
	S9xInitAPU();

	for (round = 0; round < SILENT_ROUNDS; round++)
	{
		int start [VOICE_COUNT], blocks [VOICE_COUNT];
		uint32_t seed;

		S9xResetAPU();
		spc_enable_rom( 0 );
		for (i = 0; i < 0x10000; i++)
			m.ram.ram [i] = (uint8_t) rnd(256);
		poke( R_FLG, 0x20 );
		poke( R_DIR, 0x01 );
		for (i = 0; i < VOICE_COUNT; i++)
		{
			int k;

			start [i]  = 0x1000 + i * 0x1000;
			blocks [i] = 1 + rnd(rnd(3) ? 12 : 80);
			for (k = 0; k < blocks [i]; k++)
				m.ram.ram [start [i] + k * BRR_BLOCK_SIZE] = (uint8_t) (rnd(13) << 4 | (1 + rnd(3)) << 2 | (k == blocks [i] - 1 ? 3 : 0));
			for (k = 0; k < 4; k += 2)
				SET_LE16( &m.ram.ram [0x100 + i * 4 + k], start [i] );
			poke( i * 0x10 + V_SRCN, i );
			poke( i * 0x10 + V_PITCHL, rnd(256) );
			poke( i * 0x10 + V_PITCHH, 0x08 + rnd(0x38) );
			poke( i * 0x10 + V_ADSR0, 0xFF );
			poke( i * 0x10 + V_VOLL, 0x7F );
		}
		S9xAPUSaveState( state [0] );
		seed = rng;

		for (way = 0; way < 2; way++)
		{
			rng = seed;
			S9xAPULoadState( state [0] );
			poke( R_KON, 0xFF );
			for (step = 0; step < 16; step++)
			{
				int n = step ? rnd(rnd(3) ? 1500 : 60) : 20;
				const int v = rnd(VOICE_COUNT);
				uint8_t *const at = &m.ram.ram [start [v] + rnd(blocks [v]) * BRR_BLOCK_SIZE];

				if (!way)
				{
					if (n)
						DSP_RUN( n );
				}
				else
					while (n--)
					{
						DSP_RUN( 1 );
						for (i = 0; i < VOICE_COUNT; i++)
							if (dsp_m.voices [i].owed)
								dsp_settle_brr( &dsp_m.voices [i] );
					}

				if (!step)
				{
					poke( R_KON, 0 );
					poke( R_KOFF, 0xFF );
				}
				else switch (rnd(6))
				{
					case 0: at [1 + rnd(8)] ^= (uint8_t) (1 << rnd(8)); break;
					case 1: at [0] ^= (uint8_t) (0x10 << rnd(2)); break;  /* the shift */
					case 2: at [0] ^= 3; break;                           /* the end */
					case 3: /* it begins again, and is let go of at once */
						poke( R_KOFF, 0 );
						poke( R_KON, 1 << v );
						DSP_RUN( 2 + 2 * rnd(2) );
						poke( R_KON, 0 );
						poke( R_KOFF, 0xFF );
						break;
					default: break;
				}
			}
			S9xAPUSaveState( end [way] );
		}
		if (memcmp( end [0], end [1], sizeof end [0] ))
		{
			printf( "silent loops FAILED: round %d\n", round );
			return 1;
		}
	}
	return 0;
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
	for (i = 0; i < 3 && !bad; i++)
		bad = long_runs( i );
	if (!bad)
		printf( "long runs ok\n" );
	if (!bad && !(bad = silent_loops()))
		printf( "silent loops ok\n" );
	return bad;
}
