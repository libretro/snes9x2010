/***********************************************************************************
  Snes9x - Portable Super Nintendo Entertainment System (TM) emulator.

  (c) Copyright 1996 - 2002  Gary Henderson (gary.henderson@ntlworld.com),
                             Jerremy Koot (jkoot@snes9x.com)

  (c) Copyright 2002 - 2004  Matthew Kendora

  (c) Copyright 2002 - 2005  Peter Bortas (peter@bortas.org)

  (c) Copyright 2004 - 2005  Joel Yliluoma (http://iki.fi/bisqwit/)

  (c) Copyright 2001 - 2006  John Weidman (jweidman@slip.net)

  (c) Copyright 2002 - 2006  funkyass (funkyass@spam.shaw.ca),
                             Kris Bleakley (codeviolation@hotmail.com)

  (c) Copyright 2002 - 2010  Brad Jorsch (anomie@users.sourceforge.net),
                             Nach (n-a-c-h@users.sourceforge.net),
                             zones (kasumitokoduck@yahoo.com)

  (c) Copyright 2006 - 2007  nitsuja

  (c) Copyright 2009 - 2010  BearOso,
                             OV2


  BS-X C emulator code
  (c) Copyright 2005 - 2006  Dreamer Nom,
                             zones

  C4 x86 assembler and some C emulation code
  (c) Copyright 2000 - 2003  _Demo_ (_demo_@zsnes.com),
                             Nach,
                             zsKnight (zsknight@zsnes.com)

  C4 C++ code
  (c) Copyright 2003 - 2006  Brad Jorsch,
                             Nach

  DSP-1 emulator code
  (c) Copyright 1998 - 2006  _Demo_,
                             Andreas Naive (andreasnaive@gmail.com),
                             Gary Henderson,
                             Ivar (ivar@snes9x.com),
                             John Weidman,
                             Kris Bleakley,
                             Matthew Kendora,
                             Nach,
                             neviksti (neviksti@hotmail.com)

  DSP-2 emulator code
  (c) Copyright 2003         John Weidman,
                             Kris Bleakley,
                             Lord Nightmare (lord_nightmare@users.sourceforge.net),
                             Matthew Kendora,
                             neviksti

  DSP-3 emulator code
  (c) Copyright 2003 - 2006  John Weidman,
                             Kris Bleakley,
                             Lancer,
                             z80 gaiden

  DSP-4 emulator code
  (c) Copyright 2004 - 2006  Dreamer Nom,
                             John Weidman,
                             Kris Bleakley,
                             Nach,
                             z80 gaiden

  OBC1 emulator code
  (c) Copyright 2001 - 2004  zsKnight,
                             pagefault (pagefault@zsnes.com),
                             Kris Bleakley
                             Ported from x86 assembler to C by sanmaiwashi

  SPC7110 and RTC C++ emulator code used in 1.39-1.51
  (c) Copyright 2002         Matthew Kendora with research by
                             zsKnight,
                             John Weidman,
                             Dark Force

  SPC7110 and RTC C++ emulator code used in 1.52+
  (c) Copyright 2009         byuu,
                             neviksti

  S-DD1 C emulator code
  (c) Copyright 2003         Brad Jorsch with research by
                             Andreas Naive,
                             John Weidman

  S-RTC C emulator code
  (c) Copyright 2001 - 2006  byuu,
                             John Weidman

  ST010 C++ emulator code
  (c) Copyright 2003         Feather,
                             John Weidman,
                             Kris Bleakley,
                             Matthew Kendora

  Super FX x86 assembler emulator code
  (c) Copyright 1998 - 2003  _Demo_,
                             pagefault,
                             zsKnight

  Super FX C emulator code
  (c) Copyright 1997 - 1999  Ivar,
                             Gary Henderson,
                             John Weidman

  Sound emulator code used in 1.5-1.51
  (c) Copyright 1998 - 2003  Brad Martin
  (c) Copyright 1998 - 2006  Charles Bilyue'

  Sound emulator code used in 1.52+
  (c) Copyright 2004 - 2007  Shay Green (gblargg@gmail.com)

  SH assembler code partly based on x86 assembler code
  (c) Copyright 2002 - 2004  Marcus Comstedt (marcus@mc.pp.se)

  2xSaI filter
  (c) Copyright 1999 - 2001  Derek Liauw Kie Fa

  HQ2x, HQ3x, HQ4x filters
  (c) Copyright 2003         Maxim Stepin (maxim@hiend3d.com)

  NTSC filter
  (c) Copyright 2006 - 2007  Shay Green

  GTK+ GUI code
  (c) Copyright 2004 - 2010  BearOso

  Win32 GUI code
  (c) Copyright 2003 - 2006  blip,
                             funkyass,
                             Matthew Kendora,
                             Nach,
                             nitsuja
  (c) Copyright 2009 - 2010  OV2

  Mac OS GUI code
  (c) Copyright 1998 - 2001  John Stiles
  (c) Copyright 2001 - 2010  zones

  (c) Copyright 2010 - 2016 Daniel De Matteis. (UNDER NO CIRCUMSTANCE 
  WILL COMMERCIAL RIGHTS EVER BE APPROPRIATED TO ANY PARTY)

  Specific ports contains the works of other authors. See headers in
  individual files.


  Snes9x homepage: http://www.snes9x.com/

  Permission to use, copy, modify and/or distribute Snes9x in both binary
  and source form, for non-commercial purposes, is hereby granted without
  fee, providing that this license information and copyright notice appear
  with all copies and any derived work.

  This software is provided 'as-is', without any express or implied
  warranty. In no event shall the authors be held liable for any damages
  arising from the use of this software or it's derivatives.

  Snes9x is freeware for PERSONAL USE only. Commercial users should
  seek permission of the copyright holders first. Commercial use includes,
  but is not limited to, charging money for Snes9x or software derived from
  Snes9x, including Snes9x or derivatives in commercial game bundles, and/or
  using Snes9x as a promotion for your commercial product.

  The copyright holders request that bug fixes and improvements to the code
  should be forwarded to them so everyone can benefit from the modifications
  in future versions.

  Super NES and Super Nintendo Entertainment System are trademarks of
  Nintendo Co., Limited and its subsidiary companies.
 ***********************************************************************************/

#include <string.h>
#include "snes9x.h"
#include "memmap.h"
#include "getset.h"
#include "cpuops.h"
#include "dma.h"
#include "apu.h"
#include "fxinst.h"
#include "fxemu.h"
#include "spc7110.h"
#include "srtc.h"
#include "bsflash.h"
#include "boolean.h"
#include "controls.h"
#include "cheats.h"
#include "ppu.h"
#include "snapshot.h"
#if defined(HAVE_RHI)
#include "../rhi/rhi.h"
#endif

extern struct SLineData		LineData[240];
extern struct SLineMatrixData	LineMatrixData[240];
extern uint8_t	*HDMAMemPointers[8];
static uint32_t idle_loop_target_pc;

/* What the main loop has to do after an instruction besides the next one.  It only
 * looks at CPU.Flags after each: whatever sets one of these in a run sets
 * AFTER_OP_FLAG there too. */
#define AFTER_FRAME	1	/* the frame is finished */
#define AFTER_SA1	2	/* run the SA-1 */
#define AFTER_SPEEDHACK	4	/* skip the wait at idle_loop_target_pc */
static uint8_t AfterOp;

static void S9xScheduleForState (void);

/* Set when a frame has started in a run that has already shown one. */
static uint8_t AcquireLate = FALSE;

/* Whether the vertical blank of this frame has begun. */
static uint8_t FrameEnded = FALSE;

/* How many rows the first field of the picture has had. */
static int FirstFieldRows;

/* What an opcode may do inside a loop that is collapsed.  1: it reads
 * memory or works on registers, and writes nothing - loads, compares,
 * arithmetic on A, register transfers, flag changes other than I, NOP,
 * WAI, branches and JMP.  2: REP and SEP, if it is not the interrupt mask.
 * 3: a call, and 4: a return.  5: it counts in memory.
 * 0: anything else that writes memory or uses the stack, or changes the
 * interrupt mask. */
static const uint8_t S9xIdleLoopOp[256] =
{
/*     x0 x1 x2 x3 x4 x5 x6 x7 x8 x9 xA xB xC xD xE xF */
	0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 0, 1, 0, 1,  /* 0x */
	1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1, 0, 1, 0, 1,  /* 1x */
	3, 1, 3, 1, 1, 1, 0, 1, 0, 1, 1, 0, 1, 1, 0, 1,  /* 2x */
	1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 0, 1,  /* 3x */
	0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 0, 1, 1, 0, 1,  /* 4x */
	1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 1, 0, 1,  /* 5x */
	4, 1, 0, 1, 0, 1, 0, 1, 0, 1, 1, 4, 0, 1, 0, 1,  /* 6x */
	1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1, 0, 1,  /* 7x */
	1, 0, 1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0,  /* 8x */
	1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1, 0, 0, 0, 0,  /* 9x */
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1,  /* Ax */
	1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,  /* Bx */
	1, 1, 2, 1, 1, 1, 5, 1, 1, 1, 1, 1, 1, 1, 5, 1,  /* Cx */
	1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1,  /* Dx */
	1, 1, 2, 1, 1, 1, 5, 1, 1, 1, 1, 1, 1, 1, 5, 1,  /* Ex */
	1, 1, 1, 1, 0, 1, 0, 1, 1, 1, 0, 0, 0, 1, 0, 1   /* Fx */
};

void S9xIdleLoopReset (void)
{
	CPU.Flags         &= ~IDLE_PROBE_FLAG;
	IdleLoop.Armed     = FALSE;
	IdleLoop.Listening = FALSE;
}

/* Registers.PBPC.  The CPU has just written the lower half, and a read of the whole
 * would have to wait for that. */
static INLINE uint32_t S9xIdleLoopPC (void)
{
	return ((uint32_t) Registers.PB << 16) | Registers.PCw;
}

/* The trips are only the same when nothing but the game's own code
 * runs between them: no second CPU, no interrupt about to be taken,
 * no per-game cycle hack moving the clock. */
static INLINE bool S9xIdleLoopAllowed (void)
{
	return !(CPU.Flags & ~(IRQ_FLAG | IDLE_PROBE_FLAG)) && !Settings.SA1 && !(AfterOp & AFTER_SPEEDHACK);
}

/* X, Y, and the flags that go with them if one of the two counts: then that has to
 * be the next number, and not the last. */
static INLINE bool S9xIdleLoopSameIndex (void)
{
	const uint16_t	mask = CheckIndex() ? 0xff : 0xffff;
	uint16_t	x = IdleLoop.Regs.X.W, y = IdleLoop.Regs.Y.W;

	switch (IdleLoop.Counts)
	{
		case 0xca:	x = (x - 1) & mask;	break;
		case 0xe8:	x = (x + 1) & mask;	break;
		case 0x88:	y = (y - 1) & mask;	break;
		case 0xc8:	y = (y + 1) & mask;	break;
		default:
			if (IdleLoop.Status[1] != ICPU._Zero || IdleLoop.Status[2] != ICPU._Negative)
				return FALSE;
			break;
	}
	return x == Registers.X.W && y == Registers.Y.W;
}

static INLINE bool S9xIdleLoopSameState (void)
{
	return IdleLoop.Regs.A.W  == Registers.A.W
		&& IdleLoop.Regs.S.W  == Registers.S.W
		&& IdleLoop.Regs.D.W  == Registers.D.W
		&& IdleLoop.Regs.P.W  == Registers.P.W
		&& IdleLoop.Regs.DB   == Registers.DB
		&& IdleLoop.Status[0] == ICPU._Carry
		&& S9xIdleLoopSameIndex()
		&& IdleLoop.Status[3] == ICPU._Overflow
		&& IdleLoop.OpenBus   == OpenBus
		&& IdleLoop.Flags     == CPU.Flags
		&& IdleLoop.IRQPending == CPU.IRQPending
		&& IdleLoop.IRQActive == CPU.IRQActive
		&& IdleLoop.WaitingForInterrupt == CPU.WaitingForInterrupt;
}

/* A trip starts here, in the state that is on record. */
static INLINE void S9xIdleLoopHead (void)
{
	IdleLoop.HeadEffects = IdleLoop.Effects;
	IdleLoop.HeadReads   = IdleLoop.Reads;
	IdleLoop.HeadEvent   = CPU.WhichEvent;
	IdleLoop.HeadCycles  = CPU.Cycles;
	IdleLoop.Limit       = S9X_IDLE_NO_LIMIT;
}

