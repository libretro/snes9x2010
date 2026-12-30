/* The SuperFX goes round a loop that waits for the CPU only once or twice, and
 * takes the time for the others off.  Here are loops of any instructions, most
 * of which only look at RAM, and some that write to it or count: each is run
 * with and without that, for any length of time, and has to end the same.  Some
 * count the rounds in a register, and others fill RAM.
 *
 * The loop that runs them has most instructions in it, with the registers it
 * changes all the time in variables.  It is run on programs of all instructions
 * there are, against one after the other from the table.  Every fourth has a LOOP
 * to itself with a PLOT after it, which draws more than one pixel at a time.
 *
 * It also waits when an instruction needs the ROM or the RAM while the SNES has
 * it.  Which do is found out here by running each with something else in there.
 *
 *	cc -std=gnu89 -O2 -g -w -fsanitize=address,undefined tools/fxwait_test.c \
 *		-Isrc -Ilibretro -Ilibretro/libretro-common/include -o fxwait_test
 *	./fxwait_test [programs]
 */
#include <stdio.h>
#include <stdlib.h>
#include <retro_inline.h>
#include "../src/fxemu.c"

struct FxRegs_s	GSU;
struct FxInfo_s	SuperFX;
CMemory	Memory;
struct SSettings	Settings;
struct SCPUState	CPU;
struct STimings	Timings;
struct SRegisters	Registers;
int	S9xFxHiresOn, S9xFxHiresMarks;

void S9xFxHiresPlot4 (uint32_t x, uint32_t y, uint8_t *tile) { }
void S9xFxHiresPlot8 (uint32_t x, uint32_t y, uint8_t *tile) { }
void S9xFxHiresMark (void) { }
void S9xFxHiresSide (void) { }
void S9xFxHiresCorner (void) { }

static uint8_t	code[0x10000], code_kept[0x10000], ram[0x20000], ram_kept[0x20000], ram_plain[0x20000];
static uint8_t	registers[0x300], cache[512];
static uint32_t	seed = 1;

static uint32_t rnd (uint32_t n)
{
	seed = seed * 1664525u + 1013904223u;
	return (seed >> 12) % n;
}

/* An instruction, and how many bytes it is. */
static int put (uint8_t *at)
{
	static const uint8_t	any[] =
	{
		0x03, 0x04, 0x4d, 0x4f, 0x51, 0x62, 0x71, 0x82, 0x95, 0x96, 0x97, 0x9e, 0x9f, 0xc0, 0xc3, 0xd4, 0xe5, 0xef,
		0x3d, 0x3e, 0x3f, 0x24, 0x15, 0xb6
	};
	static const uint8_t	writes[] = { 0x31, 0x90, 0x4c, 0x4e, 0xdf, 0x02 };

	switch (rnd(12))
	{
		case 0: case 1: case 2:
			/* lm r, (xx) */
			at[0] = 0x3d;
			at[1] = 0xf0 | rnd(12);
			at[2] = (uint8_t) (rnd(8) * 2);
			at[3] = 0x10;
			return 4;
		case 3:
			/* lms, and now and then sms */
			at[0] = rnd(6) ? 0x3d : 0x3e;
			at[1] = 0xa0 | rnd(12);
			at[2] = (uint8_t) rnd(8);
			return 3;
		case 4:
			at[0] = 0xa0 | rnd(12);
			at[1] = (uint8_t) rnd(256);
			return 2;
		case 5:
			at[0] = 0x40 | rnd(12);
			return 1;
		case 6:
			at[0] = rnd(2) ? 0xb0 | rnd(12) : 0x10 | rnd(12);
			return 1;
		case 7:
			if (!rnd(4))
			{
				at[0] = writes[rnd(sizeof(writes))];
				return 1;
			}
		case 8:
			at[0] = 0x01;
			return 1;
	}
	at[0] = any[rnd(sizeof(any))];
	return 1;
}

/* Counts in RAM, and leaves the registers as if it had not. */
static int put_count (uint8_t *at)
{
	static const uint8_t	head[] = { 0x3d, 0xf1, 0x00, 0x10, 0xd1 };            /* lm r1,(1000); inc r1 */
	static const uint8_t	store[4][5] =
	{
		{ 0x3e, 0xf1, 0x00, 0x10, 0x01 },                                     /* sm (1000),r1 */
		{ 0xb1, 0x90, 0x01, 0x01, 0x01 },                                     /* from r1; sbk */
		{ 0xf2, 0x00, 0x10, 0xb1, 0x32 },                                     /* iwt r2,#1000; from r1; stw (r2) */
		{ 0x3e, 0xa1, 0x00, 0x01, 0x01 }                                      /* sms (0),r1 */
	};
	static const uint8_t	tail[] = { 0xa1, 0x05, 0xd1 };                        /* ibt r1,#5; inc r1 */

	memcpy(at,      head,          5);
	memcpy(at + 5,  store[rnd(4)], 5);
	memcpy(at + 10, tail,          3);
	return 13;
}

