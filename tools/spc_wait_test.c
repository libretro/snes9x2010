/* spc_wait_test.c - the waits of the SPC700 that are left out, and the DSP that is
 * left behind.
 *
 * A sound program mostly looks at the ports and at a timer, again and again.
 * Once one round of that changed nothing the SPC700 is parked, and it, the timers
 * and the DSP are behind until something is there for it, or the frame is over.
 * That must not be seen in anything.
 *
 * While the SPC700 works the DSP does many samples at once as well, unless the
 * SPC700 gets to its registers or to what it reads or writes in RAM.
 *
 * Here are programs that go round like that, with calls, the stack, the echo and
 * all that a wait can have, and some things that it can not.  They also read and
 * write samples, the directory and the echo, and run code next to it.  Each is run
 * twice, once with everything in its time, with the same reads and writes of the
 * ports and the same frames.  What the ports say has to be the same each time, and so have
 * the samples and the state at the end of each frame.
 *
 * Build and run from the top of the tree:
 *
 *   cc -O2 -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o spc_wait_test tools/spc_wait_test.c
 *   ./spc_wait_test [programs [seed [notes]]]
 *
 * Some faults are in one of 50000 programs: run some 100000 after a change, with a
 * few seeds.  With "notes" all of them change how voices are heard and write to
 * samples that are playing, which finds faults in what is marked.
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
static int still; /* the echo has no length, and writes zeros over zeros */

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

	if (still && kind < 4)
		return rnd(6); /* where that can be */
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

/* Where samples, the directory and the echo are, and a function next to that */
static int far [4], home;
static int same; /* it writes what is there already to the DSP */
static int only_notes; /* an option: that, and writes to the samples, in all programs */
static int notes; /* it changes how voices are heard, all the time */
static int busy; /* it has notes, and writes to their samples all the time */