static void S9xIdleLoopRecord (void)
{
	IdleLoop.Regs        = Registers;
	IdleLoop.Status[0]   = ICPU._Carry;
	IdleLoop.Status[1]   = ICPU._Zero;
	IdleLoop.Status[2]   = ICPU._Negative;
	IdleLoop.Status[3]   = ICPU._Overflow;
	IdleLoop.OpenBus     = OpenBus;
	IdleLoop.Flags       = CPU.Flags;
	IdleLoop.IRQPending  = CPU.IRQPending;
	IdleLoop.IRQActive   = CPU.IRQActive;
	IdleLoop.WaitingForInterrupt = CPU.WaitingForInterrupt;
	IdleLoop.Trip        = 0;
	IdleLoop.Sources     = 0;
	IdleLoop.Checks      = S9X_IDLE_NOT_TRIED;
	S9xIdleLoopHead();
}

/* $4212 now, as REGISTER_4212 has it, and in change the next time in this
 * scanline that it is another. */
static INLINE uint8_t S9xIdleLoop4212 (int32_t *change)
{
	const int32_t	below = CPU.V_Counter - (PPU.ScreenHeight + FIRST_VISIBLE_LINE);
	const uint8_t	lines = (below < 0) ? 0 : (below < 3) ? 0x81 : 0x80;

	*change = S9X_IDLE_NO_LIMIT;
	if (CPU.Cycles < Timings.HBlankEnd)
	{
		*change = Timings.HBlankEnd;
		return lines | 0x40;
	}
	if (CPU.Cycles < Timings.HBlankStart)
	{
		*change = Timings.HBlankStart;
		return lines;
	}
	return lines | 0x40;
}

/* A read that leaves directly mapped memory, while a trip is being
 * watched.  Three status registers a game polls while it waits only change
 * with the clock or in an event, and a second read sees what the first did.
 * Every other access counts as an effect. */
void S9xIdleLoopRead (const uint8_t *GetAddress, uint32_t Address)
{
	if ((intptr_t) GetAddress == MAP_CPU && (Address & 0xffff) == 0x4212)
	{
		int32_t change;

		IdleLoop.Answer[0] = S9xIdleLoop4212(&change);
		IdleLoop.Sources  |= S9X_IDLE_4212;
		if (change < IdleLoop.Limit)
			IdleLoop.Limit = change;
		IdleLoop.Reads++;
	}
	else if ((intptr_t) GetAddress == MAP_CPU && (Address & 0xffff) == 0x4210
			&& Memory.FillRAM[0x4210] == MAX_5A22_VERSION)
	{
		IdleLoop.Sources |= S9X_IDLE_4210;
		IdleLoop.Reads++;
	}
	else if ((intptr_t) GetAddress == MAP_PPU && (Address & 0xffff) == 0x3030 && Settings.SuperFX)
	{
		/* the SuperFX runs once a scanline, in an event */
		IdleLoop.Answer[1] = Memory.FillRAM[0x3030];
		IdleLoop.Sources  |= S9X_IDLE_3030;
		IdleLoop.Reads++;
	}
	else
		IdleLoop.Effects++;
}

/* Would the reads of the trip that was measured have the same answers now?
 * Sets the limit until when. */
static bool S9xIdleLoopSameAnswers (void)
{
	IdleLoop.Limit = S9X_IDLE_NO_LIMIT;
	if (!IdleLoop.Sources)
		return TRUE;
	if ((IdleLoop.Sources & S9X_IDLE_4212) && S9xIdleLoop4212(&IdleLoop.Limit) != IdleLoop.TripAnswer[0])
		return FALSE;
	if ((IdleLoop.Sources & S9X_IDLE_3030) && Memory.FillRAM[0x3030] != IdleLoop.TripAnswer[1])
		return FALSE;
	return !(IdleLoop.Sources & S9X_IDLE_4210) || Memory.FillRAM[0x4210] == MAX_5A22_VERSION;
}

/* How many reads of an instruction of a loop could be of what the SuperFX
 * writes to, which is only RAM of the game pak, or more than that.  A read of a
 * register is one of them, a plain read of work RAM is not. */
static uint32_t S9xIdleLoopPakReads (const uint8_t *code)
{
	const uint8_t	op = code[0];
	uint32_t	address;

	switch (op & 15)
	{
		case 0x4:
		case 0x5:
		case 0x6:	/* direct page */
			address = (Registers.D.W + code[1]) & 0xffff;
			break;
		case 0xc:
		case 0xd:
		case 0xe:	/* absolute */
			address = ICPU.ShiftedDB + code[1] + (code[2] << 8);
			break;
		case 0xf:	/* long */
			address = code[1] | (code[2] << 8) | ((uint32_t) code[3] << 16);
			break;
		case 0x9:	/* immediate, or absolute with Y */
			return (op >> 4) & 1;
		case 0x1:
		case 0x3:
		case 0x7:	/* the address is in memory */
			return 4;
		case 0x2:	/* LDX immediate, or the address is in memory */
			return ((op >> 4) & 1) << 2;
		case 0xb:	/* TCD moves the direct page */
			return (op == 0x5b) ? 4 : 0;
		default:
			return 0;
	}
	/* with an index in every second row */
	if (op & 0x10)
		return 1;
	return (address & 0xfe0000) != 0x7e0000 && (address & 0x40ffff) >= 0x1fff;
}

#define S9X_IDLE_NOTHING	0xffffffffu
#define S9X_IDLE_ANYTHING	0xfffffffeu

/* Where an address is in work RAM */
static uint32_t S9xIdleLoopRAM (uint32_t address)
{
	address &= 0xffffff;
	if ((address & 0xfe0000) == 0x7e0000)
		return address & 0x1ffff;
	return (!(address & 0x400000) && (address & 0xffff) < 0x2000) ? (address & 0x1fff) : S9X_IDLE_NOTHING;
}

/* The location in work RAM that an instruction of a loop uses, or nothing, or
 * anything if that is not plain to see. */
static uint32_t S9xIdleLoopReach (const uint8_t *code)
{
	const uint8_t	op = code[0];
	uint32_t	address;

	switch (op & 15)
	{
		case 0x0:
			return (op == 0x20 || op == 0x60) ? S9X_IDLE_ANYTHING : S9X_IDLE_NOTHING;
		case 0x2:
			return ((op & 0x10) || op == 0x22) ? S9X_IDLE_ANYTHING : S9X_IDLE_NOTHING;
		case 0x8:
		case 0xa:
			return S9X_IDLE_NOTHING;
		case 0x9:
			return (op & 0x10) ? S9X_IDLE_ANYTHING : S9X_IDLE_NOTHING;
		case 0xb:
			return (op == 0xcb) ? S9X_IDLE_NOTHING : S9X_IDLE_ANYTHING;
		case 0x4:
		case 0x5:
		case 0x6:	/* direct page */
			address = (Registers.D.W + code[1]) & 0xffff;
			break;
		case 0xc:
		case 0xd:
		case 0xe:	/* absolute, and the two jumps */
			if (op == 0x4c || op == 0x5c)
				return S9X_IDLE_NOTHING;
			address = ICPU.ShiftedDB + code[1] + (code[2] << 8);
			break;
		case 0xf:	/* long */
			address = code[1] | (code[2] << 8) | ((uint32_t) code[3] << 16);
			break;
		default:	/* the address is in memory, or on the stack */
			return S9X_IDLE_ANYTHING;
	}
	if (op & 0x10)
		return S9X_IDLE_ANYTHING;
	return S9xIdleLoopRAM(address);
}

/* The instruction that is about to be executed, or NULL if it is not one that a
 * wait can have. */
static const uint8_t *S9xIdleLoopCode (void)
{
	const uint8_t	*code = CPU.PCBase;

	/* one that could go on in the next block is run in another way */
	if (!code || (Registers.PCw & MEMMAP_MASK) + 4 >= MEMMAP_BLOCK_SIZE || CheckEmulation())
		return NULL;
	code += Registers.PCw;
	if (!Memory.BlockIsROM[(S9xIdleLoopPC() & 0xffffff) >> MEMMAP_SHIFT]
			&& (uintptr_t) code - (uintptr_t) Memory.RAM >= 0x20000)
		return NULL;
	if (!S9xIdleLoopOp[*code] || (S9xIdleLoopOp[*code] == 2 && (code[1] & IRQ)))
		return NULL;
	return code;
}

/* A call puts on the stack where it is, which has to be there already. */
static void S9xIdleLoopCall (uint8_t op)
{
	const uint8_t	*at = Memory.RAM + Registers.S.W;
	const uint16_t	back = (uint16_t) (Registers.PCw + ((op == 0x20) ? 2 : 3));

	if ((uint16_t) (Registers.S.W - 4) >= 0x1ff0)
		IdleLoop.Effects++;
	else if (op == 0x20)
	{
		if (at[0] != (uint8_t) (back >> 8) || at[-1] != (uint8_t) back)
			IdleLoop.Effects++;
	}
	else if (at[0] != Registers.PB || at[-1] != (uint8_t) (back >> 8) || at[-2] != (uint8_t) back)
		IdleLoop.Effects++;
}

/* Takes down the next instruction of the first trip.  FALSE if this is no wait. */
static bool S9xIdleLoopStep (void)
{
	const uint8_t	*const code = S9xIdleLoopCode();
	uint32_t	n = IdleLoop.Steps;

	/* back to one that was here already: this began on the way to the loop */
	if (n && !IdleLoop.Depth && S9xIdleLoopPC() <= IdleLoop.Path[n - 1])
	{
		uint32_t	i;

		for (i = 0; i < n && IdleLoop.Path[i] != S9xIdleLoopPC(); i++)
			;
		if (i < n)
			n = IdleLoop.Steps = 0;
	}

	if (S9xIdleLoopPC() < IdleLoop.Low)
		IdleLoop.Low = S9xIdleLoopPC();
	if (S9xIdleLoopPC() > IdleLoop.High)
		IdleLoop.High = S9xIdleLoopPC();
	if (!code || n == S9X_IDLE_STEPS || ++IdleLoop.Looked > 2 * S9X_IDLE_STEPS)
		return FALSE;
	switch (S9xIdleLoopOp[*code])
	{
		case 3:
			IdleLoop.Depth++;
			break;
		case 4:
			if (!IdleLoop.Depth)
			{
				/* out of the function that this began in */
				IdleLoop.Steps = 0;
				return TRUE;
			}
			IdleLoop.Depth--;
			break;
	}
	if (!n)
	{
		IdleLoop.PakReads = 0;
		S9xIdleLoopRecord();
	}
	IdleLoop.Path[n]   = S9xIdleLoopPC();
	IdleLoop.Op[n]     = *code;
	IdleLoop.Reach[n]  = S9xIdleLoopReach(code);
	IdleLoop.PakReads += S9xIdleLoopPakReads(code);
	IdleLoop.Steps++;
	return TRUE;
}

/* The first trip is round.  Finds out if it counts, and how: FALSE if that is not
 * one of the ways that are known. */
static bool S9xIdleLoopClose (void)
{
	const uint32_t	length = IdleLoop.Steps;
	uint32_t	i, at = 0, memory = 0, index = 0, nops = 0;

	for (i = 0; i < length; i++)
	{
		const uint8_t	op = IdleLoop.Op[i];

		if (S9xIdleLoopOp[op] == 5)
		{
			memory++;
			at = i;
		}
		else if (op == 0xca || op == 0x88 || op == 0xe8 || op == 0xc8)
		{
			index++;
			at = i;
		}
		else if (op == 0xea)
			nops++;
	}

	IdleLoop.Counts  = 0;
	IdleLoop.Counter = S9X_IDLE_NOTHING;
	IdleLoop.NotHead = S9X_IDLE_STEPS;
	if (memory)
	{
		const uint8_t	next = IdleLoop.Op[(at + 1) % length];

		/* Nothing else may look at the number, or at the flags that it leaves:
		 * what comes next sets those itself. */
		IdleLoop.Counter = IdleLoop.Reach[at];
		if (memory + index > 1 || IdleLoop.Counter >= 0x20000 || (IdleLoop.Counter & MEMMAP_MASK) == MEMMAP_MASK)
			return FALSE;
		for (i = 0; i < length; i++)
		{
			const uint32_t	code = S9xIdleLoopRAM(IdleLoop.Path[i]);

			if (i != at && (IdleLoop.Reach[i] == S9X_IDLE_ANYTHING || IdleLoop.Reach[i] - IdleLoop.Counter + 1 <= 2))
				return FALSE;
			/* the code itself, a width or a direct page that are not
			 * the same all the way round */
			if ((code != S9X_IDLE_NOTHING && IdleLoop.Counter + 1 - code <= 4)
					|| S9xIdleLoopOp[IdleLoop.Op[i]] == 2 || IdleLoop.Op[i] == 0x5b)
				return FALSE;
		}
		switch (next)
		{
			case 0xa5: case 0xa9: case 0xad: case 0xaf: case 0xc5: case 0xc9: case 0xcd: case 0xcf:
			case 0xa0: case 0xa2: case 0xa4: case 0xa6: case 0xac: case 0xae:
			case 0xc0: case 0xe0: case 0xc4: case 0xe4: case 0xcc: case 0xec:
				break;
			default:
				return FALSE;
		}
		IdleLoop.Counts  = IdleLoop.Op[at];
		IdleLoop.NotHead = (uint8_t) ((at + 1) % length);
	}
	else if (index == 1 && nops + 2 == length && IdleLoop.Op[(at + 1) % length] == 0xd0)
		IdleLoop.Counts = IdleLoop.Op[at];

	IdleLoop.Length = (uint8_t) length;
	IdleLoop.At     = 0;
	return TRUE;
}