/* Waits for either of two places in RAM and counts, or nearly so. */
static int put_wait (uint8_t *at)
{
	const uint32_t	r = rnd(12);
	int	n = 0, k;

	for (k = 1 + rnd(2); k; k--)
	{
		const uint32_t	to = rnd(12);

		if (rnd(3))
			at[n++] = 0xd0 | (rnd(16) ? r : rnd(12));
		at[n++] = 0x3d;
		at[n++] = (rnd(2) ? 0xf0 : 0xa0) | to;
		at[n++] = (uint8_t) (rnd(8) * 2);
		if ((at[n - 2] & 0xf0) == 0xf0)
			at[n++] = 0x10;
		if (rnd(8))
			at[n++] = 0x20 | (rnd(16) ? to : rnd(12));
		at[n++] = 0xb0 | (rnd(16) ? to : rnd(12));
		if (rnd(3) == 0)
			at[n++] = 0xd0 | r;
		if (k > 1)
		{
			at[n++] = 0x06 + rnd(10);
			at[n++] = (uint8_t) rnd(3);
			at[n++] = 0x01;
		}
	}
	return n;
}

/* stw (rn); inc rn; loop; inc rn, or nearly so, from any of the four. */
static void fill (void)
{
	const uint32_t	r = 1 + rnd(10);
	const uint32_t	at = rnd(200);

	memset(code, 0x01, 256);
	code[at]     = 0x30 | r;
	code[at + 1] = 0xd0 | r;
	code[at + 2] = 0x3c;
	code[at + 3] = 0xd0 | r;
	if (!rnd(6))
		code[at + rnd(4)] = rnd(2) ? 0xd0 | rnd(12) : 0x30 | rnd(12);
	R13 = at;
	R12 = rnd(4) ? rnd(300) : rnd(0x10000);
	R15 = at + rnd(5);
	if (rnd(2))
		R0 = rnd(256) * 0x101;
	if (rnd(8))
		GSU.avReg[r] &= ~1;
	if (!rnd(8))
		GSU.vStatusReg |= 0x100 << rnd(2);
	if (!rnd(8))
		GSU.vStatusReg |= FLG_B;
	if (!rnd(8))
		GSU.pvSreg = &GSU.avReg[rnd(12)];
	if (!rnd(8))
		GSU.pvDreg = &GSU.avReg[rnd(12)];
}

static void plain (int32_t left, const uint8_t *cycles)
{
	uint32_t	idx, status;

	while (left > 0 && ((status = GSU.vStatusReg) & FLG_G))
		FX_STEP(status);
}

static int step (const struct FxRegs_s *at, uint32_t idx, struct FxRegs_s *after)
{
	const uint8_t	*cycles = fx_OpcodeCycles[0];
	int32_t	left = 100;
	int	changed;

	GSU = *at;
	memcpy(ram_kept, ram, sizeof(ram));
	FX_STEP(GSU.vStatusReg);
	*after = GSU;
	after->vRomBuffer = 0;
	changed = memcmp(ram_kept, ram, sizeof(ram)) != 0;
	memcpy(ram, ram_kept, sizeof(ram));
	return changed;
}

/* Does it wait for the RAM and for the ROM if, and only if, what is in there or
 * what it writes makes a difference? */
static int bus (const struct FxRegs_s *start)
{
	static struct FxRegs_s	at, one, other;
	uint32_t	idx, k, t;

	for (idx = 0; idx < 0x400; idx++)
	{
		int	uses_ram = FALSE, uses_rom = FALSE, waits_ram, waits_rom;

		for (t = 0; t < 40; t++)
		{
			at = *start;
			for (k = 0; k < 16; k++)
				at.avReg[k] = rnd(0x10000);
			at.pvSreg     = &GSU.avReg[rnd(14)];
			at.pvDreg     = &GSU.avReg[rnd(14)];
			at.vPipe      = (uint8_t) idx;
			at.vStatusReg = FLG_G | (idx & 0x300);
			at.vColorReg  = rnd(256);

			uses_ram |= step(&at, idx, &one);
			for (k = 0; k < sizeof(ram); k++)
				ram[k] ^= 0xa5;
			uses_ram |= step(&at, idx, &other);
			uses_ram |= memcmp(&one, &other, sizeof(one)) != 0;
			at.vRomBuffer ^= 0xa5;
			step(&at, idx, &one);
			uses_rom |= memcmp(&one, &other, sizeof(one)) != 0;
		}

		/* the program in the cache, and then not */
		GSU = *start;
		GSU.bCacheActive = TRUE;
		GSU.vCacheBaseReg = 0x8000;
		R15 = 0x81ff;
		registers[GSU_SCMR] = 0x10;
		waits_ram = fx_waitsForBus(idx);
		registers[GSU_SCMR] = 0x08;
		waits_rom = fx_waitsForBus(idx);
		if (waits_ram != uses_ram || waits_rom != uses_rom)
		{
			printf("FAIL opcode %03x: RAM %d, waits %d; ROM %d, waits %d\n", (unsigned) idx, uses_ram, waits_ram, uses_rom, waits_rom);
			return FALSE;
		}
		R15 = 0x8200;
		waits_rom = fx_waitsForBus(idx);
		GSU.vPrgBankReg = 0x70;
		registers[GSU_SCMR] = 0x10;
		waits_ram = fx_waitsForBus(idx);
		registers[GSU_SCMR] = 0x18;
		if (!waits_ram || !waits_rom || fx_waitsForBus(idx))
		{
			printf("FAIL opcode %03x, not in the cache\n", (unsigned) idx);
			return FALSE;
		}
	}
	return TRUE;
}

