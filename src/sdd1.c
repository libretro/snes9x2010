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

/* S-DD1 decompressor
 *
 * Based on code and documentation by Andreas Naive, who deserves a great deal
 * of thanks and credit for figuring this out.
 *
 * Andreas says:
 * The author is greatly indebted with The Dumper, without whose help and
 * patience providing him with real S-DD1 data the research had never been
 * possible. He also wish to note that in the very beggining of his research,
 * Neviksti had done some steps in the right direction. By last, the author is
 * indirectly indebted to all the people that worked and contributed in the
 * S-DD1 issue in the past.
 */

#include <string.h>

#include <retro_inline.h>

#include "snes9x.h"
#include "memmap.h"
#include "port.h"
#include "sdd1.h"
#include "display.h"
#include "sdd1emu.h"


/* Same power-of-two decomposition memmap.c's map_mirror uses (from
 * bsnes): out-of-range positions fold back into the ROM image the way
 * the cartridge address decoding mirrors them, including for
 * non-power-of-two ROM sizes such as Star Ocean's 48 Mbit. */
static uint32_t sdd1_mirror (uint32_t size, uint32_t pos)
{
	uint32_t mask;

	if (size == 0)
		return (0);
	if (pos < size)
		return (pos);

	mask = UINT32_C(1) << 31;
	while (!(pos & mask))
		mask >>= 1;

	if (size <= (pos & mask))
		return (sdd1_mirror(size, pos - mask));
	return (mask + sdd1_mirror(size - mask, pos - mask));
}

void S9xSetSDD1MemoryMap (uint32_t bank, uint32_t value)
{
	int i, c;
	bank = 0xc00 + bank * 0x100;
	/* The MMC bank registers hold four bank-select bits (16 pages of
	 * 1 MB), not three: both ares and the MiSTer core decode
	 * bits 0-3. Mask here as well so stale high bits from FillRAM
	 * can never index past the intended page. */
	value = (value & 0x0f) * 1024 * 1024;

	for ( c = 0; c < 0x100; c += 16)
	{
		uint8_t	*block = &Memory.ROM[sdd1_mirror(Memory.CalculatedSize, value + (c << 12))];
		for ( i = c; i < c + 16; i++)
			Memory.Map[i + bank] = block;
	}
}

void S9xResetSDD1 (void)
{
	int i;
	memset(&Memory.FillRAM[0x4800], 0, 4);
	for ( i = 0; i < 4; i++)
	{
		Memory.FillRAM[0x4804 + i] = i;
		S9xSetSDD1MemoryMap(i, i);
	}
}

void S9xSDD1PostLoadState (void)
{
	int i;
	for ( i = 0; i < 4; i++)
		S9xSetSDD1MemoryMap(i, Memory.FillRAM[0x4804 + i]);
}

static const struct
{
	uint8_t code_size;
	uint8_t MPS_next;
	uint8_t LPS_next;
} sdd1_evolution_table[] = {
    /*  0 */ { 0,25,25},
    /*  1 */ { 0, 2, 1},
    /*  2 */ { 0, 3, 1},
    /*  3 */ { 0, 4, 2},
    /*  4 */ { 0, 5, 3},
    /*  5 */ { 1, 6, 4},
    /*  6 */ { 1, 7, 5},
    /*  7 */ { 1, 8, 6},
    /*  8 */ { 1, 9, 7},
    /*  9 */ { 2,10, 8},
    /* 10 */ { 2,11, 9},
    /* 11 */ { 2,12,10},
    /* 12 */ { 2,13,11},
    /* 13 */ { 3,14,12},
    /* 14 */ { 3,15,13},
    /* 15 */ { 3,16,14},
    /* 16 */ { 3,17,15},
    /* 17 */ { 4,18,16},
    /* 18 */ { 4,19,17},
    /* 19 */ { 5,20,18},
    /* 20 */ { 5,21,19},
    /* 21 */ { 6,22,20},
    /* 22 */ { 6,23,21},
    /* 23 */ { 7,24,22},
    /* 24 */ { 7,24,23},
    /* 25 */ { 0,26, 1},
    /* 26 */ { 1,27, 2},
    /* 27 */ { 2,28, 4},
    /* 28 */ { 3,29, 8},
    /* 29 */ { 4,30,12},
    /* 30 */ { 5,31,16},
    /* 31 */ { 6,32,18},
    /* 32 */ { 7,24,22}
};

static const uint8_t run_table[128] = {
    128,  64,  96,  32, 112,  48,  80,  16, 120,  56,  88,  24, 104,  40,  72,
      8, 124,  60,  92,  28, 108,  44,  76,  12, 116,  52,  84,  20, 100,  36,
     68,   4, 126,  62,  94,  30, 110,  46,  78,  14, 118,  54,  86,  22, 102,
     38,  70,   6, 122,  58,  90,  26, 106,  42,  74,  10, 114,  50,  82,  18,
     98,  34,  66,   2, 127,  63,  95,  31, 111,  47,  79,  15, 119,  55,  87,
     23, 103,  39,  71,   7, 123,  59,  91,  27, 107,  43,  75,  11, 115,  51,
     83,  19,  99,  35,  67,   3, 125,  61,  93,  29, 109,  45,  77,  13, 117,
     53,  85,  21, 101,  37,  69,   5, 121,  57,  89,  25, 105,  41,  73,   9,
    113,  49,  81,  17,  97,  33,  65,   1
};

/* The states with the more likely bit in them, twice the state plus that bit: what
 * a bit of the output needs from the table above.  Filled in once. */