/* How many trips there are at the most before one is another.  A trip can begin
 * before the number is counted, and there it has not been 0 after that yet, or
 * between that and the branch. */
static int32_t S9xIdleLoopLeft (void)
{
	const int32_t	mask = CheckIndex() ? 0xff : 0xffff;
	int32_t	left;

	switch (IdleLoop.Counts)
	{
		case 0xca:	left = Registers.X.W;	break;
		case 0x88:	left = Registers.Y.W;	break;
		case 0xe8:	left = -Registers.X.W;	break;
		case 0xc8:	left = -Registers.Y.W;	break;
		default:	return 0x7fffffff;
	}
	if (IdleLoop.Op[IdleLoop.Head] != 0xd0)
		left--;
	return left & mask;
}

/* Counts for the trips that were not executed. */
static void S9xIdleLoopCount (int32_t trips)
{
	uint8_t	*const at = Memory.RAM + IdleLoop.Counter;
	uint16_t	*count;

	switch (IdleLoop.Counts)
	{
		case 0:
			return;
		case 0xc6:
		case 0xce:
			trips = -trips;
			/* fall through */
		case 0xe6:
		case 0xee:
			if (CheckMemory())
				*at = (uint8_t) (*at + trips);
			else
				WRITE_WORD(at, READ_WORD(at) + trips);
			return;
		case 0xca:
		case 0xe8:
			count = &Registers.X.W;
			break;
		default:
			count = &Registers.Y.W;
			break;
	}
	if (!trips)
		return;
	if (IdleLoop.Counts == 0xca || IdleLoop.Counts == 0x88)
		trips = -trips;
	if (CheckIndex())
	{
		*count     = (uint8_t) (*count + trips);
		ICPU._Zero = ICPU._Negative = (uint8_t) *count;
	}
	else
	{
		*count         = (uint16_t) (*count + trips);
		ICPU._Zero     = *count != 0;
		ICPU._Negative = (uint8_t) (*count >> 8);
	}
}

/* So many trips were added to the clock, and the next begins. */
static void S9xIdleLoopTook (int32_t trips)
{
	S9xIdleLoopCount(trips);
	if (IdleLoop.Counts)
	{
		IdleLoop.Regs.X    = Registers.X;
		IdleLoop.Regs.Y    = Registers.Y;
		IdleLoop.Status[1] = ICPU._Zero;
		IdleLoop.Status[2] = ICPU._Negative;
	}
	S9xIdleLoopHead();
}

/* Whether the H timer, the V timer or both have an interrupt in this line, at
 * PPU.HTimerPosition. */
static INLINE bool S9xTimerInLine (void)
{
	return PPU.VTimerEnabled ? CPU.V_Counter == PPU.VTimerPosition : PPU.HTimerEnabled != 0;
}

/* Until when in this scanline no event can make a difference to a loop that only
 * reads.  Drawing the line, the start of the H-blank and an HDMA that has no
 * channels do nothing that it could see, and the refresh of the RAM takes time.
 * It is the end of the line, or the H timer or HDMA before that. */
static INLINE int32_t S9xIdleLoopQuiet (void)
{
	int32_t	until = Timings.H_Max;

	if (CPU.V_Counter == 0)	/* HDMA is set up in it */
		return 0;
	if (PPU.HDMA && CPU.V_Counter <= PPU.ScreenHeight && CPU.Cycles <= Timings.HDMAStart)
		until = Timings.HDMAStart;
	if (S9xTimerInLine() && PPU.HTimerPosition >= CPU.Cycles && PPU.HTimerPosition < until)
		until = PPU.HTimerPosition;
	return until;
}

/* The end of this scanline can be run in a wait, too, unless there is something in
 * it or in the next one that the CPU would see: a frame that ends or begins, an
 * interrupt, or the SuperFX. */
/* Whether HDMA can be done in a trip that is not executed.  All that such a loop
 * reads is memory, and there is one register that a channel can write that with,
 * or $4210, which has nothing left that a read of it could take away.
 * A counter can be what is left on the bus.  $2133 says which line is the last one.  Nothing but the CPU sets up a channel, or
 * the first line, where none of this is done. */
static bool S9xIdleLoopHDMA (void)
{
	/* the last of the registers that each mode writes to, from the first */
	static const uint8_t	last[8] = { 0, 1, 0, 1, 3, 1, 0, 1 };
	const struct SDMA	*p = DMA;
	uint8_t	left;

	if ((IdleLoop.Sources & ~S9X_IDLE_4210) || IdleLoop.Counter != S9X_IDLE_NOTHING)
		return FALSE;
	for (left = PPU.HDMA; left; left >>= 1, p++)
	{
		const uint8_t	more = last[p->TransferMode & 7];

		if ((left & 1) && ((uint8_t) (0x80 - p->BAddress) <= more || (uint8_t) (0x33 - p->BAddress) <= more))
			return FALSE;
	}
	return TRUE;
}

static bool S9xIdleLoopQuietEnd (void)
{
	const int32_t	next = CPU.V_Counter + 1;

	if (next >= Timings.V_Max || next == PPU.ScreenHeight + FIRST_VISIBLE_LINE || next == PPU.ScreenHeight + 3)
		return FALSE;
	if ((PPU.HTimerEnabled || PPU.VTimerEnabled) && (!PPU.VTimerEnabled || next == PPU.VTimerPosition))
		return FALSE;
	return !(Settings.SuperFX && CHECK_EXEC_SUPERFX());
}

/* The end of a line has to be at the access that it has always been at.  So for one
 * trip there is an event at each time that it looks for one, which notes when that
 * is.  It has to end before there is a real one. */
static void S9xIdleLoopListen (void)
{
	const int32_t	cycles = CPU.Cycles - IdleLoop.ListenCycles;

	if (IdleLoop.Checks < S9X_IDLE_CHECKS && cycles <= 0xff)
	{
		IdleLoop.Bus[IdleLoop.Checks]     = OpenBus;
		IdleLoop.Check[IdleLoop.Checks++] = (uint8_t) cycles;
	}
	else
		IdleLoop.Checks = S9X_IDLE_CHECKS + 1;
	IdleLoop.ListenCycles = CPU.Cycles;
	CPU.NextEvent         = CPU.Cycles + 1;
}

static void S9xIdleLoopListenStart (void)
{
	IdleLoop.Listening    = TRUE;
	IdleLoop.ListenEvent  = CPU.NextEvent;
	IdleLoop.ListenWhich  = CPU.WhichEvent;
	IdleLoop.ListenCycles = CPU.Cycles;
	IdleLoop.Checks       = 0;
	CPU.NextEvent         = CPU.Cycles + 1;
	CPU.WhichEvent        = HC_LISTEN_EVENT;
}

static void S9xIdleLoopListenEnd (void)
{
	if (!IdleLoop.Listening)
		return;
	IdleLoop.Listening = FALSE;
	CPU.NextEvent      = IdleLoop.ListenEvent;
	CPU.WhichEvent     = IdleLoop.ListenWhich;
	/* the last thing in a trip has to be such a time, and it is as long as ever */
	if (IdleLoop.Checks > S9X_IDLE_CHECKS || IdleLoop.ListenCycles != CPU.Cycles
			|| CPU.Cycles - IdleLoop.HeadCycles != IdleLoop.Trip)
		IdleLoop.Checks = S9X_IDLE_NOT_KNOWN;
}

/* This code does work.  Leave it alone for a while, and for longer if that is so
 * the next time, too. */
static void S9xIdleLoopWork (void)
{
	const uint32_t	bytes = IdleLoop.High - IdleLoop.Low + 3;
	struct SIdlePlace	*place = NULL;
	int	i;

	IdleLoop.Armed = FALSE;
	CPU.Flags     &= ~IDLE_PROBE_FLAG;
	if (IdleLoop.After)
	{
		IdleLoop.After = FALSE;
		return;
	}
	if (IdleLoop.Known)
	{
		/* on the way out of a wait, or that code is not one any more */
		IdleLoop.Known = FALSE;
		if (++IdleLoop.Missed < 4)
			return;
		IdleLoop.Missed = 0;
		memset(IdleLoop.WaitBytes, 0, sizeof IdleLoop.WaitBytes);
	}
	for (i = 0; i < S9X_IDLE_PLACES; i++)
		if (IdleLoop.Low < IdleLoop.Work[i].PC + IdleLoop.Work[i].Bytes && IdleLoop.Work[i].PC < IdleLoop.Low + bytes)
			place = &IdleLoop.Work[i];
	if (!place)
	{
		place = &IdleLoop.Work[IdleLoop.WorkPlace++ % S9X_IDLE_PLACES];
		place->Pause = S9X_IDLE_PAUSE;
	}
	else if (place->Pause < S9X_IDLE_WORK_LINES)
		place->Pause *= 2;
	place->PC       = IdleLoop.Low;
	place->Bytes    = bytes;
	place->Lines    = place->Pause;
	IdleLoop.Stayed = 0;
}

/* This is a wait.  Have the next one here found without a search. */
static void S9xIdleLoopKeep (void)
{
	uint32_t	i, k;

	IdleLoop.Missed = 0;
	for (i = 0; i < IdleLoop.Length; i++)
	{
		const uint32_t	pc = IdleLoop.Path[i];

		for (k = 0; k < S9X_IDLE_PLACES && pc - IdleLoop.WaitPC[k] >= IdleLoop.WaitBytes[k]; k++)
			;
		if (k < S9X_IDLE_PLACES)
		{
			/* they are all there if the first one is */
			if (!i)
				return;
			continue;
		}
		/* on from the one before, or the first in another place */
		k = IdleLoop.WaitPlace;
		if (!i || pc - IdleLoop.WaitPC[k] > IdleLoop.WaitBytes[k] + 4)
		{
			k = IdleLoop.WaitPlace = (IdleLoop.WaitPlace + 1) % S9X_IDLE_PLACES;
			IdleLoop.WaitPC[k] = pc;
		}
		/* PCw is in the instruction, or after it, when a line ends */
		IdleLoop.WaitBytes[k] = pc - IdleLoop.WaitPC[k] + 4;
	}
}

static int32_t S9xIdleLoopLine (int32_t trip, int32_t *left);

/* One trip, with an event in it: at the first time that it looks for one from
 * CPU.NextEvent on.  Which one that is differs from line to line, so there is no
 * branch for it. */
static INLINE void S9xIdleLoopCross (void)
{
	const int32_t	next = CPU.NextEvent;
	int32_t	end = CPU.Cycles, at, cycles;
	int	i, step = IdleLoop.Checks;

	for (i = 0; i < IdleLoop.Checks; i++)
		end += IdleLoop.Check[i];
	at = cycles = end;
	for (i = IdleLoop.Checks; i > 0; i--)
	{
		step    = (cycles >= next) ? i : step;
		at      = (cycles >= next) ? cycles : at;
		cycles -= IdleLoop.Check[i - 1];
	}
	/* the last one is at the end of the trip, and that is not before next */
	CPU.Cycles = at;
	/* what HDMA gets where there is no memory */
	OpenBus    = IdleLoop.Bus[step - 1];
	S9xDoHEventProcessing();
	end -= at;
	if (CPU.Cycles + end < CPU.NextEvent)
	{
		CPU.Cycles += end;
		return;
	}
	for (i = step; i < IdleLoop.Checks; i++)
	{
		CPU.Cycles += IdleLoop.Check[i];
		if (CPU.Cycles >= CPU.NextEvent)
		{
			OpenBus = IdleLoop.Bus[i];
			S9xDoHEventProcessing();
		}
	}
}