/* fx_run against the table, with any instructions */
static int all (const struct FxRegs_s *start, int programs)
{
	static struct FxRegs_s	begin, end;
	int	i, k;

	for (i = 0; i < programs; i++)
	{
		const int	table = rnd(3), span = !rnd(4);
		const int32_t	time = 1 + rnd(rnd(4) ? 12 : span ? 6000 : 400);
		uint32_t	at = 0;

		if (i % 50 == 0)
			for (k = 0; k < 0x10000; k++)
				code[k] = rnd(400) ? 1 + rnd(255) : 0;
		begin = *start;
		for (k = 0; k < 16; k++)
			begin.avReg[k] = rnd(8) ? rnd(0x10000) : (uint32_t) 0 - rnd(0x10000);
		begin.pvSreg      = &GSU.avReg[rnd(16)];
		begin.pvDreg      = &GSU.avReg[rnd(16)];
		begin.vStatusReg  = FLG_G | (rnd(4) << 8) | (rnd(2) ? FLG_B : 0) | (rnd(2) ? FLG_IRQ : 0);
		begin.vPipe       = (uint8_t) rnd(256);
		begin.vRomBuffer  = (uint8_t) rnd(256);
		begin.vColorReg   = rnd(256);
		begin.vPlotOptionReg = rnd(16);
		begin.vLastRamAdr = rnd(0x10000);
		begin.vSign       = rnd(0x10000);
		begin.vZero       = rnd(2) ? 0 : rnd(0x10000);
		begin.vCarry      = rnd(2);
		begin.vOverflow   = rnd(2) << 15;
		begin.vMode       = begin.vPrevMode = rnd(5);
		for (k = 0; k < 4; k++)
			fx_OpcodeTable[k << 8 | 0x4c] = fx_PlotTable[begin.vMode + (k & 1) * 5];
		S9xFxHiresOn      = !rnd(8);

		if (span)
		{
			at = rnd(0xfff0);
			code[at]     = 0x3c;
			code[at + 1] = 0x4c;
			begin.vPipe     = 0x3c;
			begin.avReg[15] = at + 1;
			begin.avReg[13] = rnd(16) ? at : 0x10000 + at;
			begin.avReg[12] = rnd(4) ? rnd(40) : begin.avReg[12];
			begin.vPrgBankReg = rnd(8) ? 0 : 0x70;
		}

		memcpy(ram_kept, ram, sizeof(ram));
		GSU = begin;
		plain(time, fx_OpcodeCycles[table]);
		end = GSU;
		memcpy(ram_plain, ram, sizeof(ram));
		memcpy(ram, ram_kept, sizeof(ram));
		GSU = begin;
		fx_runFor(time, table);
		if (memcmp(&end, &GSU, sizeof(end)) || memcmp(ram_plain, ram, sizeof(ram)))
		{
			printf("FAIL program %d of all instructions: first %02x, status %04x, time %d\n", i, begin.vPipe, (unsigned) begin.vStatusReg, (int) time);
			for (k = 0; k < (int) (sizeof(end) / 4); k++)
				if (((uint32_t *) &end)[k] != ((uint32_t *) &GSU)[k])
					printf("  %d: %x %x\n", k, (unsigned) ((uint32_t *) &end)[k], (unsigned) ((uint32_t *) &GSU)[k]);
			return FALSE;
		}
	}
	S9xFxHiresOn = 0;
	for (k = 0; k < 4; k++)
		fx_OpcodeTable[k << 8 | 0x4c] = fx_PlotTable[start->vMode + (k & 1) * 5];
	printf("ok, %d programs of all instructions\n", programs);
	return TRUE;
}