/* One of the things that a wait has.  It goes on after it, whatever it finds. */
static void part (int calls)
{
	static const uint8_t direct [11] = { 0xE4, 0xEB, 0xF8, 0x64, 0x3E, 0x7E, 0x24, 0x04, 0x44, 0x84, 0xA4 };
	static const uint8_t numbers [11] = { 0xE8, 0xCD, 0x8D, 0x68, 0xC8, 0xAD, 0x28, 0x08, 0x48, 0x88, 0xA8 };
	static const uint8_t alone [20] = { 0x00, 0x60, 0x80, 0xED, 0x20, 0x40, 0x7D, 0xDD, 0x5D, 0xFD,
			0x9D, 0x1C, 0x5C, 0x3C, 0x7C, 0xBC, 0x9C, 0x3D, 0xFC, 0xDC };
	static const uint8_t branch [8] = { 0x10, 0x30, 0x50, 0x70, 0x90, 0xB0, 0xD0, 0xF0 };
	uint8_t *from = at;
	int i, k;

	if (notes && !rnd(3))
	{
		/* registers of a voice, one after the other, with what changes or not */
		static const uint8_t regs [14] = { 0, 1, 3, 3, 3, 3, 4, 4, 2, 5, 6, 7, 8, 9 };
		const int few = notes == 2;

		k = few ? 3 + rnd(5) : rnd(8);
		for (i = 1 + rnd(few ? 2 : 6); i; i--)
		{
			int reg = regs [rnd(few ? 8 : 14)];

			if (!rnd(4))
				k = few ? 3 + rnd(5) : rnd(8);
			if (!few && !rnd(40))
				reg = rnd(2) ? 0x0C : 0x0D;
			put( 3, 0x8F, k * 0x10 + reg, 0xF2 );
			if (reg == 8 || reg == 9)
			{
				put( 2, 0xE4, 0xF3, 0 );                /* mov a,$F3 */
				put( 2, 0xC4, 0x35, 0 );
			}
			else if (few ? rnd(3) == 0 : rnd(3))
			{
				put( 2, 0xAB, 0x36, 0 );                /* inc $36 */
				put( 2, 0xE4, 0x36, 0 );
				put( 2, 0x28, reg == 4 ? 7 : reg == 3 ? 0x3F : 0xFF, 0 );
				put( 2, 0xC4, 0xF3, 0 );
			}
			else
				put( 3, 0x8F, reg == 4 ? rnd(8) : reg == 3 && rnd(few ? 2 : 6) ? rnd(few ? 4 : 0x20) : rnd(256), 0xF3 );
		}
		return;
	}
	if (same && !rnd(3))
	{
		/* a register of the DSP gets what it has, as most do that a sound program
		   writes, or one more, or it is only read */
		i = rnd(3) ? rnd(128) : rnd(2) ? 0x08 + rnd(2) + 0x10 * rnd(8) : rnd(2) ? 0x7C : 0x4C;
		put( 3, 0x8F, rnd(20) ? i : rnd(256), 0xF2 );
		i = rnd(40);
		if (i < 10)
			put( 3, 0xFA, 0xF3, 0xF3 );                    /* mov $F3,$F3 */
		else
		{
			if (i < 25)
				put( 2, 0xE4, 0xF3, 0 );                /* mov a,$F3 */
			else
				put( 3, 0xE5, 0xF3, 0 );                /* mov a,!$F3 */
			if (i == 39)
				put( 1, 0xBC, 0, 0 );                   /* inc a */
			if (i % 5)
				put( 2, 0xC4, 0xF3, 0 );
			else if (i % 3)
				put( 3, 0xC5, 0xF3, 0 );
		}
		if (rnd(3))
			return;
	}
	switch (busy && rnd(3) ? 20 : rnd(22))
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
		case 20: /* a byte of anything: once in a while, as time goes by */
			k = rnd(3) ? far [rnd(4)] + (rnd(2) ? rnd(0x40) : rnd(0x200) - 0x80) : rnd(0x10000);
			if (still && !rnd(3))
				k = far [1] + rnd(6);
			if (busy) /* a header, or where one loops */
				k = rnd(3) ? far [2 + rnd(2)] + rnd(40) * BRR_BLOCK_SIZE : far [0] + rnd(32);
			put( 2, 0xAB, 0x34, 0 );                       /* inc $34 */
			put( 2, 0xE4, 0x34, 0 );
			put( 2, 0x28, rnd(4) && !busy ? 0x3F : 7, 0 ); /* and a,#n */
			put( 2, 0xD0, 3, 0 );
			if (rnd(3))
				put( 3, rnd(2) ? 0xC5 : 0xD5, k, k >> 8 ); /* mov abs,a or abs+x,a */
			else
				put( 3, rnd(2) ? 0xE5 : 0xEC, k, k >> 8 );
			break;
		case 21: /* goes there and back */
			if (calls)
				put( 3, 0x3F, 0x80, home >> 8 );
			break;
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
	put( 3, 0x8F, rnd(3) || still ? 0x00 : 0x20, 0xF3 );           /* the echo */
	put( 3, 0x8F, 0x7D, 0xF2 );
	put( 3, 0x8F, still ? 0 : rnd(3), 0xF3 );
	put( 3, 0x8F, 0x6D, 0xF2 );
	i = rnd(3) ? 0x40 + rnd(0x90) : rnd(2) ? 0xF8 : rnd(6);
	if (still && rnd(2))
		i = 0;
	put( 3, 0x8F, i, 0xF3 );
	far [1] = i << 8;
	home    = ((i + rnd(60) - 30) & 0xFF) << 8;
	if (home < 0x700 || home >= 0xFF00)
		home = 0x700;
	ram [home + 0x80] = 0x00;
	ram [home + 0x81] = 0x6F;                                      /* nop, ret */
	busy = !rnd(2);
	same = !rnd(2);
	notes = !rnd(3);
	if (only_notes)
		busy = 1, notes = 1 + rnd(2);  /* 2: only what the DSP can stay behind for */
	if (busy || (notes && rnd(4)))
	{
		put( 3, 0x8F, 0x4C, 0xF2 );
		put( 3, 0x8F, rnd(256), 0xF3 );                        /* KON */
	}
	k = 0x200 + (int) (at - (ram + 0x200));
	for (i = 1 + rnd(8); i && at < ram + 0x2B0; i--)
		part( 1 );
	put( 3, 0x5F, k, k >> 8 );                                     /* jmp */

	for (k = 0; k < 3; k++)
	{
		at = ram + 0x300 + k * 0x100;
		for (i = rnd(4); i && at < ram + 0x3B0 + k * 0x100; i--)
			part( 0 );
		put( 1, 0x6F, 0, 0 );                                  /* ret */
	}
}

static void dsp_put (int reg, int value)
{
	put( 3, 0x8F, reg, 0xF2 );
	put( 3, 0x8F, value, 0xF3 );
}

static void wait (int n)
{
	put( 2, 0xCD, n, 0 );           /* mov x,#n */
	put( 1, 0x1D, 0, 0 );           /* dec x */
	put( 2, 0xD0, 0xFD, 0 );        /* bne */
}

/* A voice gets to where it would not have got with what it had before, and then that is
 * written to, when it is over or just before. */