/* The CPU is before the instruction that the state is on record for, once more. */
static void S9xIdleLoopRound (void)
{
	S9xIdleLoopListenEnd();
	if (IdleLoop.Effects == IdleLoop.HeadEffects && S9xIdleLoopSameState())
	{
		int32_t trip = CPU.Cycles - IdleLoop.HeadCycles;
		int32_t left = S9xIdleLoopLeft(), trips = 0;
		int32_t quiet;
		bool	hdma;

		if (IdleLoop.HeadEvent != CPU.WhichEvent)
		{
			/* This trip had an event in it and took longer for that.
			   The one that was measured is what the next will be, if
			   it gets the same answer. */
			trip = IdleLoop.Trip;
			if (!S9xIdleLoopSameAnswers())
			{
				S9xIdleLoopRecord();
				return;
			}
		}
		else if (CPU.Cycles < IdleLoop.Limit
				&& (!Settings.SuperFX || IdleLoop.Reads - IdleLoop.HeadReads == IdleLoop.PakReads))
		{
			IdleLoop.Trip          = trip;
			IdleLoop.TripAnswer[0] = IdleLoop.Answer[0];
			IdleLoop.TripAnswer[1] = IdleLoop.Answer[1];
		}
		else
			IdleLoop.Trip = 0;

		if (IdleLoop.Checks == S9X_IDLE_NOT_TRIED && IdleLoop.Trip && left > 1
				&& !(IdleLoop.Sources & S9X_IDLE_4212) && CPU.Cycles + IdleLoop.Trip < CPU.NextEvent)
		{
			S9xIdleLoopTook(0);
			S9xIdleLoopListenStart();
			return;
		}

		if (trip != IdleLoop.InverseOf && trip > 0)
		{
			IdleLoop.InverseOf = trip;
			IdleLoop.Inverse   = ((1u << 22) + (uint32_t) trip - 1) / (uint32_t) trip;
		}

		hdma = PPU.HDMA && S9xIdleLoopHDMA();
		for (;;)
		{
			quiet = S9xIdleLoopQuiet();
			if (quiet > IdleLoop.Limit)
				quiet = IdleLoop.Limit;
			else if (quiet && trip <= S9X_IDLE_LINE_TRIP && left > SNES_CYCLES_PER_SCANLINE && trip > 0 && !S9xTimerInLine())
				trips += S9xIdleLoopLine(trip, &left);
			while (trip > 0 && left > 0)
			{
				const int32_t until = CPU.NextEvent < IdleLoop.Limit ? CPU.NextEvent : IdleLoop.Limit;
				int32_t n;

				if (CPU.Cycles >= until)
					break;
				/* divided by trip: that is exact for all of a line, which is
				 * less than 2048 cycles, and there are some of these in each */
				n = (int32_t) (((uint32_t) (until - 1 - CPU.Cycles) * IdleLoop.Inverse) >> 22);
				if (n > left)
					n = left;
				CPU.Cycles += n * trip;
				trips      += n;
				left       -= n;
				if (!left || CPU.Cycles + trip + SNES_WRAM_REFRESH_CYCLES >= quiet)
					break;
				CPU.Cycles += trip;
				trips++;
				left--;
				S9xDoHEventProcessing();
			}

			/* $4212 has another answer then */
			if ((quiet != Timings.H_Max && !(quiet == Timings.HDMAStart && hdma && CPU.WhichEvent == HC_HDMA_START_EVENT
							&& !(S9xTimerInLine() && PPU.HTimerPosition >= quiet))) || left <= 0 || CPU.Cycles >= CPU.NextEvent || !IdleLoop.Trip
					|| (IdleLoop.Sources & S9X_IDLE_4212) || !S9xIdleLoopQuietEnd()
					|| IdleLoop.Checks == S9X_IDLE_NOT_TRIED || IdleLoop.Checks == S9X_IDLE_NOT_KNOWN)
				break;
			S9xIdleLoopCross();
			/* HDMA has used the bus */
			OpenBus = IdleLoop.OpenBus;
			trips++;
			left--;
		}

		IdleLoop.Misses = 0;
		if (!IdleLoop.Waited)
			S9xIdleLoopKeep();
		IdleLoop.Waited = TRUE;
		IdleLoop.After  = FALSE;
		S9xIdleLoopTook(trips);
	}
	else if (++IdleLoop.Misses < 3)
		/* A register can take a trip to settle after what it was
		 * loaded from has changed. */
		S9xIdleLoopRecord();
	else
		S9xIdleLoopWork();
}

/* Called before each instruction while IDLE_PROBE_FLAG is up.
 *
 * The first calls take down the way round the loop that the CPU is in, if it
 * is in one.  The calls after it follow the trips.  Back at the recorded
 * instruction, if the trip had no effect and the CPU is in the recorded state,
 * the next trip does what this one did and takes as long, and so does every one
 * after it until the clock reaches the next event, or the point where a status
 * register read in the trip could answer differently.  All the trips that end
 * before that are added to the clock.  So is one that reaches an event of no
 * interest to it, which is then run here.  The end of a line has to be taken at
 * the access it has always been taken at: that is also run here if it is known
 * when those are.  A trip that reaches anything else is executed.
 *
 * The flag stays up for as long as the CPU stays in the loop.  An event
 * starts a new recording, unless the trip is known to be the same after
 * it.  It is seen by CPU.WhichEvent having moved on: there are several to
 * a scanline, and a trip is a few instructions.
 *
 * Kept out of S9xMainLoop, whose registers and size are the cost of every
 * instruction. */
#if defined(__GNUC__)
__attribute__((noinline))
#elif defined(_MSC_VER)
__declspec(noinline)
#endif
static void S9xIdleLoopProbe (void)
{
	uint8_t	op;

	if (!S9xIdleLoopAllowed() || CPU.WaitingForInterrupt)
	{
		/* An interrupt is about to be taken, or WAI waits for one and
		 * does that by itself. */
		S9xIdleLoopListenEnd();
		IdleLoop.Armed = FALSE;
		CPU.Flags     &= ~IDLE_PROBE_FLAG;
		return;
	}

	if (IdleLoop.Armed && IdleLoop.Length)
	{
		if (++IdleLoop.At == IdleLoop.Length)
			IdleLoop.At = 0;
		if (S9xIdleLoopPC() != IdleLoop.Path[IdleLoop.At])
		{
			/* The wait is over, or it goes another way round, or an
			 * interrupt has been taken.  See if there is another wait
			 * right here, if it was one. */
			IdleLoop.Armed = FALSE;
			IdleLoop.After = IdleLoop.Waited;
			if (!IdleLoop.Waited)
			{
				S9xIdleLoopListenEnd();
				CPU.Flags &= ~IDLE_PROBE_FLAG;
				return;
			}
		}
	}

	if (!IdleLoop.Armed)
	{
		S9xIdleLoopListenEnd();
		IdleLoop.Armed  = TRUE;
		IdleLoop.Waited = FALSE;
		IdleLoop.Misses = 0;
		IdleLoop.Length = 0;
		IdleLoop.Steps  = 0;
		IdleLoop.Looked = 0;
		IdleLoop.Depth  = 0;
		IdleLoop.Counts = 0;
		IdleLoop.Low    = IdleLoop.High = S9xIdleLoopPC();
	}

	if (IdleLoop.Length)
	{
		if (IdleLoop.HeadEvent != CPU.WhichEvent && !IdleLoop.Trip && IdleLoop.At != IdleLoop.NotHead)
		{
			IdleLoop.Head = IdleLoop.At;
			S9xIdleLoopRecord();
		}
		else if (IdleLoop.At == IdleLoop.Head)
			S9xIdleLoopRound();
	}
	else if (!IdleLoop.Steps || IdleLoop.Depth || S9xIdleLoopPC() != IdleLoop.Path[0])
	{
		if (!S9xIdleLoopStep())
		{
			S9xIdleLoopWork();
			return;
		}
	}
	else if (S9xIdleLoopClose())
	{
		IdleLoop.Head = 0;
		if (!IdleLoop.NotHead)
		{
			/* begin with the next one */
			IdleLoop.HeadEvent = 0;
			IdleLoop.Trip      = 0;
		}
		else if (IdleLoop.HeadEvent != CPU.WhichEvent)
			S9xIdleLoopRecord();
		else
			S9xIdleLoopRound();
	}
	else
	{
		S9xIdleLoopWork();
		return;
	}

	op = CPU.PCBase[Registers.PCw];
	if (S9xIdleLoopOp[op] == 3)
		S9xIdleLoopCall(op);
}

/* Not where a wait is known to be: ask for a probe if the last few lines that were
 * looked at have ended within a loop's length of one another, unless a probe has
 * found that the code here does work. */
static S9X_NOINLINE void S9xIdleLoopSearch (uint32_t pc)
{
	int	i;

	for (i = 0; pc - IdleLoop.LastPC[i] + S9X_IDLE_REACH > 2 * S9X_IDLE_REACH; )
		if (++i == S9X_IDLE_PLACES)
		{
			IdleLoop.LastPC[IdleLoop.LastPlace++ % S9X_IDLE_PLACES] = pc;
			IdleLoop.Stayed >>= 1;
			return;
		}
	if (IdleLoop.Stayed < S9X_IDLE_STAYED)
	{
		IdleLoop.Stayed++;
		return;
	}
	for (i = 0; i < S9X_IDLE_PLACES; i++)
		if (pc - IdleLoop.Work[i].PC < IdleLoop.Work[i].Bytes && --IdleLoop.Work[i].Lines >= 0)
			return;
	IdleLoop.After = FALSE;
	IdleLoop.Known = FALSE;
	CPU.Flags     |= IDLE_PROBE_FLAG;
}

/* Once a scanline: ask for a probe if the CPU is in one of the last waits.  A search
 * for others is only made in some lines: it has to find each of them once. */
static INLINE void S9xIdleLoopLook (void)
{
	uint32_t	pc;

	if (CPU.Flags & IDLE_PROBE_FLAG)
		return;
	pc = S9xIdleLoopPC();
	if ((pc - IdleLoop.WaitPC[0] < IdleLoop.WaitBytes[0])
			| (pc - IdleLoop.WaitPC[1] < IdleLoop.WaitBytes[1])
			| (pc - IdleLoop.WaitPC[2] < IdleLoop.WaitBytes[2])
			| (pc - IdleLoop.WaitPC[3] < IdleLoop.WaitBytes[3]))
	{
		IdleLoop.After = FALSE;
		IdleLoop.Known = TRUE;
		CPU.Flags     |= IDLE_PROBE_FLAG;
	}
	else if (!(CPU.V_Counter & (S9X_IDLE_SEARCH - 1)))
		S9xIdleLoopSearch(pc);
}

/* WAI has just run and nothing has woken it.  Until an event does, each
 * pass of the main loop fetches the same WAI and adds the same cycles, and
 * then looks for events.  All of them are done here, up to one that has
 * something to do with the CPU: the pass that reaches that is executed. */
void S9xIdleLoopWait (void)
{
	int32_t pass = CPU.MemSpeed + TWO_CYCLES;

	if ((CPU.Flags & ~IDLE_PROBE_FLAG) || !CPU.WaitingForInterrupt || (AfterOp & AFTER_FRAME)
			|| CPU.WhichEvent == HC_LISTEN_EVENT
			|| Settings.SA1 || (AfterOp & AFTER_SPEEDHACK)
			|| !CPU.PCBase || CPU.PCBase[Registers.PCw] != 0xcb
			|| (Registers.PCw & MEMMAP_MASK) + ICPU.S9xOpLengths[0xcb] >= MEMMAP_BLOCK_SIZE
			|| pass <= 0)
		return;

	while (CPU.Cycles < CPU.NextEvent)
	{
		int32_t	quiet;

		CPU.Cycles += ((CPU.NextEvent - 1 - CPU.Cycles) / pass) * pass;
		quiet       = S9xIdleLoopQuiet();
		if (CPU.Cycles + pass + SNES_WRAM_REFRESH_CYCLES >= quiet
				&& (quiet != Timings.H_Max || !S9xIdleLoopQuietEnd()))
			break;
		CPU.Cycles += pass;
		S9xDoHEventProcessing();
	}
}

void S9xUpdateMemorySpeeds (void)
{
	uint32_t block;

	/* The only thing it depends on is the speed of the ROM there. */
	if (Memory.BlockSpeed[0x808000 >> MEMMAP_SHIFT] == CPU.FastROMSpeed)
		return;

	for (block = 0; block < MEMMAP_NUM_BLOCKS; block++)
	{
		uint32_t address = block << MEMMAP_SHIFT;

		if (!(address & 0x408000) && (address & 0xf000) == 0x4000)
			Memory.BlockSpeed[block] = 0;
		else
			Memory.BlockSpeed[block] = (uint8_t) memory_speed(address);
	}
}