int main (int argc, char **argv)
{
	const int	programs = argc > 1 ? atoi(argv[1]) : 200000;
	static struct FxRegs_s	start, end;
	uint32_t	skipped = 0, counted = 0, filled = 0;
	int	i, k, n, from, fills;

	fx_initCycleTable();
	GSU.pvRegisters = registers;
	GSU.nRamBanks   = 2;
	GSU.pvRam       = GSU.pvRamBank = ram;
	GSU.nRomBanks   = 1;
	GSU.pvRom       = GSU.pvRomBank = GSU.pvPrgBank = code;
	GSU.pvCache     = cache;
	for (i = 0; i < 256; i++)
		GSU.apvRomBank[i] = code;
	for (i = 0; i < FX_RAM_BANKS; i++)
		GSU.apvRamBank[i] = ram + (i & 1) * 0x10000;
	for (i = 0; i < 32; i++)
	{
		GSU.apvScreen[i] = ram + 0x10000 + i * 0x20;
		GSU.x[i]         = i * 0x400;
	}
	GSU.vMode = GSU.vPrevMode = 1;
	GSU.pvScreenBase  = ram + 0x10000;
	GSU.vScreenHeight = GSU.vPrevScreenHeight = 128;
	for (i = 0; i < 0x20000; i++)
		ram[i] = (uint8_t) rnd(256);
	start = GSU;
	if (!bus(&start) || !all(&start, programs))
		return 1;
	memset(code, 0, sizeof(code));
	GSU = start;

	for (i = 0; i < programs; i++)
	{
		const uint8_t	*cycles = fx_OpcodeCycles[rnd(3)];
		int32_t	time = 1 + rnd(rnd(2) ? 40 : 3000), left;
		uint32_t	idx, status;

		/* a few instructions and a branch back to the first, or to one
		   further on, with one more behind it */
		memset(code, 0x01, 256);
		n = rnd(8) ? 0 : put_count(code);
		if (!n && !rnd(3))
			n = put_wait(code);
		for (k = n ? 0 : 1 + rnd(7); k; k--)
			n += put(code + n);
		from     = rnd(4) ? 0 : rnd(n);
		code[n]  = 0x05 + rnd(11);
		code[n + 1] = (uint8_t) (from - (n + 2));
		put(code + n + 2);

		GSU = start;
		GSU.pvSreg = GSU.pvDreg = &R0;
		for (k = 0; k < 15; k++)
		{
			/* or a place that is read, or soon another sign when counted */
			GSU.avReg[k] = rnd(3) ? rnd(0x10000) : 0x1000 + rnd(16);
			if (!rnd(3))
				GSU.avReg[k] = (rnd(2) ? 0x8000 : 0x10000) - 1 - rnd(60);
		}
		R15            = rnd(n);
		GSU.vStatusReg = FLG_G;
		if ((fills = !rnd(4)))
			fill();
		GSU.vPipe      = code[R15];
		GSU.vZero      = rnd(2);
		GSU.vSign      = rnd(2) << 15;
		GSU.vCarry     = rnd(2);
		R15++;
		memcpy(ram_kept, ram, sizeof(ram));
		memcpy(code_kept, code, 256);
		end = GSU;

		plain(time, cycles);
		{
			static struct FxRegs_s	was;

			was = GSU;
			memcpy(ram_plain, ram, sizeof(ram));
			GSU = end;
			memcpy(ram,  ram_kept,  sizeof(ram));
			memcpy(code, code_kept, 256);

			for (k = 0; k < 14 && end.avReg[k] == was.avReg[k]; k++)
				;
			left     = fx_skipRounds(time, cycles);
			if (time - left > 200)
			{
				skipped++;
				counted += !fills && k < 14;
				filled  += fills;
			}
			while (left > 0 && ((status = GSU.vStatusReg) & FLG_G))
				FX_STEP(status);

			if (memcmp(&was, &GSU, sizeof(GSU)) || memcmp(ram_plain, ram, sizeof(ram)))
			{
				printf("FAIL program %d, for %d:", i, (int) time);
				for (k = 0; k < n + 3; k++)
					printf(" %02x", code[k]);
				printf("\n");
				return 1;
			}
		}
	}
	if (skipped < (uint32_t) programs / 100 || counted < (uint32_t) programs / 200 || filled < (uint32_t) programs / 100)
	{
		printf("FAIL only %u of them waited, %u and counted, %u filled\n", (unsigned) skipped, (unsigned) counted, (unsigned) filled);
		return 1;
	}
	printf("ok: %d programs, %u waited or filled, %u of them counted, %u filled\n", programs, (unsigned) skipped, (unsigned) counted, (unsigned) filled);
	return 0;
}
