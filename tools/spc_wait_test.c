/* spc_wait_test.c - the waits of the SPC700 that are left out.
 *
 * A sound program mostly looks at the ports and at a timer, again and again.
 * Once one round of that changed nothing the SPC700 is parked, and it, the timers
 * and the DSP are behind until something is there for it, or the frame is over.
 * That must not be seen in anything.
 *
 * Here are programs that go round like that, with calls, the stack, the echo and
 * all that a wait can have, and some things that it can not.  Each is run twice,
 * once without looking for waits, with the same reads and writes of the ports and
 * the same frames.  What the ports say has to be the same each time, and so have
 * the samples and the state at the end of each frame.
 *
 * Build and run from the top of the tree:
 *
 *   cc -O2 -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o spc_wait_test tools/spc_wait_test.c
 *   ./spc_wait_test [programs]
 *
 * It includes apu.c, and needs nothing else of the core. */

#include <stdio.h>
#include <stdlib.h>

#include "../src/apu.c"

struct SSettings Settings;
struct SCPUState CPU;

void S9xMessage (S9xMessagePriority a, S9xMessageCategory b, const char *c) { (void) a; (void) b; (void) c; }

#define FRAMES	8

static uint32_t rng = 0x1B873593u;
static uint8_t  before [SPC_SAVE_STATE_BLOCK_SIZE], state [2] [FRAMES] [SPC_SAVE_STATE_BLOCK_SIZE];
static uint32_t sums [2] [FRAMES];

static uint32_t rnd (uint32_t n)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return (rng >> 3) % n;
}

static uint8_t *at;

static void put (int n, int a, int b, int c)
{
	*at++ = (uint8_t) a;
	if (n > 1)
		*at++ = (uint8_t) b;
	if (n > 2)
		*at++ = (uint8_t) c;
}

/* An address in the direct page: ports, timers, some RAM, and rarely any */
static int where (void)
{
	const int kind = rnd(40);

	if (kind < 12)
		return 0xF4 + rnd(4);
	if (kind < 20)
		return 0xFD + rnd(3);
	if (kind == 20)
		return 0xF0 + rnd(16);
	if (kind == 21)
		return rnd(256);
	return 0x20 + rnd(4);
}

static int ram_or_port (void)
{
	return rnd(5) ? 0x20 + rnd(4) : rnd(6) ? 0xF4 + rnd(4) : where();
}

/* One of the things that a wait has.  It goes on after it, whatever it finds. */
static void part (int calls)
{
	static const uint8_t direct [11] = { 0xE4, 0xEB, 0xF8, 0x64, 0x3E, 0x7E, 0x24, 0x04, 0x44, 0x84, 0xA4 };
	static const uint8_t numbers [11] = { 0xE8, 0xCD, 0x8D, 0x68, 0xC8, 0xAD, 0x28, 0x08, 0x48, 0x88, 0xA8 };
	static const uint8_t alone [20] = { 0x00, 0x60, 0x80, 0xED, 0x20, 0x40, 0x7D, 0xDD, 0x5D, 0xFD,
			0x9D, 0x1C, 0x5C, 0x3C, 0x7C, 0xBC, 0x9C, 0x3D, 0xFC, 0xDC };
	static const uint8_t branch [8] = { 0x10, 0x30, 0x50, 0x70, 0x90, 0xB0, 0xD0, 0xF0 };
	uint8_t *from = at;
	int i;

	switch (rnd(20))
	{
		case 0: case 1: /* waits for a timer or a port here */
			put( 2, 0xE4 + (rnd(2) ? 0x14 : 0), where(), 0 );
			if (rnd(3) == 0)
				put( 2, 0x64, where(), 0 );
			put( 2, rnd(8) ? 0xF0 : branch [rnd(8)], (from - at) - 2, 0 );
			break;
		case 2: case 3: /* has something been written?  Then that is the answer. */
			i = rnd(4);
			put( 2, 0xE4, 0xF4 + i, 0 );
			put( 2, 0x64, 0x20 + i, 0 );
			put( 2, 0xF0, 6, 0 );
			put( 2, 0xC4, 0x20 + i, 0 );
			put( 2, 0xC4, 0xF4 + i, 0 );
			put( 2, 0xAB, 0x30 + i, 0 );
			break;
		case 4: /* and so for a timer: a note for that */
			put( 2, 0xEB, 0xFD + rnd(3), 0 );
			put( 2, 0xF0, 6, 0 );
			put( 3, 0x8F, rnd(3) ? 0x4C : rnd(128), 0xF2 );
			put( 3, 0x8F, 1 << rnd(8), 0xF3 );
			break;
		case 5: put( 3, 0x2E, where(), rnd(3) ); break;
		case 6: put( 3, 0x03 + 0x10 * rnd(16), where(), rnd(3) ); break;
		case 7: put( 2, direct [rnd(11)], where(), 0 ); break;
		case 8: put( 3, direct [rnd(11)] + 1, where(), rnd(12) ? 0 : 1 ); break;
		case 9: put( 2, numbers [rnd(11)], rnd(3) ? 0 : rnd(256), 0 ); break;
		case 10: put( 1, alone [rnd(rnd(3) ? 10 : 20)], 0, 0 ); break;
		case 11: put( 3, 0x78, rnd(3), where() ); break;
		case 12: put( 3, 0x69, 0x20 + rnd(4), rnd(3) ? 0xF4 + rnd(4) : 0x20 + rnd(4) ); break;
		case 13: put( 3, 0xFA, rnd(4) ? 0xF4 + rnd(4) : where(), ram_or_port() ); break;
		case 14: put( 3, 0x8F, rnd(3), ram_or_port() ); break;
		case 15: put( 2, rnd(3) ? 0xC4 : rnd(2) ? 0xCB : 0xD8, ram_or_port(), 0 ); break;
		case 16:
			i = rnd(4) * 0x20;
			put( 1, 0x0D + i, 0, 0 );
			put( 1, i == 0 ? 0xAE : 0x8E + i, 0, 0 );
			break;
		case 17: put( 3, rnd(2) ? 0xF5 : 0xF6, rnd(8) ? 0x20 : rnd(256), rnd(8) ? 0 : rnd(256) ); break;
		case 18: put( 2, branch [rnd(8)], rnd(3), 0 ); break;
		default:
			if (calls)
				put( 3, 0x3F, 0x00, 0x03 + rnd(3) );
			else
				put( 2, rnd(2) ? 0xF4 : 0xFB, 0x18 + rnd(16), 0 );
			break;
	}
}