/* The speedhack's wait is known by its address. */
static void S9xSkipSpeedhackWait (void)
{
	if ((AfterOp & AFTER_SPEEDHACK) && Registers.PBPC == idle_loop_target_pc && CPU.Cycles < CPU.NextEvent)
		CPU.Cycles = CPU.NextEvent;
}

/* An instruction at the end of a block, or where there is none to read from */
static S9X_NOINLINE_HOT void S9xMainLoopFarOp (void)
{
	struct SOpcodes	*Opcodes = S9xOpcodesSlow;
	uint32_t	pc = Registers.PCw;
	uint8_t	Op;

	if (CPU.PCBase)
	{
		Op          = CPU.PCBase[pc];
		CPU.Cycles += CPU.MemSpeed;
		Opcodes     = ICPU.S9xOpcodes;
	}
	else
	{
		Op      = S9xGetByte(Registers.PBPC);
		OpenBus = Op;
	}

	if (OP_NEAR_BLOCK_END(pc)
			&& (pc & MEMMAP_MASK) + ICPU.S9xOpLengths[Op] >= MEMMAP_BLOCK_SIZE)
	{
		uint8_t	*oldPCBase = CPU.PCBase;

		CPU.PCBase = S9xGetBasePointer(ICPU.ShiftedPB + ((uint16_t) (pc + 4)));
		if (oldPCBase != CPU.PCBase || (pc & ~MEMMAP_MASK) == (0xffff & ~MEMMAP_MASK))
		{
			/* Those take what is on the bus from there. */
			Opcodes = S9xOpcodesSlow;
			if (oldPCBase)
				OpenBus = oldPCBase[pc];
		}
	}

	pc = (uint16_t) (pc + 1);
	Registers.PCw = pc;
	(*Opcodes[Op].S9xOpcode)(pc, CPU.Cycles);
}

/* An interrupt that waits for the program to allow it, and nothing else.  The
 * countdown has to go on, and a WAI ends. */
static INLINE int S9xOnlyMaskedIRQ (void)
{
	return CPU.Flags == IRQ_FLAG && CheckFlag(IRQ) && !CPU.IRQPending && !CPU.WaitingForInterrupt;
}

void S9xMainLoop (void)
{
	if (AcquireLate)
	{
		AcquireLate = FALSE;
		if (IPPU.RenderThisFrame && IPPU.PreviousLine == 0
				&& CPU.V_Counter >= FIRST_VISIBLE_LINE && CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)
			S9xLibretroSwFbAcquire(IPPU.RenderedScreenWidth, IPPU.RenderedScreenHeight);
	}

	if (Settings.SA1)
		AfterOp |= AFTER_SA1;
	else
		AfterOp &= ~AFTER_SA1;
	S9xSkipSpeedhackWait();

	/* as it is between runs */
	CPU.Flags &= ~AFTER_OP_FLAG;
	if (AfterOp)
		CPU.Flags |= AFTER_OP_FLAG;

	for (;;)
	{
		if (CPU.Flags & ~AFTER_OP_FLAG)
		{
			if (CPU.Flags & NMI_FLAG)
			{
				if (Timings.NMITriggerPos <= CPU.Cycles)
				{
					CPU.Flags &= ~NMI_FLAG;
					Timings.NMITriggerPos = 0xffff;
					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = FALSE;
						Registers.PCw++;
					}

					S9xOpcode_NMI();
				}
			}

			if (CPU.Flags & IRQ_FLAG)
			{
				if (CPU.IRQPending)
					CPU.IRQPending--;	/* FIXME: In case of IRQ during WRAM refresh */
				else
				{
					if (CPU.WaitingForInterrupt)
					{
						CPU.WaitingForInterrupt = FALSE;
						Registers.PCw++;
					}

					if (CPU.IRQActive)
					{
						/* in IRQ handler $4211 is supposed to be read, so IRQ_FLAG should be cleared. */
						if (!CheckFlag(IRQ))
							S9xOpcode_IRQ();
					}
					else
						CPU.Flags &= ~IRQ_FLAG;
				}
			}

			if (CPU.Flags & IDLE_PROBE_FLAG)
				S9xIdleLoopProbe();

			if (CPU.Flags & SCAN_KEYS_FLAG)
			{
				/* the interrupt itself went on into the next frame */
				if (AfterOp & AFTER_FRAME)
					break;
				S9xPackStatus();
				CPU.Flags &= ~SCAN_KEYS_FLAG;
				continue;
			}
		}

		do
		{
			const uint8_t	*base = CPU.PCBase;
			uint32_t	pc  = Registers.PCw;
			int32_t	now = CPU.Cycles;

			CPU.PrevCycles = now;
			/* the same as OP_NEAR_BLOCK_END, without an operand of 16 bits,
			   which some CPUs are slow to decode */
			if (!base || (pc << (32 - MEMMAP_SHIFT)) >= 0u - (4u << (32 - MEMMAP_SHIFT)))
				S9xMainLoopFarOp();
			else
			{
				const uint32_t	Op = base[pc];

				/* it is not in the last four, and does not go round */
				pc++;
				CPU.Cycles = now += CPU.MemSpeed;
				Registers.PCw = pc;
				(*ICPU.S9xOpcodes[Op].S9xOpcode)(pc, now);
			}
		} while (!CPU.Flags || S9xOnlyMaskedIRQ());

		if (CPU.Flags & AFTER_OP_FLAG)
		{
			if (AfterOp & AFTER_SA1)
				S9xSA1MainLoop();
			if (AfterOp & AFTER_FRAME)
				break;
			S9xSkipSpeedhackWait();
			if (!AfterOp)
				CPU.Flags &= ~AFTER_OP_FLAG;
		}
	}

	AfterOp        &= ~AFTER_FRAME;
	CPU.Flags      &= ~(IDLE_PROBE_FLAG | AFTER_OP_FLAG);
	IdleLoop.Armed  = FALSE;

	S9xAPUEndFrame();
	S9xScheduleForState();
}


static void S9xCheckMissingHTimerPosition (void)
{
	if (PPU.HTimerEnabled && (!PPU.VTimerEnabled || (CPU.V_Counter == PPU.VTimerPosition)))
	{
		S9X_SET_IRQ(PPU_IRQ_SOURCE);
	}
	else if (PPU.VTimerEnabled && (CPU.V_Counter == PPU.VTimerPosition))
	{
		S9X_SET_IRQ(PPU_IRQ_SOURCE);
	}
}

static void S9xCheckMissingHTimerHalt(void)
{
	if (PPU.HTimerEnabled && (!PPU.VTimerEnabled || (CPU.V_Counter == PPU.VTimerPosition)))
		CPU.IRQPending = 1;
	else if (PPU.VTimerEnabled && (CPU.V_Counter == PPU.VTimerPosition))
		CPU.IRQPending = 1;
}

static INLINE void speedhacks_manager (void)
{
	uint8_t var_mem, var_mem2, var_mem3;
   
   idle_loop_target_pc = 0x00;
   AfterOp &= ~AFTER_SPEEDHACK;

	switch(Settings.SpeedhackGameID)
   {
      case SPEEDHACK_CT:
         /* Chrono Trigger mid-frame overscan hack - field to battle transition */
         if (IPPU.RenderedScreenHeight == 239)
            IPPU.RenderedScreenHeight = 224;
         break;
      case SPEEDHACK_DKC1:
         PPU.SFXSpeedupHack = FALSE;
         var_mem = Memory.RAM[0x003E]; /* current level - 7E003E */
         if(var_mem == 49 || var_mem == 217 || var_mem == 66 || var_mem == 67)
            PPU.SFXSpeedupHack = TRUE;
         break;
      case SPEEDHACK_FF6:
         PPU.FullClipping = FALSE;
         coldata_update_screen = FALSE;

         var_mem = Memory.RAM[0x0063]; /* menu on/off - 7E0063 */
         var_mem2 = Memory.RAM[0x3A8F]; /* battle active - 3A8F */
         var_mem3 = Memory.RAM[0x00BA]; /* covers window toggle - 8991 */
         if(var_mem)
            PPU.FullClipping = var_mem;

         /* check if window toggle is on */
         if(var_mem3 == 1)
            coldata_update_screen = TRUE;
         /* check if menu or battle screen is on */
         if(var_mem2 == 1)
            coldata_update_screen = TRUE;
         if(var_mem)
            coldata_update_screen = TRUE;
         break;
      case SPEEDHACK_STAR_FOX_1:
         PPU.SFXSpeedupHack = (PPU.BGMode == 1 || PPU.BGMode == 2);
         break;
      case SPEEDHACK_SUPER_MARIO_WORLD:
         idle_loop_target_pc = 0x00806B;
         AfterOp   |= AFTER_SPEEDHACK;
         CPU.Flags |= AFTER_OP_FLAG;
         break;
      default:
         break;
   }
}

/* The rows of a field that no line was drawn in, when the height has changed
 * in the picture */
static void S9xClearRows (int field, int row)
{
	uint16_t	*at = GFX.Screen + row * GFX.PPL + (field ? GFX.RealPPL : 0);

	for (; row < IPPU.RenderedScreenHeight >> (IPPU.DoubleHeightPixels ? 1 : 0); row++, at += GFX.PPL)
		memset(at, 0, IPPU.RenderedScreenWidth * sizeof(uint16_t));
}

static void S9xEndScreenRefresh (void)
{
	FrameEnded = TRUE;

	/* The frame goes to the frontend after this; everything recorded
	   for it has to have been drawn. */
	S9xRenderDrain();

	/* Advance the SPC7110 RTC on the emulated frame clock (no-op unless
	 * an SPC7110+RTC cart is loaded). One tick per emulated frame keeps
	 * the in-game clock running on emulated time rather than host time. */
	S9xSPC7110RTCTick();
	S9xSRTCTick();

	/* Advance BS Memory flash block-erase timing once per emulated frame
	   (no-op unless a BS cart with a flash pack is loaded and an erase is
	   in progress). */
	if (Settings.BS)
		S9xBSFlashTick();

	FLUSH_REDRAW();
	if (!IPPU.DoubleHeightPixels || !GFX.InterlaceFrame)
		FirstFieldRows = IPPU.CurrentLine;
	if (IPPU.RenderThisFrame)
	{
		if (!GFX.DoInterlace || GFX.InterlaceFrame)
		{
			S9xClearRows(0, FirstFieldRows);
			if (IPPU.DoubleHeightPixels)
				S9xClearRows(1, IPPU.CurrentLine);
		}
		/* M7 vertical-2x post-pass: if armed by frame-start setup or
		 * the mid-frame mode-switch hook in ppu.c, expand the 224-row
		 * frame in place to 448 rows. Bumps IPPU.RenderedScreenHeight
		 * to PPU.ScreenHeight*2 so the next call to S9xDeinitUpdate
		 * picks up the new size. No-op if M7VertStartY is -1. */
		S9xMode7VertResample();
#if defined(HAVE_THREADS)
		S9xRenderFrameEnd();
#endif
	}

	if (!(GFX.DoInterlace && GFX.InterlaceFrame == 0))
	{
		/* A run shows one frame.  A DMA of more than a frame's length
		   can end two in one instruction. */
		if (!(AfterOp & AFTER_FRAME))
			S9xDeinitUpdate(IPPU.RenderedScreenWidth, IPPU.RenderedScreenHeight);
		AfterOp   |= AFTER_FRAME;
		CPU.Flags |= AFTER_OP_FLAG;
	}
	PPU.GunVLatch = 1000; /* i.e., never latch */
	PPU.GunHLatch = 0;

	if (!Settings.NormalControls && pad_read)
		S9xControlEOF();

	pad_read = FALSE;

	if (Settings.SpeedhackGameID > SPEEDHACK_NONE)
		speedhacks_manager();

	S9xApplyCheats();
	IdleLoop.Armed = FALSE; /* cheats write to memory */
}