static struct
{
	uint8_t	code_size;
	uint8_t	next [2];	/* after a run without the other bit, and after the other */
} sdd1_states [2 * 33];

static void sdd1_init (void)
{
	int	i;

	for (i = 0; i < 2 * 33; i++)
	{
		const int	state = i >> 1, likely = i & 1;

		sdd1_states[i].code_size = sdd1_evolution_table[state].code_size;
		sdd1_states[i].next[0]   = (uint8_t) (2 * sdd1_evolution_table[state].MPS_next + likely);
		/* the first two change which bit is the likely one */
		sdd1_states[i].next[1]   = (uint8_t) (2 * sdd1_evolution_table[state].LPS_next + (state < 2 ? !likely : likely));
	}
}

typedef struct
{
	const uint8_t	*in;
	uint32_t	at;		/* in bits */
	/* What is left of the run of each code size, twice the number of bits.  The
	 * last one is the unlikely bit, unless there is 1 more: then it is a run of
	 * all that the code can have, and is only the end of it. */
	uint32_t	run [8];
	uint8_t	context [32];		/* in sdd1_states */
} sdd1_decoder_t;

/* The next run of a code size.  The first bit of its code says whether it is a
 * run of all that there can be, and the others are only there if it is not.  That
 * is as good as random, so there is no branch on it. */
static INLINE uint32_t sdd1_codeword (sdd1_decoder_t *d, uint32_t bits, uint32_t left)
{
	const uint8_t	*in = d->in + (d->at >> 3);
	const uint32_t	word  = (((uint32_t) in[0] << 8) | in[1]) << (d->at & 7);
	const uint32_t	part  = 0 - ((word >> 15) & 1);
	const uint32_t	whole = (2u << bits) + 1;

	const uint32_t	need  = 0 - (uint32_t) (left == 0);

	d->at += (1 + (bits & part)) & need;
	return left | ((whole ^ ((whole ^ (2u * run_table[((word >> 8) & 0x7f) | (0x7fu >> bits)])) & part)) & need);
}

/* A bit where a run begins or ends, or both.  Again without a branch on which. */
static S9X_ALWAYS_INLINE uint32_t sdd1_run_edge (sdd1_decoder_t *d, uint8_t *context, uint32_t *left)
{
	const uint32_t	state = *context;
	const uint32_t	run   = sdd1_codeword(d, sdd1_states[state].code_size, *left);
	const uint32_t	other = !(run & 1);
	const uint32_t	more  = 0 - (uint32_t) (run >= 4);

	*left    = (run - 2) & more;
	*context = (uint8_t) ((state & more) | (sdd1_states[state].next[other] & ~more));
	return (state ^ (other & ~more)) & 1;
}

/* Takes a bit into the history of a plane.  The context is some of the bits before
 * it there, and whether the plane is odd. */
#define SDD1_BIT(HISTORY, ODD) \
{ \
	const uint32_t	context = ((ODD) << 4) | (((HISTORY) & high) >> 5) | ((HISTORY) & low); \
	const uint32_t	state   = d.context[context]; \
	uint32_t	*const run = &d.run[sdd1_states[state].code_size]; \
	uint32_t	bit = state & 1; \
	if (*run >= 4) \
		*run -= 2; \
	else \
		bit = sdd1_run_edge(&d, &d.context[context], run); \
	(HISTORY) = ((HISTORY) << 1) | bit; \
}

void SDD1_decompress(uint8_t *out, uint8_t *in, int len)
{
	/* by bits 4 and 5 of the first byte */
	static const uint16_t	high_bits [4] = { 0x01c0, 0x0180, 0x00c0, 0x0180 };
	static const uint8_t	low_bits [4]  = { 0x01, 0x01, 0x01, 0x03 };
	const uint32_t	high = high_bits[(in[0] >> 4) & 3], low = low_bits[(in[0] >> 4) & 3];
	const int	type = in[0] >> 6;
	uint32_t	history [8];
	sdd1_decoder_t	d;
	int	i;

	if (len == 0)
		len = 0x10000;
	if (!sdd1_states[0].next[0])
		sdd1_init();
	memset(&d, 0, sizeof(d));
	memset(history, 0, sizeof(history));
	d.in = in;
	d.at = 4;

	if (type == 3)
	{
		/* a pixel at a time, one bit of each plane */
		for (; len; len--)
		{
			uint32_t	byte = 0;

			for (i = 0; i < 8; i++)
			{
				SDD1_BIT(history[i], i & 1)
				byte |= (history[i] & 1) << i;
			}
			*out++ = (uint8_t) byte;
		}
	}
	else
	{
		/* two planes together, a byte of each.  After eight of them the next
		   two, of eight planes, four or just these. */
		const int	last = (type == 0) ? 0 : (type == 1) ? 6 : 2;
		int	plane = 0;

		for (;;)
		{
			uint32_t	even = history[plane], odd = history[plane + 1];

			for (i = 0; i < 8; i++)
			{
				int	n;

				for (n = 0; n < 8; n++)
				{
					SDD1_BIT(even, 0)
					SDD1_BIT(odd, 1)
				}
				/* the first bit is the highest */
				*out++ = (uint8_t) even;
				if (!--len)
					return;
				*out++ = (uint8_t) odd;
				if (!--len)
					return;
			}
			history[plane]     = even;
			history[plane + 1] = odd;
			plane = (plane + 2) & last;
		}
	}
}
#undef SDD1_BIT