static void chase (uint8_t *ram)
{
	const int voice = 0x10 * (3 + rnd(5));
	int i, k, n;

	for (k = 2; k < 4; k++)
		for (i = 0; i < 40; i++)
			ram [(far [k] + i * BRR_BLOCK_SIZE) & 0xFFFF] &= 0xFC;
	for (k = 2; k < 4; k++)
	{
		i = 1 + rnd(k == 2 ? 8 : 30);
		ram [(far [k] + i * BRR_BLOCK_SIZE) & 0xFFFF] |= 3;
		SET_LE16( &ram [far [0] + (k - 2) * 4], far [k] );
		SET_LE16( &ram [far [0] + (k - 2) * 4 + 2], far [k] );
	}

	at = ram + 0x200;
	dsp_put( R_FLG, 0x20 );
	dsp_put( R_PMON, 0 );
	dsp_put( voice + V_ADSR0, 0 );
	dsp_put( voice + V_GAIN, 0x7F );
	dsp_put( voice + V_SRCN, 0 );
	dsp_put( voice + V_PITCHH, rnd(3) );
	dsp_put( R_KON, 1 << (voice >> 4) );
	wait( 0 );
	dsp_put( R_KON, 0 );
	k = 0x200 + (int) (at - (ram + 0x200));
	wait( 1 + rnd(255) );
	n = rnd(3);
	if (n)
		dsp_put( voice + V_PITCHH, rnd(0x40) );
	if (n != 1)
		dsp_put( voice + V_SRCN, rnd(4) ? 1 : 0 );
	if (!rnd(3))
		dsp_put( voice + V_PITCHH, rnd(0x40) );
	for (i = 1 + rnd(3); i; i--)
	{
		wait( 1 + rnd(255) );
		n = rnd(4) ? far [2 + rnd(2)] + rnd(40 * BRR_BLOCK_SIZE) : far [0] + rnd(8);
		put( 2, 0xAB, 0x34, 0 );        /* inc $34 */
		put( 2, 0xE4, 0x34, 0 );
		if (n < far [0] || n >= far [0] + 8)
		{
			/* not the headers, so that it is where it was to be */
			if (rnd(4) && (n - far [2]) % BRR_BLOCK_SIZE == 0)
				n++;
		}
		put( 3, 0xC5, n, n >> 8 );
	}
	wait( 1 + rnd(255) );
	dsp_put( voice + V_PITCHH, rnd(3) );
	dsp_put( voice + V_SRCN, 0 );
	put( 3, 0x5F, k, k >> 8 );
}

int main (int argc, char **argv)
{
	const int programs = argc > 1 ? atoi( argv [1] ) : 3000;
	unsigned long parked = 0, late = 0, lines = 0;
	int n, way, i, k, t, line;

	Settings.HardDisableAudio = FALSE;
	if (argc > 2)
		rng ^= (uint32_t) atoi( argv [2] ) * 0x9E3779B1u;
	only_notes = argc > 3;
	S9xInitAPU();

	for (n = 0; n < programs; n++)
	{
		uint32_t seed;
		int writes;

		S9xResetAPU();
		spc_enable_rom( 0 );
		for (i = 0; i < 0x10000; i++)
			m.ram.ram [i] = (uint8_t) (i < 0x200 && rnd(2) ? 0 : rnd(256));

		/* samples in two places, in blocks of which some are the last */
		far [0] = (6 + rnd(0xF0)) << 8;
		for (k = 2; k < 4; k++)
		{
			far [k] = 0x600 + rnd(0xF800);
			for (i = 0; i < 40; i++)
				m.ram.ram [(far [k] + i * BRR_BLOCK_SIZE) & 0xFFFF] = (uint8_t) (rnd(12) << 4 | rnd(4) << 2 | (rnd(12) ? 0 : 1 + 2 * rnd(2)));
		}
		for (i = 0; i < 16; i++)
			SET_LE16( &m.ram.ram [far [0] + i * 2], rnd(8) ? far [2 + rnd(2)] : rnd(0x10000) );
		still = !rnd(4);
		program( m.ram.ram );
		if (only_notes && rnd(2))
			chase( m.ram.ram );
		for (i = 0; i < 128; i++)
			if (i != R_FLG && i != R_EDL && i != R_ESA)
				dsp_m.regs [i] = (uint8_t) rnd(256);
		dsp_m.regs [R_DIR] = (uint8_t) (far [0] >> 8);
		if (rnd(3))
			dsp_m.regs [R_PMON] = 0;
		dsp_m.regs [R_KOFF] = 0;
		if (still)
		{
			dsp_m.regs [R_EON] = rnd(8) ? 0 : 1 << rnd(8);
			if (rnd(2))
				dsp_m.regs [R_EFB] = 0;
			if (rnd(8))
				memset( &m.ram.ram [far [1]], 0, 4 );
		}
		for (i = 0; i < 128; i += 16)
		{
			if (rnd(4))
				dsp_m.regs [i + V_SRCN] = (uint8_t) rnd(8);
			if (rnd(2))
				dsp_m.regs [i + V_PITCHH] = (uint8_t) rnd(0x14);
		}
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
					k = rnd(4) ? 0 : 1 + rnd(3);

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
						spc_wait.lines = dsp_late.pause = 1000; /* all in its time */
					else
						parked += spc_wait.mode == SPC_PARKED, late += dsp_late.count > 2, lines++;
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
				printf( "FAIL program %d, frame %d:", n, i );
				for (k = 0; k < 90; k++)
					printf( " %02x", before [0x200 + k] );
				for (k = 0; k < SPC_SAVE_STATE_BLOCK_SIZE && state [0] [i] [k] == state [1] [i] [k]; k++)
					;
				printf( "\nfirst at %d of the state\n", k );
				return 1;
			}
	}
	printf( "ok: %d programs, parked for %lu%% of the lines, the DSP behind for %lu%%\n", programs,
			parked * 100 / (lines ? lines : 1), late * 100 / (lines ? lines : 1) );
	return 0;
}