/* Starts a frame at its first line. */
static void S9xStartScreenRefresh (void)
{
	GFX.InterlaceFrame = !GFX.InterlaceFrame;

	if (!GFX.DoInterlace || !GFX.InterlaceFrame)
	{
		/* S9x Start Screen Refresh */
		uint8_t cond_1, cond_2, cond_q;

		IPPU.Interlace    = Memory.FillRAM[0x2133] & 1;
		IPPU.InterlaceOBJ = Memory.FillRAM[0x2133] & 2;
		IPPU.PseudoHires = Memory.FillRAM[0x2133] & 8;

		/* cond_1: this frame should render at 2x or wider.
		   Triggered by Mode 5/6 / PseudoHires as on hardware,
		   plus the Mode7Hires option which forces a wider
		   buffer when the frame starts in Mode 7 so the
		   M7Hires/M7HR4X renderers have room to write into.

		   cond_q: this frame should render at 4x. Only set
		   for Mode 7 with the 4x hires setting. */
		cond_1 = (Settings.SupportHiRes && (PPU.BGMode == 5 || PPU.BGMode == 6 || IPPU.PseudoHires
				|| (Settings.Mode7Hires && PPU.BGMode == 7)));
		cond_q = (Settings.SupportHiRes && PPU.BGMode == 7 && Settings.Mode7Hires == 4);
		cond_2 = (Settings.SupportHiRes && IPPU.Interlace);

		GFX.RealPPL = GFX.Pitch >> 1;
		/* Width factor: 4 for Mode 7 + 4x hires, 2 for any
		   other hires path, 1 for native. */
		{
			int width_factor = cond_q ? 4 : (cond_1 ? 2 : 1);
			IPPU.RenderedScreenWidth = SNES_WIDTH * width_factor;
		}
		IPPU.RenderedScreenHeight = PPU.ScreenHeight << cond_2;
		IPPU.DoubleWidthPixels = cond_1;
		IPPU.QuadWidthPixels = cond_q;
		IPPU.DoubleHeightPixels = cond_2;

		GFX.PPL = GFX.RealPPL << cond_2;
		/* A picture of two fields starts with the first. */
		if (cond_2)
			GFX.InterlaceFrame = FALSE;
		GFX.DoInterlace = cond_2;

		/* M7 vertical-2x post-pass: arm if the user opted
		 * in and the frame begins in BG mode 7 with hires
		 * enabled. M7VertStartY = 0 means the entire
		 * 0..PPU.ScreenHeight range gets bilinear-Y
		 * interpolation at end-of-frame. Frames that
		 * switch to mode 7 mid-frame are armed by the
		 * mode-switch hook in ppu.c. */
		IPPU.M7VertStartY = -1;
		if (cond_1
		 && PPU.BGMode == 7
		 && Settings.Mode7HiresVertical)
			IPPU.M7VertStartY = 0;

		/* Backend hook: try to redirect GFX.Screen at the
		   frontend's swapchain buffer for zero-copy
		   presentation. May silently rewrite GFX.Screen,
		   GFX.Pitch, GFX.RealPPL and GFX.PPL. No-op when
		   redirect is not possible (NTSC filter on,
		   frontend doesn't support sw_fb, etc.).

		   One instruction can end a frame and start the
		   next, if it starts a DMA long enough.  The
		   buffer for the next is the next run's to ask
		   for, and S9xMainLoop does. */
#if defined(HAVE_RHI)
		if (S9xRhiOn && IPPU.RenderThisFrame)
			S9xRhiFrameBegin();
		else
#endif
		if (AfterOp & AFTER_FRAME)
			AcquireLate = TRUE;
		else
			S9xLibretroSwFbAcquire(IPPU.RenderedScreenWidth,
					IPPU.RenderedScreenHeight);
	}

	PPU.MosaicStart = 0;
	PPU.RecomputeClipWindows = TRUE;
	IPPU.PreviousLine = IPPU.CurrentLine = 0;
#if defined(HAVE_THREADS)
	if (IPPU.RenderThisFrame)
		S9xRenderFrameBegin();
#endif
}

/* Belongs in the event handler, which runs it for every line.  It has a
 * second caller, for states, and GCC would keep it apart for that: 2% of a
 * whole game with the render thread on. */
static S9X_ALWAYS_INLINE void RenderLine (uint8_t C)
{
	if (IPPU.RenderThisFrame)
	{
		int	i;

#if defined(HAVE_THREADS)
		S9xRenderAhead(C);
#endif

		/* From where the last one was, if lines were left out when the height
		   was changed. */
		for (i = (IPPU.CurrentLine < C) ? IPPU.CurrentLine : C; i <= C; i++)
		{
			struct SLineMatrixData *p = &LineMatrixData[i];

			LineData[i].BG[0].VOffset = PPU.BG[0].VOffset + 1;
			LineData[i].BG[0].HOffset = PPU.BG[0].HOffset;
			LineData[i].BG[1].VOffset = PPU.BG[1].VOffset + 1;
			LineData[i].BG[1].HOffset = PPU.BG[1].HOffset;

			/* Those of mode 7 and the others: a mosaic goes on over a
			   change of the mode with the line it began with. */
			LineData[i].BG[2].VOffset = PPU.BG[2].VOffset + 1;
			LineData[i].BG[2].HOffset = PPU.BG[2].HOffset;
			LineData[i].BG[3].VOffset = PPU.BG[3].VOffset + 1;
			LineData[i].BG[3].HOffset = PPU.BG[3].HOffset;
			p->MatrixA = PPU.MatrixA;
			p->MatrixB = PPU.MatrixB;
			p->MatrixC = PPU.MatrixC;
			p->MatrixD = PPU.MatrixD;
			p->CentreX = PPU.CentreX;
			p->CentreY = PPU.CentreY;
			p->M7HOFS  = PPU.M7HOFS;
			p->M7VOFS  = PPU.M7VOFS;
		}
	}
	IPPU.CurrentLine = C + 1;
}

/* Takes up the picture of a state that was saved in the middle of a frame, or
 * between its two fields, which happens when the last instruction of a run was
 * a DMA that went on into it.  What the lines before had for registers is not in the state; the
 * ones it does have are as close as it gets, and are the same unless HDMA
 * changed them. */
void S9xResumeScreenRefresh (void)
{
	uint8_t	mosaic_start = PPU.MosaicStart;
	uint8_t	interlace    = GFX.DoInterlace;
	uint8_t	field        = GFX.InterlaceFrame;
	uint8_t	setini       = Memory.FillRAM[0x2133];
	uint8_t	between;
	int	lines = CPU.V_Counter - FIRST_VISIBLE_LINE;
	int	i;

	between = interlace && !field && (FrameEnded || lines < 0);
	if (between)
		lines = PPU.ScreenHeight;	/* all of the first */
	else if (lines < 0 || lines >= PPU.ScreenHeight || FrameEnded)
		return;
	/* The current line as well if its time to be drawn has passed. */
	else if (CPU.NextEvent > Timings.RenderPos)
		lines++;

	/* Two fields only if it was that by then. */
	Memory.FillRAM[0x2133] = (setini & ~1) | (interlace != 0);
	GFX.InterlaceFrame = TRUE;
	AfterOp |= AFTER_FRAME; /* no buffer outside of a run */
	S9xStartScreenRefresh();
	AfterOp &= ~AFTER_FRAME;
	Memory.FillRAM[0x2133] = setini;
	GFX.DoInterlace    = interlace;
	GFX.InterlaceFrame = field;
	IPPU.Interlace     = setini & 1;
	PPU.MosaicStart = mosaic_start;

	for (i = 0; i < lines; i++)
		RenderLine((uint8_t) i);

	if (between)
	{
		uint8_t	flags = PPU.RangeTimeOver;	/* the state has them */

		FLUSH_REDRAW();
		S9xRenderDrain();
		PPU.RangeTimeOver = flags;
#if defined(HAVE_THREADS)
		S9xRenderFrameEnd();
#endif
	}
	if (between || (interlace && field))
		FirstFieldRows = PPU.ScreenHeight;
}

/* The next event, unless the H timer comes before it.  A write to a register of
 * the timers puts it in by itself, see S9xUpdateHVTimerPosition, so that it is
 * only there if it has something to do; or if there is a speedhack, whose wait
 * goes from event to event and takes its time from that. */
static INLINE void S9xSchedule (uint8_t next, int32_t hpos, uint8_t irq)
{
	int32_t timer = PPU.HTimerPosition;

	if (timer > CPU.NextEvent && timer < hpos && (S9xTimerInLine() || (AfterOp & AFTER_SPEEDHACK)))
	{
		hpos = timer;
		next = irq;
	}

	CPU.NextEvent  = hpos;
	CPU.WhichEvent = next;
}

/* The events of a scanline, each scheduled by the one before.  A line only has
 * those that something can happen at:
 *
 *   HBLANK_START	none, but the speedhack has them all
 *   HDMA_INIT		the first line of a frame
 *   RENDER, HDMA_START	lines that can be on the screen, which is up to
 *			S9X_LAST_LINE: how many there are can change at any time
 *   HDMA_START		if there is a channel for it, and else when $420C gets
 *			one before it is time, see S9xScheduleHDMA
 *
 * A run ends with the next one of all of them, see S9xScheduleForState. */
#define S9X_LAST_LINE		(SNES_HEIGHT_EXTENDED + FIRST_VISIBLE_LINE)

#define SCHEDULE_HBLANK_START()	S9xSchedule(HC_HBLANK_START_EVENT, Timings.HBlankStart, HC_IRQ_A_1_EVENT)
#define SCHEDULE_HDMA_START()	S9xSchedule(HC_HDMA_START_EVENT, Timings.HDMAStart, HC_IRQ_1_3_EVENT)
#define SCHEDULE_HCOUNTER_MAX()	S9xSchedule(HC_HCOUNTER_MAX_EVENT, Timings.H_Max, HC_IRQ_3_5_EVENT)
#define SCHEDULE_HDMA_INIT()	S9xSchedule(HC_HDMA_INIT_EVENT, Timings.HDMAInit, HC_IRQ_5_7_EVENT)
#define SCHEDULE_RENDER()	S9xSchedule(HC_RENDER_EVENT, Timings.RenderPos, HC_IRQ_7_9_EVENT)
#define SCHEDULE_WRAM_REFRESH()	S9xSchedule(HC_WRAM_REFRESH_EVENT, Timings.WRAMRefreshPos, HC_IRQ_9_A_EVENT)

/* After the H timer, what it came before */
static void S9xScheduleAfterTimer (void)
{
	switch (CPU.WhichEvent)
	{
		case HC_IRQ_1_3_EVENT: SCHEDULE_HDMA_START();   break;
		case HC_IRQ_3_5_EVENT: SCHEDULE_HCOUNTER_MAX(); break;
		case HC_IRQ_5_7_EVENT: SCHEDULE_HDMA_INIT();    break;
		case HC_IRQ_7_9_EVENT: SCHEDULE_RENDER();       break;
		case HC_IRQ_9_A_EVENT: SCHEDULE_WRAM_REFRESH(); break;
		case HC_IRQ_A_1_EVENT: SCHEDULE_HBLANK_START(); break;
	}
}

/* Between runs the next event is the next one that a line can have, also if there
 * is nothing to do at it here.  That is what it has always been in states. */
static void S9xScheduleForState (void)
{
	const int32_t	now = CPU.Cycles;

	if (now >= CPU.NextEvent)
		return;
	if (now < Timings.HDMAInit)
	{
		CPU.WhichEvent = HC_HDMA_INIT_EVENT;
		CPU.NextEvent  = Timings.HDMAInit;
	}
	else if (now < Timings.RenderPos)
	{
		CPU.WhichEvent = HC_RENDER_EVENT;
		CPU.NextEvent  = Timings.RenderPos;
	}
	else if (now < Timings.WRAMRefreshPos)
	{
		CPU.WhichEvent = HC_WRAM_REFRESH_EVENT;
		CPU.NextEvent  = Timings.WRAMRefreshPos;
	}
	else if (now < Timings.HBlankStart)
	{
		CPU.WhichEvent = HC_HBLANK_START_EVENT;
		CPU.NextEvent  = Timings.HBlankStart;
	}
	else if (now < Timings.HDMAStart)
	{
		CPU.WhichEvent = HC_HDMA_START_EVENT;
		CPU.NextEvent  = Timings.HDMAStart;
	}
	else
	{
		CPU.WhichEvent = HC_HCOUNTER_MAX_EVENT;
		CPU.NextEvent  = Timings.H_Max;
	}
	if (PPU.HTimerPosition > now && PPU.HTimerPosition < CPU.NextEvent)
	{
		/* the timer comes before it, and has the number before its */
		CPU.WhichEvent = (CPU.WhichEvent == HC_HBLANK_START_EVENT) ? HC_IRQ_A_1_EVENT : CPU.WhichEvent - 1;
		CPU.NextEvent  = PPU.HTimerPosition;
	}
}

/* Says which state what is next to it in FillRAM was written for: an older core
 * leaves it there, and has it in its own states from then on. */
static uint8_t S9xStateMark (void)
{
	return (uint8_t) (CPU.V_Counter ^ CPU.Cycles ^ (CPU.Cycles >> 8) ^ Registers.PCw ^ Registers.A.W);
}

