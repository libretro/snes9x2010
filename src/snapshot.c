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
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "snes9x.h"
#include "memmap.h"
#include "getset.h"
#include "dma.h"
#include "apu.h"
#include "fxinst.h"
#include "fxemu.h"
#include "sdd1.h"
#include "srtc.h"
#include "msu1.h"
#include "snapshot.h"
#include "controls.h"
#include "display.h"

extern uint8_t	*HDMAMemPointers[8];
extern uint8_t	OpenBus;

#ifndef min
#define min(a,b)	(((a) < (b)) ? (a) : (b))
#endif

typedef struct
{
	int		offset;
	int		offset2;
	int		size;
	int		type;
	uint16_t		debuted_in;
	uint16_t		deleted_in;
	const char	*name;
}	FreezeData;

enum
{
	INT_V,
	uint8_ARRAY_V,
	uint16_ARRAY_V,
	uint32_ARRAY_V,
	uint8_INDIR_ARRAY_V,
	uint16_INDIR_ARRAY_V,
	uint32_INDIR_ARRAY_V,
	POINTER_V,
	OBJECTS_V
};

#define COUNT(ARRAY)			(sizeof(ARRAY) / sizeof(ARRAY[0]))
#define Offset(field, structure)	((int) (((char *) (&(((structure) NULL)->field))) - ((char *) NULL)))
#define OFFSET(f)			Offset(f, STRUCT *)
#define DUMMY(f)			Offset(f, struct Obsolete *)
#define DELETED(f)			(-1)

#define INT_ENTRY(save_version_introduced, field) \
{ \
	OFFSET(field), \
	0, \
	sizeof(((STRUCT *) NULL)->field), \
	INT_V, \
	save_version_introduced, \
	9999, \
	#field \
}

#define ARRAY_ENTRY(save_version_introduced, field, count, elemType) \
{ \
	OFFSET(field), \
	0, \
	count, \
	elemType, \
	save_version_introduced, \
	9999, \
	#field \
}

#define POINTER_ENTRY(save_version_introduced, field, relativeToField) \
{ \
	OFFSET(field), \
	OFFSET(relativeToField), \
	4, \
	POINTER_V, \
	save_version_introduced, \
	9999, \
	#field \
}

