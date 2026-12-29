/* spc_run_test.c - runs the SPC700 for any length of time at once.
 *
 * The SNES asks for the SPC700 to be run up to some time, at each access to its
 * ports and each line.  How the time is cut must not matter, and neither must
 * that a program which waits for a timer is not gone through round by round.
 *
 * Here are programs that set timers, wait for them in each way there is and in
 * some that are nearly one, count and look at the ports.  Each is run in pieces
 * of any length and then again a clock at a time, where there is never time for
 * a second round, with states taken and loaded on the way, and has to end in the
 * same state.
 *
 * Build and run from the top of the tree:
 *
 *   cc -O2 -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o spc_run_test tools/spc_run_test.c
 *   ./spc_run_test [programs]
 *
 * It includes apu.c, and needs nothing else of the core. */

#include <stdio.h>
#include <stdlib.h>

#include "../src/apu.c"

struct SSettings Settings;
struct SCPUState CPU;

void S9xMessage (S9xMessagePriority a, S9xMessageCategory b, const char *c) { (void) a; (void) b; (void) c; }

#define PIECES	60

static uint32_t rng = 0x2545F491u;
static uint8_t  before [SPC_SAVE_STATE_BLOCK_SIZE], state [2] [SPC_SAVE_STATE_BLOCK_SIZE], taken [SPC_SAVE_STATE_BLOCK_SIZE];

static uint32_t rnd (uint32_t n)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return (rng >> 3) % n;
}

static uint8_t *put3 (uint8_t *at, int a, int b, int c)
{
	at [0] = (uint8_t) a;
	at [1] = (uint8_t) b;
	at [2] = (uint8_t) c;
	return at + 3;
}

/* Reads a timer until it is not zero, or nearly so. */
static uint8_t *put_wait (uint8_t *at)
{
	static const uint8_t direct [5] = { 0xE4, 0xEB, 0xF8, 0xF9, 0xFB };
	uint8_t *const from = at;
	const int timer = rnd(16) ? 0xFD + rnd(3) : 0xF4 + rnd(12);

	if (rnd(3))
	{
		*at++ = direct [rnd(8) ? rnd(3) : rnd(5)];
		*at++ = (uint8_t) timer;
	}
	else
		at = put3( at, 0xEC, timer, rnd(20) ? 0 : 1 );
	if (!rnd(8))
		*at++ = 0x00;                                  /* nop */
	*at++ = rnd(12) ? 0xF0 : 0xD0;                         /* beq, bne */
	*at   = (uint8_t) (from - (at + 1));
	if (!rnd(12))
		*at = 0;
	return at + 1;
}

static void program (uint8_t *at)
{
	int i;

	for (i = 0; i < 3; i++)
		at = put3( at, 0x8F, rnd(4) ? 1 + rnd(12) : rnd(256), 0xFA + i );   /* mov target,#n */
	at = put3( at, 0x8F, rnd(4) ? 7 : rnd(8), 0xF1 );                      /* mov control,#n */

	for (i = 0; i < 12; i++)
		switch (rnd(9))
		{
			case 0: at = put3( at, 0x8F, 1 + rnd(20), 0xFA + rnd(3) ); break;
			case 1: at = put3( at, 0x8F, rnd(8), 0xF1 ); break;
			case 2: *at++ = 0xAB; *at++ = (uint8_t) rnd(0x40); break;  /* inc dp */
			case 3: *at++ = 0x84; *at++ = (uint8_t) (0xF4 + rnd(12)); break;   /* adc a,dp */
			case 4: *at++ = 0xC4; *at++ = (uint8_t) (0x40 + rnd(0x40)); break; /* mov dp,a */
			case 5: at = put3( at, 0xFA, 0xF4 + rnd(4), rnd(0x80) ); break;    /* mov dp,port */
			case 6: *at++ = 0xCD; *at++ = (uint8_t) rnd(3); break;     /* mov x,#n */
			default: at = put_wait( at ); break;
		}
	put3( at, 0x5F, 0x00, 0x02 );                                          /* jmp $0200 */
}

int main (int argc, char **argv)
{
	const int programs = argc > 1 ? atoi( argv [1] ) : 3000;
	int n, way, i, t;

	Settings.HardDisableAudio = TRUE;
	S9xInitAPU();

	for (n = 0; n < programs; n++)
	{
		uint32_t seed;

		S9xResetAPU();
		spc_enable_rom( 0 );
		for (i = 0; i < 0x200; i++)
			m.ram.ram [i] = (uint8_t) rnd(256);
		program( &m.ram.ram [0x200] );
		m.cpu_regs.pc  = 0x200;
		m.cpu_regs.sp  = 0xEF;
		m.cpu_regs.psw = rnd(4) ? 0 : rnd(256) & ~0x20;
		S9xAPUSaveState( before );
		seed = rng;

		for (way = 0; way < 2; way++)
		{
			rng = seed;
			S9xAPULoadState( before );
			for (i = 0; i < PIECES; i++)
			{
				const int length = 1 + rnd(rnd(3) ? 70 : 5000);
				const int port   = rnd(length + 1);

				/* the SNES writes to a port somewhere in it */
				if (way)
					for (t = 1; t < port; t++)
						spc_run_until_( t );
				spc_run_until_( port );
				m.smp_regs [1] [R_CPUIO0 + rnd(4)] = (uint8_t) rnd(256);
				if (way)
					for (t = port + 1; t < length; t++)
						spc_run_until_( t );
				spc_end_frame( length );

				/* nor does it matter that a state is taken, or loaded */
				if (way && !(i % 5))
					S9xAPUSaveState( taken );
				if (way && !(i % 15))
					S9xAPULoadState( taken );
			}
			S9xAPUSaveState( state [way] );
		}
		if (memcmp( state [0], state [1], sizeof state [0] ))
		{
			printf( "FAIL program %d:", n );
			for (i = 0; i < 60; i++)
				printf( " %02x", before [0x200 + i] );
			for (i = 0; state [0] [i] == state [1] [i]; i++)
				;
			printf( "\nfirst at %d: %02x, a clock at a time %02x\n", i, state [0] [i], state [1] [i] );
			return 1;
		}
	}
	printf( "ok: %d programs\n", programs );
	return 0;
}