/* How far the picture is, for states, in the place of two registers that can
 * only be read.  A run is two fields if the picture is, and ends with the
 * second. */
void S9xFrameStateSave (void)
{
	Memory.FillRAM[0x2138] = S9xStateMark();
	Memory.FillRAM[0x213d] = (uint8_t) (0x80 | (FrameEnded << 3) | (GFX.DoInterlace << 1) | GFX.InterlaceFrame);
}

/* Power on: no picture has been started. */
void S9xScreenRefreshReset (void)
{
	FrameEnded         = FALSE;
	FirstFieldRows     = 0;
	GFX.DoInterlace    = 0;
	GFX.InterlaceFrame = 0;
}

/* Everything the scheduler goes by, after a state has been loaded.  Where
 * the events of a line are belongs to the cartridge and is kept, not taken
 * from the state.  What the state says about where the machine was in the
 * line is taken if it can have been there; an event that never comes, or a
 * clock that does not move, is a frame that never ends. */
void S9xTimingPostLoadState (const struct STimings *own)
{
	int32_t v_max = Timings.V_Max_Master;
	uint8_t	frame;

	if (Memory.FillRAM[0x2138] != S9xStateMark())
		Memory.FillRAM[0x213d] = 0;
	frame = Memory.FillRAM[0x213d];

	Timings.H_Max_Master = own->H_Max_Master;
	Timings.HBlankStart  = own->HBlankStart;
	Timings.HBlankEnd    = own->HBlankEnd;
	Timings.HDMAInit     = own->HDMAInit;
	Timings.HDMAStart    = own->HDMAStart;
	Timings.RenderPos    = own->RenderPos;
	Timings.DMACPUSync   = own->DMACPUSync;
	Timings.NMIDMADelay  = own->NMIDMADelay;
	Timings.IRQPendCount = own->IRQPendCount;
	Timings.APUSpeedup   = own->APUSpeedup;

	if (v_max != SNES_MAX_NTSC_VCOUNTER && v_max != SNES_MAX_PAL_VCOUNTER)
		Timings.V_Max_Master = own->V_Max_Master;
	if (Timings.V_Max != Timings.V_Max_Master + 1)
		Timings.V_Max = Timings.V_Max_Master;
	if (Timings.H_Max != Timings.H_Max_Master - ONE_DOT_CYCLE)
		Timings.H_Max = Timings.H_Max_Master;
	if (Timings.WRAMRefreshPos != SNES_WRAM_REFRESH_HC_v2_MIN_ONE_DOT_CYCLE)
		Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2;
	Timings.InterlaceField &= 1;

	/* An access can start just before the end of a line, and take the
	   refresh with it. */
	if (CPU.Cycles < 0 || CPU.Cycles >= Timings.H_Max * 2)
		CPU.Cycles = 0;
	if (CPU.V_Counter < 0 || CPU.V_Counter >= Timings.V_Max)
		CPU.V_Counter = 0;
	if (frame)
	{
		FrameEnded         = (frame >> 3) & 1;
		GFX.DoInterlace    = (frame >> 1) & 3;
		GFX.InterlaceFrame = frame & 1;
	}
	else
	{
		/* From before that was in states: a run ends where the frame does,
		   or in the next one, and the next field is the first. */
		FrameEnded         = CPU.V_Counter > PPU.ScreenHeight;
		GFX.DoInterlace    = Memory.FillRAM[0x2133] & 1;
		GFX.InterlaceFrame = TRUE;
	}
	if (CPU.WhichEvent < HC_HBLANK_START_EVENT || CPU.WhichEvent > HC_IRQ_A_1_EVENT
			|| CPU.NextEvent < 0 || CPU.NextEvent > Timings.H_Max)
	{
		CPU.WhichEvent = HC_HCOUNTER_MAX_EVENT;
		CPU.NextEvent  = Timings.H_Max;
	}
	if (CPU.IRQPending < 0 || CPU.IRQPending > 2)
		CPU.IRQPending = 0;

	CPU.FastROMSpeed = (Memory.FillRAM[0x420d] & 1) ? SLOW_ONE_CYCLE - 2 : SLOW_ONE_CYCLE;
	CPU.MemSpeed     = SLOW_ONE_CYCLE; /* until the PC is set */
	CPU.MemSpeedx2   = SLOW_ONE_CYCLE * 2;
}

static INLINE uint8_t HDMAReadLineCount (int d)
{
	/* CPU.InDMA is set, so S9xGetXXX() / S9xSetXXX() incur no charges. */

	uint8_t	line;

	line = S9xGetByte((DMA[d].ABank << 16) + DMA[d].Address);
	CPU.Cycles += SLOW_ONE_CYCLE;

	DMA[d].LineCount = 128;

	if (!line)
	{
		DMA[d].Repeat = FALSE;

		if (DMA[d].HDMAIndirectAddressing)
		{
			if (PPU.HDMA & (0xfe << d))
			{
				DMA[d].Address++;
				CPU.Cycles += (SLOW_ONE_CYCLE << 1);
			}
			else
				CPU.Cycles += SLOW_ONE_CYCLE;

			DMA[d].IndirectAddress = S9xGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
			DMA[d].Address++;
		}

		DMA[d].Address++;
		HDMAMemPointers[d] = NULL;

		return (FALSE);
	}
	else
	if (line == 0x80)
		DMA[d].Repeat = TRUE;
	else
	{
		DMA[d].Repeat = !(line & 0x80);
		DMA[d].LineCount = line & 0x7f;
	}

	DMA[d].Address++;
	DMA[d].DoTransfer = TRUE;

	if (DMA[d].HDMAIndirectAddressing)
	{
		CPU.Cycles += (SLOW_ONE_CYCLE << 1);
		DMA[d].IndirectAddress = S9xGetWord((DMA[d].ABank << 16) + DMA[d].Address, WRAP_NONE);
		DMA[d].Address += 2;
		HDMAMemPointers[d] = S9xGetMemPointer((DMA[d].IndirectBank << 16) + DMA[d].IndirectAddress);
	}
	else
		HDMAMemPointers[d] = S9xGetMemPointer((DMA[d].ABank << 16) + DMA[d].Address);

	return (TRUE);
}

static void S9xStartHDMA (void)
{
	uint8_t i;
	int32_t tmpch;

	PPU.HDMA = Memory.FillRAM[0x420c];
	PPU.HDMAEnded = 0;

	CPU.InHDMA = TRUE;
	CPU.InDMAorHDMA = TRUE;

	tmpch = CPU.CurrentDMAorHDMAChannel;

	/* XXX: Not quite right... */
	if (PPU.HDMA != 0)
		CPU.Cycles += Timings.DMACPUSync;

	for ( i = 0; i < 8; i++)
	{
		if (PPU.HDMA & (1 << i))
		{
			CPU.CurrentDMAorHDMAChannel = i;

			DMA[i].Address = DMA[i].AAddress;

			if (!HDMAReadLineCount(i))
			{
				PPU.HDMA &= ~(1 << i);
				PPU.HDMAEnded |= (1 << i);
			}
		}
		else
			DMA[i].DoTransfer = FALSE;
	}

	CPU.InHDMA = FALSE;
	CPU.InDMAorHDMA = CPU.InDMA;
	CPU.HDMARanInDMA = CPU.InDMA ? PPU.HDMA : 0;
	CPU.CurrentDMAorHDMAChannel = tmpch;
}

static const int HDMA_ModeByteCounts[8] =
{
	1, 2, 2, 4, 4, 4, 2, 4
};