#define OBSOLETE_INT_ENTRY(save_version_introduced, save_version_removed, field) \
{ \
	DUMMY(field), \
	0, \
	sizeof(((struct Obsolete *) NULL)->field), \
	INT_V, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

#define OBSOLETE_ARRAY_ENTRY(save_version_introduced, save_version_removed, field, count, elemType) \
{ \
	DUMMY(field), \
	0, \
	count, \
	elemType, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

#define OBSOLETE_POINTER_ENTRY(save_version_introduced, save_version_removed, field, relativeToField) \
{ \
	DUMMY(field), \
	DUMMY(relativeToField), \
	4, \
	POINTER_V, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

#define DELETED_INT_ENTRY(save_version_introduced, save_version_removed, field, size) \
{ \
	DELETED(field), \
	0, \
	size, \
	INT_V, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

#define DELETED_ARRAY_ENTRY(save_version_introduced, save_version_removed, field, count, elemType) \
{ \
	DELETED(field), \
	0, \
	count, \
	elemType, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

#define DELETED_POINTER_ENTRY(save_version_introduced, save_version_removed, field, relativeToField) \
{ \
	DELETED(field), \
	DELETED(relativeToField), \
	4, \
	POINTER_V, \
	save_version_introduced, \
	save_version_removed, \
	#field \
}

/* DMA as a whole, for the field table */
struct SDMASnapshot
{
	struct SDMA	dma[8];
};

static struct Obsolete
{
	uint8_t	reserved;
}	Obsolete;

#define STRUCT	struct SCPUState

static FreezeData	SnapCPU[] =
{
	INT_ENTRY(6, Cycles),
	INT_ENTRY(6, PrevCycles),
	INT_ENTRY(6, V_Counter),
	INT_ENTRY(6, Flags),
	INT_ENTRY(6, IRQActive),
	INT_ENTRY(6, IRQPending),
	INT_ENTRY(6, MemSpeed),
	INT_ENTRY(6, MemSpeedx2),
	INT_ENTRY(6, FastROMSpeed),
	INT_ENTRY(6, InDMA),
	INT_ENTRY(6, InHDMA),
	INT_ENTRY(6, InDMAorHDMA),
	INT_ENTRY(6, InWRAMDMAorHDMA),
	INT_ENTRY(6, HDMARanInDMA),
	INT_ENTRY(6, WhichEvent),
	INT_ENTRY(6, NextEvent),
	INT_ENTRY(6, WaitingForInterrupt),
};

#undef STRUCT
#define STRUCT	struct SRegisters

static FreezeData	SnapRegisters[] =
{
	INT_ENTRY(6, PB),
	INT_ENTRY(6, DB),
	INT_ENTRY(6, P.W),
	INT_ENTRY(6, A.W),
	INT_ENTRY(6, D.W),
	INT_ENTRY(6, S.W),
	INT_ENTRY(6, X.W),
	INT_ENTRY(6, Y.W),
	INT_ENTRY(6, PCw)
};

#undef STRUCT
#define STRUCT	struct SPPU

static FreezeData	SnapPPU[] =
{
	INT_ENTRY(6, VMA.High),
	INT_ENTRY(6, VMA.Increment),
	INT_ENTRY(6, VMA.Address),
	INT_ENTRY(6, VMA.Mask1),
	INT_ENTRY(6, VMA.FullGraphicCount),
	INT_ENTRY(6, VMA.Shift),
	INT_ENTRY(6, WRAM),
#define O(N) \
	INT_ENTRY(6, BG[N].SCBase), \
	INT_ENTRY(6, BG[N].HOffset), \
	INT_ENTRY(6, BG[N].VOffset), \
	INT_ENTRY(6, BG[N].BGSize), \
	INT_ENTRY(6, BG[N].NameBase), \
	INT_ENTRY(6, BG[N].SCSize)
	O(0), O(1), O(2), O(3),
#undef O
	INT_ENTRY(6, BGMode),
	INT_ENTRY(6, BG3Priority),
	INT_ENTRY(6, CGFLIP),
	INT_ENTRY(6, CGFLIPRead),
	INT_ENTRY(6, CGADD),
	ARRAY_ENTRY(6, CGDATA, 256, uint16_ARRAY_V),
	ARRAY_ENTRY(6, OBJ, 128, OBJECTS_V),
	INT_ENTRY(6, OBJThroughMain),
	INT_ENTRY(6, OBJThroughSub),
	INT_ENTRY(6, OBJAddition),
	INT_ENTRY(6, OBJNameBase),
	INT_ENTRY(6, OBJNameSelect),
	INT_ENTRY(6, OBJSizeSelect),
	INT_ENTRY(6, OAMAddr),
	INT_ENTRY(6, SavedOAMAddr),
	INT_ENTRY(6, OAMPriorityRotation),
	INT_ENTRY(6, OAMFlip),
	INT_ENTRY(6, OAMReadFlip),
	INT_ENTRY(6, OAMTileAddress),
	INT_ENTRY(6, OAMWriteRegister),
	ARRAY_ENTRY(6, OAMData, 512 + 32, uint8_ARRAY_V),
	INT_ENTRY(6, FirstSprite),
	INT_ENTRY(6, LastSprite),
	INT_ENTRY(6, HTimerEnabled),
	INT_ENTRY(6, VTimerEnabled),
	INT_ENTRY(6, HTimerPosition),
	INT_ENTRY(6, VTimerPosition),
	INT_ENTRY(6, IRQHBeamPos),
	INT_ENTRY(6, IRQVBeamPos),
	INT_ENTRY(6, HBeamFlip),
	INT_ENTRY(6, VBeamFlip),
	INT_ENTRY(6, HBeamPosLatched),
	INT_ENTRY(6, VBeamPosLatched),
	INT_ENTRY(6, GunHLatch),
	INT_ENTRY(6, GunVLatch),
	INT_ENTRY(6, HVBeamCounterLatched),
	INT_ENTRY(6, Mode7HFlip),
	INT_ENTRY(6, Mode7VFlip),
	INT_ENTRY(6, Mode7Repeat),
	INT_ENTRY(6, MatrixA),
	INT_ENTRY(6, MatrixB),
	INT_ENTRY(6, MatrixC),
	INT_ENTRY(6, MatrixD),
	INT_ENTRY(6, CentreX),
	INT_ENTRY(6, CentreY),
	INT_ENTRY(6, M7HOFS),
	INT_ENTRY(6, M7VOFS),
	INT_ENTRY(6, Mosaic),
	INT_ENTRY(6, MosaicStart),
	ARRAY_ENTRY(6, BGMosaic, 4, uint8_ARRAY_V),
	INT_ENTRY(6, Window1Left),
	INT_ENTRY(6, Window1Right),
	INT_ENTRY(6, Window2Left),
	INT_ENTRY(6, Window2Right),
	INT_ENTRY(6, RecomputeClipWindows),
#define O(N) \
	INT_ENTRY(6, ClipCounts[N]), \
	INT_ENTRY(6, ClipWindowOverlapLogic[N]), \
	INT_ENTRY(6, ClipWindow1Enable[N]), \
	INT_ENTRY(6, ClipWindow2Enable[N]), \
	INT_ENTRY(6, ClipWindow1Inside[N]), \
	INT_ENTRY(6, ClipWindow2Inside[N])
	O(0), O(1), O(2), O(3), O(4), O(5),
#undef O
	INT_ENTRY(6, ForcedBlanking),
	INT_ENTRY(6, FixedColourRed),
	INT_ENTRY(6, FixedColourGreen),
	INT_ENTRY(6, FixedColourBlue),
	INT_ENTRY(6, Brightness),
	INT_ENTRY(6, ScreenHeight),
	INT_ENTRY(6, Need16x8Mulitply),
	INT_ENTRY(6, BGnxOFSbyte),
	INT_ENTRY(6, M7byte),
	INT_ENTRY(6, HDMA),
	INT_ENTRY(6, HDMAEnded),
	INT_ENTRY(6, OpenBus1),
	INT_ENTRY(6, OpenBus2)
};

#undef STRUCT
#define STRUCT	struct SDMASnapshot

static FreezeData	SnapDMA[] =
{
#define O(N) \
	INT_ENTRY(6, dma[N].ReverseTransfer), \
	INT_ENTRY(6, dma[N].HDMAIndirectAddressing), \
	INT_ENTRY(6, dma[N].UnusedBit43x0), \
	INT_ENTRY(6, dma[N].AAddressFixed), \
	INT_ENTRY(6, dma[N].AAddressDecrement), \
	INT_ENTRY(6, dma[N].TransferMode), \
	INT_ENTRY(6, dma[N].BAddress), \
	INT_ENTRY(6, dma[N].AAddress), \
	INT_ENTRY(6, dma[N].ABank), \
	INT_ENTRY(6, dma[N].DMACount_Or_HDMAIndirectAddress), \
	INT_ENTRY(6, dma[N].IndirectBank), \
	INT_ENTRY(6, dma[N].Address), \
	INT_ENTRY(6, dma[N].Repeat), \
	INT_ENTRY(6, dma[N].LineCount), \
	INT_ENTRY(6, dma[N].UnknownByte), \
	INT_ENTRY(6, dma[N].DoTransfer)
	O(0), O(1), O(2), O(3), O(4), O(5), O(6), O(7)
#undef O
};

#undef STRUCT
#define STRUCT	struct SControlSnapshot

static FreezeData	SnapControls[] =
{
	INT_ENTRY(6, ver),
	ARRAY_ENTRY(6, port1_read_idx, 2, uint8_ARRAY_V),
	ARRAY_ENTRY(6, dummy1, 4, uint8_ARRAY_V),
	ARRAY_ENTRY(6, port2_read_idx, 2, uint8_ARRAY_V),
	ARRAY_ENTRY(6, dummy2, 4, uint8_ARRAY_V),
	ARRAY_ENTRY(6, mouse_speed, 2, uint8_ARRAY_V),
	INT_ENTRY(6, justifier_select),
	ARRAY_ENTRY(6, dummy3, 8, uint8_ARRAY_V),
	INT_ENTRY(6, pad_read),
	ARRAY_ENTRY(6, internal, 60, uint8_ARRAY_V)
};

#undef STRUCT
#define STRUCT	struct STimings

static FreezeData	SnapTimings[] =
{
	INT_ENTRY(6, H_Max_Master),
	INT_ENTRY(6, H_Max),
	INT_ENTRY(6, V_Max_Master),
	INT_ENTRY(6, V_Max),
	INT_ENTRY(6, HBlankStart),
	INT_ENTRY(6, HBlankEnd),
	INT_ENTRY(6, HDMAInit),
	INT_ENTRY(6, HDMAStart),
	INT_ENTRY(6, NMITriggerPos),
	INT_ENTRY(6, WRAMRefreshPos),
	INT_ENTRY(6, RenderPos),
	INT_ENTRY(6, InterlaceField),
	INT_ENTRY(6, DMACPUSync),
	INT_ENTRY(6, NMIDMADelay),
	INT_ENTRY(6, IRQPendCount),
	INT_ENTRY(6, APUSpeedup)
};

#undef STRUCT
#define STRUCT	struct FxRegs_s

static FreezeData	SnapFX[] =
{
	ARRAY_ENTRY(6, avReg, 16, uint32_ARRAY_V),
	INT_ENTRY(6, vColorReg),
	INT_ENTRY(6, vPlotOptionReg),
	INT_ENTRY(6, vStatusReg),
	INT_ENTRY(6, vPrgBankReg),
	INT_ENTRY(6, vRomBankReg),
	INT_ENTRY(6, vRamBankReg),
	INT_ENTRY(6, vCacheBaseReg),
	INT_ENTRY(6, vCacheFlags),
	INT_ENTRY(6, vLastRamAdr),
	POINTER_ENTRY(6, pvDreg, avRegAddr),
	POINTER_ENTRY(6, pvSreg, avRegAddr),
	INT_ENTRY(6, vRomBuffer),
	INT_ENTRY(6, vPipe),
	INT_ENTRY(6, vPipeAdr),
	INT_ENTRY(6, vSign),
	INT_ENTRY(6, vZero),
	INT_ENTRY(6, vCarry),
	INT_ENTRY(6, vOverflow),
	INT_ENTRY(6, vErrorCode),
	INT_ENTRY(6, vIllegalAddress),
	INT_ENTRY(6, bBreakPoint),
	INT_ENTRY(6, vBreakPoint),
	INT_ENTRY(6, vStepPoint),
	INT_ENTRY(6, nRamBanks),
	INT_ENTRY(6, nRomBanks),
	INT_ENTRY(6, vMode),
	INT_ENTRY(6, vPrevMode),
	POINTER_ENTRY(6, pvScreenBase, pvRam),
#define O(N) \
	POINTER_ENTRY(6, apvScreen[N], pvRam)
	O(  0), O(  1), O(  2), O(  3), O(  4), O(  5), O(  6), O(  7),
	O(  8), O(  9), O( 10), O( 11), O( 12), O( 13), O( 14), O( 15),
	O( 16), O( 17), O( 18), O( 19), O( 20), O( 21), O( 22), O( 23),
	O( 24), O( 25), O( 26), O( 27), O( 28), O( 29), O( 30), O( 31),
#undef O
	ARRAY_ENTRY(6, x, 32, uint32_ARRAY_V),
	INT_ENTRY(6, vScreenHeight),
	INT_ENTRY(6, vScreenRealHeight),
	INT_ENTRY(6, vPrevScreenHeight),
	INT_ENTRY(6, vScreenSize),
	POINTER_ENTRY(6, pvRamBank, apvRamBank),
	POINTER_ENTRY(6, pvRomBank, apvRomBank),
	POINTER_ENTRY(6, pvPrgBank, apvRomBank),
#define O(N) \
	POINTER_ENTRY(6, apvRamBank[N], pvRam)
	O(0), O(1), O(2), O(3),
#undef O
	INT_ENTRY(6, bCacheActive),
	POINTER_ENTRY(6, pvCache, pvRegisters),
	ARRAY_ENTRY(6, avCacheBackup, 512, uint8_ARRAY_V),
	INT_ENTRY(6, vCounter),
	INT_ENTRY(6, vInstCount),
	INT_ENTRY(6, vSCBRDirty)
};

#undef STRUCT
#define STRUCT	struct SSA1

static FreezeData	SnapSA1[] =
{
	INT_ENTRY(6, ShiftedPB),
	INT_ENTRY(6, ShiftedDB),
	INT_ENTRY(6, Flags),
	INT_ENTRY(6, IRQActive),
	INT_ENTRY(6, WaitingForInterrupt),
	INT_ENTRY(6, overflow),
	INT_ENTRY(6, in_char_dma),
	INT_ENTRY(6, op1),
	INT_ENTRY(6, op2),
	INT_ENTRY(6, arithmetic_op),
	INT_ENTRY(6, sum),
	INT_ENTRY(6, VirtualBitmapFormat),
	INT_ENTRY(6, variable_bit_pos)
};

#undef STRUCT
#define STRUCT	struct SSA1Registers

static FreezeData	SnapSA1Registers[] =
{
	INT_ENTRY(6, PB),
	INT_ENTRY(6, DB),
	INT_ENTRY(6, P.W),
	INT_ENTRY(6, A.W),
	INT_ENTRY(6, D.W),
	INT_ENTRY(6, S.W),
	INT_ENTRY(6, X.W),
	INT_ENTRY(6, Y.W),
	INT_ENTRY(6, PCw)
};

#undef STRUCT
#define STRUCT	struct SDSP1

static FreezeData	SnapDSP1[] =
{
	INT_ENTRY(6, waiting4command),
	INT_ENTRY(6, first_parameter),
	INT_ENTRY(6, command),
	INT_ENTRY(6, in_count),
	INT_ENTRY(6, in_index),
	INT_ENTRY(6, out_count),
	INT_ENTRY(6, out_index),
	ARRAY_ENTRY(6, parameters, 512, uint8_ARRAY_V),
	ARRAY_ENTRY(6, output, 512, uint8_ARRAY_V),
	INT_ENTRY(6, CentreX),
	INT_ENTRY(6, CentreY),
	INT_ENTRY(6, VOffset),
	INT_ENTRY(6, VPlane_C),
	INT_ENTRY(6, VPlane_E),
	INT_ENTRY(6, SinAas),
	INT_ENTRY(6, CosAas),
	INT_ENTRY(6, SinAzs),
	INT_ENTRY(6, CosAzs),
	INT_ENTRY(6, SinAZS),
	INT_ENTRY(6, CosAZS),
	INT_ENTRY(6, SecAZS_C1),
	INT_ENTRY(6, SecAZS_E1),
	INT_ENTRY(6, SecAZS_C2),
	INT_ENTRY(6, SecAZS_E2),
	INT_ENTRY(6, Nx),
	INT_ENTRY(6, Ny),
	INT_ENTRY(6, Nz),
	INT_ENTRY(6, Gx),
	INT_ENTRY(6, Gy),
	INT_ENTRY(6, Gz),
	INT_ENTRY(6, C_Les),
	INT_ENTRY(6, E_Les),
	INT_ENTRY(6, G_Les),
#define O(N) \
	ARRAY_ENTRY(6, matrixA[N], 3, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, matrixB[N], 3, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, matrixC[N], 3, uint16_ARRAY_V)
	O(0), O(1), O(2),
#undef O
	INT_ENTRY(6, Op00Multiplicand),
	INT_ENTRY(6, Op00Multiplier),
	INT_ENTRY(6, Op00Result),
	INT_ENTRY(6, Op20Multiplicand),
	INT_ENTRY(6, Op20Multiplier),
	INT_ENTRY(6, Op20Result),
	INT_ENTRY(6, Op10Coefficient),
	INT_ENTRY(6, Op10Exponent),
	INT_ENTRY(6, Op10CoefficientR),
	INT_ENTRY(6, Op10ExponentR),
	INT_ENTRY(6, Op04Angle),
	INT_ENTRY(6, Op04Radius),
	INT_ENTRY(6, Op04Sin),
	INT_ENTRY(6, Op04Cos),
	INT_ENTRY(6, Op0CA),
	INT_ENTRY(6, Op0CX1),
	INT_ENTRY(6, Op0CY1),
	INT_ENTRY(6, Op0CX2),
	INT_ENTRY(6, Op0CY2),
	INT_ENTRY(6, Op02FX),
	INT_ENTRY(6, Op02FY),
	INT_ENTRY(6, Op02FZ),
	INT_ENTRY(6, Op02LFE),
	INT_ENTRY(6, Op02LES),
	INT_ENTRY(6, Op02AAS),
	INT_ENTRY(6, Op02AZS),
	INT_ENTRY(6, Op02VOF),
	INT_ENTRY(6, Op02VVA),
	INT_ENTRY(6, Op02CX),
	INT_ENTRY(6, Op02CY),
	INT_ENTRY(6, Op0AVS),
	INT_ENTRY(6, Op0AA),
	INT_ENTRY(6, Op0AB),
	INT_ENTRY(6, Op0AC),
	INT_ENTRY(6, Op0AD),
	INT_ENTRY(6, Op06X),
	INT_ENTRY(6, Op06Y),
	INT_ENTRY(6, Op06Z),
	INT_ENTRY(6, Op06H),
	INT_ENTRY(6, Op06V),
	INT_ENTRY(6, Op06M),
	INT_ENTRY(6, Op01m),
	INT_ENTRY(6, Op01Zr),
	INT_ENTRY(6, Op01Xr),
	INT_ENTRY(6, Op01Yr),
	INT_ENTRY(6, Op11m),
	INT_ENTRY(6, Op11Zr),
	INT_ENTRY(6, Op11Xr),
	INT_ENTRY(6, Op11Yr),
	INT_ENTRY(6, Op21m),
	INT_ENTRY(6, Op21Zr),
	INT_ENTRY(6, Op21Xr),
	INT_ENTRY(6, Op21Yr),
	INT_ENTRY(6, Op0DX),
	INT_ENTRY(6, Op0DY),
	INT_ENTRY(6, Op0DZ),
	INT_ENTRY(6, Op0DF),
	INT_ENTRY(6, Op0DL),
	INT_ENTRY(6, Op0DU),
	INT_ENTRY(6, Op1DX),
	INT_ENTRY(6, Op1DY),
	INT_ENTRY(6, Op1DZ),
	INT_ENTRY(6, Op1DF),
	INT_ENTRY(6, Op1DL),
	INT_ENTRY(6, Op1DU),
	INT_ENTRY(6, Op2DX),
	INT_ENTRY(6, Op2DY),
	INT_ENTRY(6, Op2DZ),
	INT_ENTRY(6, Op2DF),
	INT_ENTRY(6, Op2DL),
	INT_ENTRY(6, Op2DU),
	INT_ENTRY(6, Op03F),
	INT_ENTRY(6, Op03L),
	INT_ENTRY(6, Op03U),
	INT_ENTRY(6, Op03X),
	INT_ENTRY(6, Op03Y),
	INT_ENTRY(6, Op03Z),
	INT_ENTRY(6, Op13F),
	INT_ENTRY(6, Op13L),
	INT_ENTRY(6, Op13U),
	INT_ENTRY(6, Op13X),
	INT_ENTRY(6, Op13Y),
	INT_ENTRY(6, Op13Z),
	INT_ENTRY(6, Op23F),
	INT_ENTRY(6, Op23L),
	INT_ENTRY(6, Op23U),
	INT_ENTRY(6, Op23X),
	INT_ENTRY(6, Op23Y),
	INT_ENTRY(6, Op23Z),
	INT_ENTRY(6, Op14Zr),
	INT_ENTRY(6, Op14Xr),
	INT_ENTRY(6, Op14Yr),
	INT_ENTRY(6, Op14U),
	INT_ENTRY(6, Op14F),
	INT_ENTRY(6, Op14L),
	INT_ENTRY(6, Op14Zrr),
	INT_ENTRY(6, Op14Xrr),
	INT_ENTRY(6, Op14Yrr),
	INT_ENTRY(6, Op0EH),
	INT_ENTRY(6, Op0EV),
	INT_ENTRY(6, Op0EX),
	INT_ENTRY(6, Op0EY),
	INT_ENTRY(6, Op0BX),
	INT_ENTRY(6, Op0BY),
	INT_ENTRY(6, Op0BZ),
	INT_ENTRY(6, Op0BS),
	INT_ENTRY(6, Op1BX),
	INT_ENTRY(6, Op1BY),
	INT_ENTRY(6, Op1BZ),
	INT_ENTRY(6, Op1BS),
	INT_ENTRY(6, Op2BX),
	INT_ENTRY(6, Op2BY),
	INT_ENTRY(6, Op2BZ),
	INT_ENTRY(6, Op2BS),
	INT_ENTRY(6, Op28X),
	INT_ENTRY(6, Op28Y),
	INT_ENTRY(6, Op28Z),
	INT_ENTRY(6, Op28R),
	INT_ENTRY(6, Op1CX),
	INT_ENTRY(6, Op1CY),
	INT_ENTRY(6, Op1CZ),
	INT_ENTRY(6, Op1CXBR),
	INT_ENTRY(6, Op1CYBR),
	INT_ENTRY(6, Op1CZBR),
	INT_ENTRY(6, Op1CXAR),
	INT_ENTRY(6, Op1CYAR),
	INT_ENTRY(6, Op1CZAR),
	INT_ENTRY(6, Op1CX1),
	INT_ENTRY(6, Op1CY1),
	INT_ENTRY(6, Op1CZ1),
	INT_ENTRY(6, Op1CX2),
	INT_ENTRY(6, Op1CY2),
	INT_ENTRY(6, Op1CZ2),
	INT_ENTRY(6, Op0FRamsize),
	INT_ENTRY(6, Op0FPass),
	INT_ENTRY(6, Op2FUnknown),
	INT_ENTRY(6, Op2FSize),
	INT_ENTRY(6, Op08X),
	INT_ENTRY(6, Op08Y),
	INT_ENTRY(6, Op08Z),
	INT_ENTRY(6, Op08Ll),
	INT_ENTRY(6, Op08Lh),
	INT_ENTRY(6, Op18X),
	INT_ENTRY(6, Op18Y),
	INT_ENTRY(6, Op18Z),
	INT_ENTRY(6, Op18R),
	INT_ENTRY(6, Op18D),
	INT_ENTRY(6, Op38X),
	INT_ENTRY(6, Op38Y),
	INT_ENTRY(6, Op38Z),
	INT_ENTRY(6, Op38R),
	INT_ENTRY(6, Op38D)
};

#undef STRUCT
#define STRUCT	struct SDSP2

static FreezeData	SnapDSP2[] =
{
	INT_ENTRY(6, waiting4command),
	INT_ENTRY(6, command),
	INT_ENTRY(6, in_count),
	INT_ENTRY(6, in_index),
	INT_ENTRY(6, out_count),
	INT_ENTRY(6, out_index),
	ARRAY_ENTRY(6, parameters, 512, uint8_ARRAY_V),
	ARRAY_ENTRY(6, output, 512, uint8_ARRAY_V),
	INT_ENTRY(6, Op05HasLen),
	INT_ENTRY(6, Op05Len),
	INT_ENTRY(6, Op05Transparent),
	INT_ENTRY(6, Op06HasLen),
	INT_ENTRY(6, Op06Len),
	INT_ENTRY(6, Op09Word1),
	INT_ENTRY(6, Op09Word2),
	INT_ENTRY(6, Op0DHasLen),
	INT_ENTRY(6, Op0DOutLen),
	INT_ENTRY(6, Op0DInLen)
};

#undef STRUCT
#define STRUCT	struct SDSP3

static FreezeData	SnapDSP3[] =
{
	INT_ENTRY(11, DR),
	INT_ENTRY(11, SR),
	INT_ENTRY(11, MemoryIndex),
	INT_ENTRY(11, WinLo),
	INT_ENTRY(11, WinHi),
	INT_ENTRY(11, AddLo),
	INT_ENTRY(11, AddHi),
	INT_ENTRY(11, Codewords),
	INT_ENTRY(11, Outwords),
	INT_ENTRY(11, Symbol),
	INT_ENTRY(11, BitCount),
	INT_ENTRY(11, Index),
	ARRAY_ENTRY(11, Codes, 512, uint16_ARRAY_V),
	INT_ENTRY(11, BitsLeft),
	INT_ENTRY(11, ReqBits),
	INT_ENTRY(11, ReqData),
	INT_ENTRY(11, BitCommand),
	INT_ENTRY(11, BaseLength),
	INT_ENTRY(11, BaseCodes),
	INT_ENTRY(11, BaseCode),
	ARRAY_ENTRY(11, CodeLengths, 8, uint8_ARRAY_V),
	ARRAY_ENTRY(11, CodeOffsets, 8, uint16_ARRAY_V),
	INT_ENTRY(11, LZCode),
	INT_ENTRY(11, LZLength),
	INT_ENTRY(11, X),
	INT_ENTRY(11, Y),
	ARRAY_ENTRY(11, Bitmap, 8, uint8_ARRAY_V),
	ARRAY_ENTRY(11, Bitplane, 8, uint8_ARRAY_V),
	INT_ENTRY(11, BMIndex),
	INT_ENTRY(11, BPIndex),
	INT_ENTRY(11, Count),
	INT_ENTRY(11, op3e_x),
	INT_ENTRY(11, op3e_y),
	ARRAY_ENTRY(11, op1e_terrain, 0x2000, uint16_ARRAY_V),
	ARRAY_ENTRY(11, op1e_cost, 0x2000, uint16_ARRAY_V),
	ARRAY_ENTRY(11, op1e_weight, 0x2000, uint16_ARRAY_V),
	INT_ENTRY(11, op1e_cell),
	INT_ENTRY(11, op1e_turn),
	INT_ENTRY(11, op1e_search),
	INT_ENTRY(11, op1e_x),
	INT_ENTRY(11, op1e_y),
	INT_ENTRY(11, op1e_min_radius),
	INT_ENTRY(11, op1e_max_radius),
	INT_ENTRY(11, op1e_max_search_radius),
	INT_ENTRY(11, op1e_max_path_radius),
	INT_ENTRY(11, op1e_lcv_radius),
	INT_ENTRY(11, op1e_lcv_steps),
	INT_ENTRY(11, op1e_lcv_turns),
	INT_ENTRY(11, Step)
};

#undef STRUCT
#define STRUCT	struct SDSP4

static FreezeData	SnapDSP4[] =
{
	INT_ENTRY(6, waiting4command),
	INT_ENTRY(6, half_command),
	INT_ENTRY(6, command),
	INT_ENTRY(6, in_count),
	INT_ENTRY(6, in_index),
	INT_ENTRY(6, out_count),
	INT_ENTRY(6, out_index),
	ARRAY_ENTRY(6, parameters, 512, uint8_ARRAY_V),
	ARRAY_ENTRY(6, output, 512, uint8_ARRAY_V),
	INT_ENTRY(6, byte),
	INT_ENTRY(6, address),
	INT_ENTRY(6, Logic),
	INT_ENTRY(6, lcv),
	INT_ENTRY(6, distance),
	INT_ENTRY(6, raster),
	INT_ENTRY(6, segments),
	INT_ENTRY(6, world_x),
	INT_ENTRY(6, world_y),
	INT_ENTRY(6, world_dx),
	INT_ENTRY(6, world_dy),
	INT_ENTRY(6, world_ddx),
	INT_ENTRY(6, world_ddy),
	INT_ENTRY(6, world_xenv),
	INT_ENTRY(6, world_yofs),
	INT_ENTRY(6, view_x1),
	INT_ENTRY(6, view_y1),
	INT_ENTRY(6, view_x2),
	INT_ENTRY(6, view_y2),
	INT_ENTRY(6, view_dx),
	INT_ENTRY(6, view_dy),
	INT_ENTRY(6, view_xofs1),
	INT_ENTRY(6, view_yofs1),
	INT_ENTRY(6, view_xofs2),
	INT_ENTRY(6, view_yofs2),
	INT_ENTRY(6, view_yofsenv),
	INT_ENTRY(6, view_turnoff_x),
	INT_ENTRY(6, view_turnoff_dx),
	INT_ENTRY(6, viewport_cx),
	INT_ENTRY(6, viewport_cy),
	INT_ENTRY(6, viewport_left),
	INT_ENTRY(6, viewport_right),
	INT_ENTRY(6, viewport_top),
	INT_ENTRY(6, viewport_bottom),
	INT_ENTRY(6, sprite_x),
	INT_ENTRY(6, sprite_y),
	INT_ENTRY(6, sprite_attr),
	INT_ENTRY(6, sprite_size),
	INT_ENTRY(6, sprite_clipy),
	INT_ENTRY(6, sprite_count),
#define O(N) \
	ARRAY_ENTRY(6, poly_clipLf[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_clipRt[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_ptr[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_raster[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_top[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_bottom[N], 2, uint16_ARRAY_V), \
	ARRAY_ENTRY(6, poly_cx[N], 2, uint16_ARRAY_V)
	O(0), O(1),
#undef O
	ARRAY_ENTRY(6, poly_start, 2, uint16_ARRAY_V),
	ARRAY_ENTRY(6, poly_plane, 2, uint16_ARRAY_V),
	ARRAY_ENTRY(6, OAM_attr, 16, uint16_ARRAY_V),
	INT_ENTRY(6, OAM_index),
	INT_ENTRY(6, OAM_bits),
	INT_ENTRY(6, OAM_RowMax),
	ARRAY_ENTRY(6, OAM_Row, 32, uint16_ARRAY_V)
};

#undef STRUCT
#define STRUCT	struct SST010

static FreezeData	SnapST010[] =
{
	ARRAY_ENTRY(6, input_params, 16, uint8_ARRAY_V),
	ARRAY_ENTRY(6, output_params, 16, uint8_ARRAY_V),
	INT_ENTRY(6, op_reg),
	INT_ENTRY(6, execute),
	INT_ENTRY(6, control_enable)
};

#undef STRUCT
#define STRUCT	struct SOBC1

static FreezeData	SnapOBC1[] =
{
	INT_ENTRY(6, address),
	INT_ENTRY(6, basePtr),
	INT_ENTRY(6, shift)
};

#undef STRUCT
#define STRUCT	struct SMSU1

static FreezeData	SnapMSU1[] =
{
	INT_ENTRY(7, MSU1_STATUS),
	INT_ENTRY(7, MSU1_DataSeekOffset),
	INT_ENTRY(7, MSU1_DataReadOffset),
	INT_ENTRY(7, MSU1_AudioPlayOffset),
	INT_ENTRY(7, MSU1_AudioLoopOffset),
	INT_ENTRY(7, MSU1_CurrentTrack),
	INT_ENTRY(7, MSU1_VolumeB),
	INT_ENTRY(7, MSU1_AudioResumeTrack),
	INT_ENTRY(7, MSU1_AudioResumeOffset),
	INT_ENTRY(7, MSU1_Control),
	INT_ENTRY(7, MSU1_AudioError),
	INT_ENTRY(7, MSU1_AudioPlay),
	INT_ENTRY(7, MSU1_AudioRepeat),
	INT_ENTRY(7, MSU1_AudioBusy),
	INT_ENTRY(7, MSU1_DataBusy),
	INT_ENTRY(8, MSU1_RsmpFrac),
	INT_ENTRY(10, MSU1_RsmpPrvL),
	INT_ENTRY(10, MSU1_RsmpPrvR),
	INT_ENTRY(10, MSU1_RsmpNx2L),
	INT_ENTRY(10, MSU1_RsmpNx2R),
	INT_ENTRY(8, MSU1_RsmpCurL),
	INT_ENTRY(8, MSU1_RsmpCurR),
	INT_ENTRY(8, MSU1_RsmpNxtL),
	INT_ENTRY(8, MSU1_RsmpNxtR),
	INT_ENTRY(8, MSU1_RsmpPrimed),
	INT_ENTRY(9, MSU1_EnhFrac),
	INT_ENTRY(9, MSU1_EnhCurL),
	INT_ENTRY(9, MSU1_EnhCurR),
	INT_ENTRY(9, MSU1_EnhNxtL),
	INT_ENTRY(9, MSU1_EnhNxtR),
	INT_ENTRY(9, MSU1_EnhFill)
};

#undef STRUCT
#define STRUCT	struct SSPC7110Snapshot

static FreezeData	SnapSPC7110Snap[] =
{
	INT_ENTRY(6, r4801),
	INT_ENTRY(6, r4802),
	INT_ENTRY(6, r4803),
	INT_ENTRY(6, r4804),
	INT_ENTRY(6, r4805),
	INT_ENTRY(6, r4806),
	INT_ENTRY(6, r4807),
	INT_ENTRY(6, r4808),
	INT_ENTRY(6, r4809),
	INT_ENTRY(6, r480a),
	INT_ENTRY(6, r480b),
	INT_ENTRY(6, r480c),
	INT_ENTRY(6, r4811),
	INT_ENTRY(6, r4812),
	INT_ENTRY(6, r4813),
	INT_ENTRY(6, r4814),
	INT_ENTRY(6, r4815),
	INT_ENTRY(6, r4816),
	INT_ENTRY(6, r4817),
	INT_ENTRY(6, r4818),
	INT_ENTRY(6, r481x),
	INT_ENTRY(6, r4814_latch),
	INT_ENTRY(6, r4815_latch),
	INT_ENTRY(6, r4820),
	INT_ENTRY(6, r4821),
	INT_ENTRY(6, r4822),
	INT_ENTRY(6, r4823),
	INT_ENTRY(6, r4824),
	INT_ENTRY(6, r4825),
	INT_ENTRY(6, r4826),
	INT_ENTRY(6, r4827),
	INT_ENTRY(6, r4828),
	INT_ENTRY(6, r4829),
	INT_ENTRY(6, r482a),
	INT_ENTRY(6, r482b),
	INT_ENTRY(6, r482c),
	INT_ENTRY(6, r482d),
	INT_ENTRY(6, r482e),
	INT_ENTRY(6, r482f),
	INT_ENTRY(6, r4830),
	INT_ENTRY(6, r4831),
	INT_ENTRY(6, r4832),
	INT_ENTRY(6, r4833),
	INT_ENTRY(6, r4834),
	INT_ENTRY(6, dx_offset),
	INT_ENTRY(6, ex_offset),
	INT_ENTRY(6, fx_offset),
	INT_ENTRY(6, r4840),
	INT_ENTRY(6, r4841),
	INT_ENTRY(6, r4842),
	INT_ENTRY(6, rtc_state),
	INT_ENTRY(6, rtc_mode),
	INT_ENTRY(6, rtc_index),
	INT_ENTRY(6, decomp_mode),
	INT_ENTRY(6, decomp_offset),
	ARRAY_ENTRY(6, decomp_buffer, SPC7110_DECOMP_BUFFER_SIZE, uint8_ARRAY_V),
	INT_ENTRY(6, decomp_buffer_rdoffset),
	INT_ENTRY(6, decomp_buffer_wroffset),
	INT_ENTRY(6, decomp_buffer_length),
#define O(N) \
	INT_ENTRY(6, context[N].index), \
	INT_ENTRY(6, context[N].invert)
	O(  0), O(  1), O(  2), O(  3), O(  4), O(  5), O(  6), O(  7),
	O(  8), O(  9), O( 10), O( 11), O( 12), O( 13), O( 14), O( 15),
	O( 16), O( 17), O( 18), O( 19), O( 20), O( 21), O( 22), O( 23),
	O( 24), O( 25), O( 26), O( 27), O( 28), O( 29), O( 30), O( 31),
#undef O
	INT_ENTRY(7, rtc_subframe)
};

#undef STRUCT
#define STRUCT	struct SSRTCSnapshot

static FreezeData	SnapSRTCSnap[] =
{
	INT_ENTRY(6, rtc_mode),
	INT_ENTRY(6, rtc_index),
	INT_ENTRY(7, rtc_subframe)
};

#undef STRUCT
#define STRUCT	struct SBSX

static FreezeData	SnapBSX[] =
{
	INT_ENTRY(6, dirty),
	INT_ENTRY(6, dirty2),
	INT_ENTRY(6, bootup),
	INT_ENTRY(6, flash_enable),
	INT_ENTRY(6, write_enable),
	INT_ENTRY(6, read_enable),
	INT_ENTRY(6, flash_command),
	INT_ENTRY(6, old_write),
	INT_ENTRY(6, new_write),
	INT_ENTRY(6, out_index),
	ARRAY_ENTRY(6, output, 32, uint8_ARRAY_V),
	ARRAY_ENTRY(6, PPU, 32, uint8_ARRAY_V),
	ARRAY_ENTRY(6, MMC, 16, uint8_ARRAY_V),
	ARRAY_ENTRY(6, prevMMC, 16, uint8_ARRAY_V),
	ARRAY_ENTRY(6, test2192, 32, uint8_ARRAY_V)
};

/* A state in the frontend's buffer.  It is written and read right there:
 * saving puts every field where it belongs, and loading borrows the blocks
 * until they have been copied into the machine, once. */
typedef struct
{
	uint8_t	*data;
	size_t	size;
	size_t	pos;
	uint8_t	full;	/* a block did not fit */
} snap_t;

typedef struct
{
	const uint8_t	*data;	/* NULL if the state does not have it */
	int	len;
} snap_block_t;

#define BLOCK_HEADER	11

/* Starts a block and returns where its contents go. */
static uint8_t *FreezeOpen (snap_t *s, const char *name, int size)
{
	char	header[20];
	uint8_t	*block;

	if (s->full || s->size - s->pos < (size_t) size + BLOCK_HEADER)
	{
		s->full = TRUE;
		return NULL;
	}

	/* check if it fits in 6 digits. (letting it go over and using strlen isn't safe)*/
	if (size <= 999999)
		sprintf(header, "%s:%06d:", name, size);
	else
	{
		/* to make it fit, pack it in the bytes instead of as digits*/
		sprintf(header, "%s:------:", name);
		header[6] = (unsigned char) ((unsigned) size >> 24);
		header[7] = (unsigned char) ((unsigned) size >> 16);
		header[8] = (unsigned char) ((unsigned) size >> 8);
		header[9] = (unsigned char) ((unsigned) size);
	}

	block = s->data + s->pos;
	memcpy(block, header, BLOCK_HEADER);
	s->pos += (size_t) size + BLOCK_HEADER;
	return block + BLOCK_HEADER;
}

static void FreezeBlock (snap_t *s, const char *name, const uint8_t *block, int size)
{
	uint8_t	*ptr = FreezeOpen(s, name, size);
	if (ptr)
		memcpy(ptr, block, size);
}

/* The object table is as many fields as all the rest, so it goes in and out as
 * one: 128 times these, in this order. */
#define OBJECT_SIZE	11

static void FreezeObjects (uint8_t *ptr, const struct SOBJ *obj, int count)
{
	for (; count; count--, obj++, ptr += OBJECT_SIZE)
	{
		ptr[0]  = (uint8_t) ((uint16_t) obj->HPos >> 8);
		ptr[1]  = (uint8_t) obj->HPos;
		ptr[2]  = (uint8_t) (obj->VPos >> 8);
		ptr[3]  = (uint8_t) obj->VPos;
		ptr[4]  = obj->HFlip;
		ptr[5]  = obj->VFlip;
		ptr[6]  = (uint8_t) (obj->Name >> 8);
		ptr[7]  = (uint8_t) obj->Name;
		ptr[8]  = obj->Priority;
		ptr[9]  = obj->Palette;
		ptr[10] = obj->Size;
	}
}

static void UnfreezeObjects (struct SOBJ *obj, const uint8_t *ptr, int count)
{
	for (; count; count--, obj++, ptr += OBJECT_SIZE)
	{
		obj->HPos     = (int16_t) (ptr[0] << 8 | ptr[1]);
		obj->VPos     = (uint16_t) (ptr[2] << 8 | ptr[3]);
		obj->HFlip    = ptr[4];
		obj->VFlip    = ptr[5];
		obj->Name     = (uint16_t) (ptr[6] << 8 | ptr[7]);
		obj->Priority = ptr[8];
		obj->Palette  = ptr[9];
		obj->Size     = ptr[10];
	}
}

static int FreezeSize (int size, int type)
{
	switch (type)
	{
		case OBJECTS_V:
			return (size * OBJECT_SIZE);

		case uint32_ARRAY_V:
		case uint32_INDIR_ARRAY_V:
			return (size * 4);

		case uint16_ARRAY_V:
		case uint16_INDIR_ARRAY_V:
			return (size * 2);

		default:
			return (size);
	}
}

static void FreezeStruct (snap_t *s, const char *name, void *base, FreezeData *fields, int num_fields)
{
	uint8_t	*addr, *ptr;
	uint16_t	word;
	uint32_t	dword;
	int64_t	qaword;
	int	len, i, j, relativeAddr;

	len  = 0;

	for (i = 0; i < num_fields; i++)
	{
		if (SNAPSHOT_VERSION < fields[i].debuted_in)
			continue;

		if (SNAPSHOT_VERSION < fields[i].deleted_in)
			len += FreezeSize(fields[i].size, fields[i].type);
	}

	ptr = FreezeOpen(s, name, len);
	if (!ptr)
		return;

	for (i = 0; i < num_fields; i++)
	{
		if (SNAPSHOT_VERSION >= fields[i].deleted_in || SNAPSHOT_VERSION < fields[i].debuted_in)
			continue;

		addr = (uint8_t *) base + fields[i].offset;

		/* determine real address of indirect-type fields*/
		/* (where the structure contains a pointer to an array rather than the array itself)*/
		if (fields[i].type == uint8_INDIR_ARRAY_V || fields[i].type == uint16_INDIR_ARRAY_V || fields[i].type == uint32_INDIR_ARRAY_V)
			addr = (uint8_t *) (*((intptr_t *) addr));

		/* convert pointer-type saves from absolute to relative pointers*/
		if (fields[i].type == POINTER_V)
		{
			uint8_t	*pointer    = (uint8_t *) *((intptr_t *) ((uint8_t *) base + fields[i].offset));
			uint8_t	*relativeTo = (uint8_t *) *((intptr_t *) ((uint8_t *) base + fields[i].offset2));
			relativeAddr = pointer - relativeTo;
			addr = (uint8_t *) &relativeAddr;
		}

		switch (fields[i].type)
		{
			case INT_V:
			case POINTER_V:
				switch (fields[i].size)
				{
					case 1:
						*ptr++ = *(addr);
						break;

					case 2:
						word = *((uint16_t *) (addr));
						*ptr++ = (uint8_t) (word >> 8);
						*ptr++ = (uint8_t) word;
						break;

					case 4:
						dword = *((uint32_t *) (addr));
						*ptr++ = (uint8_t) (dword >> 24);
						*ptr++ = (uint8_t) (dword >> 16);
						*ptr++ = (uint8_t) (dword >> 8);
						*ptr++ = (uint8_t) dword;
						break;

					case 8:
						qaword = *((int64_t *) (addr));
						*ptr++ = (uint8_t) (qaword >> 56);
						*ptr++ = (uint8_t) (qaword >> 48);
						*ptr++ = (uint8_t) (qaword >> 40);
						*ptr++ = (uint8_t) (qaword >> 32);
						*ptr++ = (uint8_t) (qaword >> 24);
						*ptr++ = (uint8_t) (qaword >> 16);
						*ptr++ = (uint8_t) (qaword >> 8);
						*ptr++ = (uint8_t) qaword;
						break;
				}

				break;

			case OBJECTS_V:
				FreezeObjects(ptr, (const struct SOBJ *) addr, fields[i].size);
				ptr += fields[i].size * OBJECT_SIZE;

				break;

			case uint8_ARRAY_V:
			case uint8_INDIR_ARRAY_V:
				memcpy(ptr, addr, fields[i].size);
				ptr += fields[i].size;

				break;

			case uint16_ARRAY_V:
			case uint16_INDIR_ARRAY_V:
				for (j = 0; j < fields[i].size; j++)
				{
					word = *((uint16_t *) (addr + j * 2));
					*ptr++ = (uint8_t) (word >> 8);
					*ptr++ = (uint8_t) word;
				}

				break;

			case uint32_ARRAY_V:
			case uint32_INDIR_ARRAY_V:
				for (j = 0; j < fields[i].size; j++)
				{
					dword = *((uint32_t *) (addr + j * 4));
					*ptr++ = (uint8_t) (dword >> 24);
					*ptr++ = (uint8_t) (dword >> 16);
					*ptr++ = (uint8_t) (dword >> 8);
					*ptr++ = (uint8_t) dword;
				}

				break;
		}
	}
}

/* What the next read of VRAM gives, in the place of registers that can only be
 * read.  $2139 says whether it is the first since the address was set.  With
 * CORRECT_VRAM_READS there is the word that was read ahead instead.  It is in
 * $21FE and $21FF, where there is no register, and bit 1 of $2139 says so.  Either
 * build loads the states of the other. */
#ifdef CORRECT_VRAM_READS
static uint16_t S9xVRAMWord (uint32_t addr)
{
	if (PPU.VMA.FullGraphicCount)
	{
		const uint32_t	rem = addr & PPU.VMA.Mask1;
		addr = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
	}
	return READ_WORD(Memory.VRAM + ((addr << 1) & 0xffff));
}
#endif

static void S9xFreezeVRAMRead (void)
{
#ifdef CORRECT_VRAM_READS
	Memory.FillRAM[0x21fe] = (uint8_t) IPPU.VRAMReadBuffer;
	Memory.FillRAM[0x21ff] = (uint8_t) (IPPU.VRAMReadBuffer >> 8);
	Memory.FillRAM[0x2139] = (uint8_t) (2 | (IPPU.VRAMReadBuffer == S9xVRAMWord(PPU.VMA.Address)));
#else
	Memory.FillRAM[0x2139] = IPPU.FirstVRAMRead;
#endif
}

static void S9xUnfreezeVRAMRead (void)
{
	const uint8_t	how = Memory.FillRAM[0x2139];

#ifdef CORRECT_VRAM_READS
	if (how & 2)
		IPPU.VRAMReadBuffer = (uint16_t) (Memory.FillRAM[0x21fe] | (Memory.FillRAM[0x21ff] << 8));
	else
		IPPU.VRAMReadBuffer = S9xVRAMWord(PPU.VMA.Address - ((how & 1) ? 0 : 1));
#else
	IPPU.FirstVRAMRead = how & 1;
#endif
}

uint8_t S9xFreezeGame (void)
{
	struct SControlSnapshot	ctl_snap;
	snap_t	s;
	uint8_t	*ptr;
	char	header[32];
	size_t	len;

	/* The renderer writes state a snapshot saves, so it must have
	   finished before one is taken or loaded.  That goes for the lines it
	   has not been given too: with the thread it may have been. */
	FLUSH_REDRAW();
	S9xRenderDrain();

	S9xPackStatus();

	/* The next frame sets it, whatever is left of it after the lines the
	   thread may have been given ahead. */
	PPU.RecomputeClipWindows = TRUE;

	s.data = s9x_stream_buffer;
	s.size = (size_t) s9x_stream_buffer_size;
	s.pos  = 0;
	s.full = FALSE;

	len = sprintf(header, "%s:%04d\n", SNAPSHOT_MAGIC, SNAPSHOT_VERSION_USED);
	if (s.size < len)
		return (FALSE);
	memcpy(s.data, header, len);
	s.pos = len;

	FreezeBlock(&s, "NAM", (const uint8_t *) "", 1);

	FreezeStruct(&s, "CPU", &CPU, SnapCPU, COUNT(SnapCPU));

	FreezeStruct(&s, "REG", &Registers, SnapRegisters, COUNT(SnapRegisters));

	FreezeStruct(&s, "PPU", &PPU, SnapPPU, COUNT(SnapPPU));

	FreezeStruct(&s, "DMA", DMA, SnapDMA, COUNT(SnapDMA));

	FreezeBlock(&s, "VRA", Memory.VRAM, 0x10000);

	FreezeBlock(&s, "RAM", Memory.RAM, 0x20000);

	FreezeBlock(&s, "SRA", Memory.SRAM, Memory.SRAMReach);

	/* Whether the next read of VRAM is the first since its address was set,
	   in the place of a register that can only be read. */
	S9xFreezeVRAMRead();
	/* Likewise what the last access left on the bus, and the two sprite
	   limits a line of this frame has been over. */
	Memory.FillRAM[0x2137] = OpenBus;
	Memory.FillRAM[0x213e] = PPU.RangeTimeOver;
	S9xFrameStateSave();
	if (Settings.SuperFX)
		S9xSuperFXCelDelaySave(&Memory.FillRAM[0x213a]);
	FreezeBlock(&s, "FIL", Memory.FillRAM, 0x8000);

	ptr = FreezeOpen(&s, "SND", SPC_SAVE_STATE_BLOCK_SIZE);
	if (ptr)
		S9xAPUSaveState(ptr);

	S9xControlPreSaveState(&ctl_snap);
	FreezeStruct(&s, "CTL", &ctl_snap, SnapControls, COUNT(SnapControls));

	FreezeStruct(&s, "TIM", &Timings, SnapTimings, COUNT(SnapTimings));

	if (Settings.SuperFX)
	{
		GSU.avRegAddr = (uint8_t *) &GSU.avReg;
		FreezeStruct(&s, "SFX", &GSU, SnapFX, COUNT(SnapFX));
	}

	if (Settings.SA1)
	{
		S9xSA1PackStatus();
		FreezeStruct(&s, "SA1", &SA1, SnapSA1, COUNT(SnapSA1));
		FreezeStruct(&s, "SAR", &SA1Registers, SnapSA1Registers, COUNT(SnapSA1Registers));
	}

	if (Settings.DSP == 1)
		FreezeStruct(&s, "DP1", &DSP1, SnapDSP1, COUNT(SnapDSP1));

	if (Settings.DSP == 2)
		FreezeStruct(&s, "DP2", &DSP2, SnapDSP2, COUNT(SnapDSP2));

	if (Settings.DSP == 3)
	{
		S9xDSP3PreSaveState();
		FreezeStruct(&s, "DP3", &DSP3, SnapDSP3, COUNT(SnapDSP3));
	}

	if (Settings.DSP == 4)
		FreezeStruct(&s, "DP4", &DSP4, SnapDSP4, COUNT(SnapDSP4));

	if (Settings.C4)
		FreezeBlock(&s, "CX4", Memory.C4RAM, 8192);

	if (Settings.SETA == ST_010)
		FreezeStruct(&s, "ST0", &ST010, SnapST010, COUNT(SnapST010));

	if (Settings.OBC1)
	{
		FreezeStruct(&s, "OBC", &OBC1, SnapOBC1, COUNT(SnapOBC1));
		FreezeBlock(&s, "OBM", Memory.OBC1RAM, 8192);
	}

	if (Settings.MSU1)
	{
		S9xMSU1PreSaveState();
		FreezeStruct(&s, "MS1", &MSU1, SnapMSU1, COUNT(SnapMSU1));
	}

	if (Settings.SPC7110)
	{
		S9xSPC7110PreSaveState();
		FreezeStruct(&s, "S71", &s7snap, SnapSPC7110Snap, COUNT(SnapSPC7110Snap));
	}

	if (Settings.SRTC)
	{
		S9xSRTCPreSaveState();
		FreezeStruct(&s, "SRT", &srtcsnap, SnapSRTCSnap, COUNT(SnapSRTCSnap));
	}

	if (Settings.SRTC || Settings.SPC7110RTC)
		FreezeBlock(&s, "CLK", RTCData.reg, 20);

	if (Settings.BS)
		FreezeStruct(&s, "BSX", &BSX, SnapBSX, COUNT(SnapBSX));

	return (!s.full);
}

/* Finds the next block if it has this name, and moves on past it. */
static int UnfreezeFind (snap_t *s, const char *name, snap_block_t *block)
{
	char	header[BLOCK_HEADER + 1];
	int	len;

	block->data = NULL;
	block->len  = 0;

	if (s->size - s->pos < BLOCK_HEADER)
		return (WRONG_FORMAT);

	memcpy(header, s->data + s->pos, BLOCK_HEADER);
	header[BLOCK_HEADER] = 0;

	if (strncmp(header, name, 3) != 0 || header[3] != ':')
		return (WRONG_FORMAT);

	if (header[4] == '-')
		len = (int) ((uint32_t) (uint8_t) header[6] << 24 |
			(uint32_t) (uint8_t) header[7] << 16 |
			(uint32_t) (uint8_t) header[8] << 8 |
			(uint32_t) (uint8_t) header[9]);
	else
		len = atoi(header + 4);

	if (len <= 0 || s->size - s->pos - BLOCK_HEADER < (size_t) len)
		return (WRONG_FORMAT);

	block->data = s->data + s->pos + BLOCK_HEADER;
	block->len  = len;
	s->pos     += (size_t) len + BLOCK_HEADER;
	return (SUCCESS);
}

/* A block of another size is cut off, or leaves the rest zero. */
static void UnfreezeBlock (uint8_t *dst, int size, const snap_block_t *block)
{
	int	len = block->len < size ? block->len : size;

	if (!block->data)
		return;

	memcpy(dst, block->data, len);
	if (len < size)
		memset(dst + len, 0, size - len);
}

static void UnfreezeStruct (void *sbase, FreezeData *fields, int num_fields, const snap_block_t *block, int version)
{
	const uint8_t	*ptr = block->data;
	const uint8_t	*end = ptr + block->len;
	uint16_t	word;
	uint32_t	dword;
	uint64_t	qword;
	uint8_t	*addr, *relativeTo;
	void	*base;
	int	relativeAddr;
	int	i, j, size;

	if (!ptr)
		return;

	for (i = 0; i < num_fields; i++)
	{
		if (version < fields[i].debuted_in || version >= fields[i].deleted_in)
			continue;

		base = (SNAPSHOT_VERSION >= fields[i].deleted_in) ? ((void *) &Obsolete) : sbase;
		addr = (uint8_t *) base + fields[i].offset;

		if (fields[i].type == uint8_INDIR_ARRAY_V || fields[i].type == uint16_INDIR_ARRAY_V || fields[i].type == uint32_INDIR_ARRAY_V)
			addr = (uint8_t *) (*((intptr_t *) addr));

		/* A block that stops short leaves the rest zero. */
		size = FreezeSize(fields[i].size, fields[i].type);
		if (end - ptr < size)
		{
			ptr = end;
			if (fields[i].offset >= 0)
				memset(addr, 0, (fields[i].type == OBJECTS_V) ? fields[i].size * sizeof(struct SOBJ) : (size_t) size);
		}
		else

		switch (fields[i].type)
		{
			case INT_V:
			case POINTER_V:
				switch (fields[i].size)
				{
					case 1:
						if (fields[i].offset < 0)
						{
							ptr++; 
							break;
						}

						*(addr) = *ptr++;
						break;

					case 2:
						if (fields[i].offset < 0)
						{
							ptr += 2;
							break;
						}

						word  = *ptr++ << 8;
						word |= *ptr++;
						*((uint16_t *) (addr)) = word;
						break;

					case 4:
						if (fields[i].offset < 0)
						{
							ptr += 4;
							break;
						}

						dword  = (uint32_t) *ptr++ << 24;
						dword |= *ptr++ << 16;
						dword |= *ptr++ << 8;
						dword |= *ptr++;
						*((uint32_t *) (addr)) = dword;
						break;

					case 8:
						if (fields[i].offset < 0)
						{
							ptr += 8;
							break;
						}

						for (qword = 0, j = 0; j < 8; j++)
							qword = qword << 8 | *ptr++;
						*((uint64_t *) (addr)) = qword;
						break;

					default:
						break;
				}

				break;

			case OBJECTS_V:
				UnfreezeObjects((struct SOBJ *) addr, ptr, fields[i].size);
				ptr += fields[i].size * OBJECT_SIZE;

				break;

			case uint8_ARRAY_V:
			case uint8_INDIR_ARRAY_V:
				if (fields[i].offset >= 0)
					memcpy(addr, ptr, fields[i].size);
				ptr += fields[i].size;

				break;

			case uint16_ARRAY_V:
			case uint16_INDIR_ARRAY_V:
				if (fields[i].offset < 0)
				{
					ptr += fields[i].size * 2;
					break;
				}

				for (j = 0; j < fields[i].size; j++)
				{
					word  = *ptr++ << 8;
					word |= *ptr++;
					*((uint16_t *) (addr + j * 2)) = word;
				}

				break;

			case uint32_ARRAY_V:
			case uint32_INDIR_ARRAY_V:
				if (fields[i].offset < 0)
				{
					ptr += fields[i].size * 4;
					break;
				}

				for (j = 0; j < fields[i].size; j++)
				{
					dword  = (uint32_t) *ptr++ << 24;
					dword |= *ptr++ << 16;
					dword |= *ptr++ << 8;
					dword |= *ptr++;
					*((uint32_t *) (addr + j * 4)) = dword;
				}

				break;
		}

		if (fields[i].type == POINTER_V)
		{
			relativeAddr = (int) *((intptr_t *) ((uint8_t *) base + fields[i].offset));
			relativeTo = (uint8_t *) *((intptr_t *) ((uint8_t *) base + fields[i].offset2));
			*((intptr_t *) (addr)) = (intptr_t) (relativeTo + relativeAddr);
		}
	}
}

/* The blocks of a state, in their order in it. */
enum
{
	B_NAM, B_CPU, B_REG, B_PPU, B_DMA, B_VRA, B_RAM, B_SRA, B_FIL, B_SND,
	B_CTL, B_TIM, B_SFX, B_SA1, B_SAR, B_DP1, B_DP2, B_DP3, B_DP4, B_CX4, B_ST0,
	B_OBC, B_OBM, B_MS1, B_S71, B_SRT, B_CLK, B_BSX,
	B_COUNT
};

/* Finds every block of a state, and whether those this cartridge needs are
 * there.  The machine is not touched: a state that is cut short or damaged
 * is refused with the game still as it was. */
static int UnfreezeScan (snap_t *s, snap_block_t *b, int *version)
{
	static const char	names[B_COUNT][4] =
	{
		"NAM", "CPU", "REG", "PPU", "DMA", "VRA", "RAM", "SRA", "FIL", "SND",
		"CTL", "TIM", "SFX", "SA1", "SAR", "DP1", "DP2", "DP3", "DP4", "CX4", "ST0",
		"OBC", "OBM", "MS1", "S71", "SRT", "CLK", "BSX"
	};
	const size_t	magic_len = sizeof(SNAPSHOT_MAGIC) - 1;
	const size_t	len       = magic_len + 1 + 4 + 1;
	uint8_t	need[B_COUNT];
	char	digits[5];
	int	i;

	if (s->size < len || memcmp(s->data, SNAPSHOT_MAGIC, magic_len) != 0)
		return (WRONG_FORMAT);

	memcpy(digits, s->data + magic_len + 1, 4);
	digits[4] = 0;
	*version  = atoi(digits);
	if (*version > SNAPSHOT_VERSION)
		return (WRONG_VERSION);
	s->pos = len;

	for (i = 0; i < B_COUNT; i++)
		need[i] = (i <= B_TIM);
	need[B_SFX] = Settings.SuperFX;
	need[B_SA1] = Settings.SA1;
	need[B_SAR] = Settings.SA1;
	need[B_DP1] = (Settings.DSP == 1);
	need[B_DP2] = (Settings.DSP == 2);
	need[B_DP3] = (Settings.DSP == 3 && *version >= 11);
	need[B_DP4] = (Settings.DSP == 4);
	need[B_CX4] = Settings.C4;
	need[B_ST0] = (Settings.SETA == ST_010);
	need[B_OBC] = Settings.OBC1;
	need[B_OBM] = Settings.OBC1;
	need[B_MS1] = Settings.MSU1;
	need[B_S71] = Settings.SPC7110;
	need[B_SRT] = Settings.SRTC;
	need[B_CLK] = (Settings.SRTC || Settings.SPC7110RTC);
	need[B_BSX] = Settings.BS;

	for (i = 0; i < B_COUNT; i++)
		if (UnfreezeFind(s, names[i], &b[i]) != SUCCESS && need[i])
			return (WRONG_FORMAT);

	return (SUCCESS);
}

#define UNFREEZE(id, base, fields)	UnfreezeStruct(base, fields, COUNT(fields), &b[id], version)

uint8_t S9xUnfreezeGame (void)
{
	struct SControlSnapshot	ctl_snap;
	snap_block_t	b[B_COUNT];
	snap_t	s;
	struct STimings	own_timings;
	uint32_t	old_flags, sa1_old_flags;
	int	version, i;

	S9xRenderDrain();

	s.data = s9x_stream_buffer;
	s.size = (size_t) s9x_stream_buffer_size;
	s.pos  = 0;
	s.full = FALSE;

	if (UnfreezeScan(&s, b, &version) != SUCCESS)
		return (FALSE);

	old_flags     = CPU.Flags;
	sa1_old_flags = SA1.Flags;
	own_timings   = Timings;

	if (Settings.FastSavestates)
		S9xResetPPUFast();
	else
		S9xReset();

	UNFREEZE(B_CPU, &CPU, SnapCPU);
	UNFREEZE(B_REG, &Registers, SnapRegisters);
	UNFREEZE(B_PPU, &PPU, SnapPPU);

	/* The state before or after this frame has almost the same VRAM; the
	   tiles that did not change need not be decoded again. */
	if (Settings.FastSavestates && b[B_VRA].len == 0x10000)
		S9xUpdateVRAM(b[B_VRA].data);
	else
	{
		UnfreezeBlock(Memory.VRAM, 0x10000, &b[B_VRA]);
		S9xForgetTiles();
	}
	UnfreezeBlock(Memory.RAM, 0x20000, &b[B_RAM]);
	/* Older states have all of the allocation here. */
	UnfreezeBlock(Memory.SRAM, Memory.SRAMReach, &b[B_SRA]);
	UnfreezeBlock(Memory.FillRAM, 0x8000, &b[B_FIL]);

	S9xAPULoadState(b[B_SND].data);

	UNFREEZE(B_CTL, &ctl_snap, SnapControls);
	UNFREEZE(B_TIM, &Timings, SnapTimings);

	if (b[B_SFX].data)
		GSU.avRegAddr = (uint8_t *) &GSU.avReg;
	if (Settings.SuperFX && b[B_SFX].data)
	{
		struct FxRegs_s	own = GSU;

		UNFREEZE(B_SFX, &GSU, SnapFX);
		S9xSuperFXPostLoadState(&own);
	}
	UNFREEZE(B_SA1, &SA1, SnapSA1);
	UNFREEZE(B_SAR, &SA1Registers, SnapSA1Registers);
	UNFREEZE(B_DP1, &DSP1, SnapDSP1);
	UNFREEZE(B_DP2, &DSP2, SnapDSP2);
	UNFREEZE(B_DP3, &DSP3, SnapDSP3);
	UNFREEZE(B_DP4, &DSP4, SnapDSP4);
	S9xDSPPostLoadState();
	if (b[B_DP3].data)
		S9xDSP3PostLoadState();
	if (Settings.C4)
		UnfreezeBlock(Memory.C4RAM, 8192, &b[B_CX4]);
	UNFREEZE(B_ST0, &ST010, SnapST010);
	UNFREEZE(B_OBC, &OBC1, SnapOBC1);
	S9xOBC1PostLoadState();
	if (Settings.OBC1)
		UnfreezeBlock(Memory.OBC1RAM, 8192, &b[B_OBM]);

	UNFREEZE(B_MS1, &MSU1, SnapMSU1);
	if (Settings.MSU1)
		S9xMSU1PostLoadState();

	UNFREEZE(B_S71, &s7snap, SnapSPC7110Snap);
	UNFREEZE(B_SRT, &srtcsnap, SnapSRTCSnap);
	UnfreezeBlock(RTCData.reg, 20, &b[B_CLK]);
	UNFREEZE(B_BSX, &BSX, SnapBSX);

	CPU.Flags |= old_flags & (DEBUG_MODE_FLAG | TRACE_FLAG | SINGLE_STEP_FLAG);
	ICPU.ShiftedPB = Registers.PB << 16;
	ICPU.ShiftedDB = Registers.DB << 16;
	S9xPPUPostLoadState();
	S9xTimingPostLoadState(&own_timings);
	S9xUpdateMemorySpeeds();
	S9xIdleLoopReset();
	S9xSetPCBase(Registers.PBPC);
	S9xUnpackStatus();
	S9xFixCycles();

	/* After S9xReset, which clears it */
	UNFREEZE(B_DMA, DMA, SnapDMA);
	for (i = 0; i < 8; i++)
	{
		DMA[i].TransferMode &= 7;
		/* Of the tables as they were being read before; worked out again
		   from the addresses by the next line that needs it. */
		HDMAMemPointers[i] = NULL;
	}

	CPU.InDMA = CPU.InHDMA = FALSE;
	CPU.InDMAorHDMA = CPU.InWRAMDMAorHDMA = FALSE;
	CPU.HDMARanInDMA = 0;

	S9xFixColourBrightness();
	IPPU.RenderThisFrame = TRUE;
	IPPU.OBJChanged = TRUE;
	S9xUnfreezeVRAMRead();
	if (Memory.FillRAM[0x213d]) /* else it is from before these were there */
	{
		OpenBus           = Memory.FillRAM[0x2137];
		PPU.RangeTimeOver = Memory.FillRAM[0x213e] & 0xc0;
	}
	IPPU.Interlace     = Memory.FillRAM[0x2133] & 1;
	IPPU.InterlaceOBJ  = Memory.FillRAM[0x2133] & 2;
	IPPU.PseudoHires   = Memory.FillRAM[0x2133] & 8;
	if (Settings.SuperFX)
		S9xSuperFXCelDelayLoad(&Memory.FillRAM[0x213a]);

	S9xControlPostLoadState(&ctl_snap);

	if (b[B_SA1].data && b[B_SAR].data)
	{
		SA1.Flags |= sa1_old_flags & TRACE_FLAG;
		S9xSA1PostLoadState();
	}

	if (Settings.SDD1)
		S9xSDD1PostLoadState();

	if (b[B_S71].data)
		S9xSPC7110PostLoadState();

	if (b[B_SRT].data)
		S9xSRTCPostLoadState();

	if (b[B_BSX].data)
		S9xBSXPostLoadState();

	S9xResumeScreenRefresh();

	return (TRUE);
}

static int32_t BlockSize (const char *name, int data_size)
{
	(void)name;
	return 11 + data_size;
}

static int32_t StructSize (const char *name, FreezeData *fields, int num_fields)
{
	int	len, i;

	len  = 0;

	for (i = 0; i < num_fields; i++)
	{
		if (SNAPSHOT_VERSION < fields[i].debuted_in)
			continue;

		if (SNAPSHOT_VERSION < fields[i].deleted_in)
			len += FreezeSize(fields[i].size, fields[i].type);
	}

	return BlockSize(name, len);
}

int32_t SnapshotSize(void)
{
	char	buffer[1024];
	int32_t len = 0;

	snprintf(buffer, sizeof(buffer), "%s:%04d\n", SNAPSHOT_MAGIC, SNAPSHOT_VERSION_USED);
	len += strlen(buffer);

	strcpy(buffer, "NAM:000001:");
	len += strlen(buffer) + 1;

	len += StructSize("CPU", SnapCPU, COUNT(SnapCPU));

	len += StructSize("REG", SnapRegisters, COUNT(SnapRegisters));

	len += StructSize("PPU", SnapPPU, COUNT(SnapPPU));

	len += StructSize("DMA", SnapDMA, COUNT(SnapDMA));

	len += BlockSize ("VRA", 0x10000);

	len += BlockSize ("RAM", 0x20000);

	len += BlockSize ("SRA", Memory.SRAMReach);

	len += BlockSize ("FIL", 0x8000);

	len += BlockSize ("SND", SPC_SAVE_STATE_BLOCK_SIZE);

	len += StructSize("CTL", SnapControls, COUNT(SnapControls));

	len += StructSize("TIM", SnapTimings, COUNT(SnapTimings));

	if (Settings.SuperFX)
		len += StructSize("SFX", SnapFX, COUNT(SnapFX));

	if (Settings.SA1)
	{
		len += StructSize("SA1", SnapSA1, COUNT(SnapSA1));
		len += StructSize("SAR", SnapSA1Registers, COUNT(SnapSA1Registers));
	}

	if (Settings.DSP == 1)
		len += StructSize("DP1", SnapDSP1, COUNT(SnapDSP1));

	if (Settings.DSP == 2)
		len += StructSize("DP2", SnapDSP2, COUNT(SnapDSP2));

	if (Settings.DSP == 3)
		len += StructSize("DP3", SnapDSP3, COUNT(SnapDSP3));

	if (Settings.DSP == 4)
		len += StructSize("DP4", SnapDSP4, COUNT(SnapDSP4));

	if (Settings.C4)
		len += BlockSize ("CX4", 8192);

	if (Settings.SETA == ST_010)
		len += StructSize("ST0", SnapST010, COUNT(SnapST010));

	if (Settings.OBC1)
	{
		len += StructSize("OBC", SnapOBC1, COUNT(SnapOBC1));
		len += BlockSize ("OBM", 8192);
	}

	if (Settings.MSU1)
		len += StructSize("MS1", SnapMSU1, COUNT(SnapMSU1));

	if (Settings.SPC7110)
		len += StructSize("S71", SnapSPC7110Snap, COUNT(SnapSPC7110Snap));

	if (Settings.SRTC)
		len += StructSize("SRT", SnapSRTCSnap, COUNT(SnapSRTCSnap));

	if (Settings.SRTC || Settings.SPC7110RTC)
		len += BlockSize ("CLK", 20);

	if (Settings.BS)
		len += StructSize("BSX", SnapBSX, COUNT(SnapBSX));

	return len;
}