static void program (uint8_t *ram)
{
	int i, k;

	at = ram + 0x200;
	for (i = 0; i < 3; i++)
		put( 3, 0x8F, rnd(4) ? 1 + rnd(24) : rnd(256), 0xFA + i );   /* mov target,#n */
	put( 3, 0x8F, rnd(4) ? 7 : rnd(8), 0xF1 );                      /* mov control,#n */
	put( 3, 0x8F, 0x6C, 0xF2 );
	put( 3, 0x8F, rnd(3) ? 0x00 : 0x20, 0xF3 );                    /* the echo */
	put( 3, 0x8F, 0x7D, 0xF2 );
	put( 3, 0x8F, rnd(3), 0xF3 );
	put( 3, 0x8F, 0x6D, 0xF2 );
	put( 3, 0x8F, rnd(3) ? 0x40 + rnd(0x90) : rnd(2) ? 0xF8 : rnd(6), 0xF3 );
	k = 0x200 + (int) (at - (ram + 0x200));
	for (i = 1 + rnd(8); i; i--)
		part( 1 );
	put( 3, 0x5F, k, k >> 8 );                                     /* jmp */

	for (k = 0; k < 3; k++)
	{
		at = ram + 0x300 + k * 0x100;
		for (i = rnd(4); i; i--)
			part( 0 );
		put( 1, 0x6F, 0, 0 );                                  /* ret */
	}
}

int main (int argc, char **argv)
{
	const int programs = argc > 1 ? atoi( argv [1] ) : 3000;
	unsigned long parked = 0, lines = 0;
	int n, way, i, t, line;

	Settings.HardDisableAudio = FALSE;
	S9xInitAPU();

	for (n = 0; n < programs; n++)
	{
		uint32_t seed;
		int writes;

		S9xResetAPU();
		spc_enable_rom( 0 );
		for (i = 0; i < 0x10000; i++)
			m.ram.ram [i] = (uint8_t) (i < 0x200 && rnd(2) ? 0 : rnd(256));
		program( m.ram.ram );
		for (i = 0; i < 128; i++)
			if (i != R_FLG && i != R_EDL && i != R_ESA)
				dsp_m.regs [i] = (uint8_t) rnd(256);
		m.cpu_regs.pc  = 0x200;
		m.cpu_regs.sp  = rnd(4) ? 0xEF : rnd(4) ? 0xFF : rnd(6);
		m.cpu_regs.psw = 0;
		S9xAPUSaveState( before );
		seed   = rng;
		writes = 1 + rnd(400);

		for (way = 0; way < 2; way++)
		{
			rng = seed;
			S9xAPULoadState( before );
			for (i = 0; i < FRAMES; i++)
			{
				const short *samples;
				uint32_t sum = 0;
				int count;

				for (line = 0; line < 262; line++)
				{
					const int length = 60 + rnd(6);
					int k = rnd(4) ? 0 : 1 + rnd(3);

					for (t = 0; k; k--)
					{
						t += rnd(length - t + 1);
						if (rnd(writes))
							sum = sum * 31 + spc_run_until_( t ) [rnd(4)];
						else
						{
							const int port = rnd(4);
							spc_write_port( t, port, (uint8_t) (rnd(4) ? rnd(256) : m.smp_regs [0] [R_CPUIO0 + port]) );
						}
					}
					if (way)
						spc_wait.lines = 1000; /* do not look for one */
					else
						parked += spc_wait.mode == SPC_PARKED, lines++;
					spc_end_frame( length );
				}
				t = rnd(60);
				if (rnd(2))
					spc_run_until_( t );
				S9xAPUEndFrame();
				samples = S9xDrainAudio( &count );
				while (count--)
					sum = sum * 31 + (uint16_t) *samples++;
				sums [way] [i] = sum;
				S9xAPUSaveState( state [way] [i] );
				if (!way && !rnd(4))
					S9xAPULoadState( state [way] [i] );
				else if (way)
					rnd(4);
			}
		}
		for (i = 0; i < FRAMES; i++)
			if (sums [0] [i] != sums [1] [i] || memcmp( state [0] [i], state [1] [i], sizeof state [0] [0] ))
			{
				int k;

				printf( "FAIL program %d, frame %d:", n, i );
				for (k = 0; k < 90; k++)
					printf( " %02x", before [0x200 + k] );
				for (k = 0; k < SPC_SAVE_STATE_BLOCK_SIZE && state [0] [i] [k] == state [1] [i] [k]; k++)
					;
				printf( "\nfirst at %d of the state\n", k );
				return 1;
			}
	}
	printf( "ok: %d programs, parked for %lu%% of the lines\n", programs, parked * 100 / (lines ? lines : 1) );
	return 0;
}