static uint8_t S9xDoHDMA (uint8_t byte)
{
	uint8_t mask;
	uint32_t	ShiftedIBank;
	uint16_t	IAddr;
	uint8_t	temp;
	int32_t	tmpch;
	int d;
	struct SDMA *p;

	p = &DMA[0];

	d = 0;

	CPU.InHDMA = TRUE;
	CPU.InDMAorHDMA = TRUE;
	CPU.HDMARanInDMA = CPU.InDMA ? byte : 0;
	temp = CPU.InWRAMDMAorHDMA;
	tmpch = CPU.CurrentDMAorHDMAChannel;

	/* XXX: Not quite right... */
	CPU.Cycles += Timings.DMACPUSync;

	for ( mask = 1; mask; mask <<= 1, p++, d++)
	{
		if (byte & mask)
		{
			CPU.InWRAMDMAorHDMA = FALSE;
			CPU.CurrentDMAorHDMAChannel = d;

			if (p->HDMAIndirectAddressing)
			{
				ShiftedIBank = (p->IndirectBank << 16);
				IAddr = p->IndirectAddress;
			}
			else
			{
				ShiftedIBank = (p->ABank << 16);
				IAddr = p->Address;
			}

			if (!HDMAMemPointers[d])
				HDMAMemPointers[d] = S9xGetMemPointer(ShiftedIBank + IAddr);

			if (p->DoTransfer)
			{
				/* XXX: Hack for Uniracers, because we don't understand 
				OAM Address Invalidation */
				if (p->BAddress == 0x04 && SNESGameFixes.Uniracers)
				{
					PPU.OAMAddr = 0x10c;
					PPU.OAMFlip = 0;
				}


				if (p->ReverseTransfer)
				{
					IdleLoop.Armed = FALSE;
					/* the address goes on without it */
					HDMAMemPointers[d] = NULL;
				}

				if (!p->ReverseTransfer)
				{
					if ((IAddr & MEMMAP_MASK) + HDMA_ModeByteCounts[p->TransferMode] >= MEMMAP_BLOCK_SIZE)
					{
						/* HDMA REALLY-SLOW PATH */
						HDMAMemPointers[d] = NULL;

						#define DOBYTE(Addr, RegOff) \
							CPU.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 || \
								(!(ShiftedIBank & 0x400000) && ((uint16_t) (Addr)) < 0x2000)); \
							S9xSetPPU(S9xGetByte(ShiftedIBank + ((uint16_t) (Addr))), 0x2100 + p->BAddress + (RegOff));

						DOBYTE(IAddr, 0);
						CPU.Cycles += SLOW_ONE_CYCLE;
						switch (p->TransferMode)
						{
							case 0:
								break;

							case 5:
								DOBYTE(IAddr + 1, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 2, 0);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 3, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								break;

							case 1:
								DOBYTE(IAddr + 1, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								break;

							case 2:
							case 6:
								DOBYTE(IAddr + 1, 0);
								CPU.Cycles += SLOW_ONE_CYCLE;
								break;

							case 3:
							case 7:
								DOBYTE(IAddr + 1, 0);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 2, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 3, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								break;

							case 4:
								DOBYTE(IAddr + 1, 1);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 2, 2);
								CPU.Cycles += SLOW_ONE_CYCLE;
								DOBYTE(IAddr + 3, 3);
								CPU.Cycles += SLOW_ONE_CYCLE;
								break;
						}

						#undef DOBYTE
					}
					else
					{
						CPU.InWRAMDMAorHDMA = (ShiftedIBank == 0x7e0000 || ShiftedIBank == 0x7f0000 ||
							(!(ShiftedIBank & 0x400000) && IAddr < 0x2000));

						if (!HDMAMemPointers[d])
						{
							/* HDMA SLOW PATH */
							uint32_t	Addr = ShiftedIBank + IAddr;

							switch (p->TransferMode)
							{
								case 0:
									S9xSetPPU(S9xGetByte(Addr), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;

								case 5:
									S9xSetPPU(S9xGetByte(Addr + 0), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									Addr += 2;
									/* fall through */
								case 1:
									S9xSetPPU(S9xGetByte(Addr + 0), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;

								case 2:
								case 6:
									S9xSetPPU(S9xGetByte(Addr + 0), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 1), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;

								case 3:
								case 7:
									S9xSetPPU(S9xGetByte(Addr + 0), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 1), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 2), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 3), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;

								case 4:
									S9xSetPPU(S9xGetByte(Addr + 0), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 2), 0x2102 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(S9xGetByte(Addr + 3), 0x2103 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;
							}
						}
						else
						{
							/* HDMA FAST PATH */
							switch (p->TransferMode)
							{
								case 0:
									S9xSetPPU(*HDMAMemPointers[d]++, 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									break;

								case 5:
									S9xSetPPU(*(HDMAMemPointers[d]), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									HDMAMemPointers[d] += 2;
									/* fall through */
								case 1:
									S9xSetPPU(*(HDMAMemPointers[d]), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									HDMAMemPointers[d] += 2;
									break;

								case 2:
								case 6:
									S9xSetPPU(*(HDMAMemPointers[d]), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 1), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									HDMAMemPointers[d] += 2;
									break;

								case 3:
								case 7:
									S9xSetPPU(*(HDMAMemPointers[d]), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 1), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 2), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 3), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									HDMAMemPointers[d] += 4;
									break;

								case 4:
									S9xSetPPU(*(HDMAMemPointers[d]), 0x2100 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 1), 0x2101 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 2), 0x2102 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									S9xSetPPU(*(HDMAMemPointers[d] + 3), 0x2103 + p->BAddress);
									CPU.Cycles += SLOW_ONE_CYCLE;
									HDMAMemPointers[d] += 4;
									break;
							}
						}
					}
				}

				if (p->HDMAIndirectAddressing)
					p->IndirectAddress += HDMA_ModeByteCounts[p->TransferMode];
				else
					p->Address += HDMA_ModeByteCounts[p->TransferMode];
			}

			p->DoTransfer = !p->Repeat;

			if (!--p->LineCount)
			{
				if (!HDMAReadLineCount(d))
				{
					byte &= ~mask;
					PPU.HDMAEnded |= mask;
					p->DoTransfer = FALSE;
					continue;
				}
			}
			else
				CPU.Cycles += SLOW_ONE_CYCLE;
		}
	}

	CPU.InHDMA = FALSE;
	CPU.InDMAorHDMA = CPU.InDMA;
	CPU.InWRAMDMAorHDMA = temp;
	CPU.CurrentDMAorHDMAChannel = tmpch;

	return (byte);
}

/* The end of a line and the beginning of the next.  It is a lot more than the
 * other events are, which is why it is apart from them. */
static S9X_NOINLINE_HOT void S9xEndLine (void)
{
	uint8_t tmp;

	S9xIdleLoopLook();
	if (Settings.SuperFX && !SuperFX.oneLineDone && CHECK_EXEC_SUPERFX())
		S9xSuperFXExec();
	SuperFX.oneLineDone = FALSE; /* do this even without SFX */
	/* Ticks every line, whether or not the GSU ran; see the comment
	   on the function for why it cannot live in the exec above.
	   No-op unless fx_cel_delay is set. */
	if (Settings.SuperFX)
		S9xSuperFXCelDelayTick();

	S9xAPUExecute();
	CPU.Cycles -= Timings.H_Max;
	S9xAPUSetReferenceTime(CPU.Cycles);

	if ((Timings.NMITriggerPos != 0xffff) && (Timings.NMITriggerPos >= Timings.H_Max))
		Timings.NMITriggerPos -= Timings.H_Max;

	CPU.V_Counter++;
	if (CPU.V_Counter >= Timings.V_Max)	/* V ranges from 0 to Timings.V_Max - 1 */
	{
		/* It begins at the line after the last one, and there is no
		   such line if that is set to one before this in the lines
		   that make the difference.  Without an end the run would
		   go on, for as long as the game does that. */
		if (!FrameEnded)
			S9xEndScreenRefresh();
		FrameEnded = FALSE;
		/* or it has had more lines since then */
		S9xRenderDrain();

		CPU.V_Counter = 0;
		Timings.InterlaceField ^= 1;

		/* From byuu:
		   [NTSC]
		   interlace mode has 525 scanlines: 263 on
		   the even frame, and 262 on the odd.

		   non-interlace mode has 524 scanlines:
		   262 scanlines on both even and odd frames.

		   [PAL] <PAL info is unverified on hardware>
		   interlace mode has 625 scanlines: 313 on
		   the even frame, and 312 on the odd.

		   non-interlace mode has 624 scanlines:
		   312 scanlines on both even and odd frames. */

		Timings.V_Max = Timings.V_Max_Master;	/* 262 (NTSC), 312?(PAL) */

		if (IPPU.Interlace && !Timings.InterlaceField)
			Timings.V_Max += 1;	/* 263 (NTSC), 313?(PAL) */

		Memory.FillRAM[0x213F] ^= 0x80;
		PPU.RangeTimeOver = 0;

		/* FIXME: reading $4210 will wait 2 cycles,
		then perform reading, then wait 4 more cycles. */

		Memory.FillRAM[0x4210] = MAX_5A22_VERSION;
		CPU.Flags &= ~NMI_FLAG;
		Timings.NMITriggerPos = 0xffff;

		ICPU.Frame++;
		PPU.HVBeamCounterLatched = 0;
		CPU.Flags |= SCAN_KEYS_FLAG;
	}

	/* From byuu:
	   In non-interlace mode, there are 341 dots
	   per scanline, and 262 scanlines per frame.

	   On odd frames, scanline 240 is one dot short.
	   In interlace mode, there are always 341 dots
	   per scanline. Even frames have 263 scanlines,
	   and odd frames have 262 scanlines.

	   Interlace mode scanline 240 on odd frames is
	   not missing a dot. */

	Timings.H_Max = Timings.H_Max_Master;					/* HC=1364 */

	if (CPU.V_Counter == 240 && !IPPU.Interlace && Timings.InterlaceField)	/* V=240 */
		Timings.H_Max -= ONE_DOT_CYCLE;					/* HC=1360 */

	if (CPU.V_Counter != 240 || IPPU.Interlace || !Timings.InterlaceField)	/* V=240 */
	{
		if (Timings.WRAMRefreshPos == SNES_WRAM_REFRESH_HC_v2_MIN_ONE_DOT_CYCLE) /* HC=534 */
			Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2; /* HC=538 */
		else
			Timings.WRAMRefreshPos = SNES_WRAM_REFRESH_HC_v2_MIN_ONE_DOT_CYCLE; /* HC=534 */
	}

	if (PPU.HTimerPosition == 0)
		S9xCheckMissingHTimerPosition();

	if (CPU.V_Counter == PPU.ScreenHeight + FIRST_VISIBLE_LINE) /* VBlank starts from V=225(240). */
	{
		/* More lines can be asked for when it has ended already. */
		if (!FrameEnded)
			S9xEndScreenRefresh();

		PPU.HDMA = 0;
		/* Bits 7 and 6 of $4212 are computed when read in S9xGetPPU. */
		PPU.ForcedBlanking = (Memory.FillRAM[0x2100] >> 7) & 1;

		if (!PPU.ForcedBlanking)
		{
			PPU.OAMAddr = PPU.SavedOAMAddr;

			tmp = 0;

			if (PPU.OAMPriorityRotation)
				tmp = (PPU.OAMAddr & 0xFE) >> 1;
			if ((PPU.OAMFlip & 1) || PPU.FirstSprite != tmp)
			{
				PPU.FirstSprite = tmp;
				IPPU.OBJChanged = TRUE;
			}

			PPU.OAMFlip = 0;
		}

		/* FIXME: writing to $4210 will wait 6 cycles. */
		Memory.FillRAM[0x4210] = 0x80 | MAX_5A22_VERSION;
		if (Memory.FillRAM[0x4200] & 0x80)
		{
			/* FIXME: triggered at HC=6, checked just
			before the final CPU cycle, then, when to
			call S9xOpcode_NMI()? */
			CPU.Flags |= NMI_FLAG;
			Timings.NMITriggerPos = 6 + 6;
		}

	}

	/* FIXME: not true */
	if ((CPU.V_Counter == PPU.ScreenHeight + 3) && (Memory.FillRAM[0x4200] & 1))
	{
		S9xDoAutoJoypad();
	}

	/* V = 1 */
	if (CPU.V_Counter == FIRST_VISIBLE_LINE)
		S9xStartScreenRefresh();

	CPU.NextEvent = -1;
	if (CPU.V_Counter == 0 || (AfterOp & AFTER_SPEEDHACK))
	{
		SCHEDULE_HDMA_INIT();
	}
	else if (CPU.V_Counter <= S9X_LAST_LINE)
	{
		SCHEDULE_RENDER();
	}
	else
	{
		SCHEDULE_WRAM_REFRESH();
	}
}

static INLINE void S9xDoNextEvent (void)
{
	switch (CPU.WhichEvent)
	{
		case HC_HBLANK_START_EVENT:
			if (PPU.HTimerPosition == Timings.HBlankStart)
				S9xCheckMissingHTimerPosition();
			SCHEDULE_HDMA_START();
			break;

		case HC_HDMA_START_EVENT:
			if (PPU.HTimerPosition == Timings.HDMAStart)
				S9xCheckMissingHTimerPosition();
			SCHEDULE_HCOUNTER_MAX();

			if (PPU.HDMA && CPU.V_Counter <= PPU.ScreenHeight)
				PPU.HDMA = S9xDoHDMA(PPU.HDMA);

			break;

		case HC_HCOUNTER_MAX_EVENT:
			S9xEndLine();
			break;

		case HC_HDMA_INIT_EVENT:
			if (PPU.HTimerPosition == Timings.HDMAInit)
				S9xCheckMissingHTimerPosition();
			SCHEDULE_RENDER();

			if (CPU.V_Counter == 0)
				S9xStartHDMA();

			break;

		case HC_RENDER_EVENT:
			if (CPU.V_Counter >= FIRST_VISIBLE_LINE && CPU.V_Counter <= PPU.ScreenHeight && !FrameEnded)
				RenderLine((uint8_t) (CPU.V_Counter - FIRST_VISIBLE_LINE));

			if (PPU.HTimerPosition == Timings.RenderPos)
				S9xCheckMissingHTimerPosition();
			SCHEDULE_WRAM_REFRESH();

			break;

		case HC_WRAM_REFRESH_EVENT:

			if ((PPU.HTimerPosition >= Timings.WRAMRefreshPos) && (PPU.HTimerPosition < (Timings.WRAMRefreshPos + SNES_WRAM_REFRESH_CYCLES)))
				S9xCheckMissingHTimerHalt();
			CPU.Cycles += SNES_WRAM_REFRESH_CYCLES;

			if (PPU.HTimerPosition == Timings.WRAMRefreshPos)
				S9xCheckMissingHTimerPosition();
			if (AfterOp & AFTER_SPEEDHACK)
			{
				SCHEDULE_HBLANK_START();
			}
			else if (PPU.HDMA && CPU.V_Counter <= S9X_LAST_LINE)
			{
				SCHEDULE_HDMA_START();
			}
			else
			{
				SCHEDULE_HCOUNTER_MAX();
			}

			break;

		case HC_LISTEN_EVENT:
			S9xIdleLoopListen();
			break;

		case HC_IRQ_1_3_EVENT:
		case HC_IRQ_3_5_EVENT:
		case HC_IRQ_5_7_EVENT:
		case HC_IRQ_7_9_EVENT:
		case HC_IRQ_9_A_EVENT:
		case HC_IRQ_A_1_EVENT:
			if ((PPU.HTimerEnabled && (!PPU.VTimerEnabled || (CPU.V_Counter == PPU.VTimerPosition))) || (PPU.VTimerEnabled && (CPU.V_Counter == PPU.VTimerPosition)))
			{
				S9X_SET_IRQ(PPU_IRQ_SOURCE);
			}

			S9xScheduleAfterTimer();
			break;
	}

}

/* Runs the events that are due.  For when there is at least one. */
/* The part of a line up to HDMA or its end, if the CPU does nothing but wait in it
 * and there is no timer: as S9xDoNextEvent does it event by event.  Returns how
 * many trips that was.  A trip is so short that no two events are in one. */
static int32_t S9xIdleLoopLine (int32_t trip, int32_t *left)
{
	int32_t	n;

	if (AfterOp & AFTER_SPEEDHACK)
		return 0;
	if (CPU.WhichEvent == HC_RENDER_EVENT)
	{
		if (CPU.V_Counter >= FIRST_VISIBLE_LINE && CPU.V_Counter <= PPU.ScreenHeight && !FrameEnded)
			RenderLine((uint8_t) (CPU.V_Counter - FIRST_VISIBLE_LINE));
	}
	else if (CPU.WhichEvent != HC_WRAM_REFRESH_EVENT)
		return 0;

	CPU.NextEvent  = Timings.H_Max;
	CPU.WhichEvent = HC_HCOUNTER_MAX_EVENT;
	if (PPU.HDMA && CPU.V_Counter <= S9X_LAST_LINE)
	{
		CPU.NextEvent  = Timings.HDMAStart;
		CPU.WhichEvent = HC_HDMA_START_EVENT;
	}
	n = (int32_t) (((uint32_t) (CPU.NextEvent - 1 - SNES_WRAM_REFRESH_CYCLES - CPU.Cycles) * IdleLoop.Inverse) >> 22);
	CPU.Cycles += n * trip + SNES_WRAM_REFRESH_CYCLES;
	*left      -= n;
	return n;
}

void S9xDoHEventProcessing (void)
{
	do
		S9xDoNextEvent();
	while (CPU.Cycles >= CPU.NextEvent);
}

#include "cpuops_.h"
