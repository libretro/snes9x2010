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

  (c) Copyright 2020         Mahyar Koshkouei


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
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <stdlib.h>
#include <limits.h>

#include <retro_inline.h>

#include "boolean.h"

#include "apu.h"

#include "snes9x.h"
#include "snapshot.h"
#include "display.h"

#if defined(__SSE2__)
#include <emmintrin.h>
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#endif

/* The Wii version sometimes has issues with memcpy fnt when optimized, 
   so we remove optimzations from save/load state fnts using this macro */
#ifdef GEKKO
#define NO_OPTIMIZE __attribute__((optimize("O0")))
#else
#define NO_OPTIMIZE
#endif

/* Endianness is a compile-time property; see port.h for the policy.
 *
 *   MSB_FIRST defined     -> host is big endian
 *   MSB_FIRST not defined -> host is little endian
 *
 * On little-endian hosts the SPC700's little-endian words match the
 * host, so a 16/32-bit access is a single (possibly unaligned) load
 * or store. On big-endian PowerPC we use the byte-reversed
 * load/store instructions. Anywhere else big endian, we fall back
 * to manual byte assembly. */

#ifndef MSB_FIRST

/* The SPC700 has no alignment, so neither do these.  The type says so to
 * the compiler, which then uses what the host needs for it: one plain
 * load where unaligned ones are allowed.  Not a memcpy, which may alias
 * anything and makes the interpreter reload its state after each store. */
#if defined(__GNUC__) || defined(__clang__)
typedef uint16_t __attribute__((aligned(1))) spc_u16_t;
#else
typedef uint16_t spc_u16_t;
#endif

#define GET_LE16(addr)		(*(spc_u16_t *) (addr))
/* Byte loads: the source may be unaligned (savestate buffers). */
#define GET_LE32(addr)		((uint32_t) ((const uint8_t *) (addr))[0] | \
				 ((uint32_t) ((const uint8_t *) (addr))[1] << 8) | \
				 ((uint32_t) ((const uint8_t *) (addr))[2] << 16) | \
				 ((uint32_t) ((const uint8_t *) (addr))[3] << 24))
#define SET_LE16(addr, data)	((void) (*(spc_u16_t *) (addr) = (uint16_t) (data)))
#define SET_LE32(addr, data)	((void) (((uint8_t *) (addr))[0] = (uint8_t) (data), \
				 ((uint8_t *) (addr))[1] = (uint8_t) ((data) >> 8), \
				 ((uint8_t *) (addr))[2] = (uint8_t) ((data) >> 16), \
				 ((uint8_t *) (addr))[3] = (uint8_t) ((data) >> 24)))

#else

#if defined(__SNC__)
#include <ppu_intrinsics.h>
#define GET_LE16(addr)		(__builtin_lhbrx(addr, 0))
#define GET_LE32(addr)		(__builtin_lwbrx(addr, 0))
#define SET_LE16(addr, in)	(__builtin_sthbrx(in, addr, 0))
#define SET_LE32(addr, in)	(__builtin_stwbrx(in, addr, 0))
#elif defined(_XBOX360)
#include <PPCIntrinsics.h>
#define GET_LE16(addr)		(__loadshortbytereverse(0, addr))
#define GET_LE32(addr)		(__loadwordbytereverse(0, addr))
#define SET_LE16(addr, in)	(__storeshortbytereverse(in, 0, addr))
#define SET_LE32(addr, in)	(__storewordbytereverse(in, 0, addr))
#elif defined(__MWERKS__)
#define GET_LE16(addr)		(__lhbrx(addr, 0))
#define GET_LE32(addr)		(__lwbrx(addr, 0))
#define SET_LE16(addr, in)	(__sthbrx(in, addr, 0))
#define SET_LE32(addr, in)	(__stwbrx(in, addr, 0))
#elif (defined(__GNUC__) || defined(__SNC__)) && (defined(__powerpc__) || defined(__ppc__) || defined(__POWERPC__))
/* The memory is an operand too, or the compiler does not know it is used. */
#define GET_LE16(addr) \
	({ const uint8_t *ppc_at_ = (const uint8_t *) (addr); unsigned ppc_in_; \
	__asm__( "lhbrx %0,0,%1" : "=r" (ppc_in_) : "r" (ppc_at_), "m" (*(const uint8_t (*) [2]) ppc_at_) ); ppc_in_; })
#define GET_LE32(addr) \
	({ const uint8_t *ppc_at_ = (const uint8_t *) (addr); unsigned ppc_in_; \
	__asm__( "lwbrx %0,0,%1" : "=r" (ppc_in_) : "r" (ppc_at_), "m" (*(const uint8_t (*) [4]) ppc_at_) ); ppc_in_; })
#define SET_LE16(addr, in) \
	({ uint8_t *ppc_at_ = (uint8_t *) (addr); \
	__asm__( "sthbrx %1,0,%2" : "=m" (*(uint8_t (*) [2]) ppc_at_) : "r" (in), "r" (ppc_at_) ); })
#define SET_LE32(addr, in) \
	({ uint8_t *ppc_at_ = (uint8_t *) (addr); \
	__asm__( "stwbrx %1,0,%2" : "=m" (*(uint8_t (*) [4]) ppc_at_) : "r" (in), "r" (ppc_at_) ); })
#else
/* Generic big-endian fallback: assemble/disassemble byte by byte. */
#define GET_LE16(addr) \
	((uint16_t) (((unsigned char const *) (addr))[0]) \
	 | ((uint16_t) (((unsigned char const *) (addr))[1]) << 8))
#define GET_LE32(addr) \
	((uint32_t) (((unsigned char const *) (addr))[0]) \
	 | ((uint32_t) (((unsigned char const *) (addr))[1]) << 8) \
	 | ((uint32_t) (((unsigned char const *) (addr))[2]) << 16) \
	 | ((uint32_t) (((unsigned char const *) (addr))[3]) << 24))
#define SET_LE16(addr, data) \
	((void) (((unsigned char *) (addr))[0] = (unsigned char) (data), \
		 ((unsigned char *) (addr))[1] = (unsigned char) ((data) >> 8)))
#define SET_LE32(addr, data) \
	((void) (((unsigned char *) (addr))[0] = (unsigned char) (data), \
		 ((unsigned char *) (addr))[1] = (unsigned char) ((data) >> 8), \
		 ((unsigned char *) (addr))[2] = (unsigned char) ((data) >> 16), \
		 ((unsigned char *) (addr))[3] = (unsigned char) ((data) >> 24)))
#endif

#endif /* MSB_FIRST */

/***********************************************************************************
	SPC DSP
***********************************************************************************/

static dsp_state_t dsp_m;

/* Copyright (C) 2007 Shay Green. This module is free software; you
can redistribute it and/or modify it under the terms of the GNU Lesser
General Public License as published by the Free Software Foundation; either
version 2.1 of the License, or (at your option) any later version. This
module is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
details. You should have received a copy of the GNU Lesser General Public
License along with this module; if not, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA */

#if INT_MAX < 0x7FFFFFFF
	#error "Requires that int type have at least 32 bits"
#endif

/* if ( io < -32768 ) io = -32768; */
/* if ( io >  32767 ) io =  32767; */
#define CLAMP16( io ) if ( (int16_t) io != io ) io = ((io >> 31) ^ 0x7FFF)

/* Access global DSP register */
#define REG(n)      dsp_m.regs [R_##n]

/* Access voice DSP register */
#define VREG(r,n)   r [V_##n]

#define WRITE_SAMPLES( l, r, out ) \
{\
	out [0] = l;\
	out [1] = r;\
	out += 2;\
}\


/* Volume registers and efb are signed! Easy to forget int8_t cast. */
/* Prefixes are to avoid accidental use of locals with same names. */

/* Gaussian interpolation */

static const short gauss [512] =
{
   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   1,   2,   2,   2,   2,   2,
   2,   2,   3,   3,   3,   3,   3,   4,   4,   4,   4,   4,   5,   5,   5,   5,
   6,   6,   6,   6,   7,   7,   7,   8,   8,   8,   9,   9,   9,  10,  10,  10,
  11,  11,  11,  12,  12,  13,  13,  14,  14,  15,  15,  15,  16,  16,  17,  17,
  18,  19,  19,  20,  20,  21,  21,  22,  23,  23,  24,  24,  25,  26,  27,  27,
  28,  29,  29,  30,  31,  32,  32,  33,  34,  35,  36,  36,  37,  38,  39,  40,
  41,  42,  43,  44,  45,  46,  47,  48,  49,  50,  51,  52,  53,  54,  55,  56,
  58,  59,  60,  61,  62,  64,  65,  66,  67,  69,  70,  71,  73,  74,  76,  77,
  78,  80,  81,  83,  84,  86,  87,  89,  90,  92,  94,  95,  97,  99, 100, 102,
 104, 106, 107, 109, 111, 113, 115, 117, 118, 120, 122, 124, 126, 128, 130, 132,
 134, 137, 139, 141, 143, 145, 147, 150, 152, 154, 156, 159, 161, 163, 166, 168,
 171, 173, 175, 178, 180, 183, 186, 188, 191, 193, 196, 199, 201, 204, 207, 210,
 212, 215, 218, 221, 224, 227, 230, 233, 236, 239, 242, 245, 248, 251, 254, 257,
 260, 263, 267, 270, 273, 276, 280, 283, 286, 290, 293, 297, 300, 304, 307, 311,
 314, 318, 321, 325, 328, 332, 336, 339, 343, 347, 351, 354, 358, 362, 366, 370,
 374, 378, 381, 385, 389, 393, 397, 401, 405, 410, 414, 418, 422, 426, 430, 434,
 439, 443, 447, 451, 456, 460, 464, 469, 473, 477, 482, 486, 491, 495, 499, 504,
 508, 513, 517, 522, 527, 531, 536, 540, 545, 550, 554, 559, 563, 568, 573, 577,
 582, 587, 592, 596, 601, 606, 611, 615, 620, 625, 630, 635, 640, 644, 649, 654,
 659, 664, 669, 674, 678, 683, 688, 693, 698, 703, 708, 713, 718, 723, 728, 732,
 737, 742, 747, 752, 757, 762, 767, 772, 777, 782, 787, 792, 797, 802, 806, 811,
 816, 821, 826, 831, 836, 841, 846, 851, 855, 860, 865, 870, 875, 880, 884, 889,
 894, 899, 904, 908, 913, 918, 923, 927, 932, 937, 941, 946, 951, 955, 960, 965,
 969, 974, 978, 983, 988, 992, 997,1001,1005,1010,1014,1019,1023,1027,1032,1036,
1040,1045,1049,1053,1057,1061,1066,1070,1074,1078,1082,1086,1090,1094,1098,1102,
1106,1109,1113,1117,1121,1125,1128,1132,1136,1139,1143,1146,1150,1153,1157,1160,
1164,1167,1170,1174,1177,1180,1183,1186,1190,1193,1196,1199,1202,1205,1207,1210,
1213,1216,1219,1221,1224,1227,1229,1232,1234,1237,1239,1241,1244,1246,1248,1251,
1253,1255,1257,1259,1261,1263,1265,1267,1269,1270,1272,1274,1275,1277,1279,1280,
1282,1283,1284,1286,1287,1288,1290,1291,1292,1293,1294,1295,1296,1297,1297,1298,
1299,1300,1300,1301,1302,1302,1303,1303,1303,1304,1304,1304,1304,1304,1305,1305,
};

/* Sinc interpolation table (inaccurate brightening option).
 * 256 phases x 8 taps, Q14 fixed point. Identical to the table
 * shipped by snes9x mainline (apu/bapu/dsp/SPC_DSP.cpp), itself
 * from bsnes/blargg. Each 8-tap row sums to ~16384 (unity gain).
 * Applied as a plain FIR over in[0..7]; window safety for the
 * 8-tap read is guaranteed by the buf[24] double-ring (max read
 * index 18, all of buf[12..23] mirror buf[0..11]). */
static const short sinc [2048] =
{
       39,  -315,   666, 15642,   666,  -315,    39,   -38,
       38,  -302,   613, 15642,   718,  -328,    41,   -38,
       36,  -288,   561, 15641,   772,  -342,    42,   -38,
       35,  -275,   510, 15639,   826,  -355,    44,   -38,
       33,  -263,   459, 15636,   880,  -369,    46,   -38,
       32,  -250,   408, 15632,   935,  -383,    47,   -38,
       31,  -237,   358, 15628,   990,  -396,    49,   -38,
       29,  -224,   309, 15622,  1046,  -410,    51,   -38,
       28,  -212,   259, 15616,  1103,  -425,    53,   -38,
       27,  -200,   211, 15609,  1159,  -439,    54,   -38,
       25,  -188,   163, 15601,  1216,  -453,    56,   -38,
       24,  -175,   115, 15593,  1274,  -467,    58,   -38,
       23,  -164,    68, 15583,  1332,  -482,    60,   -38,
       22,  -152,    22, 15573,  1391,  -496,    62,   -37,
       21,  -140,   -24, 15562,  1450,  -511,    64,   -37,
       19,  -128,   -70, 15550,  1509,  -526,    66,   -37,
       18,  -117,  -115, 15538,  1569,  -540,    68,   -37,
       17,  -106,  -159, 15524,  1629,  -555,    70,   -37,
       16,   -94,  -203, 15510,  1690,  -570,    72,   -36,
       15,   -83,  -247, 15495,  1751,  -585,    74,   -36,
       14,   -72,  -289, 15479,  1813,  -600,    76,   -36,
       13,   -62,  -332, 15462,  1875,  -616,    79,   -36,
       12,   -51,  -374, 15445,  1937,  -631,    81,   -35,
       11,   -40,  -415, 15426,  2000,  -646,    83,   -35,
       11,   -30,  -456, 15407,  2063,  -662,    85,   -35,
       10,   -20,  -496, 15387,  2127,  -677,    88,   -34,
        9,    -9,  -536, 15366,  2191,  -693,    90,   -34,
        8,     1,  -576, 15345,  2256,  -708,    92,   -34,
        7,    10,  -614, 15323,  2321,  -724,    95,   -33,
        7,    20,  -653, 15300,  2386,  -740,    97,   -33,
        6,    30,  -690, 15276,  2451,  -755,    99,   -33,
        5,    39,  -728, 15251,  2517,  -771,   102,   -32,
        5,    49,  -764, 15226,  2584,  -787,   104,   -32,
        4,    58,  -801, 15200,  2651,  -803,   107,   -32,
        3,    67,  -836, 15173,  2718,  -819,   109,   -31,
        3,    76,  -871, 15145,  2785,  -835,   112,   -31,
        2,    85,  -906, 15117,  2853,  -851,   115,   -30,
        2,    93,  -940, 15087,  2921,  -867,   117,   -30,
        1,   102,  -974, 15057,  2990,  -883,   120,   -29,
        1,   110, -1007, 15027,  3059,  -899,   122,   -29,
        0,   118, -1039, 14995,  3128,  -915,   125,   -29,
        0,   127, -1071, 14963,  3198,  -931,   128,   -28,
       -1,   135, -1103, 14930,  3268,  -948,   131,   -28,
       -1,   142, -1134, 14896,  3338,  -964,   133,   -27,
       -1,   150, -1164, 14862,  3409,  -980,   136,   -27,
       -2,   158, -1194, 14827,  3480,  -996,   139,   -26,
       -2,   165, -1224, 14791,  3551, -1013,   142,   -26,
       -3,   172, -1253, 14754,  3622, -1029,   144,   -25,
       -3,   179, -1281, 14717,  3694, -1045,   147,   -25,
       -3,   187, -1309, 14679,  3766, -1062,   150,   -24,
       -3,   193, -1337, 14640,  3839, -1078,   153,   -24,
       -4,   200, -1363, 14601,  3912, -1094,   156,   -23,
       -4,   207, -1390, 14561,  3985, -1110,   159,   -23,
       -4,   213, -1416, 14520,  4058, -1127,   162,   -22,
       -4,   220, -1441, 14479,  4131, -1143,   165,   -22,
       -4,   226, -1466, 14437,  4205, -1159,   168,   -22,
       -5,   232, -1490, 14394,  4279, -1175,   171,   -21,
       -5,   238, -1514, 14350,  4354, -1192,   174,   -21,
       -5,   244, -1537, 14306,  4428, -1208,   177,   -20,
       -5,   249, -1560, 14261,  4503, -1224,   180,   -20,
       -5,   255, -1583, 14216,  4578, -1240,   183,   -19,
       -5,   260, -1604, 14169,  4653, -1256,   186,   -19,
       -5,   265, -1626, 14123,  4729, -1272,   189,   -18,
       -5,   271, -1647, 14075,  4805, -1288,   192,   -18,
       -5,   276, -1667, 14027,  4881, -1304,   195,   -17,
       -6,   280, -1687, 13978,  4957, -1320,   198,   -17,
       -6,   285, -1706, 13929,  5033, -1336,   201,   -16,
       -6,   290, -1725, 13879,  5110, -1352,   204,   -16,
       -6,   294, -1744, 13829,  5186, -1368,   207,   -15,
       -6,   299, -1762, 13777,  5263, -1383,   210,   -15,
       -6,   303, -1779, 13726,  5340, -1399,   213,   -14,
       -6,   307, -1796, 13673,  5418, -1414,   216,   -14,
       -6,   311, -1813, 13620,  5495, -1430,   219,   -13,
       -5,   315, -1829, 13567,  5573, -1445,   222,   -13,
       -5,   319, -1844, 13512,  5651, -1461,   225,   -13,
       -5,   322, -1859, 13458,  5728, -1476,   229,   -12,
       -5,   326, -1874, 13402,  5806, -1491,   232,   -12,
       -5,   329, -1888, 13347,  5885, -1506,   235,   -11,
       -5,   332, -1902, 13290,  5963, -1521,   238,   -11,
       -5,   335, -1915, 13233,  6041, -1536,   241,   -10,
       -5,   338, -1928, 13176,  6120, -1551,   244,   -10,
       -5,   341, -1940, 13118,  6199, -1566,   247,   -10,
       -5,   344, -1952, 13059,  6277, -1580,   250,    -9,
       -5,   347, -1964, 13000,  6356, -1595,   253,    -9,
       -5,   349, -1975, 12940,  6435, -1609,   256,    -8,
       -4,   352, -1986, 12880,  6514, -1623,   259,    -8,
       -4,   354, -1996, 12819,  6594, -1637,   262,    -8,
       -4,   356, -2005, 12758,  6673, -1651,   265,    -7,
       -4,   358, -2015, 12696,  6752, -1665,   268,    -7,
       -4,   360, -2024, 12634,  6831, -1679,   271,    -7,
       -4,   362, -2032, 12572,  6911, -1693,   274,    -6,
       -4,   364, -2040, 12509,  6990, -1706,   277,    -6,
       -4,   366, -2048, 12445,  7070, -1719,   280,    -6,
       -3,   367, -2055, 12381,  7149, -1732,   283,    -5,
       -3,   369, -2062, 12316,  7229, -1745,   286,    -5,
       -3,   370, -2068, 12251,  7308, -1758,   289,    -5,
       -3,   371, -2074, 12186,  7388, -1771,   291,    -4,
       -3,   372, -2079, 12120,  7467, -1784,   294,    -4,
       -3,   373, -2084, 12054,  7547, -1796,   297,    -4,
       -3,   374, -2089, 11987,  7626, -1808,   300,    -4,
       -2,   375, -2094, 11920,  7706, -1820,   303,    -3,
       -2,   376, -2098, 11852,  7785, -1832,   305,    -3,
       -2,   376, -2101, 11785,  7865, -1844,   308,    -3,
       -2,   377, -2104, 11716,  7944, -1855,   311,    -3,
       -2,   377, -2107, 11647,  8024, -1866,   313,    -2,
       -2,   378, -2110, 11578,  8103, -1877,   316,    -2,
       -2,   378, -2112, 11509,  8182, -1888,   318,    -2,
       -1,   378, -2113, 11439,  8262, -1899,   321,    -2,
       -1,   378, -2115, 11369,  8341, -1909,   323,    -2,
       -1,   378, -2116, 11298,  8420, -1920,   326,    -2,
       -1,   378, -2116, 11227,  8499, -1930,   328,    -1,
       -1,   378, -2116, 11156,  8578, -1940,   331,    -1,
       -1,   378, -2116, 11084,  8656, -1949,   333,    -1,
       -1,   377, -2116, 11012,  8735, -1959,   335,    -1,
       -1,   377, -2115, 10940,  8814, -1968,   337,    -1,
       -1,   377, -2114, 10867,  8892, -1977,   340,    -1,
       -1,   376, -2112, 10795,  8971, -1985,   342,    -1,
        0,   375, -2111, 10721,  9049, -1994,   344,    -1,
        0,   375, -2108, 10648,  9127, -2002,   346,     0,
        0,   374, -2106, 10574,  9205, -2010,   348,     0,
        0,   373, -2103, 10500,  9283, -2018,   350,     0,
        0,   372, -2100, 10426,  9360, -2025,   352,     0,
        0,   371, -2097, 10351,  9438, -2032,   354,     0,
        0,   370, -2093, 10276,  9515, -2039,   355,     0,
        0,   369, -2089, 10201,  9592, -2046,   357,     0,
        0,   367, -2084, 10126,  9669, -2052,   359,     0,
        0,   366, -2080, 10050,  9745, -2058,   360,     0,
        0,   365, -2075,  9974,  9822, -2064,   362,     0,
        0,   363, -2070,  9898,  9898, -2070,   363,     0,
        0,   362, -2064,  9822,  9974, -2075,   365,     0,
        0,   360, -2058,  9745, 10050, -2080,   366,     0,
        0,   359, -2052,  9669, 10126, -2084,   367,     0,
        0,   357, -2046,  9592, 10201, -2089,   369,     0,
        0,   355, -2039,  9515, 10276, -2093,   370,     0,
        0,   354, -2032,  9438, 10351, -2097,   371,     0,
        0,   352, -2025,  9360, 10426, -2100,   372,     0,
        0,   350, -2018,  9283, 10500, -2103,   373,     0,
        0,   348, -2010,  9205, 10574, -2106,   374,     0,
        0,   346, -2002,  9127, 10648, -2108,   375,     0,
       -1,   344, -1994,  9049, 10721, -2111,   375,     0,
       -1,   342, -1985,  8971, 10795, -2112,   376,    -1,
       -1,   340, -1977,  8892, 10867, -2114,   377,    -1,
       -1,   337, -1968,  8814, 10940, -2115,   377,    -1,
       -1,   335, -1959,  8735, 11012, -2116,   377,    -1,
       -1,   333, -1949,  8656, 11084, -2116,   378,    -1,
       -1,   331, -1940,  8578, 11156, -2116,   378,    -1,
       -1,   328, -1930,  8499, 11227, -2116,   378,    -1,
       -2,   326, -1920,  8420, 11298, -2116,   378,    -1,
       -2,   323, -1909,  8341, 11369, -2115,   378,    -1,
       -2,   321, -1899,  8262, 11439, -2113,   378,    -1,
       -2,   318, -1888,  8182, 11509, -2112,   378,    -2,
       -2,   316, -1877,  8103, 11578, -2110,   378,    -2,
       -2,   313, -1866,  8024, 11647, -2107,   377,    -2,
       -3,   311, -1855,  7944, 11716, -2104,   377,    -2,
       -3,   308, -1844,  7865, 11785, -2101,   376,    -2,
       -3,   305, -1832,  7785, 11852, -2098,   376,    -2,
       -3,   303, -1820,  7706, 11920, -2094,   375,    -2,
       -4,   300, -1808,  7626, 11987, -2089,   374,    -3,
       -4,   297, -1796,  7547, 12054, -2084,   373,    -3,
       -4,   294, -1784,  7467, 12120, -2079,   372,    -3,
       -4,   291, -1771,  7388, 12186, -2074,   371,    -3,
       -5,   289, -1758,  7308, 12251, -2068,   370,    -3,
       -5,   286, -1745,  7229, 12316, -2062,   369,    -3,
       -5,   283, -1732,  7149, 12381, -2055,   367,    -3,
       -6,   280, -1719,  7070, 12445, -2048,   366,    -4,
       -6,   277, -1706,  6990, 12509, -2040,   364,    -4,
       -6,   274, -1693,  6911, 12572, -2032,   362,    -4,
       -7,   271, -1679,  6831, 12634, -2024,   360,    -4,
       -7,   268, -1665,  6752, 12696, -2015,   358,    -4,
       -7,   265, -1651,  6673, 12758, -2005,   356,    -4,
       -8,   262, -1637,  6594, 12819, -1996,   354,    -4,
       -8,   259, -1623,  6514, 12880, -1986,   352,    -4,
       -8,   256, -1609,  6435, 12940, -1975,   349,    -5,
       -9,   253, -1595,  6356, 13000, -1964,   347,    -5,
       -9,   250, -1580,  6277, 13059, -1952,   344,    -5,
      -10,   247, -1566,  6199, 13118, -1940,   341,    -5,
      -10,   244, -1551,  6120, 13176, -1928,   338,    -5,
      -10,   241, -1536,  6041, 13233, -1915,   335,    -5,
      -11,   238, -1521,  5963, 13290, -1902,   332,    -5,
      -11,   235, -1506,  5885, 13347, -1888,   329,    -5,
      -12,   232, -1491,  5806, 13402, -1874,   326,    -5,
      -12,   229, -1476,  5728, 13458, -1859,   322,    -5,
      -13,   225, -1461,  5651, 13512, -1844,   319,    -5,
      -13,   222, -1445,  5573, 13567, -1829,   315,    -5,
      -13,   219, -1430,  5495, 13620, -1813,   311,    -6,
      -14,   216, -1414,  5418, 13673, -1796,   307,    -6,
      -14,   213, -1399,  5340, 13726, -1779,   303,    -6,
      -15,   210, -1383,  5263, 13777, -1762,   299,    -6,
      -15,   207, -1368,  5186, 13829, -1744,   294,    -6,
      -16,   204, -1352,  5110, 13879, -1725,   290,    -6,
      -16,   201, -1336,  5033, 13929, -1706,   285,    -6,
      -17,   198, -1320,  4957, 13978, -1687,   280,    -6,
      -17,   195, -1304,  4881, 14027, -1667,   276,    -5,
      -18,   192, -1288,  4805, 14075, -1647,   271,    -5,
      -18,   189, -1272,  4729, 14123, -1626,   265,    -5,
      -19,   186, -1256,  4653, 14169, -1604,   260,    -5,
      -19,   183, -1240,  4578, 14216, -1583,   255,    -5,
      -20,   180, -1224,  4503, 14261, -1560,   249,    -5,
      -20,   177, -1208,  4428, 14306, -1537,   244,    -5,
      -21,   174, -1192,  4354, 14350, -1514,   238,    -5,
      -21,   171, -1175,  4279, 14394, -1490,   232,    -5,
      -22,   168, -1159,  4205, 14437, -1466,   226,    -4,
      -22,   165, -1143,  4131, 14479, -1441,   220,    -4,
      -22,   162, -1127,  4058, 14520, -1416,   213,    -4,
      -23,   159, -1110,  3985, 14561, -1390,   207,    -4,
      -23,   156, -1094,  3912, 14601, -1363,   200,    -4,
      -24,   153, -1078,  3839, 14640, -1337,   193,    -3,
      -24,   150, -1062,  3766, 14679, -1309,   187,    -3,
      -25,   147, -1045,  3694, 14717, -1281,   179,    -3,
      -25,   144, -1029,  3622, 14754, -1253,   172,    -3,
      -26,   142, -1013,  3551, 14791, -1224,   165,    -2,
      -26,   139,  -996,  3480, 14827, -1194,   158,    -2,
      -27,   136,  -980,  3409, 14862, -1164,   150,    -1,
      -27,   133,  -964,  3338, 14896, -1134,   142,    -1,
      -28,   131,  -948,  3268, 14930, -1103,   135,    -1,
      -28,   128,  -931,  3198, 14963, -1071,   127,     0,
      -29,   125,  -915,  3128, 14995, -1039,   118,     0,
      -29,   122,  -899,  3059, 15027, -1007,   110,     1,
      -29,   120,  -883,  2990, 15057,  -974,   102,     1,
      -30,   117,  -867,  2921, 15087,  -940,    93,     2,
      -30,   115,  -851,  2853, 15117,  -906,    85,     2,
      -31,   112,  -835,  2785, 15145,  -871,    76,     3,
      -31,   109,  -819,  2718, 15173,  -836,    67,     3,
      -32,   107,  -803,  2651, 15200,  -801,    58,     4,
      -32,   104,  -787,  2584, 15226,  -764,    49,     5,
      -32,   102,  -771,  2517, 15251,  -728,    39,     5,
      -33,    99,  -755,  2451, 15276,  -690,    30,     6,
      -33,    97,  -740,  2386, 15300,  -653,    20,     7,
      -33,    95,  -724,  2321, 15323,  -614,    10,     7,
      -34,    92,  -708,  2256, 15345,  -576,     1,     8,
      -34,    90,  -693,  2191, 15366,  -536,    -9,     9,
      -34,    88,  -677,  2127, 15387,  -496,   -20,    10,
      -35,    85,  -662,  2063, 15407,  -456,   -30,    11,
      -35,    83,  -646,  2000, 15426,  -415,   -40,    11,
      -35,    81,  -631,  1937, 15445,  -374,   -51,    12,
      -36,    79,  -616,  1875, 15462,  -332,   -62,    13,
      -36,    76,  -600,  1813, 15479,  -289,   -72,    14,
      -36,    74,  -585,  1751, 15495,  -247,   -83,    15,
      -36,    72,  -570,  1690, 15510,  -203,   -94,    16,
      -37,    70,  -555,  1629, 15524,  -159,  -106,    17,
      -37,    68,  -540,  1569, 15538,  -115,  -117,    18,
      -37,    66,  -526,  1509, 15550,   -70,  -128,    19,
      -37,    64,  -511,  1450, 15562,   -24,  -140,    21,
      -37,    62,  -496,  1391, 15573,    22,  -152,    22,
      -38,    60,  -482,  1332, 15583,    68,  -164,    23,
      -38,    58,  -467,  1274, 15593,   115,  -175,    24,
      -38,    56,  -453,  1216, 15601,   163,  -188,    25,
      -38,    54,  -439,  1159, 15609,   211,  -200,    27,
      -38,    53,  -425,  1103, 15616,   259,  -212,    28,
      -38,    51,  -410,  1046, 15622,   309,  -224,    29,
      -38,    49,  -396,   990, 15628,   358,  -237,    31,
      -38,    47,  -383,   935, 15632,   408,  -250,    32,
      -38,    46,  -369,   880, 15636,   459,  -263,    33,
      -38,    44,  -355,   826, 15639,   510,  -275,    35,
      -38,    42,  -342,   772, 15641,   561,  -288,    36,
      -38,    41,  -328,   718, 15642,   613,  -302,    38,
};

/* Gaussian interpolation */

/* The four coefficients of each phase together, for the samples in their
 * order: the table above has them 256 apart, in two directions.  Filled in
 * by S9xInitAPU. */
static int16_t gauss_phase [256] [4];

static void dsp_init_gauss( void )
{
	int i;
	for ( i = 0; i < 256; i++ )
	{
		gauss_phase [i] [0] = gauss [255 - i];
		gauss_phase [i] [1] = gauss [511 - i];
		gauss_phase [i] [2] = gauss [256 + i];
		gauss_phase [i] [3] = gauss [i];
	}
}

/* Eight samples at once.  DSP_VEC_MUL is the low half of the shifted product. */
#if defined(__SSE2__)
#define DSP_VEC
typedef __m128i dsp_vec_t;
#define DSP_VEC_LOAD( from )      _mm_loadu_si128( (const __m128i *) (from) )
#define DSP_VEC_LOAD_2( lo, hi )  _mm_castps_si128( _mm_loadh_pi( _mm_castsi128_ps( \
		_mm_loadl_epi64( (const __m128i *) (lo) ) ), (const __m64 *) (hi) ) )
#define DSP_VEC_STORE( to, a )    _mm_storeu_si128( (__m128i *) (to), a )
#define DSP_VEC_ALL( value )      _mm_set1_epi16( (short) (value) )
#define DSP_VEC_ADD( a, b )       _mm_add_epi16( a, b )
#define DSP_VEC_ADDS( a, b )      _mm_adds_epi16( a, b )
#define DSP_VEC_EVEN( a )         _mm_and_si128( a, _mm_set1_epi16( -2 ) )
#define DSP_VEC_HALF( a )         _mm_srai_epi16( a, 1 )
#define DSP_VEC_DOWN( a, bits )   _mm_srli_epi64( a, bits )
#define DSP_VEC_GET( a, i )       _mm_extract_epi16( a, i )
#define DSP_VEC_ZIP( l, r, lo, hi ) \
	(lo) = _mm_unpacklo_epi16( l, r ); \
	(hi) = _mm_unpackhi_epi16( l, r )
#define DSP_VEC_MUL( a, b, bits ) _mm_or_si128( \
		_mm_srli_epi16( _mm_mullo_epi16( a, b ), bits ), \
		_mm_slli_epi16( _mm_mulhi_epi16( a, b ), 16 - (bits) ) )
#elif (defined(__ARM_NEON) || defined(__ARM_NEON__)) && !defined(MSB_FIRST)
#define DSP_VEC
typedef int16x8_t dsp_vec_t;
#define DSP_VEC_LOAD( from )      vld1q_s16( from )
#define DSP_VEC_LOAD_2( lo, hi )  vcombine_s16( vld1_s16( lo ), vld1_s16( hi ) )
#define DSP_VEC_STORE( to, a )    vst1q_s16( to, a )
#define DSP_VEC_ALL( value )      vdupq_n_s16( (int16_t) (value) )
#define DSP_VEC_ADD( a, b )       vaddq_s16( a, b )
#define DSP_VEC_ADDS( a, b )      vqaddq_s16( a, b )
#define DSP_VEC_EVEN( a )         vandq_s16( a, vdupq_n_s16( -2 ) )
#define DSP_VEC_HALF( a )         vshrq_n_s16( a, 1 )
#define DSP_VEC_DOWN( a, bits )   vreinterpretq_s16_u64( vshrq_n_u64( vreinterpretq_u64_s16( a ), bits ) )
#define DSP_VEC_GET( a, i )       vgetq_lane_s16( a, i )
#define DSP_VEC_ZIP( l, r, lo, hi ) \
{ \
	const int16x8x2_t zip_ = vzipq_s16( l, r ); \
	(lo) = zip_.val [0]; \
	(hi) = zip_.val [1]; \
}
#define DSP_VEC_MUL( a, b, bits ) vcombine_s16( \
		vshrn_n_s32( vmull_s16( vget_low_s16( a ),  vget_low_s16( b ) ),  bits ), \
		vshrn_n_s32( vmull_s16( vget_high_s16( a ), vget_high_s16( b ) ), bits ) )
#endif

/* The oldest three wrap around and the newest is clamped, as in the echo
 * filter, and sixteen bits are enough here for the same reason. */
static INLINE int dsp_interpolate( dsp_voice_t *v )
{
	const int16_t *coef = gauss_phase [v->interp_pos >> 4 & 0xFF];
	const int16_t *in   = &v->buf [(v->interp_pos >> 12) + v->buf_pos];
#if defined(__SSE2__)
	__m128i s = _mm_loadl_epi64( (const __m128i *) in );
	__m128i c = _mm_loadl_epi64( (const __m128i *) coef );
	__m128i p = _mm_or_si128( _mm_srli_epi16( _mm_mullo_epi16( s, c ), 11 ),
			_mm_slli_epi16( _mm_mulhi_epi16( s, c ), 5 ) );

	s = _mm_add_epi16( p, _mm_srli_epi64( p, 16 ) );
	s = _mm_add_epi16( s, _mm_srli_epi64( p, 32 ) );
	s = _mm_adds_epi16( s, _mm_srli_epi64( p, 48 ) );
	return (int16_t) _mm_cvtsi128_si32( s ) & ~1;
#else
	int out;

	out  = (coef [0] * in [0]) >> 11;
	out += (coef [1] * in [1]) >> 11;
	out += (coef [2] * in [2]) >> 11;
	out  = (int16_t) out;
	out += (coef [3] * in [3]) >> 11;

	CLAMP16( out );
	return out & ~1;
#endif
}

/* DSP voice interpolation mode (core option). 0 = gaussian (accurate,
 * hardware default). 1 = cubic. Inaccurate modes brighten the high end
 * by replacing the SPC's gaussian pitch interpolation; they do NOT
 * recover BRR quantization loss and do NOT match real hardware.
 * DSP_INTERP_* constants are declared in apu.h. */
int dsp_interp_mode = DSP_INTERP_GAUSSIAN;

/* 4-point cubic interpolation (inaccurate brightening option).
 * Coefficient form is the integer equivalent of Mesen2's
 * Core/SNES/DSP/DspInterpolation.h cubic. Mesen2 normalises samples by
 * 1/32768, interpolates in float, then scales back by 32768; that
 * normalisation cancels exactly (every coefficient is linear in the
 * sample values), so we interpolate directly in sample units and avoid
 * the round-trip rounding entirely.
 *
 * Fixed point: the fraction t = f/256 (f = bits 11..4 of interp_pos) is
 * Q8, so each Horner step multiplies by f and shifts right by 8, with
 * +128 for round-to-nearest. Verified against the float reference over a
 * 4M-sample sweep of the full s16 input range: max error +/-2 pre-mask
 * (the &~1 low-bit clear makes the effective resolution 2 LSB anyway).
 * Worst-case |acc*f| is ~3.3e7, well inside int32, so no widening needed.
 *
 * This is fully deterministic and bit-identical across platforms/CPUs
 * (no float), which is the property that matters for a libretro core.
 * It is NOT and cannot be bit-exact to real hardware (which only does
 * gaussian) nor to Mesen2's float path (float last-bit rounding differs).
 *
 * The four taps line up with the gaussian path's in[0..3]; the doubled
 * buf wrap-around copy guarantees the window is contiguous, so no modulo
 * is needed. */
static INLINE int dsp_interpolate_cubic( dsp_voice_t *v )
{
	const int16_t *in = &v->buf[(v->interp_pos >> 12) + v->buf_pos];
	int f    = (v->interp_pos >> 4) & 0xFF;
	int s0   = in[0];
	int s1   = in[1];
	int s2   = in[2];
	int s3   = in[3];
	int A    = (s3 - s2) - (s0 - s1);
	int B    = (s0 - s1) - A;
	int C    = s2 - s0;
	int D    = s1;
	int out  = A;

	out = (((out * f) + 128) >> 8) + B;
	out = (((out * f) + 128) >> 8) + C;
	out = (((out * f) + 128) >> 8) + D;

	CLAMP16( out );
	out &= ~1;
	return out;
}

/* 8-tap windowed-sinc interpolation (inaccurate brightening option).
 * Straight FIR over in[0..7] with the Q14 sinc[] table; matches snes9x
 * mainline's case-4 sinc exactly, including its phase index
 * (interp_pos & 0xFF0) >> 1 -- note this differs from the gaussian/cubic
 * (interp_pos >> 4 & 0xFF) phase form. Unlike gaussian/cubic, mainline's
 * sinc does NOT clear the low output bit, so neither do we. The 8-tap
 * read is in-bounds: worst-case index is 18 in buf[24], and buf[12..23]
 * mirror buf[0..11] every decode cycle (see dsp_decode_brr). */
static INLINE int dsp_interpolate_sinc( dsp_voice_t *v )
{
	const int16_t *in  = &v->buf[(v->interp_pos >> 12) + v->buf_pos];
	const short *filt  = sinc + ((v->interp_pos & 0xFF0) >> 1);
	int out;

#if defined(__SSE2__)
	__m128i s = _mm_madd_epi16( _mm_loadu_si128( (const __m128i *) in ),
			_mm_loadu_si128( (const __m128i *) filt ) );
	s    = _mm_add_epi32( s, _mm_shuffle_epi32( s, 0x4E ) );
	s    = _mm_add_epi32( s, _mm_shuffle_epi32( s, 0xB1 ) );
	out  = _mm_cvtsi128_si32( s );
#else
	out  = filt[0] * in[0];
	out += filt[1] * in[1];
	out += filt[2] * in[2];
	out += filt[3] * in[3];
	out += filt[4] * in[4];
	out += filt[5] * in[5];
	out += filt[6] * in[6];
	out += filt[7] * in[7];
#endif
	out >>= 14;

	CLAMP16( out );
	return out;
}

/* Counters */

/* The envelope and noise clocks fire when (counter + offset) is an exact
 * multiple of that rate's period.  Only the zero test is ever needed, so
 * each rate carries a Granlund-Montgomery divisibility triple instead of a
 * divisor: for period p = 2^shift * q with q odd, x is divisible by p iff
 * rotating (x * q^-1 mod 2^32) right by shift lands at or below limit.
 * That is two multiplies and a rotate against a variable-divisor modulo.
 *
 * COUNTER_RANGE is 30720 (2048 * 5 * 3); every period divides it, and rate 0
 * carries period 30721 with offset 1 so that it can never fire.
 *
 * tools/verify_dsp_counter.c regenerates this table from the period list and
 * checks the triples against the modulo across the whole input domain.
 */
#define COUNTER_RANGE 30720

typedef struct
{
	uint32_t inv;      /* q^-1 mod 2^32, q = period with twos factored out */
	uint32_t limit;    /* (2^32 - 1) / period                              */
	uint32_t offset;   /* counter offset from zero for this rate           */
	uint32_t shift;    /* number of twos factored out of the period        */
} dsp_counter_t;

static const dsp_counter_t dsp_counters [32] =
{
	{ 0x383F8801u, 0x0002221Du,     1u,  0u },   /* rate 30721 */
	{ 0x00000001u, 0x001FFFFFu,     0u, 11u },   /* rate  2048 */
	{ 0xAAAAAAABu, 0x002AAAAAu,  1040u,  9u },   /* rate  1536 */
	{ 0xCCCCCCCDu, 0x00333333u,   536u,  8u },   /* rate  1280 */
	{ 0x00000001u, 0x003FFFFFu,     0u, 10u },   /* rate  1024 */
	{ 0xAAAAAAABu, 0x00555555u,  1040u,  8u },   /* rate   768 */
	{ 0xCCCCCCCDu, 0x00666666u,   536u,  7u },   /* rate   640 */
	{ 0x00000001u, 0x007FFFFFu,     0u,  9u },   /* rate   512 */
	{ 0xAAAAAAABu, 0x00AAAAAAu,  1040u,  7u },   /* rate   384 */
	{ 0xCCCCCCCDu, 0x00CCCCCCu,   536u,  6u },   /* rate   320 */
	{ 0x00000001u, 0x00FFFFFFu,     0u,  8u },   /* rate   256 */
	{ 0xAAAAAAABu, 0x01555555u,  1040u,  6u },   /* rate   192 */
	{ 0xCCCCCCCDu, 0x01999999u,   536u,  5u },   /* rate   160 */
	{ 0x00000001u, 0x01FFFFFFu,     0u,  7u },   /* rate   128 */
	{ 0xAAAAAAABu, 0x02AAAAAAu,  1040u,  5u },   /* rate    96 */
	{ 0xCCCCCCCDu, 0x03333333u,   536u,  4u },   /* rate    80 */
	{ 0x00000001u, 0x03FFFFFFu,     0u,  6u },   /* rate    64 */
	{ 0xAAAAAAABu, 0x05555555u,  1040u,  4u },   /* rate    48 */
	{ 0xCCCCCCCDu, 0x06666666u,   536u,  3u },   /* rate    40 */
	{ 0x00000001u, 0x07FFFFFFu,     0u,  5u },   /* rate    32 */
	{ 0xAAAAAAABu, 0x0AAAAAAAu,  1040u,  3u },   /* rate    24 */
	{ 0xCCCCCCCDu, 0x0CCCCCCCu,   536u,  2u },   /* rate    20 */
	{ 0x00000001u, 0x0FFFFFFFu,     0u,  4u },   /* rate    16 */
	{ 0xAAAAAAABu, 0x15555555u,  1040u,  2u },   /* rate    12 */
	{ 0xCCCCCCCDu, 0x19999999u,   536u,  1u },   /* rate    10 */
	{ 0x00000001u, 0x1FFFFFFFu,     0u,  3u },   /* rate     8 */
	{ 0xAAAAAAABu, 0x2AAAAAAAu,  1040u,  1u },   /* rate     6 */
	{ 0xCCCCCCCDu, 0x33333333u,   536u,  0u },   /* rate     5 */
	{ 0x00000001u, 0x3FFFFFFFu,     0u,  2u },   /* rate     4 */
	{ 0xAAAAAAABu, 0x55555555u,  1040u,  0u },   /* rate     3 */
	{ 0x00000001u, 0x7FFFFFFFu,     0u,  1u },   /* rate     2 */
	{ 0x00000001u, 0xFFFFFFFFu,     0u,  0u },   /* rate     1 */
};

static INLINE int dsp_counter_fired ( int rate )
{
	const dsp_counter_t *d = &dsp_counters [rate];
	uint32_t v = ((uint32_t) dsp_m.counter + d->offset) * d->inv;
	v = (v >> d->shift) | (v << ((32u - d->shift) & 31u));
	return v <= d->limit;
}

/* The periods themselves, for finding out how long nothing fires */
static const uint16_t dsp_periods [32] =
{
	0, 2048, 1536, 1280, 1024, 768, 640, 512, 384, 320, 256, 192, 160, 128, 96, 80,
	64, 48, 40, 32, 24, 20, 16, 12, 10, 8, 6, 5, 4, 3, 2, 1
};

#define DSP_NEVER	0x10000

/* How many samples it is until this rate fires, 0 if it does in this one */
static INLINE int dsp_counter_wait( int counter, int rate )
{
	if ( !rate )
		return DSP_NEVER;
	return (int) (((uint32_t) counter + dsp_counters [rate].offset) % dsp_periods [rate]);
}

/* Envelope */

/* Returns the rate that it has. */
static INLINE int dsp_run_envelope( dsp_voice_t* v, int adsr0 )
{
	int rate;
	int env      = v->env;
	int env_data = v->regs[V_ADSR1];

	if ( adsr0 & 0x80 ) /* 99% ADSR */
	{
		if ( v->env_mode >= ENV_DECAY ) /* 99% */
		{
			env--;
			env -= env >> 8;
			rate = env_data & 0x1F;
			if ( v->env_mode == ENV_DECAY ) /* 1% */
				rate = (adsr0 >> 3 & 0x0E) + 0x10;
		}
		else /* ENV_ATTACK */
		{
			rate = (adsr0 & 0x0F) * 2 + 1;
			env += rate < 31 ? 0x20 : 0x400;
		}
	}
	else /* GAIN */
	{
		int mode;
		env_data = v->regs[V_GAIN];
		mode = env_data >> 5;
		if ( mode < 4 ) /* direct */
		{
			env = env_data * 0x10;
			rate = 31;
		}
		else
		{
			rate = env_data & 0x1F;
			if ( mode == 4 ) /* 4: linear decrease */
				env -= 0x20;
			else if ( mode < 6 ) /* 5: exponential decrease */
			{
				env--;
				env -= env >> 8;
			}
			else /* 6,7: linear increase */
			{
				env += 0x20;
				if ( mode > 6 && (unsigned) v->hidden_env >= 0x600 )
					env += 0x8 - 0x20; /* 7: two-slope linear increase */
			}
		}
	}

	/* Sustain level */
	if ( (env >> 8) == (env_data >> 5) && v->env_mode == ENV_DECAY )
		v->env_mode = ENV_SUSTAIN;

	v->hidden_env = env;

	/* unsigned cast because linear decrease going negative also triggers this */
	if ( (unsigned) env > 0x7FF )
	{
		env = (env < 0 ? 0 : 0x7FF);
		if ( v->env_mode == ENV_ATTACK )
			v->env_mode = ENV_DECAY;
	}

	if ( dsp_counter_fired( rate ) )
		v->env = env; /* nothing else is controlled by the counter */
	return rate;
}

/* BRR Decoding */

/* Decodes groups of four samples.  Each is its position in the voice's
 * buffer, its block's header, and its nybbles in 0xABCD order. */
static void dsp_decode_brr( dsp_voice_t* v, const uint32_t *groups, int count )
{
	int p1 = 0, p2 = 0;     /* the last two samples, the older one halved */
	uint32_t next = BRR_BUF_SIZE;
	int i;

	do
	{
		uint32_t brr   = *groups++;
		const uint32_t at = brr >> 24;
		int16_t *const pos = &v->buf [at];
		const int filter = (brr >> 18) & 3;
		int left  = (brr >> 20) & 0x0F;       /* Shift sample based on header */
		int right = 28;

		/* The first, and where a KON began the buffer again */
		if ( at != next )
		{
			p1 = pos [BRR_BUF_SIZE - 1];
			p2 = pos [BRR_BUF_SIZE - 2] >> 1;
		}
		next = (at + 4 == BRR_BUF_SIZE) ? 0 : at + 4;

		if ( left >= 0xD ) /* invalid range: only the sign is left */
		{
			left  = 12;
			right = 31;
		}
		brr <<= 16;

/* Extracts a nybble, sign-extends and scales it, runs filter on it, and
 * writes it twice, which simplifies wrap-around.  Left-shifting a negative
 * value is undefined; going through unsigned gives the same bits. */
#define DECODE_GROUP( filter ) \
	for ( i = 0; i < 4; i++ ) \
	{ \
		int s = (int) ((uint32_t) ((int32_t) brr >> right) << left) >> 1; \
		brr <<= 4; \
		filter; \
		CLAMP16( s ); \
		s  = (int16_t) (s * 2); \
		p2 = p1 >> 1; \
		p1 = s; \
		pos [BRR_BUF_SIZE + i] = pos [i] = (int16_t) s; \
	}

		switch ( filter )
		{
			case 0:
				DECODE_GROUP( (void) 0 )
				break;
			case 1: /* s += p1 * 0.46875 */
				DECODE_GROUP( s += (p1 >> 1) + ((-p1) >> 5) )
				break;
			case 2: /* s += p1 * 0.953125 - p2 * 0.46875 */
				DECODE_GROUP( s += p1 - p2 + (p2 >> 4) + ((p1 * -3) >> 6) )
				break;
			default: /* s += p1 * 0.8984375 - p2 * 0.40625 */
				DECODE_GROUP( s += p1 - p2 + ((p1 * -13) >> 7) + ((p2 * 3) >> 4) )
				break;
		}
#undef DECODE_GROUP
	} while ( --count );
}

#define BRR_FILTER( brr )   ((brr) & 0x0C0000)

/* Decodes what a voice owes.  A group with filter 0 needs nothing from
 * before it, and three in a row fill the buffer, so whatever came before
 * the last such three is never decoded at all. */
static void dsp_settle_brr( dsp_voice_t* v )
{
	int i;
	const int owed = v->owed;

	for ( i = owed - 3; i >= v->owed_kon; i-- )
		if ( !BRR_FILTER( v->owed_brr [i] ) )
			break;
	if ( i < v->owed_kon )
		i = 0;

	dsp_decode_brr( v, &v->owed_brr [i], owed - i );

	v->owed     = 0;
	v->owed_kon = 0;
}

/* Samples are played again and again, and a group that was decoded with the same two
 * samples before it gives the same.  So the results are kept, and each has the one
 * that came after it the last time.  Mostly that is the one that is needed, and it
 * does not have to be looked for. */
#define BRR_KEPT	8192	/* powers of 2 */
#define BRR_KEPT_WAYS	16384	/* 14 bits: the hash is shifted by 18 */

typedef struct
{
	uint32_t brr;           /* the header and the two bytes */
	uint32_t before;        /* the two samples */
	int16_t out [4];
	uint32_t next;
} brr_kept_t;

/* All zero is right as well: a group of zeros after zeros. */
static brr_kept_t brr_kept [BRR_KEPT];
static uint16_t brr_kept_at [BRR_KEPT_WAYS];
static uint32_t brr_kept_new;   /* where the next one goes, over the oldest */

/* When it is another one that comes now */
static S9X_NOINLINE_HOT uint32_t dsp_decode_other( dsp_voice_t* v, uint32_t brr, uint32_t before )
{
	const uint32_t group = brr & 0xFFFFFF;
	uint32_t hash = (group ^ (before << 7 | before >> 25)) * 0x9E3779B1u;
	uint32_t at;
	uint16_t *way;
	brr_kept_t *k;

	hash ^= hash >> 15;
	way   = &brr_kept_at [(hash * 0x85EBCA77u) >> 18];
	at    = *way;
	k     = &brr_kept [at];
	if ( k->brr != group || k->before != before )
	{
		at   = brr_kept_new;
		brr_kept_new = (at + 1) & (BRR_KEPT - 1);
		*way = (uint16_t) at;
		dsp_decode_brr( v, &brr, 1 );
		k         = &brr_kept [at];
		k->brr    = group;
		k->before = before;
		k->next   = brr_kept_new; /* most likely */
		memcpy( k->out, &v->buf [brr >> 24], sizeof k->out );
	}
	brr_kept [v->brr_last].next = at;
	return at;
}

/* Decodes one group of a voice that is heard. */
static INLINE void dsp_decode_one( dsp_voice_t* v, uint32_t brr )
{
	int16_t *const pos = &v->buf [brr >> 24];
	uint32_t at = brr_kept [v->brr_last].next;
	uint32_t before;
	const brr_kept_t *k = &brr_kept [at];

	memcpy( &before, &pos [BRR_BUF_SIZE - 2], sizeof before );
	if ( k->brr != (brr & 0xFFFFFF) || k->before != before )
	{
		at = dsp_decode_other( v, brr, before );
		k  = &brr_kept [at];
	}
	v->brr_last = (int) at;
	memcpy( pos, k->out, sizeof k->out );
	memcpy( &pos [BRR_BUF_SIZE], k->out, sizeof k->out );
}

/* A silent voice goes round and round the loop of its sample, and what it owes is
 * the same each time.  What the same groups leave only depends on the two samples
 * before them, which come back as well: the filters end up in a cycle that is a few
 * rounds long.  So that is kept for the groups that a loop has, in as many parts as
 * it takes. */
#define BRR_LOOP_PARTS	4
#define BRR_LOOP_LEAST	32	/* so many groups, if the loop is a short one */
#define BRR_LOOP_WAYS	64	/* results for one part, a power of 2 */

typedef struct
{
	uint32_t before;                /* the two samples */
	uint32_t groups;                /* those that it is for, or 0 */
	int16_t last [BRR_BUF_SIZE];    /* what is in the buffer after it, oldest first */
} brr_result_t;

typedef struct
{
	uint32_t brr [BRR_OWED_MAX];
	uint32_t groups;                /* goes up when they are others */
	int count;
	brr_result_t results [BRR_LOOP_WAYS];
} brr_loop_t;

static brr_loop_t brr_loops [VOICE_COUNT] [BRR_LOOP_PARTS];

/* Settles what a silent voice owes, from where its sample loops or from the last
 * time that there was no more room.  Those are never less than three groups. */
static void dsp_settle_silent( dsp_voice_t* v )
{
	brr_loop_t *l;
	brr_result_t *r;
	const int owed = v->owed;
	const uint32_t *const last = &v->owed_brr [owed - BRR_BUF_SIZE / 4];
	const int16_t *const buf   = &v->buf [v->owed_brr [0] >> 24];
	uint32_t before, other;
	int i;

	if ( v->owed_kon || v->owed_part >= BRR_LOOP_PARTS )
	{
		dsp_settle_brr( v );
		return;
	}

	l      = &brr_loops [(v->regs - dsp_m.regs) >> 4] [v->owed_part];
	before = (uint32_t) (uint16_t) buf [BRR_BUF_SIZE - 1] << 16 | (uint16_t) buf [BRR_BUF_SIZE - 2];
	r      = &l->results [(before * 0x9E3779B1u) >> 16 & (BRR_LOOP_WAYS - 1)];

	/* the same but for where they are in the buffer? */
	other = l->count ^ owed;
	for ( i = 0; i < owed; i++ )
		other |= (l->brr [i] ^ v->owed_brr [i]) << 8;
	if ( other )
	{
		l->count = owed;
		l->groups++;
		memcpy( l->brr, v->owed_brr, owed * sizeof l->brr [0] );
	}
	else if ( r->groups == l->groups && r->before == before )
	{
		for ( i = 0; i < BRR_BUF_SIZE / 4; i++ )
		{
			int16_t *const to = &v->buf [last [i] >> 24];

			memcpy( to, &r->last [i * 4], 4 * sizeof to [0] );
			memcpy( to + BRR_BUF_SIZE, &r->last [i * 4], 4 * sizeof to [0] );
		}
		v->owed = 0;
		return;
	}

	dsp_settle_brr( v );
	r->before = before;
	r->groups = l->groups;
	for ( i = 0; i < BRR_BUF_SIZE / 4; i++ )
		memcpy( &r->last [i * 4], &v->buf [last [i] >> 24], 4 * sizeof r->last [0] );
}

/* Voices */

/* A sample is 32 clocks, and dsp_run is only ever asked for whole ones,
 * so no register changes while one is worked out.  The hardware overlaps
 * its voices, starting on the next before the last is done; without
 * anything changing in between, that is the same as one voice after the
 * other, and what a voice hands on stays in registers.
 *
 * The order of the reads and writes of RAM is the hardware's.  An echo
 * buffer can lie over samples, or over the directory. */

typedef struct
{
	int next_addr;  /* from the directory: loop, or start during KON */
	int adsr0;
	int pitch;
	int header;
	int brr_byte;
} dsp_fetch_t;

/* Where in the directory each voice's sample is.  The address is worked out
 * two voices ahead on the hardware, so the first two after voice 0 have theirs
 * from the sample before this one. */
typedef struct
{
	int page;       /* the directory */
	int first;      /* for voice 1 */
	int second;     /* for voice 2 */
} dsp_dir_t;

/* Reads the start of a voice's sample, or its loop.  Only a few of the voices
 * need it at a time, and nothing writes to RAM before the last of them is
 * done, so it is read when it is needed. */
static INLINE int dsp_dir_read( const dsp_voice_t *v, const dsp_dir_t *dir, int loop )
{
	int addr = dir->page + v->regs [V_SRCN] * 4;
	if ( v->vbit <= 4 )
		addr = v->vbit == 2 ? dir->first : dir->second;
	return GET_LE16( &dsp_m.ram [(addr & 0xFFFF) + loop] );
}

#define DSP_VOICE_PITCH( v ) \
	((v)->regs [V_PITCHL] | ((v)->regs [V_PITCHH] & 0x3F) << 8)

/* What voice 0 reads from RAM before its sample: the echo is written between
 * that and the rest of it.  The others have dir instead, and read their
 * header here and what else they need on the way. */
#define DSP_VOICE_FETCH( f, v, dir_addr ) \
{ \
	const uint8_t *entry_ = &dsp_m.ram [(dir_addr) & 0xFFFF]; \
	if ( !(v)->kon_delay ) \
		entry_ += 2; \
	(f).next_addr = GET_LE16( entry_ ); \
	(f).adsr0     = (v)->regs [V_ADSR0]; \
	(f).brr_byte  = dsp_m.ram [((v)->brr_addr + (v)->brr_offset) & 0xFFFF]; \
	(f).header    = dsp_m.ram [(v)->brr_addr]; \
}

/* Decodes four more samples if the voice has got that far, and applies
 * the pitch.  Nobody hears a silent voice, so it only takes note of what
 * was read and owes the rest: the groups matter again after KON, whose
 * first filter can reach back to them, and in save states.
 *
 * Returns the voice's bit if it went on to another block from the end of
 * its sample. */
static S9X_ALWAYS_INLINE int dsp_voice_advance( dsp_voice_t* v, dsp_fetch_t *f, const dsp_dir_t *dir, int loop, int silent )
{
	int looped     = 0;
	int interp_pos = v->interp_pos;

	if ( interp_pos >= 0x4000 )
	{
		uint32_t brr;

		if ( dir )
			f->brr_byte = dsp_m.ram [(v->brr_addr + v->brr_offset) & 0xFFFF];
		brr = (uint32_t) v->buf_pos << 24 | (uint32_t) f->header << 16 |
			(uint32_t) f->brr_byte << 8 |
			dsp_m.ram [(v->brr_addr + v->brr_offset + 1) & 0xFFFF];

		if ( (v->buf_pos += 4) >= BRR_BUF_SIZE )
			v->buf_pos = 0;

		if ( silent )
		{
			uint32_t *const last = &v->owed_brr [v->owed++];

			*last = brr;
			/* As in dsp_settle_brr: what came before is not needed. */
			if ( v->owed - 3 >= v->owed_kon && !BRR_FILTER( last [-2] ) )
			{
				v->owed_brr [0] = last [-2];
				v->owed_brr [1] = last [-1];
				v->owed_brr [2] = brr;
				v->owed         = 3;
				v->owed_kon     = 0;
			}
			else if ( v->owed == BRR_OWED_MAX )
			{
				dsp_settle_silent( v );
				v->owed_part++;
			}
		}
		else
			dsp_decode_one( v, brr );

		if ( (v->brr_offset += 2) >= BRR_BLOCK_SIZE )
		{
			/* Start decoding next BRR block */
			v->brr_addr = (v->brr_addr + BRR_BLOCK_SIZE) & 0xFFFF;
			if ( f->header & 1 )
			{
				v->brr_addr = dir ? dsp_dir_read( v, dir, loop ) : f->next_addr;
				looped      = v->vbit;

				/* From here it is as it was the last time.  A filter 0 at
				 * the front keeps it from growing in the end. */
				if ( silent && (!v->owed || (v->owed >= BRR_LOOP_LEAST && BRR_FILTER( v->owed_brr [0] ))) )
				{
					if ( v->owed )
						dsp_settle_silent( v );
					v->owed_part = 0;
				}
			}
			v->brr_offset = 1;
		}
	}

	/* Keep from getting too far ahead (when using pitch modulation) */
	interp_pos    = (interp_pos & 0x3FFF) + f->pitch;
	v->interp_pos = interp_pos > 0x7FFF ? 0x7FFF : interp_pos;
	return looped;
}

/* Runs a voice for a sample.  Returns its output, and sets looped to its
 * bit if it went on to another block from the end of its sample. */
static S9X_ALWAYS_INLINE int dsp_voice_run( dsp_voice_t* v, dsp_fetch_t *f, const dsp_dir_t *dir, int prev_output, int *looped, int *rate )
{
	int output, silent;
	int env       = v->env;
	int kon_delay = v->kon_delay;
	const int loop = kon_delay ? 0 : 2;
	const int vbit = v->vbit;

	/* Pitch modulation using previous voice's output */
	if ( dsp_m.t_pmon & vbit )
		f->pitch += ((prev_output >> 5) * f->pitch) >> 10;

	if ( kon_delay )
	{
		/* Get ready to start BRR decoding on next sample */
		if ( kon_delay == 5 )
		{
			v->brr_addr    = dir ? dsp_dir_read( v, dir, loop ) : f->next_addr;
			v->brr_offset  = 1;
			v->buf_pos     = 0;
			f->header      = 0; /* header is ignored on this sample */
			v->owed_kon    = v->owed;
		}

		/* Envelope is never run during KON */
		env           = 0;
		v->env        = 0;
		v->hidden_env = 0;

		/* Disable BRR decoding until last three samples */
		v->kon_delay  = --kon_delay;
		v->interp_pos = (kon_delay & 3) ? 0x4000 : 0;

		/* Pitch is never added during KON */
		f->pitch = 0;
	}

	/* A silent voice is silent whatever it plays: unused ones, released
	 * ones and those still in KON.  Any other way of working out the
	 * sample gives something that is multiplied by zero. */
	output = 0;
	silent = !env;
	if ( !silent )
	{
		if ( v->owed )
			dsp_settle_brr( v );

		if ( dsp_m.t_non & vbit )
			output = (int16_t) (dsp_m.noise * 2);
		else if ( dsp_interp_mode == DSP_INTERP_GAUSSIAN )
			output = dsp_interpolate( v );
		else if ( dsp_interp_mode == DSP_INTERP_CUBIC )
			output = dsp_interpolate_cubic( v );
		else
			output = dsp_interpolate_sinc( v );

		/* Apply envelope */
		output = (output * env) >> 11 & ~1;
	}
	v->t_envx_out = (uint8_t) (env >> 4);

	/* Immediate silence due to end of sample or soft reset */
	if ( dsp_m.regs[R_FLG] & 0x80 || (f->header & 3) == 1 )
	{
		v->env_mode = ENV_RELEASE;
		v->env      = 0;
	}

	if ( dsp_m.every_other_sample )
	{
		/* KOFF */
		if ( dsp_m.t_koff & vbit )
			v->env_mode = ENV_RELEASE;

		/* KON */
		if ( dsp_m.kon & vbit )
		{
			v->kon_delay = kon_delay = 5;
			v->env_mode  = ENV_ATTACK;
		}
	}

	/* Run envelope for next sample */
	*rate = 0;
	if ( !kon_delay )
	{
		if ( v->env_mode == ENV_RELEASE ) /* 60% */
		{
			env    = v->env - 0x8;
			v->env = env < 0 ? 0 : env;
		}
		else
			*rate = dsp_run_envelope( v, f->adsr0 );
	}

	*looped = dsp_voice_advance( v, f, dir, loop, silent );
	return output;
}

/* A voice that has been released and has faded out stays silent until
 * KON, and only moves on through its sample. */
#define DSP_VOICE_IDLE( v, kon ) \
	(!((v)->env | (v)->kon_delay | (v)->env_mode) && !((kon) & (v)->vbit))

/* The output and the echo of all voices but the first, left and right of
 * each.  A voice never fills sixteen bits, so that adding with saturation is
 * the clamp after each one. */
#if defined(__SSE2__)
typedef __m128i dsp_mix_t;

#define DSP_MIX_LOAD( mix, ml, mr, el, er ) \
	(mix) = _mm_unpacklo_epi32( _mm_cvtsi32_si128( (int) ((uint32_t) (mr) << 16 | (uint16_t) (ml)) ), \
			_mm_cvtsi32_si128( (int) ((uint32_t) (er) << 16 | (uint16_t) (el)) ) )

#define DSP_MIX_STORE( mix, ml, mr, el, er ) \
{ \
	int lr_ = _mm_cvtsi128_si32( mix ); \
	ml  = (int16_t) lr_; \
	mr  = lr_ >> 16; \
	lr_ = _mm_cvtsi128_si32( _mm_srli_si128( mix, 4 ) ); \
	el  = (int16_t) lr_; \
	er  = lr_ >> 16; \
}

static S9X_ALWAYS_INLINE __m128i dsp_mix_add( __m128i mix, const dsp_voice_t *v, int output )
{
	/* sign-extended, and the echo only if it is on */
	__m128i vol = _mm_cvtsi32_si128( v->regs [V_VOLL] << 8 | (int) ((uint32_t) v->regs [V_VOLR] << 24) );
	__m128i out = _mm_shufflelo_epi16( _mm_cvtsi32_si128( output ), 0 );
	__m128i lo, hi;

	vol = _mm_srai_epi16( vol, 8 );
	if ( dsp_m.t_eon & v->vbit )
		vol = _mm_unpacklo_epi32( vol, vol );
	lo  = _mm_mullo_epi16( out, vol );
	hi  = _mm_mulhi_epi16( out, vol );
	return _mm_adds_epi16( mix, _mm_or_si128( _mm_srli_epi16( lo, 7 ), _mm_slli_epi16( hi, 9 ) ) );
}
#define DSP_MIX_ADD( mix, v, output )	(mix) = dsp_mix_add( mix, v, output )

#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
typedef int16x4_t dsp_mix_t;

#define DSP_MIX_LOAD( mix, ml, mr, el, er ) \
{ \
	(mix) = vdup_n_s16( (int16_t) (ml) ); \
	(mix) = vset_lane_s16( (int16_t) (mr), mix, 1 ); \
	(mix) = vset_lane_s16( (int16_t) (el), mix, 2 ); \
	(mix) = vset_lane_s16( (int16_t) (er), mix, 3 ); \
}

#define DSP_MIX_STORE( mix, ml, mr, el, er ) \
{ \
	ml = vget_lane_s16( mix, 0 ); \
	mr = vget_lane_s16( mix, 1 ); \
	el = vget_lane_s16( mix, 2 ); \
	er = vget_lane_s16( mix, 3 ); \
}

static S9X_ALWAYS_INLINE int16x4_t dsp_mix_add( int16x4_t mix, const dsp_voice_t *v, int output )
{
	const uint32_t lr = (uint16_t) (int8_t) v->regs [V_VOLL] | (uint32_t) (int8_t) v->regs [V_VOLR] << 16;
	int16x4_t vol = vreinterpret_s16_u32( vset_lane_u32( (dsp_m.t_eon & v->vbit) ? lr : 0, vdup_n_u32( lr ), 1 ) );

	return vqadd_s16( mix, vshrn_n_s32( vmull_n_s16( vol, (int16_t) output ), 7 ) );
}
#define DSP_MIX_ADD( mix, v, output )	(mix) = dsp_mix_add( mix, v, output )

#else
typedef struct
{
	int ml, mr, el, er;
} dsp_mix_t;

#define DSP_MIX_LOAD( mix, l, r, l_, r_ ) \
	((mix).ml = (l), (mix).mr = (r), (mix).el = (l_), (mix).er = (r_))
#define DSP_MIX_STORE( mix, l, r, l_, r_ ) \
	((l) = (mix).ml, (r) = (mix).mr, (l_) = (mix).el, (r_) = (mix).er)
#define DSP_MIX_ADD( mix, v, output ) \
{ \
	DSP_VOICE_OUTPUT( v, 0, output, (mix).ml, (mix).el ); \
	DSP_VOICE_OUTPUT( v, 1, output, (mix).mr, (mix).er ); \
}
#endif

/* Applies a voice's volume on one side, and adds it to the output and to
 * the echo. */
#define DSP_VOICE_OUTPUT( v, ch, output, main_out, echo_out ) \
{ \
	int amp_ = ((output) * (int8_t) (v)->regs [V_VOLL + (ch)]) >> 7; \
	main_out += amp_; \
	CLAMP16( main_out ); \
	if ( dsp_m.t_eon & (v)->vbit ) \
	{ \
		echo_out += amp_; \
		CLAMP16( echo_out ); \
	} \
}

/* Echo */

/* Reads one side of the echo buffer. */
static INLINE int dsp_echo_read( int addr, int ch )
{
	const uint8_t *ptr = &dsp_m.ram [addr + ch * 2];
	if ( addr >= 0xffc0 && dsp_m.rom_enabled )
		ptr = &dsp_m.hi_ram [addr + ch * 2 - 0xffc0];
	return ((int16_t) GET_LE16( ptr )) >> 1;
}

static INLINE void dsp_echo_write( int addr, int ch, int data )
{
	uint8_t *ptr = &dsp_m.ram [addr + ch * 2];
	SET_LE16( ptr, data );
	if ( addr >= 0xffc0 )
	{
		SET_LE16( &dsp_m.hi_ram [addr + ch * 2 - 0xffc0], data );
		if ( dsp_m.rom_enabled )
			SET_LE16( ptr, GET_LE16( &dsp_m.rom [addr + ch * 2 - 0xffc0] ) );
	}
}

/* The eight taps on both sides.  Each is shifted down by itself, the
 * oldest seven wrap around and the newest is clamped.  Sixteen bits are
 * enough all the way: the shifted product only ever counts modulo 2^16.
 *
 * The newest pair comes in l and r and is put into the history here, twice,
 * which simplifies wrap-around.  The vectors take it from the registers: a
 * load over what was just stored in parts would wait for it. */
static INLINE void dsp_echo_fir( int16_t (*hist) [2], int l, int r, int *in_l, int *in_r )
{
#if defined(__SSE2__)
	__m128i h0 = _mm_loadu_si128( (const __m128i *) hist [1] );
	__m128i h1 = _mm_loadu_si128( (const __m128i *) hist [5] );
	__m128i c0 = _mm_loadu_si128( (const __m128i *) dsp_m.fir [0] );
	__m128i c1 = _mm_loadu_si128( (const __m128i *) dsp_m.fir [4] );
	__m128i h7 = _mm_cvtsi32_si128( (int) ((uint32_t) r << 16 | (uint16_t) l) );
	__m128i c7 = _mm_srli_si128( c1, 12 );
	__m128i p0 = _mm_or_si128( _mm_srli_epi16( _mm_mullo_epi16( h0, c0 ), 6 ),
			_mm_slli_epi16( _mm_mulhi_epi16( h0, c0 ), 10 ) );
	__m128i p1 = _mm_or_si128( _mm_srli_epi16( _mm_mullo_epi16( h1, c1 ), 6 ),
			_mm_slli_epi16( _mm_mulhi_epi16( h1, c1 ), 10 ) );
	__m128i p7 = _mm_or_si128( _mm_srli_epi16( _mm_mullo_epi16( h7, c7 ), 6 ),
			_mm_slli_epi16( _mm_mulhi_epi16( h7, c7 ), 10 ) );
	__m128i s  = _mm_add_epi16( p0, _mm_slli_si128( p1, 4 ) );
	int     lr = _mm_cvtsi128_si32( h7 );

	memcpy( hist [0], &lr, sizeof lr );
	memcpy( hist [ECHO_HIST_SIZE], &lr, sizeof lr );

	s     = _mm_add_epi16( s, _mm_srli_si128( s, 8 ) );
	s     = _mm_add_epi16( s, _mm_srli_si128( s, 4 ) );
	s     = _mm_adds_epi16( s, p7 );
	lr    = _mm_cvtsi128_si32( s );
	*in_l = (int16_t) lr & ~1;
	*in_r = (lr >> 16) & ~1;
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
	int16x8_t h0 = vld1q_s16( hist [1] );
	int16x8_t h1 = vld1q_s16( hist [5] );
	int16x8_t c0 = vld1q_s16( dsp_m.fir [0] );
	int16x8_t c1 = vld1q_s16( dsp_m.fir [4] );
	int16x4_t h7 = vset_lane_s16( (int16_t) r, vdup_n_s16( (int16_t) l ), 1 );
	int16x4_t c7 = vext_s16( vget_high_s16( c1 ), vget_high_s16( c1 ), 2 );
	int16x4_t s  = vshrn_n_s32( vmull_s16( vget_low_s16( h0 ), vget_low_s16( c0 ) ), 6 );
	int16x4_t p6 = vshrn_n_s32( vmull_s16( vget_high_s16( h1 ), vget_high_s16( c1 ) ), 6 );
	int16x4_t p7 = vshrn_n_s32( vmull_s16( h7, c7 ), 6 );

	s     = vadd_s16( s, vshrn_n_s32( vmull_s16( vget_high_s16( h0 ), vget_high_s16( c0 ) ), 6 ) );
	s     = vadd_s16( s, vshrn_n_s32( vmull_s16( vget_low_s16( h1 ), vget_low_s16( c1 ) ), 6 ) );
	s     = vadd_s16( s, vext_s16( s, s, 2 ) );
	s     = vqadd_s16( vadd_s16( s, p6 ), p7 );

	hist [0] [0] = hist [ECHO_HIST_SIZE] [0] = (int16_t) l;
	hist [0] [1] = hist [ECHO_HIST_SIZE] [1] = (int16_t) r;
	*in_l = vget_lane_s16( s, 0 ) & ~1;
	*in_r = vget_lane_s16( s, 1 ) & ~1;
#else
	int ch;
	hist [0] [0] = hist [ECHO_HIST_SIZE] [0] = (int16_t) l;
	hist [0] [1] = hist [ECHO_HIST_SIZE] [1] = (int16_t) r;
	for ( ch = 0; ch < 2; ch++ )
	{
		int i;
		int s = 0;
		for ( i = 0; i < ECHO_HIST_SIZE - 1; i++ )
			s += (hist [i + 1] [ch] * dsp_m.fir [i] [ch]) >> 6;
		s  = (int16_t) s;
		s += (int16_t) ((hist [8] [ch] * dsp_m.fir [7] [ch]) >> 6);
		CLAMP16( s );
		*(ch ? in_r : in_l) = s & ~1;
	}
#endif
}

/* The coefficient a register holds, for both sides. */
#define DSP_SET_FIR( i ) \
	(dsp_m.fir [i] [0] = dsp_m.fir [i] [1] = (int8_t) dsp_m.regs [R_FIR + (i) * 0x10])

#define ECHO_OUTPUT( main, in, ch ) \
	((int16_t) (((main) * (int8_t) dsp_m.regs [R_MVOLL + (ch) * 0x10]) >> 7) + \
	 (int16_t) (((in)   * (int8_t) dsp_m.regs [R_EVOLL + (ch) * 0x10]) >> 7))

#define ECHO_FEEDBACK( out, in ) \
{ \
	out += (int16_t) (((in) * (int8_t) dsp_m.regs [R_EFB]) >> 7); \
	CLAMP16( out ); \
	out &= ~1; \
}

/* The echo of a sample, and its way out.  The next one is in the buffer. */
static S9X_ALWAYS_INLINE short *dsp_echo_run( int main_l, int main_r, int echo_l, int echo_r, int flg, short *out, int *in_l, int *in_r )
{
	const int echo_addr = (dsp_m.t_esa * 0x100 + dsp_m.echo_offset) & 0xFFFF;
	int16_t (*hist) [2] = dsp_m.echo_hist_pos + 1;

	if ( hist >= &dsp_m.echo_hist [ECHO_HIST_SIZE] )
		hist = dsp_m.echo_hist;
	dsp_m.echo_hist_pos = hist;

	dsp_echo_fir( hist, dsp_echo_read( echo_addr, 0 ), dsp_echo_read( echo_addr, 1 ), in_l, in_r );

	main_l = ECHO_OUTPUT( main_l, *in_l, 0 );
	main_r = ECHO_OUTPUT( main_r, *in_r, 1 );
	CLAMP16( main_l );
	CLAMP16( main_r );
	if ( flg & 0x40 )
		main_l = main_r = 0;

	/* A frame can hold more than the buffer does: Top Gear 3000 has
	 * some of about five times the usual length.  What does not fit
	 * is dropped. */
	if ( out + 2 <= dsp_m.out_end )
	{
		out [0] = (short) main_l;
		out [1] = (short) main_r;
		out += 2;
	}

	if ( !dsp_m.echo_offset )
		dsp_m.echo_length = (dsp_m.regs [R_EDL] & 0x0F) * 0x800;
	dsp_m.echo_offset += 4;
	if ( dsp_m.echo_offset >= dsp_m.echo_length )
		dsp_m.echo_offset = 0;

	if ( !(flg & 0x20) )
	{
		ECHO_FEEDBACK( echo_l, *in_l );
		ECHO_FEEDBACK( echo_r, *in_r );
		dsp_echo_write( echo_addr, 0, echo_l );
		dsp_echo_write( echo_addr, 1, echo_r );
	}
	return out;
}

/* Runs for many samples.
 *
 * With no registers written in between, and no KON on its way, what the voices do
 * depends on nothing but themselves and the output of the one before, for pitch
 * modulation.  So each goes through all of the samples at once.  It stays on its
 * four decoded samples and at its envelope for a while, which leaves only the
 * interpolation to do for each.  Then the outputs are mixed, and the echo is last.
 *
 * That is the hardware's order only if the echo writes nothing that a voice reads.
 * Where it could, all is put back and done sample by sample. */
#define DSP_BLOCK	64	/* the most samples at once */
#define DSP_BLOCK_MIN	5	/* and the least */

typedef struct
{
	int count;
	int counter;              /* for the first sample */
	int echo_at, echo_bytes;  /* what the echo writes to */
	dsp_dir_t dir;
	int looped;               /* voices that went on from their end */
	int16_t noise [DSP_BLOCK + 1];
} dsp_block_t;

/* Is any of a voice's nine bytes, or its entry in the directory, in the echo? */
#define DSP_IN_ECHO( b, addr ) \
	((((addr) + 8 - (b)->echo_at) & 0xFFFF) < (b)->echo_bytes + 8)

/* The samples up to the one that also goes on to the next four */
#define DSP_BLOCK_OUTPUT( value ) \
	for ( ;; ) \
	{ \
		*o++ = (int16_t) (value); \
		m--; \
		if ( v->interp_pos >= 0x4000 ) \
		{ \
			on = 1; \
			break; \
		} \
		v->interp_pos += pitch; \
		env           -= step; \
		if ( !m ) \
			break; \
	}

#ifdef DSP_VEC
/* The same with dsp_interpolate, two samples at a time as far as that goes. */
#define DSP_BLOCK_GAUSS( output, count, on ) \
{ \
	const int16_t *const buf_ = &v->buf [v->buf_pos]; \
	const int first_ = count; \
	int pos_ = v->interp_pos; \
	int16_t envs_ [8]; \
	dsp_vec_t env_, step_; \
	memset( envs_, 0, sizeof envs_ ); \
	envs_ [0] = (int16_t) env; \
	envs_ [4] = (int16_t) (env - step); \
	env_  = DSP_VEC_LOAD( envs_ ); \
	step_ = DSP_VEC_ALL( -2 * step ); \
	while ( count >= 2 && pos_ < 0x4000 ) \
	{ \
		const int next_ = pos_ + pitch; \
		const dsp_vec_t p_ = DSP_VEC_MUL( \
				DSP_VEC_LOAD_2( &buf_ [pos_ >> 12], &buf_ [next_ >> 12] ), \
				DSP_VEC_LOAD_2( gauss_phase [pos_ >> 4 & 0xFF], gauss_phase [next_ >> 4 & 0xFF] ), 11 ); \
		dsp_vec_t s_ = DSP_VEC_ADD( p_, DSP_VEC_DOWN( p_, 16 ) ); \
		s_    = DSP_VEC_ADD( s_, DSP_VEC_DOWN( p_, 32 ) ); \
		s_    = DSP_VEC_ADDS( s_, DSP_VEC_DOWN( p_, 48 ) ); \
		s_    = DSP_VEC_MUL( DSP_VEC_EVEN( s_ ), env_, 11 ); \
		env_  = DSP_VEC_ADD( env_, step_ ); \
		output [0] = (int16_t) (DSP_VEC_GET( s_, 0 ) & ~1); \
		output [1] = (int16_t) (DSP_VEC_GET( s_, 4 ) & ~1); \
		output += 2; \
		count  -= 2; \
		pos_ = next_; \
		if ( next_ >= 0x4000 ) \
		{ \
			on   = 1; \
			env += step; /* that one is for the caller */ \
			break; \
		} \
		pos_ += pitch; \
	} \
	env -= (first_ - count) * step; \
	v->interp_pos = pos_; \
	if ( count && !on ) \
		DSP_BLOCK_OUTPUT( (dsp_interpolate( v ) * env) >> 11 & ~1 ) \
}
#else
#define DSP_BLOCK_GAUSS( output, count, on ) \
	DSP_BLOCK_OUTPUT( (dsp_interpolate( v ) * env) >> 11 & ~1 )
#endif

/* Runs one voice for some samples, the first of which has this number in the block.
 * 0 if the echo is in the way, and 2 if it was silent for all of it. */
static int dsp_block_voice( dsp_block_t *b, dsp_voice_t *v, int first, const int16_t *prev, int16_t *out, int count )
{
	const int pitch = DSP_VOICE_PITCH( v );
	const int adsr0 = v->regs [V_ADSR0];
	const int slow  = (dsp_m.t_pmon | dsp_m.t_non) & v->vbit;
	int16_t *o      = out;
	int16_t *const end = out + count;
	int quiet = 0; /* for so many samples the envelope stays as it is */
	int block = v->brr_addr;

	if ( DSP_IN_ECHO( b, block ) || DSP_IN_ECHO( b, b->dir.page + v->regs [V_SRCN] * 4 ) )
		return 0;

	while ( o < end )
	{
		dsp_fetch_t g;

		if ( !(v->env | v->env_mode) && !(dsp_m.t_pmon & v->vbit) )
		{
			/* Silent from here on: it only moves on through its sample. */
			int m = (int) (end - o);
			const int all = (o == out) ? 2 : 1;

			memset( o, 0, m * sizeof *o );
			v->t_envx_out = 0;
			if ( !pitch && v->interp_pos < 0x4000 )
				return all;
			do
			{
				if ( v->interp_pos < 0x4000 )
				{
					v->interp_pos += pitch;
					continue;
				}
				g.pitch  = pitch;
				g.header = dsp_m.ram [v->brr_addr];
				b->looped |= dsp_voice_advance( v, &g, &b->dir, 2, 1 );
				if ( v->brr_addr != block )
				{
					block = v->brr_addr;
					if ( DSP_IN_ECHO( b, block ) )
						return 0;
				}
			} while ( --m );
			return all;
		}

		/* A released voice that is not at its end fades out by itself. */
		if ( !v->env_mode && v->env && (dsp_m.ram [block] & 3) != 1 )
			quiet = (v->env + 7) >> 3;

		if ( quiet && !slow )
		{
			const int step = v->env_mode ? 0 : 8;
			const int silent = !v->env;
			int env = v->env;
			int m   = (int) (end - o);

			if ( m > quiet )
				m = quiet;
			quiet -= m;
			if ( v->owed && !silent )
				dsp_settle_brr( v );
			do
			{
				int on = 0;

				if ( silent )
					DSP_BLOCK_OUTPUT( 0 )
				else if ( dsp_interp_mode == DSP_INTERP_GAUSSIAN )
					DSP_BLOCK_GAUSS( o, m, on )
				else if ( dsp_interp_mode == DSP_INTERP_CUBIC )
					DSP_BLOCK_OUTPUT( (dsp_interpolate_cubic( v ) * env) >> 11 & ~1 )
				else
					DSP_BLOCK_OUTPUT( (dsp_interpolate_sinc( v ) * env) >> 11 & ~1 )
				if ( !on )
					break;

				env     -= step;
				g.pitch  = pitch;
				g.header = dsp_m.ram [block];
				b->looped |= dsp_voice_advance( v, &g, &b->dir, 2, silent );
				if ( v->brr_addr != block )
				{
					block = v->brr_addr;
					if ( DSP_IN_ECHO( b, block ) )
						return 0;
					if ( (dsp_m.ram [block] & 3) == 1 )
					{
						/* The next sample is its last. */
						quiet = 0;
						break;
					}
				}
			} while ( m );
			v->t_envx_out = (uint8_t) ((env + step) >> 4);
			v->env        = env < 0 ? 0 : env;
			continue;
		}

		/* One sample, as it is done by itself */
		{
			const int k      = (int) (o - out) + first;
			const int env    = v->env;
			const int mode   = v->env_mode;
			const int hidden = v->hidden_env;
			int looped, rate;

			dsp_m.counter = b->counter - k;
			if ( dsp_m.counter < 0 )
				dsp_m.counter += COUNTER_RANGE;
			dsp_m.noise   = b->noise [k];

			g.pitch  = pitch;
			g.header = dsp_m.ram [block];
			g.adsr0  = adsr0;
			*o = (int16_t) dsp_voice_run( v, &g, &b->dir, prev ? prev [o - out] : 0, &looped, &rate );
			o++;
			b->looped |= looped;
			quiet = 0;
			if ( v->brr_addr != block )
			{
				block = v->brr_addr;
				if ( DSP_IN_ECHO( b, block ) )
					return 0;
				if ( (dsp_m.ram [block] & 3) == 1 )
					continue;
			}

			/* If the envelope did not change it stays until it fires, or if it
			 * just did, for good.  With GAIN there is a mode that also goes by
			 * hidden_env. */
			if ( mode != ENV_RELEASE && env == v->env && mode == v->env_mode
					&& (hidden == v->hidden_env || (adsr0 & 0x80) || v->regs [V_GAIN] < 0xE0) )
			{
				quiet = dsp_counter_wait( dsp_m.counter, rate );
				quiet = quiet ? quiet - 1 : DSP_NEVER;
			}
		}
	}
	return 1;
}

/* Adds a voice's output on one side, and to the echo if there is one. */
static void dsp_block_mix( int16_t *mix, int16_t *echo, const int16_t *out, int volume, int count )
{
	int i = 0;

#ifdef DSP_VEC
	const dsp_vec_t vol = DSP_VEC_ALL( volume );

	if ( echo )
		for ( ; i < count; i += 8 )
		{
			const dsp_vec_t amp = DSP_VEC_MUL( DSP_VEC_LOAD( &out [i] ), vol, 7 );

			DSP_VEC_STORE( &mix [i], DSP_VEC_ADDS( DSP_VEC_LOAD( &mix [i] ), amp ) );
			DSP_VEC_STORE( &echo [i], DSP_VEC_ADDS( DSP_VEC_LOAD( &echo [i] ), amp ) );
		}
	else
		for ( ; i < count; i += 8 )
			DSP_VEC_STORE( &mix [i], DSP_VEC_ADDS( DSP_VEC_LOAD( &mix [i] ),
						DSP_VEC_MUL( DSP_VEC_LOAD( &out [i] ), vol, 7 ) ) );
#else
	for ( ; i < count; i++ )
	{
		const int amp = (out [i] * volume) >> 7;
		int sum = mix [i] + amp;
		CLAMP16( sum );
		mix [i] = (int16_t) sum;
		if ( echo )
		{
			sum = echo [i] + amp;
			CLAMP16( sum );
			echo [i] = (int16_t) sum;
		}
	}
#endif
}

#ifdef DSP_VEC
/* dsp_echo_run for many samples, if there is room for all.  If they write to the
 * buffer as well they have to be in one piece of it, so that what they read is from
 * before all of that.  Returns where the output goes on, or NULL. */
static short *dsp_block_echo( const int16_t *main_l, const int16_t *main_r,
		const int16_t *echo_l, const int16_t *echo_r, int flg, short *out, int count )
{
	int16_t line [ECHO_HIST_SIZE - 1 + DSP_BLOCK + 8] [2]; /* seven from before, and these */
	int16_t back [DSP_BLOCK + 8] [2];
	int16_t sums [DSP_BLOCK + 8] [2];
	dsp_vec_t fir [ECHO_HIST_SIZE];
	const dsp_vec_t mvol_l = DSP_VEC_ALL( (int8_t) dsp_m.regs [R_MVOLL] );
	const dsp_vec_t mvol_r = DSP_VEC_ALL( (int8_t) dsp_m.regs [R_MVOLR] );
	const dsp_vec_t evol_l = DSP_VEC_ALL( (int8_t) dsp_m.regs [R_EVOLL] );
	const dsp_vec_t evol_r = DSP_VEC_ALL( (int8_t) dsp_m.regs [R_EVOLR] );
	const dsp_vec_t efb    = DSP_VEC_ALL( (int8_t) dsp_m.regs [R_EFB] );
	dsp_vec_t mvol, evol, unused;
	const int page   = dsp_m.t_esa * 0x100;
	const int edl    = (dsp_m.regs [R_EDL] & 0x0F) * 0x800;
	int length = dsp_m.echo_offset ? dsp_m.echo_length : edl;
	int offset = dsp_m.echo_offset;
	int16_t (*hist) [2] = dsp_m.echo_hist_pos + 1;
	int i, k;

	if ( page + offset + 4 > 0xFFC0 || page + length > 0xFFC0 || page + edl > 0xFFC0
			|| out + count * 2 > dsp_m.out_end || (!(flg & 0x20) && offset + count * 4 > length) )
		return NULL;

	DSP_VEC_ZIP( mvol_l, mvol_r, mvol, unused );
	DSP_VEC_ZIP( evol_l, evol_r, evol, unused );
	(void) unused;

	if ( hist >= &dsp_m.echo_hist [ECHO_HIST_SIZE] )
		hist = dsp_m.echo_hist;
	memcpy( line [0], hist [1], (ECHO_HIST_SIZE - 1) * sizeof line [0] );
	for ( i = 0; i < count; i += k )
	{
		/* One at least: with a length of 0 it is the first again and again. */
		k = (length - offset) >> 2;
		if ( k > count - i )
			k = count - i;
		if ( k < 1 )
			k = 1;
		memcpy( line [ECHO_HIST_SIZE - 1 + i], &dsp_m.ram [page + offset], k * sizeof line [0] );
		if ( !offset )
			length = edl;
		offset += k * 4;
		if ( offset >= length )
		{
			offset = 0;
			if ( i + k < count )
				length = edl;
		}
	}
	for ( i = 0; i < ECHO_HIST_SIZE; i++ )
		fir [i] = DSP_VEC_ALL( dsp_m.fir [i] [0] );

	for ( i = 0; i < count; i += 4 )
	{
		int16_t (*const in) [2] = &line [i];
		dsp_vec_t s, newest, m, e, next;

		newest = DSP_VEC_HALF( DSP_VEC_LOAD( in [ECHO_HIST_SIZE - 1] ) );
		DSP_VEC_STORE( in [ECHO_HIST_SIZE - 1], newest );

		s = DSP_VEC_MUL( DSP_VEC_LOAD( in [0] ), fir [0], 6 );
		for ( k = 1; k < ECHO_HIST_SIZE - 1; k++ )
			s = DSP_VEC_ADD( s, DSP_VEC_MUL( DSP_VEC_LOAD( in [k] ), fir [k], 6 ) );
		s = DSP_VEC_EVEN( DSP_VEC_ADDS( s, DSP_VEC_MUL( newest, fir [ECHO_HIST_SIZE - 1], 6 ) ) );

		DSP_VEC_ZIP( DSP_VEC_LOAD( &main_l [i] ), DSP_VEC_LOAD( &main_r [i] ), m, next );
		DSP_VEC_STORE( sums [i], DSP_VEC_ADDS( DSP_VEC_MUL( m, mvol, 7 ), DSP_VEC_MUL( s, evol, 7 ) ) );

		DSP_VEC_ZIP( DSP_VEC_LOAD( &echo_l [i] ), DSP_VEC_LOAD( &echo_r [i] ), e, next );
		DSP_VEC_STORE( back [i], DSP_VEC_EVEN( DSP_VEC_ADDS( e, DSP_VEC_MUL( s, efb, 7 ) ) ) );
		(void) next;
	}

	if ( flg & 0x40 )
		memset( out, 0, count * sizeof sums [0] );
	else
		memcpy( out, sums, count * sizeof sums [0] );
	if ( !(flg & 0x20) )
		memcpy( &dsp_m.ram [page + dsp_m.echo_offset], back, count * sizeof back [0] );

	/* The last eight are the history of what comes next. */
	k = (int) (dsp_m.echo_hist_pos - dsp_m.echo_hist);
	for ( i = (count > ECHO_HIST_SIZE) ? count - ECHO_HIST_SIZE : 0; i < count; i++ )
	{
		const int to = (k + 1 + i) & (ECHO_HIST_SIZE - 1);
		memcpy( dsp_m.echo_hist [to], line [ECHO_HIST_SIZE - 1 + i], sizeof line [0] );
		memcpy( dsp_m.echo_hist [to + ECHO_HIST_SIZE], line [ECHO_HIST_SIZE - 1 + i], sizeof line [0] );
	}
	dsp_m.echo_hist_pos = &dsp_m.echo_hist [(k + count) & (ECHO_HIST_SIZE - 1)];

	dsp_m.echo_length = length;
	dsp_m.echo_offset = offset;
	return out + count * 2;
}
#endif

/* Runs up to this many samples and returns how many.  That is none if the echo is in
 * the way.  What is there for save states is left to the sample after them. */
/* The SPC700 mostly writes to the volume, the pitch and the envelope of a voice, and
 * the other voices have nothing to do with that.  So if the DSP is left behind it can
 * stay so: the write is kept, with how many samples were due before it, and the voice
 * comes to it at that sample.
 *
 * The register has the new value at once, as the SPC700 can read it. */
#define DSP_KEPT	64

static struct
{
	int count;
	int voices;             /* those that have any */
	int done;               /* samples of this run that are over */
	struct
	{
		uint8_t reg;
		uint8_t value;  /* the other one: what was there, or what will be */
		uint8_t there;
		uint8_t at;
	} write [DSP_KEPT];
} dsp_kept;

static INLINE void dsp_kept_swap( int i )
{
	uint8_t *const reg  = &dsp_m.regs [dsp_kept.write [i].reg];
	const uint8_t value = *reg;

	*reg = dsp_kept.write [i].value;
	dsp_kept.write [i].value = value;
	dsp_kept.write [i].there = !dsp_kept.write [i].there;
}

/* One voice of a block in pieces, between the writes to it, and its part of the sums.
 * 0 as from dsp_block_voice. */
static S9X_NOINLINE_HOT int dsp_block_pieces( dsp_block_t *b, dsp_voice_t *v, const int16_t *prev, int16_t *out,
		int16_t *main_l, int16_t *main_r, int16_t *echo_l, int16_t *echo_r )
{
	const int voice = (int) (v - dsp_m.voices);
	int at = 0, i = 0;

	while ( at < b->count )
	{
		int16_t piece [DSP_BLOCK + 8];
		int to = b->count, silent;

		for ( ; i < dsp_kept.count; i++ )
			if ( dsp_kept.write [i].reg >> 4 == voice && !dsp_kept.write [i].there )
			{
				const int then = dsp_kept.write [i].at - dsp_kept.done;

				if ( then > at )
				{
					if ( then < to )
						to = then;
					break;
				}
				dsp_kept_swap( i );
			}

		silent = dsp_block_voice( b, v, at, prev + at, out + at, to - at );
		if ( !silent )
			return 0;
		if ( silent != 2 )
		{
			/* The sums are done in eights, and get nothing after the end. */
			memset( piece, 0, sizeof piece );
			memcpy( piece, out + at, (to - at) * sizeof *out );
			dsp_block_mix( main_l + at, echo_l ? echo_l + at : NULL, piece, (int8_t) v->regs [V_VOLL], to - at );
			dsp_block_mix( main_r + at, echo_r ? echo_r + at : NULL, piece, (int8_t) v->regs [V_VOLR], to - at );
		}
		at = to;
	}
	return 1;
}

static int dsp_run_block( int count )
{
	static dsp_voice_t before [VOICE_COUNT];
	int16_t outs [2] [DSP_BLOCK + 8];
	int16_t main_l [DSP_BLOCK + 8], main_r [DSP_BLOCK + 8];
	int16_t echo_l [DSP_BLOCK + 8], echo_r [DSP_BLOCK + 8];
	dsp_block_t b;
	const int flg     = dsp_m.regs [R_FLG];
	const int counter = dsp_m.counter;
	const int noise   = dsp_m.noise;
	int endx, i, k, wait, sample, silent;
	int next = 0; /* what voice 0 leaves */
	short *out = dsp_m.out;

	b.counter    = counter;
	b.dir.page   = dsp_m.t_dir * 0x100;
	b.dir.first  = b.dir.page + dsp_m.regs [0x10 + V_SRCN] * 4;
	b.dir.second = b.dir.page + dsp_m.regs [V_SRCN] * 4; /* voice 0 for now */
	b.looped     = 0;
	b.echo_at    = dsp_m.t_esa * 0x100 + dsp_m.echo_offset;
	b.echo_bytes = -8; /* so that nothing is in it */
	if ( !(flg & 0x20) )
	{
		/* It ends where the echo goes back to its beginning, so that what is
		 * written is in one piece.  A length of 0 is one sample again and
		 * again. */
		const int length = dsp_m.echo_offset ? dsp_m.echo_length : (dsp_m.regs [R_EDL] & 0x0F) * 0x800;

		if ( length && count > (length - dsp_m.echo_offset) >> 2 )
			count = (length - dsp_m.echo_offset) >> 2;
		if ( count <= 0 )
			return 0;
		b.echo_bytes = length ? count * 4 : 4;
		memcpy( before, dsp_m.voices, sizeof before );
	}
	b.count = count;

	/* The noise, which is one ahead for voice 0 as the counter is */
	sample = noise;
	wait   = dsp_counter_wait( counter ? counter - 1 : COUNTER_RANGE - 1, flg & 0x1F );
	b.noise [0] = (int16_t) sample;
	for ( k = 1; k <= count; k++ )
	{
		if ( !wait-- )
		{
			int feedback = (sample << 13) ^ (sample << 14);
			sample = (feedback & 0x4000) ^ (sample >> 1);
			wait   = dsp_periods [flg & 0x1F] - 1;
		}
		b.noise [k] = (int16_t) sample;
	}

	memset( main_l, 0, sizeof main_l );
	memset( main_r, 0, sizeof main_r );
	memset( echo_l, 0, sizeof echo_l );
	memset( echo_r, 0, sizeof echo_r );

	endx = dsp_m.regs [R_ENDX] | dsp_m.t_looped;
	for ( i = 0; i < VOICE_COUNT; i++ )
	{
		dsp_voice_t *const v = &dsp_m.voices [i];
		int16_t *const o = outs [i & 1];
		const int vol_l = (int8_t) v->regs [V_VOLL];
		const int vol_r = (int8_t) v->regs [V_VOLR];

		/* Voice 0 has done its first sample, and does one that is for the
		 * next run. */
		if ( !i )
		{
			o [0] = (int16_t) dsp_m.t_output;
			if ( !(silent = dsp_block_voice( &b, v, 1, NULL, &o [1], count )) )
				break;
			if ( o [0] )
				silent = 1;
			next = o [count];
			b.dir.second = b.dir.page + dsp_m.regs [0x20 + V_SRCN] * 4;
		}
		else if ( dsp_kept.voices >> i & 1 )
		{
			const int eon = dsp_m.t_eon & v->vbit;

			if ( !dsp_block_pieces( &b, v, outs [~i & 1], o, main_l, main_r, eon ? echo_l : NULL, eon ? echo_r : NULL ) )
				break;
			continue;
		}
		else if ( !(silent = dsp_block_voice( &b, v, 0, outs [~i & 1], o, count )) )
			break;

		if ( silent != 2 )
		{
			const int eon = dsp_m.t_eon & v->vbit;

			dsp_block_mix( main_l, eon ? echo_l : NULL, o, vol_l, count );
			dsp_block_mix( main_r, eon ? echo_r : NULL, o, vol_r, count );
		}
	}
	if ( i < VOICE_COUNT )
	{
		for ( k = dsp_kept.count - 1; k >= 0; k-- )
			if ( dsp_kept.write [k].there && dsp_kept.write [k].at >= dsp_kept.done )
				dsp_kept_swap( k );
		memcpy( dsp_m.voices, before, sizeof before );
		dsp_m.counter = counter;
		dsp_m.noise   = noise;
		return 0;
	}

	dsp_m.regs [R_ENDX]       = (uint8_t) (endx | b.looped);
	dsp_m.noise               = sample;
	dsp_m.every_other_sample ^= count & 1;
	dsp_m.counter             = counter - count;
	if ( dsp_m.counter < 0 )
		dsp_m.counter += COUNTER_RANGE;

#ifdef DSP_VEC
	out = dsp_block_echo( main_l, main_r, echo_l, echo_r, flg, out, count );
	if ( !out )
#endif
	{
		out = dsp_m.out;
		for ( k = 0; k < count; k++ )
		{
			int in_l, in_r;
			out = dsp_echo_run( main_l [k], main_r [k], echo_l [k], echo_r [k], flg, out, &in_l, &in_r );
		}
	}
	dsp_m.out      = out;
	dsp_m.t_output = next;
	dsp_m.t_looped = 0; /* that is in ENDX, which nobody reads before the next */

	/* The left side of that is done.  The sums are the same for one voice. */
	dsp_m.t_main_out [0] = (next * (int8_t) dsp_m.regs [V_VOLL]) >> 7;
	dsp_m.t_main_out [1] = 0;
	dsp_m.t_echo_out [0] = (dsp_m.t_eon & 1) ? dsp_m.t_main_out [0] : 0;
	dsp_m.t_echo_out [1] = 0;
	return count;
}

/* Runs the DSP for a number of samples, one after the other. */
static void dsp_run_each( int samples )
{
	dsp_fetch_t f;
	int main_l, main_r, echo_l, echo_r;
	int output, looped, endx;
	int in_l, in_r, echo_addr;
	int dir_addr, srcn; /* read two voices ahead, and used one ahead */
	dsp_dir_t dir;
	dsp_mix_t mix;
	short *out;
	dsp_voice_t *const v0 = &dsp_m.voices [0];

	/* What voice 0 left, a sample ahead of the others */
	main_l = dsp_m.t_main_out [0];
	main_r = dsp_m.t_main_out [1];
	echo_l = dsp_m.t_echo_out [0];
	echo_r = dsp_m.t_echo_out [1];
	output = dsp_m.t_output;
	looped = dsp_m.t_looped;
	out    = dsp_m.out;
	dir_addr = dsp_m.t_dir_addr;
	srcn     = dsp_m.t_srcn;

	do
	{
		int i, rate;
		const int flg = dsp_m.regs [R_FLG];
		const int kon = dsp_m.every_other_sample ? dsp_m.kon : 0;

		/* The rest of voice 0 */
		DSP_VOICE_OUTPUT( v0, 1, output, main_r, echo_r );
		endx = dsp_m.regs [R_ENDX] | looped;
		if ( v0->kon_delay == 5 ) /* KON just began */
			endx &= ~1;
		v0->regs [V_OUTX] = (uint8_t) (output >> 8);
		v0->regs [V_ENVX] = v0->t_envx_out;

		dir.page   = dsp_m.t_dir * 0x100;
		dir.first  = dir_addr;
		dir.second = dir.page + srcn * 4;
		DSP_MIX_LOAD( mix, main_l, main_r, echo_l, echo_r );

		for ( i = 1; i < VOICE_COUNT; i++ )
		{
			dsp_voice_t *const v = &dsp_m.voices [i];
			dsp_fetch_t g; /* by itself, it stays in registers */

			g.pitch = DSP_VOICE_PITCH( v );

			if ( DSP_VOICE_IDLE( v, kon ) )
			{
				uint8_t *const regs = v->regs;

				if ( dsp_m.t_pmon & v->vbit )
					g.pitch += ((output >> 5) * g.pitch) >> 10;
				if ( v->interp_pos >= 0x4000 )
					g.header = dsp_m.ram [v->brr_addr];
				endx |= dsp_voice_advance( v, &g, &dir, 2, 1 );
				output         = 0;
				v->t_envx_out  = 0;
				regs [V_OUTX]  = 0;
				regs [V_ENVX]  = 0;
				continue;
			}

			g.header = dsp_m.ram [v->brr_addr];
			g.adsr0  = v->regs [V_ADSR0];
			output   = dsp_voice_run( v, &g, &dir, output, &looped, &rate );
			if ( output )
				DSP_MIX_ADD( mix, v, output );

			endx |= looped;
			if ( v->kon_delay == 5 )
				endx &= ~v->vbit;
			v->regs [V_OUTX] = (uint8_t) (output >> 8);
			v->regs [V_ENVX] = v->t_envx_out;
		}
		DSP_MIX_STORE( mix, main_l, main_r, echo_l, echo_r );
		dsp_m.regs [R_ENDX] = (uint8_t) endx;

		DSP_VOICE_FETCH( f, v0, dir.page + v0->regs [V_SRCN] * 4 );
		f.pitch = DSP_VOICE_PITCH( v0 );
		srcn = dsp_m.regs [0x10 + V_SRCN];

		/* Echo */
		echo_addr = (dsp_m.t_esa * 0x100 + dsp_m.echo_offset) & 0xFFFF;
		out = dsp_echo_run( main_l, main_r, echo_l, echo_r, flg, out, &in_l, &in_r );
		main_l = 0;
		main_r = 0;
		echo_l = 0;
		echo_r = 0;

		dsp_m.t_pmon = dsp_m.regs [R_PMON] & 0xFE; /* voice 0 doesn't support PMON */
		dsp_m.t_non  = dsp_m.regs [R_NON];
		dsp_m.t_eon  = dsp_m.regs [R_EON];
		dsp_m.t_dir  = dsp_m.regs [R_DIR];
		dsp_m.t_esa  = dsp_m.regs [R_ESA];

		/* KON and KOFF are read every other sample */
		if ( (dsp_m.every_other_sample ^= 1) != 0 )
		{
			dsp_m.new_kon &= ~dsp_m.kon; /* clears KON 63 clocks after it was last read */
			dsp_m.kon      = dsp_m.new_kon;
			dsp_m.t_koff   = dsp_m.regs [R_KOFF];
		}

		if ( --dsp_m.counter < 0 )
			dsp_m.counter = COUNTER_RANGE - 1;

		/* Noise */
		if ( dsp_counter_fired( flg & 0x1F ) )
		{
			int feedback = (dsp_m.noise << 13) ^ (dsp_m.noise << 14);
			dsp_m.noise = (feedback & 0x4000) ^ (dsp_m.noise >> 1);
		}

		/* Voice 0 of the next sample, up to its left side */
		output = dsp_voice_run( v0, &f, NULL, 0, &looped, &rate );
		DSP_VOICE_OUTPUT( v0, 0, output, main_l, echo_l );
		dir_addr = dsp_m.t_dir * 0x100 + srcn * 4;
		srcn     = dsp_m.regs [0x20 + V_SRCN];
	} while ( --samples );

	/* What the next run goes on from */
	dsp_m.out            = out;
	dsp_m.t_dir_addr     = dir_addr & 0xFFFF;
	dsp_m.t_srcn         = srcn;
	dsp_m.t_output       = output;
	dsp_m.t_looped       = looped;
	dsp_m.t_main_out [0] = main_l;
	dsp_m.t_main_out [1] = main_r;
	dsp_m.t_echo_out [0] = echo_l;
	dsp_m.t_echo_out [1] = echo_r;

	/* The rest is there for save states */
	dsp_m.t_echo_in [0]   = in_l;
	dsp_m.t_echo_in [1]   = in_r;
	dsp_m.t_echo_ptr      = echo_addr;
	dsp_m.t_echo_enabled  = dsp_m.regs [R_FLG];
	dsp_m.t_brr_next_addr = f.next_addr;
	dsp_m.t_adsr0         = f.adsr0;
	dsp_m.t_brr_header    = f.header;
	dsp_m.t_brr_byte      = f.brr_byte;
	dsp_m.t_pitch         = f.pitch;
	dsp_m.endx_buf        = dsp_m.regs [R_ENDX];
	dsp_m.envx_buf        = dsp_m.voices [VOICE_COUNT - 1].t_envx_out;
	dsp_m.outx_buf        = dsp_m.voices [VOICE_COUNT - 1].regs [V_OUTX];
}

/* Runs the DSP for a number of samples. */
static int dsp_settled; /* samples since a register was written, up to DSP_SETTLED */
#define DSP_SETTLED	4

/* One by one, with what was written in between */
static void dsp_run_alone( int samples )
{
	while ( dsp_kept.count && samples )
	{
		int i, count = samples;

		for ( i = 0; i < dsp_kept.count; i++ )
			if ( !dsp_kept.write [i].there )
			{
				const int then = dsp_kept.write [i].at - dsp_kept.done;

				if ( then > 0 )
				{
					if ( then < count )
						count = then;
					break;
				}
				dsp_kept_swap( i );
			}
		dsp_run_each( count );
		dsp_kept.done += count;
		samples       -= count;
	}
	if ( samples )
		dsp_run_each( samples );
}

static void dsp_run_all( int samples )
{
	int alone = DSP_SETTLED - dsp_settled;

	if ( Settings.HardDisableAudio )
		return;

	dsp_settled = samples < alone ? dsp_settled + samples : DSP_SETTLED;

	/* What the registers were set to is everywhere after four, and a KON has begun. */
	if ( samples > DSP_BLOCK_MIN + alone )
	{
		do
		{
			int i, count, busy = 0;

			if ( alone )
				dsp_run_alone( alone );
			samples -= alone;
			alone    = 1;
			for ( i = 0; i < VOICE_COUNT; i++ )
				busy |= dsp_m.voices [i].kon_delay;
			if ( busy )
				continue;

			do
			{
				count    = dsp_run_block( samples > DSP_BLOCK ? DSP_BLOCK : samples - 1 );
				samples -= count;
				dsp_kept.done += count;
			} while ( count && samples > DSP_BLOCK_MIN );
			if ( !count )
				alone = samples > DSP_BLOCK ? DSP_BLOCK : samples;
		} while ( samples > DSP_BLOCK_MIN );
		if ( !samples )
			return;
	}
	dsp_run_alone( samples );
}

static void dsp_run( int samples )
{
	int i;

	if ( !dsp_kept.count )
	{
		dsp_run_all( samples );
		return;
	}

	/* First as it was before all of them, and in the end as it is now */
	dsp_kept.done = 0;
	for ( i = dsp_kept.count - 1; i >= 0; i-- )
		dsp_kept_swap( i );
	dsp_run_all( samples );
	for ( i = 0; i < dsp_kept.count; i++ )
		if ( !dsp_kept.write [i].there )
			dsp_kept_swap( i );
	dsp_kept.count  = 0;
	dsp_kept.voices = 0;
}

/* Sets destination for output samples. The caller is responsible for
   passing a real buffer; with the bsnes-style audio path this is always
   landing_buffer. A pathological long frame can exceed this; dsp_run
   clamps the write cursor at out_end so an overrun drops samples instead
   of corrupting adjacent memory. */

static void dsp_set_output( short * out, int size )
{
	dsp_m.out_begin = out;
	dsp_m.out       = out;
	dsp_m.out_end   = out + size;
}

/* Setup */

static void dsp_soft_reset_common (void)
{
	dsp_settled           = 0;
	dsp_m.noise              = 0x4000;
	dsp_m.echo_hist_pos      = dsp_m.echo_hist;
	dsp_m.every_other_sample = 1;
	dsp_m.echo_offset        = 0;
	dsp_m.phase              = 0;
	
	dsp_m.counter = 0;
}

/* Resets DSP to power-on state */

static void dsp_reset (void)
{
	int i;

	static const uint8_t initial_regs [REGISTER_COUNT] =
	{
		0x45,0x8B,0x5A,0x9A,0xE4,0x82,0x1B,0x78,0x00,0x00,0xAA,0x96,0x89,0x0E,0xE0,0x80,
		0x2A,0x49,0x3D,0xBA,0x14,0xA0,0xAC,0xC5,0x00,0x00,0x51,0xBB,0x9C,0x4E,0x7B,0xFF,
		0xF4,0xFD,0x57,0x32,0x37,0xD9,0x42,0x22,0x00,0x00,0x5B,0x3C,0x9F,0x1B,0x87,0x9A,
		0x6F,0x27,0xAF,0x7B,0xE5,0x68,0x0A,0xD9,0x00,0x00,0x9A,0xC5,0x9C,0x4E,0x7B,0xFF,
		0xEA,0x21,0x78,0x4F,0xDD,0xED,0x24,0x14,0x00,0x00,0x77,0xB1,0xD1,0x36,0xC1,0x67,
		0x52,0x57,0x46,0x3D,0x59,0xF4,0x87,0xA4,0x00,0x00,0x7E,0x44,0x00,0x4E,0x7B,0xFF,
		0x75,0xF5,0x06,0x97,0x10,0xC3,0x24,0xBB,0x00,0x00,0x7B,0x7A,0xE0,0x60,0x12,0x0F,
		0xF7,0x74,0x1C,0xE5,0x39,0x3D,0x73,0xC1,0x00,0x00,0x7A,0xB3,0xFF,0x4E,0x7B,0xFF
	};

	/* Nothing of the game before, except where things are */
	uint8_t *const rom    = dsp_m.rom;
	uint8_t *const hi_ram = dsp_m.hi_ram;
	uint8_t *const ram    = dsp_m.ram;
	const int rom_enabled = dsp_m.rom_enabled;

	memset( &dsp_m, 0, sizeof dsp_m );
	dsp_m.rom         = rom;
	dsp_m.hi_ram      = hi_ram;
	dsp_m.ram         = ram;
	dsp_m.rom_enabled = rom_enabled;

	/* Resets DSP and uses supplied values to initialize registers */
   memcpy(dsp_m.regs,initial_regs,REGISTER_COUNT);
	for ( i = 0; i < ECHO_HIST_SIZE; i++ )
		DSP_SET_FIR( i );
	
	/* Internal state */
	for ( i = VOICE_COUNT; --i >= 0; )
	{
		dsp_voice_t* v = &dsp_m.voices [i];
		v->brr_offset = 1;
		v->vbit       = 1 << i;
		v->regs       = &dsp_m.regs [i * 0x10];
	}
	dsp_m.new_kon = dsp_m.regs[R_KON];
	dsp_m.t_dir   = dsp_m.regs[R_DIR];
	dsp_m.t_esa   = dsp_m.regs[R_ESA];
	
	dsp_soft_reset_common();
}

/* Initializes DSP and has it use the 64K RAM provided */

static void dsp_init( void* ram_64k )
{
	dsp_m.ram = (uint8_t*) ram_64k;
	dsp_reset();
}

/* Emulates pressing reset switch on SNES */

static void dsp_soft_reset (void)
{
	dsp_m.regs[R_FLG] = 0xE0;
	dsp_soft_reset_common();
}


/* State save/load */

static void spc_copier_copy(spc_state_copy_t * copier, void* state, size_t size )
{
	copier->func(copier->buf, state, size );
}

static int spc_copier_copy_int(spc_state_copy_t * copier, int32_t state, int32_t size )
{
	uint8_t s [2];
	SET_LE16( s, state );
	copier->func(copier->buf, &s, size );
	return GET_LE16( s );
}

static void spc_copier_extra(spc_state_copy_t * copier)
{
	int32_t n = 0;
	n = (uint8_t) spc_copier_copy_int(copier, n, sizeof (uint8_t) );

	if ( n > 0 )
	{
		int8_t temp [64];
		memset( temp, 0, sizeof(temp));
		do
		{
			int32_t size_n = sizeof(temp);
			if ( size_n > n )
				size_n = n;
			n -= size_n;
			copier->func(copier->buf, temp, size_n );
		}
		while ( n );
	}
}

/* Saves/loads exact emulator state */

static void NO_OPTIMIZE dsp_copy_state( unsigned char** io, dsp_copy_func_t copy )
{
	int32_t i, j;

	spc_state_copy_t copier;
	copier.func = copy;
	copier.buf = io;
	
	/* DSP registers */
	spc_copier_copy(&copier, dsp_m.regs, REGISTER_COUNT );
	dsp_settled = 0;
	for ( i = 0; i < ECHO_HIST_SIZE; i++ )
		DSP_SET_FIR( i );
	
	/* Internal state */
	
	/* Voices */
	for ( i = 0; i < VOICE_COUNT; i++ )
	{
		dsp_voice_t *v = (dsp_voice_t*)&dsp_m.voices [i];
		
		/* BRR buffer */
		if ( v->owed )
			dsp_settle_brr( v );
		for ( j = 0; j < BRR_BUF_SIZE; j++ )
		{
			int s;

			s = v->buf [j];
			SPC_COPY(  int16_t, s );
			v->buf [j] = v->buf [j + BRR_BUF_SIZE] = (int16_t) s;
		}
		
		SPC_COPY( uint16_t, v->interp_pos );
		SPC_COPY( uint16_t, v->brr_addr );
		SPC_COPY( uint16_t, v->env );
		SPC_COPY(  int16_t, v->hidden_env );
		SPC_COPY(  uint8_t, v->buf_pos );
		/* Both index the buffer, so not from a damaged state */
		v->interp_pos &= 0x7FFF;
		if ( v->buf_pos != 4 && v->buf_pos != 8 )
			v->buf_pos = 0;
		SPC_COPY(  uint8_t, v->brr_offset );
		SPC_COPY(  uint8_t, v->kon_delay );
		{
			int m;

			m = v->env_mode;
			SPC_COPY(  uint8_t, m );
			v->env_mode = m;
		}
		SPC_COPY(  uint8_t, v->t_envx_out );
		
		spc_copier_extra(&copier);
	}
	
	/* Echo history */
	for ( i = 0; i < ECHO_HIST_SIZE; i++ )
	{
		int s, s2;

		s = dsp_m.echo_hist_pos [i] [0];
		s2 = dsp_m.echo_hist_pos [i] [1];

		SPC_COPY( int16_t, s );
		dsp_m.echo_hist [i] [0] = s; /* write back at offset 0 */

		SPC_COPY( int16_t, s2 );
		dsp_m.echo_hist [i] [1] = s2; /* write back at offset 0 */
	}
	dsp_m.echo_hist_pos = dsp_m.echo_hist;
	memcpy( &dsp_m.echo_hist [ECHO_HIST_SIZE], dsp_m.echo_hist, ECHO_HIST_SIZE * sizeof dsp_m.echo_hist [0] );
	
	/* Misc */
	SPC_COPY(  uint8_t, dsp_m.every_other_sample );
	SPC_COPY(  uint8_t, dsp_m.kon );
	
	SPC_COPY( uint16_t, dsp_m.noise );
	SPC_COPY( uint16_t, dsp_m.counter );
	SPC_COPY( uint16_t, dsp_m.echo_offset );
	SPC_COPY( uint16_t, dsp_m.echo_length );
	SPC_COPY(  uint8_t, dsp_m.phase );
	
	SPC_COPY(  uint8_t, dsp_m.new_kon );
	SPC_COPY(  uint8_t, dsp_m.endx_buf );
	SPC_COPY(  uint8_t, dsp_m.envx_buf );
	SPC_COPY(  uint8_t, dsp_m.outx_buf );
	
	SPC_COPY(  uint8_t, dsp_m.t_pmon );
	SPC_COPY(  uint8_t, dsp_m.t_non );
	SPC_COPY(  uint8_t, dsp_m.t_eon );
	SPC_COPY(  uint8_t, dsp_m.t_dir );
	SPC_COPY(  uint8_t, dsp_m.t_koff );
	
	SPC_COPY( uint16_t, dsp_m.t_brr_next_addr );
	SPC_COPY(  uint8_t, dsp_m.t_adsr0 );
	SPC_COPY(  uint8_t, dsp_m.t_brr_header );
	SPC_COPY(  uint8_t, dsp_m.t_brr_byte );
	SPC_COPY(  uint8_t, dsp_m.t_srcn );
	SPC_COPY(  uint8_t, dsp_m.t_esa );
	SPC_COPY(  uint8_t, dsp_m.t_echo_enabled );
	
	SPC_COPY(  int16_t, dsp_m.t_main_out [0] );
	SPC_COPY(  int16_t, dsp_m.t_main_out [1] );
	SPC_COPY(  int16_t, dsp_m.t_echo_out [0] );
	SPC_COPY(  int16_t, dsp_m.t_echo_out [1] );
	SPC_COPY(  int16_t, dsp_m.t_echo_in  [0] );
	SPC_COPY(  int16_t, dsp_m.t_echo_in  [1] );
	
	SPC_COPY( uint16_t, dsp_m.t_dir_addr );
	SPC_COPY( uint16_t, dsp_m.t_pitch );
	SPC_COPY(  int16_t, dsp_m.t_output );
	SPC_COPY( uint16_t, dsp_m.t_echo_ptr );
	SPC_COPY(  uint8_t, dsp_m.t_looped );
	
	spc_copier_extra(&copier);
}

/* Core SPC emulation: CPU, timers, SMP registers, memory */

/* snes_spc 0.9.0. http://www.slack.net/~ant/ */

/***********************************************************************************
	SNES SPC
***********************************************************************************/

static spc_state_t m;
static const signed char reg_times [256] =
{
        -1,  0,-11,-10,-15,-11, -2, -2,  4,  3, 14, 14, 26, 26, 14, 22,
         2,  3,  0,  1,-12,  0,  1,  1,  7,  6, 14, 14, 27, 14, 14, 23,
         5,  6,  3,  4, -1,  3,  4,  4, 10,  9, 14, 14, 26, -5, 14, 23,
         8,  9,  6,  7,  2,  6,  7,  7, 13, 12, 14, 14, 27, -4, 14, 24,
        11, 12,  9, 10,  5,  9, 10, 10, 16, 15, 14, 14, -2, -4, 14, 24,
        14, 15, 12, 13,  8, 12, 13, 13, 19, 18, 14, 14, -2,-36, 14, 24,
        17, 18, 15, 16, 11, 15, 16, 16, 22, 21, 14, 14, 28, -3, 14, 25,
        20, 21, 18, 19, 14, 18, 19, 19, 25, 24, 14, 14, 14, 29, 14, 25,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
        29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29, 29,
};
static uint8_t allow_time_overflow;

/* Copyright (C) 2004-2007 Shay Green. This module is free software; you
can redistribute it and/or modify it under the terms of the GNU Lesser
General Public License as published by the Free Software Foundation; either
version 2.1 of the License, or (at your option) any later version. This
module is distributed in the hope that it will be useful, but WITHOUT ANY
WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more
details. You should have received a copy of the GNU Lesser General Public
License along with this module; if not, write to the Free Software Foundation,
Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA */

/* (n ? n : 256) */
#define IF_0_THEN_256( n ) ((uint8_t) ((n) - 1) + 1)

/* Timers */

#define TIMER_DIV( t, n ) ((n) >> t->prescaler)
#define TIMER_MUL( t, n ) ((n) << t->prescaler)

static Timer* spc_run_timer_( Timer* t, int time )
{
   int remain, divider, over, n;
   int elapsed = TIMER_DIV( t, time - t->next_time ) + 1;

   t->next_time += TIMER_MUL( t, elapsed );

   if (!t->enabled )
      return t;

   remain  = IF_0_THEN_256( t->period - t->divider );
   divider = t->divider + elapsed;
   over    = elapsed - remain;

   if ( over >= 0 )
   {
      n = over / t->period;
      t->counter = (t->counter + 1 + n) & 0x0F;
      divider = over - n * t->period;
   }

   t->divider = (uint8_t) divider;

   return t;
}

/* ROM */

static void dsp_catch_up( void );

void spc_enable_rom( int enable )
{
	if ( m.rom_enabled != enable )
	{
		dsp_catch_up();
		m.rom_enabled = dsp_m.rom_enabled = enable;
		if ( enable )
			memcpy( m.hi_ram, &m.ram.ram[ROM_ADDR], sizeof m.hi_ram );
		memcpy( &m.ram.ram[ROM_ADDR], (enable ? m.rom : m.hi_ram), ROM_SIZE );
		/* TODO: ROM can still get overwritten when DSP writes to echo buffer */
	}
}


/* DSP */

#define MAX_REG_TIME 29

/* Leaving the DSP behind.
 *
 * At the end of a line the DSP is due up to where the SPC700 is, which is one or two
 * samples.  Many at a time take a lot less.  So they are left until the SPC700
 * accesses a register of the DSP, there are enough of them, or the frame is over.
 *
 * What it reads until then has to be what was there at the end of the line, and
 * what the echo writes has to be there after it.  So the RAM that the DSP can get to
 * in that time is marked, and an access of the SPC700 to that has it catch up first:
 * a write to any, and a read only where the echo writes.  It is marked 64 bytes at a
 * time, as some games put new samples next to those that are playing.
 *
 * The direct page and the stack are written to all the time, and are not marked.
 * Voices that no program ever set up go round in there.  Those are silent, so that
 * nothing depends on them, and they alone do their samples in time.  An echo of no
 * length that does not write reads the same four bytes all the time, often there as
 * well: what it reads is kept, and if that changes the DSP catches up.  The same is
 * done for one that writes, if that is nothing but zeros where there are zeros. */
#define DSP_LATE_MAX	64	/* so many samples at the most */
#define DSP_LATE_SAMPLES	(DSP_LATE_MAX + 8)
#define DSP_LATE_GROUPS( v )	(((DSP_LATE_SAMPLES * DSP_VOICE_PITCH( v )) >> 14) + 2)
#define DSP_LATE_PAUSE	2	/* lines before it is tried again */

#define DSP_LATE_BITS	6	/* of an address, for what is marked as one */

#define DSP_READS	1
#define DSP_WRITES	2

static struct
{
	int count;            /* samples that are due */
	int pause;
	int code_first;       /* pages that code can be run from */
	int code_last;
	int writes;           /* pieces of RAM that the echo writes to, up to 2 */
	int write_at [2];
	int write_bytes [2];
	int in_time;          /* the voices that are */
	uint8_t reach [VOICE_COUNT]; /* so many blocks are marked for each voice */
	int sources;          /* voices that got another sample */
	int take_echo;
	int marked;
	uint8_t echo [4];     /* what an echo of no length reads */
	uint8_t what [0x10000 >> DSP_LATE_BITS];
	uint16_t mark [256];  /* those of them that are not 0 */
} dsp_late;

static void dsp_late_done( void )
{
	int i;

	for ( i = 0; i < dsp_late.marked; i++ )
		dsp_late.what [dsp_late.mark [i]] = 0;
	dsp_late.marked       = 0;
	dsp_late.count        = 0;
	dsp_late.code_first   = 0;
	dsp_late.code_last    = 0x7FFF;
	dsp_late.writes       = 0;
	dsp_late.in_time      = 0;
	dsp_late.sources      = 0;
	dsp_late.take_echo    = 0;
}

/* Marks the pages of these bytes.  0 if they can not be: there is no look at the
 * marks for the direct page and the stack, and reads of a word there can get to
 * the page after them. */
static int dsp_late_mark( int at, int bytes, int how )
{
	int i          = at >> DSP_LATE_BITS;
	const int last = (at + bytes - 1) >> DSP_LATE_BITS;

	/* The direct page and the stack, which is also where it goes on from the end */
	if ( at < ((how & DSP_WRITES) ? 0x300 : 0x200) || at + bytes > 0x10000
			|| dsp_late.marked + last - i >= (int) (sizeof dsp_late.mark / sizeof dsp_late.mark [0]) )
		return 0;

	for ( ; i <= last; i++ )
	{
		const int what = dsp_late.what [i];

		/* What a voice reads says where it goes on, and may not be written. */
		if ( what && ((what | how) & DSP_WRITES) )
			return 0;
		if ( !what )
			dsp_late.mark [dsp_late.marked++] = (uint16_t) i;
		dsp_late.what [i] = (uint8_t) (what | how);
	}
	return 1;
}

/* The echo.  Code is not run from there, nor from where branches could get there in
 * a line. */
#define DSP_LATE_BRANCHES	20	/* pages */

static int dsp_late_echo( int at, int bytes, int how )
{
	at &= 0xFFFF;
	if ( at + bytes > 0x10000 )
		return 0;
	if ( how & DSP_WRITES )
	{
		const int first = (at >> 8) - DSP_LATE_BRANCHES, last = ((at + bytes - 1) >> 8) + DSP_LATE_BRANCHES;

		dsp_late.write_at [dsp_late.writes]      = at;
		dsp_late.write_bytes [dsp_late.writes++] = bytes;
		if ( (m.cpu_regs.pc >> 8) < first )
		{
			if ( dsp_late.code_last >= first )
				dsp_late.code_last = first - 1;
		}
		else if ( dsp_late.code_first <= last )
			dsp_late.code_first = last + 1;
	}
	return dsp_late_mark( at, bytes, how );
}

/* What a voice reads: its sample from where it is, and if that ends, from where it
 * loops up to its end. */
static int dsp_late_voice( const dsp_voice_t *v, int blocks )
{
	const int entry = dsp_m.regs [R_DIR] * 0x100 + v->regs [V_SRCN] * 4;
	int at = v->brr_addr, round, n;

	/* Voice 0 reads that for each sample. */
	if ( v == dsp_m.voices && !dsp_late_mark( entry, 4, DSP_READS ) )
		return 0;

	for ( round = 0; round < 2; round++ )
	{
		for ( n = 1; n < blocks && !(dsp_m.ram [(at + (n - 1) * BRR_BLOCK_SIZE) & 0xFFFF] & 1); n++ )
			;
		if ( !dsp_late_mark( at, n * BRR_BLOCK_SIZE, DSP_READS ) )
			return 0;
		if ( n == blocks )
			return 1;
		blocks -= n;
		if ( !dsp_late_mark( entry, 4, DSP_READS ) )
			return 0;
		at = GET_LE16( &dsp_m.ram [(entry + 2) & 0xFFFF] );
	}
	return 1;
}

/* Does an echo of no length write zeros over zeros?  Then it has to read nothing else,
 * now and from before. */
static int dsp_late_echo_still( int at )
{
	static const uint8_t zeros [sizeof dsp_m.echo_hist];

	return !(dsp_m.regs [R_EON] | dsp_m.t_eon) && !memcmp( &dsp_m.ram [at], zeros, 4 )
		&& (!dsp_m.regs [R_EFB] || !memcmp( dsp_m.echo_hist, zeros, sizeof zeros ));
}

/* Can code be run from here? */
#define DSP_LATE_CODE( pc ) \
	(((pc) >> 8) >= dsp_late.code_first && ((pc) >> 8) <= dsp_late.code_last)

/* Can it be left behind from here on? */
static S9X_NOINLINE_HOT int dsp_late_begin( void )
{
	const int dir  = dsp_m.regs [R_DIR] * 0x100;
	const int echo = dsp_m.regs [R_ESA] * 0x100;
	const int how  = (dsp_m.regs [R_FLG] & 0x20) ? DSP_READS : DSP_READS | DSP_WRITES;
	const int pmon = dsp_m.regs [R_PMON] | dsp_m.t_pmon;
	int i, length, bytes;

	/* all that is on its way from the registers has to be there */
	if ( allow_time_overflow || (dsp_m.kon | dsp_m.new_kon) || dsp_m.t_dir * 0x100 != dir || dsp_m.t_esa * 0x100 != echo
			|| dsp_m.t_dir_addr != ((dir + dsp_m.regs [0x10 + V_SRCN] * 4) & 0xFFFF)
			|| dsp_m.t_srcn != dsp_m.regs [0x20 + V_SRCN] )
		return 0;

	for ( i = 0; i < VOICE_COUNT; i++ )
	{
		const dsp_voice_t *const v = &dsp_m.voices [i];
		int groups = DSP_LATE_SAMPLES;

		if ( v->kon_delay )
			return 0;
		/* a group is four samples at a pitch of 0x1000, and a block has four */
		if ( !(pmon & v->vbit) )
			groups = DSP_LATE_GROUPS( v );
		dsp_late.reach [i] = (uint8_t) ((groups >> 2) + 2);
		if ( dsp_late_voice( v, dsp_late.reach [i] ) )
			continue;

		/* It has to be silent, and everything of it zero. */
		if ( !DSP_VOICE_IDLE( v, 0 ) || (pmon & v->vbit) || (v->regs [V_OUTX] | v->regs [V_ENVX] | v->t_envx_out)
				|| (!i && dsp_m.t_output) )
			return 0;
		dsp_late.in_time |= v->vbit;
	}

	/* The echo goes on from where it is, and then from its beginning. */
	bytes  = DSP_LATE_SAMPLES * 4;
	length = (dsp_m.regs [R_EDL] & 0x0F) * 0x800;
	if ( !length && !dsp_m.echo_offset && (!(how & DSP_WRITES) || dsp_late_echo_still( echo )) )
	{
		dsp_late.take_echo = 1;
		return 1;
	}
	if ( dsp_m.echo_offset )
	{
		const int left = dsp_m.echo_length - dsp_m.echo_offset;

		if ( left <= 0 || !dsp_late_echo( echo + dsp_m.echo_offset, left < bytes ? left : bytes, how ) )
			return 0;
		bytes -= left;
	}
	if ( bytes > 0 && !dsp_late_echo( echo, !length ? 4 : length < bytes ? length : bytes, how ) )
		return 0;

	return DSP_LATE_CODE( m.cpu_regs.pc );
}

/* Does the echo write to any of these? */
static INLINE int dsp_late_echo_in( int at, int bytes )
{
	int i;

	/* It does not go there, and most voices that are asked for are. */
	if ( at + bytes <= 0x300 )
		return 0;
	for ( i = 0; i < dsp_late.writes; i++ )
		if ( ((at - dsp_late.write_at [i]) & 0xFFFF) < dsp_late.write_bytes [i]
				|| ((dsp_late.write_at [i] - at) & 0xFFFF) < bytes )
			return 1;
	return 0;
}

/* What is to be done in time for this many more samples.  0 if a voice could get to
 * what the echo writes, or if the echo reads something else now. */
static int dsp_late_add( int count )
{
	int i, k;

	if ( dsp_late.take_echo )
	{
		const uint8_t *const from = &dsp_m.ram [dsp_m.t_esa * 0x100];

		if ( !dsp_late.count )
			memcpy( dsp_late.echo, from, sizeof dsp_late.echo );
		else if ( memcmp( dsp_late.echo, from, sizeof dsp_late.echo ) )
		{
			dsp_late.pause = DSP_LATE_PAUSE;
			return 0;
		}
	}

	if ( dsp_late.in_time )
	{
		dsp_dir_t dir;

		dir.page   = dsp_m.t_dir * 0x100;
		dir.first  = dir.page + dsp_m.regs [0x10 + V_SRCN] * 4;
		dir.second = dir.page + dsp_m.regs [0x20 + V_SRCN] * 4;

		/* It is no more than a group for each sample. */
		if ( dsp_late.writes )
			for ( i = 0; i < VOICE_COUNT; i++ )
				if ( dsp_late.in_time >> i & 1 )
				{
					const dsp_voice_t *const v = &dsp_m.voices [i];
					const int entry = dir.page + v->regs [V_SRCN] * 4;
					const int bytes = ((count >> 2) + 2) * BRR_BLOCK_SIZE;

					/* It reads nothing if it does not get to the next group. */
					if ( i && v->interp_pos + (count - 1) * DSP_VOICE_PITCH( v ) < 0x4000 )
						continue;
					if ( dsp_late_echo_in( v->brr_addr, bytes ) || dsp_late_echo_in( entry, 4 )
							|| dsp_late_echo_in( GET_LE16( &dsp_m.ram [(entry + 2) & 0xFFFF] ), bytes ) )
						return 0;
				}

		for ( i = 0; i < VOICE_COUNT; i++ )
			if ( dsp_late.in_time >> i & 1 )
			{
				dsp_voice_t *const v = &dsp_m.voices [i];
				const dsp_dir_t *const from = i ? &dir : NULL;
				const int pitch = DSP_VOICE_PITCH( v );
				dsp_fetch_t f;

				/* Mostly none of these samples gets to the next group. */
				if ( v->interp_pos + (count - 1) * pitch < 0x4000 )
				{
					v->interp_pos += count * pitch;
					if ( !i )
					{
						DSP_VOICE_FETCH( f, v, dir.page + v->regs [V_SRCN] * 4 );
						dsp_m.regs [R_ENDX]  |= dsp_m.t_looped;
						dsp_m.t_looped        = 0;
						dsp_m.t_brr_next_addr = f.next_addr;
						dsp_m.t_adsr0         = f.adsr0;
						dsp_m.t_brr_header    = f.header;
						dsp_m.t_brr_byte      = f.brr_byte;
						dsp_m.t_pitch         = pitch;
					}
					continue;
				}

				f.next_addr = f.adsr0 = f.header = f.brr_byte = 0;
				f.pitch     = pitch;
				for ( k = count; k; k-- )
				{
					int looped = 0;

					/* Voice 0 is a sample ahead, and the last that it read is in
					 * the state. */
					if ( !i && (k == 1 || v->interp_pos >= 0x4000) )
						DSP_VOICE_FETCH( f, v, dir.page + v->regs [V_SRCN] * 4 );
					if ( v->interp_pos < 0x4000 )
						v->interp_pos += f.pitch;
					else
					{
						if ( i )
							f.header = dsp_m.ram [v->brr_addr];
						looped = dsp_voice_advance( v, &f, from, 2, 1 );
					}
					if ( i )
						dsp_m.regs [R_ENDX] |= looped;
					else
					{
						dsp_m.regs [R_ENDX] |= dsp_m.t_looped;
						dsp_m.t_looped       = looped;
					}
				}
				if ( !i )
				{
					dsp_m.t_brr_next_addr = f.next_addr;
					dsp_m.t_adsr0         = f.adsr0;
					dsp_m.t_brr_header    = f.header;
					dsp_m.t_brr_byte      = f.brr_byte;
					dsp_m.t_pitch         = f.pitch;
				}
			}
	}

	dsp_late.count += count;
	return 1;
}

/* Does the samples that are due, but for the voices that did them in time.  Those
 * stand still, with registers that are all zero. */
static S9X_NOINLINE_HOT void dsp_catch_up( void )
{
	static uint8_t still [0x10];
	const int count = dsp_late.count, in_time = dsp_late.in_time;
	const int next_addr = dsp_m.t_brr_next_addr;
	const int adsr0     = dsp_m.t_adsr0;
	const int header    = dsp_m.t_brr_header;
	const int brr_byte  = dsp_m.t_brr_byte;
	const int pitch     = dsp_m.t_pitch;
	const int looped    = dsp_m.t_looped;
	uint8_t *const from = &dsp_m.ram [dsp_m.t_esa * 0x100];
	const int echo      = dsp_late.take_echo;
	uint8_t now [4] = { 0, 0, 0, 0 };
	int pos [VOICE_COUNT], i;

	if ( !count )
		return;

	if ( in_time )
	{
		for ( i = 0; i < VOICE_COUNT; i++ )
			if ( in_time >> i & 1 )
			{
				pos [i] = dsp_m.voices [i].interp_pos;
				dsp_m.voices [i].interp_pos = 0;
				dsp_m.voices [i].regs       = still;
			}
		if ( in_time & 1 )
			dsp_m.t_looped = 0;
	}
	if ( echo )
	{
		memcpy( now, from, sizeof now );
		memcpy( from, dsp_late.echo, sizeof now );
	}

	dsp_late_done();
	m.dsp_time += count * CLOCKS_PER_SAMPLE;
	dsp_run( count );

	if ( echo )
		memcpy( from, now, sizeof now );
	if ( in_time )
	{
		for ( i = 0; i < VOICE_COUNT; i++ )
			if ( in_time >> i & 1 )
			{
				dsp_m.voices [i].interp_pos = pos [i];
				dsp_m.voices [i].regs       = &dsp_m.regs [i * 0x10];
			}
		if ( in_time & 1 )
		{
			dsp_m.t_brr_next_addr = next_addr;
			dsp_m.t_adsr0         = adsr0;
			dsp_m.t_brr_header    = header;
			dsp_m.t_brr_byte      = brr_byte;
			dsp_m.t_pitch         = pitch;
			dsp_m.t_looped        = looped;
		}
	}
}

/* The SPC700 gets to what the DSP was to do before. */
static S9X_NOINLINE_HOT void dsp_catch_up_for( void )
{
	dsp_late.pause = DSP_LATE_PAUSE;
	dsp_catch_up();
}

#define DSP_BEFORE_WRITE( addr ) \
	if ( dsp_late.what [(addr) >> DSP_LATE_BITS] ) \
		dsp_catch_up_for()
#define DSP_BEFORE_READ( addr ) \
	if ( dsp_late.what [(addr) >> DSP_LATE_BITS] & DSP_WRITES ) \
		dsp_catch_up_for()
#define DSP_BEFORE_JUMP( pc ) \
	if ( !DSP_LATE_CODE( pc ) ) \
		dsp_catch_up_for()
	
/* It can have been left behind for a register that is later in a sample than this
 * one.  Then there is one more that it has to do than are due for this. */
#define RUN_DSP( time, offset ) \
	int count; \
	if ( dsp_late.in_time | dsp_late.take_echo ) \
		dsp_catch_up(); \
	count = (time) - (offset) - m.dsp_time; \
	count = count >= 0 ? count / CLOCKS_PER_SAMPLE + 1 : 0; \
	if ( count < dsp_late.count ) \
		count = dsp_late.count; \
	if ( count ) \
	{ \
		m.dsp_time += count * CLOCKS_PER_SAMPLE; \
		dsp_run( count ); \
		if ( dsp_late.count ) \
			dsp_late_done(); \
	}

/* Most of what sound drivers write is there already.  That is nothing for the DSP,
 * so it stays behind if it is.  What is due up to then is counted as at the end of a
 * line, as it reads the RAM before what the SPC700 writes to that later.  0 if it has
 * to run. */
static S9X_NOINLINE_HOT int dsp_stay( int time )
{
	const int late = dsp_late.count;
	int due        = time - m.dsp_time;

	if ( due < 0 )
		return 1;
	due = due / CLOCKS_PER_SAMPLE + 1;
	return due <= late || (due < DSP_LATE_MAX && dsp_late_add( due - late ));
}

/* ENVX, OUTX and ENDX are what the DSP writes itself.  Any write clears ENDX. */
#define DSP_OWN( reg )	(((reg) & 0x0E) == V_ENVX || (reg) == R_ENDX)

#define DSP_SAME( reg, data ) \
	((reg) > 0x7F || (dsp_m.regs [reg] == (data) && !DSP_OWN( reg ) && ((reg) != R_KON || dsp_m.new_kon == (data))))

/* These are of one voice only, and the DSP takes them from there in the sample that
 * they are for.  For voice 0, and for where voices 1 and 2 go on, it has them from
 * before. */
#define DSP_AT_ONCE( reg ) \
	(((reg) & 0x0F) < V_ENVX && (reg) < 0x80 && (reg) >= (((reg) & 0x0F) == V_SRCN ? 0x30 : 0x10))

/* A write while the DSP is behind.  0 if it has to run before that. */
static S9X_NOINLINE_HOT int dsp_keep_write( int reg, uint8_t data )
{
	const int i                = reg >> 4 & 7;
	const dsp_voice_t *const v = &dsp_m.voices [i];
	const uint8_t was          = dsp_m.regs [reg];
	int marked = 1;

	if ( dsp_late.in_time >> i & 1 )
	{
		/* It has been run up to here. */
		dsp_m.regs [reg] = data;
		return 1;
	}
	if ( dsp_kept.count == DSP_KEPT )
		return 0;

	dsp_m.regs [reg] = data;
	if ( (reg & 0x0F) == V_SRCN )
	{
		/* At the end of any block it can go on there. */
		const int entry = dsp_m.regs [R_DIR] * 0x100 + data * 4;
		const int at    = GET_LE16( &dsp_m.ram [(entry + 2) & 0xFFFF] );
		int n;

		for ( n = 1; n < dsp_late.reach [i] && !(dsp_m.ram [(at + (n - 1) * BRR_BLOCK_SIZE) & 0xFFFF] & 1); n++ )
			;
		dsp_late.sources |= v->vbit;
		marked = dsp_late_mark( entry, 4, DSP_READS ) && dsp_late_mark( at, n * BRR_BLOCK_SIZE, DSP_READS );
	}
	else if ( (reg & 0x0E) == V_PITCHL )
	{
		const int reach = (DSP_LATE_GROUPS( v ) >> 2) + 2;

		if ( reach > dsp_late.reach [i] )
		{
			/* It gets further. */
			marked = !(dsp_late.sources & v->vbit) && dsp_late_voice( v, reach );
			dsp_late.reach [i] = (uint8_t) reach;
		}
	}
	if ( !marked )
	{
		dsp_m.regs [reg] = was;
		return 0;
	}

	dsp_kept.write [dsp_kept.count].reg   = (uint8_t) reg;
	dsp_kept.write [dsp_kept.count].value = was;
	dsp_kept.write [dsp_kept.count].there = 1;
	dsp_kept.write [dsp_kept.count].at    = (uint8_t) dsp_late.count;
	dsp_kept.count++;
	dsp_kept.voices |= v->vbit;
	return 1;
}

/* Is this the level of a voice that is silent?  It is that until the DSP runs. */
static S9X_NOINLINE_HOT int dsp_level_is_still( int reg )
{
	const dsp_voice_t *const v = &dsp_m.voices [reg >> 4];

	return (reg & 0x0E) == V_ENVX && DSP_VOICE_IDLE( v, 0 )
		&& !(dsp_m.regs [(reg & 0x70) + V_ENVX] | dsp_m.regs [(reg & 0x70) + V_OUTX] | v->t_envx_out)
		&& (reg >> 4 || !dsp_m.t_output);
}

static INLINE void spc_dsp_write( const uint8_t data )
{
	uint_fast8_t addr;

	/* Writes DSP registers. */
	addr = m.smp_regs[0][R_DSPADDR] & 0x7F; /* not for one that is higher */
	if ( !DSP_AT_ONCE( addr ) )
		dsp_settled = 0;
	dsp_m.regs [addr] = data;
	switch ( addr & 0x0F )
	{
		case V_ENVX:
			dsp_m.envx_buf = data;
			break;

		case V_OUTX:
			dsp_m.outx_buf = data;
			break;
		case 0x0C:
			if ( addr == R_KON )
				dsp_m.new_kon = data;

			if ( addr == R_ENDX ) /* always cleared, regardless of data written */
			{
				dsp_m.endx_buf = 0;
				dsp_m.regs [R_ENDX] = 0;
			}
			break;

		case R_FIR:
			DSP_SET_FIR( addr >> 4 );
			break;
	}
	/* dprintf( "SPC wrote to DSP register > $7F\n" ); */
}

/* The SPC700 writes to a register of the DSP, and reads one. */
#define DSP_WRITE( time, data ) \
{ \
	const int dsp_reg = m.smp_regs[0][R_DSPADDR]; \
	const int dsp_same = DSP_SAME( dsp_reg, (uint8_t) (data) ); \
	if ( !dsp_late.count || !(dsp_same || DSP_AT_ONCE( dsp_reg )) || !dsp_stay( (time) - reg_times [dsp_reg] ) \
			|| !(dsp_same || dsp_keep_write( dsp_reg, (uint8_t) (data) )) ) \
	{ \
		RUN_DSP( time, reg_times [dsp_reg] ); \
		if ( dsp_reg <= 0x7F ) \
			spc_dsp_write( (uint8_t) (data) ); \
	} \
}

#define DSP_READ( time, out ) \
{ \
	const int dsp_reg = m.smp_regs[0][R_DSPADDR] & 0x7F; \
	if ( !dsp_late.count || (DSP_OWN( dsp_reg ) && !dsp_level_is_still( dsp_reg )) || !dsp_stay( (time) - reg_times [dsp_reg] ) ) \
	{ \
		RUN_DSP( time, reg_times [dsp_reg] ); \
	} \
	out = dsp_m.regs [dsp_reg]; /* 0xF3 */ \
}


/* Memory access extras */

/* CPU write */

/* divided into multiple functions to keep rarely-used functionality separate
   so often-used functionality can be optimized better by compiler */

/* If write isn't preceded by read, data has this added to it
   int const no_read_before_write = 0x2000; */

#define NO_READ_BEFORE_WRITE			8192
#define NO_READ_BEFORE_WRITE_DIVIDED_BY_TWO	4096 

static void spc_cpu_write_smp_reg_( unsigned data, int time, int addr )
{
	switch ( addr )
   {
      case R_T0TARGET:
      case R_T1TARGET:
      case R_T2TARGET:
         {
            Timer *t = (Timer*)&m.timers [addr - R_T0TARGET];
            int period = IF_0_THEN_256( data );

            if ( t->period != period )
            {
               if ( time >= t->next_time )
                  t = spc_run_timer_( t, time );
               t->period = period;
            }
            break;
         }
      case R_T0OUT:
      case R_T1OUT:
      case R_T2OUT:
         /* dprintf( "SPC wrote to counter %d\n", (int) addr - R_T0OUT ); */

         if ( data < NO_READ_BEFORE_WRITE_DIVIDED_BY_TWO)
         {
            if ( (time - 1) >= m.timers[addr - R_T0OUT].next_time )
               spc_run_timer_( &m.timers [addr - R_T0OUT], time - 1 )->counter = 0;
            else
               m.timers[addr - R_T0OUT].counter = 0;
         }
         break;

         /* Registers that act like RAM */
      case 0x8:
      case 0x9:
         m.smp_regs[1][addr] = (uint8_t) data;
         break;

      case R_TEST:
         break;

      case R_CONTROL:
         {
            int i;
            /* port clears */
            if ( data & 0x10 )
            {
               m.smp_regs[1][R_CPUIO0] = 0;
               m.smp_regs[1][R_CPUIO1] = 0;
            }
            if ( data & 0x20 )
            {
               m.smp_regs[1][R_CPUIO2] = 0;
               m.smp_regs[1][R_CPUIO3] = 0;
            }

            /* timers */
            {
               for ( i = 0; i < TIMER_COUNT; i++ )
               {
                  Timer* t = (Timer*)&m.timers [i];
                  int enabled = data >> i & 1;
                  if ( t->enabled != enabled )
                  {
                     if ( time >= t->next_time )
                        t = spc_run_timer_( t, time );
                     t->enabled = enabled;
                     if ( enabled )
                     {
                        t->divider = 0;
                        t->counter = 0;
                     }
                  }
               }
            }
            spc_enable_rom( data & 0x80 );
         }
         break;
   }
}

/* Out-of-line slow path: SPC700 hardware-register write
 * ($F0-$FF) and IPL-ROM area shadow ($FFC0-$FFFF). The fast
 * path — plain RAM write for the other ~65,440 addresses — runs
 * inline in the spc_cpu_write macro below, which calls this
 * function only when the address falls in one of the two slow
 * regions.
 *
 * RAM is written by the macro before this is invoked; this body
 * only handles the side-effects (DSP / timer / IPL-ROM shadow). */
#ifdef __GNUC__
__attribute__((noinline))
#endif
static void spc_cpu_write_io( unsigned data, uint16_t addr, int32_t time )
{
	int32_t reg = addr - 0xF0;
	if ( reg < REG_COUNT ) /* 87%: $F0-$FF hardware registers */
	{
		m.smp_regs[0][reg] = (uint8_t) data;

		/* Registers other than $F2 and $F4-$F7
		   if ( reg != 2 && reg != 4 && reg != 5 && reg != 6 && reg != 7 )
		   TODO: this is a bit on the fragile side */

         if ( (0x2F00 & (1 << (15 - reg))) == 0 ) /* 36% */
		{
			if ( reg == R_DSPDATA ) /* 99% */
			{
				DSP_WRITE( time, data )
			}
			else
				spc_cpu_write_smp_reg_( data, time, reg);
		}
	}
	/* IPL-ROM area shadow ($FFC0-$FFFF). The else branch from the
	 * original function: the macro gates the middle range
	 * ($0100-$FFBF) out so it is never reached here. */
	else
	{
		reg -= ROM_ADDR - 0xF0;
		if ( reg >= 0 ) /* IPL ROM area or address wrapped around */
		{
			m.hi_ram [reg] = (uint8_t) data;
			if ( m.rom_enabled )
				m.ram.ram[reg + ROM_ADDR] = m.rom [reg]; /* restore overwritten ROM */
		}
	}
}

/* SPC700 memory write fast path.
 *
 * Folded to a do-while-0 macro (no return value, so plain C, no
 * GCC statement-expression extension needed). The preprocessor
 * splices the body at every use site, bypassing the inline cost
 * model the way memory_speed and spc_cpu_read are.
 *
 * The slow regions are $00F0-$00FF (hardware registers) and
 * $FFC0-$FFFF (IPL-ROM shadow). The middle range $0100-$FFBF was a
 * no-op in the original function: \`reg < REG_COUNT\` was false and
 * the else branch's \`reg -= ROM_ADDR - 0xF0; if (reg >= 0)\` was
 * also false. The macro tests both slow regions inline and only
 * tail-calls spc_cpu_write_io when one is hit, so direct-page
 * writes with DP=1 ($0100-$01FF) — which the original would have
 * called through but then short-circuited — stay fully inline.
 *
 * Each argument is captured into a local so a side-effecting call
 * site is safe; no current site does that, but the same trap that
 * bit spc_cpu_read with READ_PC(++pc) is easy to fall into. */
#define spc_cpu_write(data, addr, time) do { \
	unsigned _spcw_data = (data); \
	uint16_t _spcw_addr = (addr); \
	int32_t  _spcw_time = (time); \
	DSP_BEFORE_WRITE( _spcw_addr ); \
	m.ram.ram[_spcw_addr] = (uint8_t) _spcw_data; \
	if ((unsigned) (_spcw_addr - 0xF0) < 0x10 || _spcw_addr >= ROM_ADDR) \
		spc_cpu_write_io(_spcw_data, _spcw_addr, _spcw_time); \
} while (0)

/* CPU read */

/* Out-of-line slow path: SPC700 hardware register read (addr in
 * [0xF0, 0xFF]). The fast path — plain RAM read for the other
 * 65,520 addresses — is in the inline wrapper below, so this body
 * never runs unless the SPC700 actually touched one of its 16
 * memory-mapped registers.
 *
 * __attribute__((noinline)) keeps GCC from inlining this back into
 * spc_cpu_read; without it the optimizer notices spc_cpu_read is
 * the only caller and folds them together, restoring the original
 * monolithic shape and defeating the purpose of the split. */
#ifdef __GNUC__
__attribute__((noinline))
#endif
static int spc_cpu_read_io ( uint16_t addr, int32_t time )
{
	int32_t result = m.ram.ram[addr];
	int32_t reg    = addr - 0x100 + 0x10 - R_T0OUT;

	/* Timers */
	if ( (uint32_t) reg < TIMER_COUNT ) /* 90% */
	{
		Timer* t = &m.timers [reg];
		if ( time >= t->next_time )
			t = spc_run_timer_( t, time );
		result = t->counter;
		t->counter = 0;
	}
	/* Other registers */
	else /* 10% */
	{
		int32_t reg_tmp = reg + R_T0OUT;
		result = m.smp_regs[1][reg_tmp];
		reg_tmp -= R_DSPADDR;
		/* DSP addr and data */
		if ( (uint32_t) reg_tmp <= 1 ) /* 4% 0xF2 and 0xF3 */
		{
			result = m.smp_regs[0][R_DSPADDR];
			if ( (uint32_t) reg_tmp == 1 )
			{
				DSP_READ( time, result )
			}
		}
	}

	return result;
}

/* spc_cpu_read: SPC700 memory read.
 *
 * Implemented as a static INLINE function rather than a macro. The
 * earlier statement-expression form was replaced with a plain
 * expression macro for MSVC portability, but that macro references
 * its `addr` argument up to three times, and several of the ~50 call
 * sites in the opcode dispatch reach it through wrappers
 * (spc_CPU_mem_bit, READ_DP / READ_DP_TIMER -> CPU_READ_TIMER) that
 * pass address expressions which are themselves re-evaluated. Any
 * such argument with a side effect was therefore stepped multiple
 * times per opcode, corrupting SPC700 execution -- observed as the
 * FF6 sound driver wedging after the first battle (music stops and
 * never resumes while the game keeps running).
 *
 * A static INLINE function evaluates each argument exactly once, like
 * the original statement-expression, and is fully portable (no GCC
 * extension), so it keeps the MSVC fix while restoring correctness.
 * The optimizer inlines it at the call sites just as the macro did. */
static INLINE int spc_cpu_read_fn( uint16_t addr, int32_t time )
{
	if ( (unsigned) ( addr - 0xF0 ) < 0x10 )
		return spc_cpu_read_io( addr, time );
	DSP_BEFORE_READ( addr );
	return (int) m.ram.ram[ addr ];
}
#define spc_cpu_read(addr, time) spc_cpu_read_fn( (addr), (time) )

/***********************************************************************************
 SPC CPU
***********************************************************************************/

/* Inclusion here allows static memory access functions and better optimization */

/* Timers are by far the most common thing read from dp */

#define CPU_READ_TIMER( now, offset, addr_, out ) \
{ \
	int adj_time = now + offset; \
	int dp_addr = addr_; \
	int ti = dp_addr - (R_T0OUT + 0xF0); \
	if ( (unsigned) ti < TIMER_COUNT ) \
	{ \
		Timer* t = &m.timers [ti]; \
		if ( adj_time >= t->next_time ) \
		t = spc_run_timer_( t, adj_time ); \
		out = t->counter; \
		t->counter = 0; \
	} \
	else \
	{ \
		int i, reg; \
		out = ram [dp_addr]; \
		i = dp_addr - 0xF0; \
		if ( (unsigned) i < 0x10 ) \
		{ \
			reg = i; \
			out = m.smp_regs[1][reg]; \
			reg -= R_DSPADDR; \
			/* DSP addr and data */ \
			if ( (unsigned) reg <= 1 ) /* 4% 0xF2 and 0xF3 */ \
			{ \
				out = m.smp_regs[0][R_DSPADDR]; \
				if ( (unsigned) reg == 1 ) \
				{ \
					DSP_READ( adj_time, out ) \
				} \
			} \
		} \
	} \
}

/* spc_run_ counts up to 0, which costs less than to compare with the end each time. */
#define SPC_NOW	(rel_time + end_time)

/* The few instructions that need the opcode again read it again.  If the compiler knew
 * that it is the same it would keep it in a register, for all of them. */
#define OPCODE()	(((const volatile uint8_t *) pc) [-1])

#define READ_TIMER( offset, addr, out )	CPU_READ_TIMER( SPC_NOW, offset, (addr), out )
#define SPC_CPU_READ( offset, addr )		spc_cpu_read((addr), SPC_NOW + (offset) )
#define SPC_CPU_WRITE( offset, addr, data )	spc_cpu_write((data), (addr), SPC_NOW + (offset) )

#define spc_CPU_mem_bit(pc, when, result) \
   addr = GET_LE16( pc ); \
   t = spc_cpu_read((addr & 0x1FFF), (when)) >> (addr >> 13); \
   result = ((t << 8) & 0x100)

#define DP_ADDR( addr )                     (dp + (addr))

#define READ_DP_TIMER( offset, addr, out )   CPU_READ_TIMER( SPC_NOW, offset, DP_ADDR( addr ), out )
#define READ_DP( offset, addr )             SPC_CPU_READ( offset, DP_ADDR( addr ) )
#define WRITE_DP( offset, addr, data )      SPC_CPU_WRITE( offset, DP_ADDR( addr ), data )

#define READ_PROG16( addr )                 GET_LE16( ram + (addr) )

#define SET_PC( n ) \
{ \
	const int to_ = (n); \
	DSP_BEFORE_JUMP( to_ ); \
	pc = ram + to_; \
}
#define GET_PC()        (pc - ram)
#define READ_PC( pc )   (*(pc))

#define SET_SP( v )     (sp = ram + 0x101 + (v))
#define GET_SP()        (sp - 0x101 - ram)

#define PUSH16( v )     (sp -= 2, SET_LE16( sp, v ))
#define PUSH( v )       (void) (*--sp = (uint8_t) (v))
#define POP( out )      (void) ((out) = *sp++)

#define GET_PSW( out )\
{\
	out = psw & ~(N80 | P20 | Z02 | C01);\
	out |= c  >> 8 & C01;\
	out |= dp >> 3 & P20;\
	out |= ((nz >> 4) | nz) & N80;\
	if ( !(uint8_t) nz ) out |= Z02;\
}

#define SET_PSW( in )\
{\
	psw = in;\
	c   = in << 8;\
	dp  = in << 3 & 0x100;\
	nz  = (in << 4 & 0x800) | (~in & Z02);\
}

/* The flags as the instructions leave them.  The SPC700 is run up to the end of a line
 * and up to each access of a port, and mostly nobody looks at them in between: so they
 * stay like that, and are only made into m.cpu_regs.psw where that is needed. */
static struct
{
	int apart;      /* m.cpu_regs.psw is from before, and it is these */
	int psw, c, dp, nz;
} spc_flags;

static void spc_flags_together( void )
{
	int temp;
	const int psw = spc_flags.psw, c = spc_flags.c, dp = spc_flags.dp, nz = spc_flags.nz;

	if ( !spc_flags.apart )
		return;
	GET_PSW( temp );
	m.cpu_regs.psw  = (uint8_t) temp;
	spc_flags.apart = 0;
}

/* Most sound programs wait for a timer this way:
 *
 *	mov a,timer; beq back to it
 *
 * It has read a zero now, and will until the timer has gone round.  Returns the
 * time of the last of the reads that are sure to, of those there is time for:
 * nothing is different then.  next is behind the MOV, which is length long. */
static S9X_NOINLINE_HOT int spc_wait_timer( const uint8_t *next, int length, int timer, int time, int end )
{
	const Timer *t  = &m.timers [timer];
	const int round = m.cycle_table [next [-length]] + m.cycle_table [0xF0];

	if ( next [0] != 0xF0 || next [1] != (uint8_t) (-length - 2) || allow_time_overflow )
		return time;
	if ( t->enabled )
	{
		const int counts = t->next_time + TIMER_MUL( t, IF_0_THEN_256( t->period - t->divider ) - 1 );
		if ( end >= counts )
			end = counts - 1;
	}
	while ( time + round <= end )
		time += round;
	return time;
}

#define SPC_WAIT_TIMER( addr, value, length ) \
{ \
	const unsigned timer_ = (addr) - (R_T0OUT + 0xF0); \
	if ( !(uint8_t) (value) && timer_ < TIMER_COUNT ) \
		rel_time = spc_wait_timer( pc, length, timer_, SPC_NOW, end_time ) - end_time; \
}

/* spc_run_ is the SPC700 instruction dispatcher. Its address-mode
   macros (ADDR_MODES, ADDR_MODES_, ADDR_MODES_NO_DP, LOGICAL_OP) deliberately
   chain case labels via fallthrough to share the address calculation
   prologue across opcodes. The same macros also redeclare locals named
   't' and 'addr' inside nested blocks, shadowing the function-scope
   declarations - this is upstream Blargg code where renaming locals is
   unsafe. Silence both warnings around the whole function. */
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wshadow"
#endif

static S9X_NOINLINE_HOT uint8_t* spc_run_( int end_time )
{
   unsigned addr, t;
   unsigned tmp_spc_cpu_mem_bit;
	int dp, nz, c, psw, a, x, y;
	uint8_t *ram, *pc, *sp;
	int rel_time = m.spc_time - end_time; /* until it is over */
	ram = m.ram.ram;
	a = m.cpu_regs.a;
	x = m.cpu_regs.x;
	y = m.cpu_regs.y;

	SET_PC( m.cpu_regs.pc );
	SET_SP( m.cpu_regs.sp );
	if ( spc_flags.apart )
	{
		psw = spc_flags.psw;
		c   = spc_flags.c;
		dp  = spc_flags.dp;
		nz  = spc_flags.nz;
	}
	else
		SET_PSW( m.cpu_regs.psw );

	goto loop;


	/* Main loop */

cbranch_taken_loop:
	pc += *(int8_t const*) pc;
inc_pc_loop:
	pc++;
loop:
	{
		/* As wide as an address, so that they need not be made that for the
		 * tables and the RAM. */
		size_t data;
		unsigned nth; /* bit */
		const size_t opcode = *pc;

		/* An instruction that would end after the time there is waits for the
		 * next run.  With allow_time_overflow it only has to begin before. */
		if ( (rel_time += m.cycle_table [opcode]) > 0
				&& (!allow_time_overflow || rel_time >= m.cycle_table [*pc]) )
			goto out_of_time;

		/* TODO: if PC is at end of memory, this will get wrong operand (very obscure) */
		data = *++pc;
		switch ( opcode )
		{

			/* Common instructions */

#define BRANCH( cond )\
			{\
				pc++;\
				pc += (int8_t) data;\
				if ( cond )\
				goto loop;\
				pc -= (int8_t) data;\
				rel_time -= 2;\
				goto loop;\
			}

			case 0xF0: /* BEQ */
				BRANCH( !(uint8_t) nz ) /* 89% taken */

			case 0xD0: /* BNE */
					BRANCH( (uint8_t) nz )

			case 0x3F:
					{ /* CALL */
						int old_addr = GET_PC() + 2;
						SET_PC( GET_LE16( pc ) );
						PUSH16( old_addr );
						goto loop;
					}
			case 0x6F: /* RET */
					SET_PC( GET_LE16( sp ) );
					sp += 2;
					goto loop;

			case 0xE4: /* MOV a,dp */
					++pc;
					/* 80% from timer */
					READ_DP_TIMER( 0, data, a = nz );
					SPC_WAIT_TIMER( DP_ADDR( data ), nz, 2 );
					goto loop;

			case 0xFA:{ /* MOV dp,dp */
					  int temp;
					  READ_DP_TIMER( -2, data, temp );
					  data = temp + NO_READ_BEFORE_WRITE ;
				  }
				  /* fall through */
			case 0x8F:
				  { /* MOV dp,#imm */
					  int32_t i;
					  int32_t temp = READ_PC( pc + 1 );
					  pc += 2;

					  i = dp + temp;
					  ram [i] = (uint8_t) data;
					  i -= 0xF0;
					  if ( (uint32_t) i < 0x10 ) /* 76% */
					  {
						  m.smp_regs[0][i] = (uint8_t) data;

						  /* Registers other than $F2 and $F4-$F7 */
                    if ( (0x2F00 & (1 << (15 - i))) == 0 ) /* 12% */
						  {
							  if ( i == R_DSPDATA ) /* 99% */
							  {
								  DSP_WRITE( SPC_NOW, data )
							  }
							  else
								  spc_cpu_write_smp_reg_( data, SPC_NOW, i);
						  }
					  }
					  goto loop;
				  }

			case 0xC4: /* MOV dp,a */
				  ++pc;
				  {
					  int i = dp + data;
					  ram [i] = (uint8_t) a;
					  i -= 0xF0;
					  if ( (unsigned) i < 0x10 ) /* 39% */
					  {
						  unsigned sel = i - 2;
						  m.smp_regs[0][i] = (uint8_t) a;

						  if ( sel == 1 ) /* 51% $F3 */
						  {
							  DSP_WRITE( SPC_NOW, a )
						  }
						  else if ( sel > 1 ) /* 1% not $F2 or $F3 */
							  spc_cpu_write_smp_reg_( a, SPC_NOW, i );
					  }
				  }
				  goto loop;

#define CASE( n )   case n:

				  /* Define common address modes based on opcode for immediate mode. Execution
				     ends with data set to the address of the operand. */
#define ADDR_MODES_( op )\
				  CASE( op - 0x02 ) /* (X) */\
				  data = x + dp;\
				  pc--;\
				  goto end_##op;\
				  CASE( op + 0x0F ) /* (dp)+Y */\
				  data = READ_PROG16( data + dp ) + y;\
				  goto end_##op;\
				  CASE( op - 0x01 ) /* (dp+X) */\
				  data = READ_PROG16( ((uint8_t) (data + x)) + dp );\
				  goto end_##op;\
				  CASE( op + 0x0E ) /* abs+Y */\
				  data += y;\
				  goto abs_##op;\
				  CASE( op + 0x0D ) /* abs+X */\
				  data += x;\
				  CASE( op - 0x03 ) /* abs */\
				  abs_##op:\
				  data += 0x100 * READ_PC( ++pc );\
				  goto end_##op;\
				  CASE( op + 0x0C ) /* dp+X */\
				  data = (uint8_t) (data + x);

#define ADDR_MODES_NO_DP( op )\
				  ADDR_MODES_( op )\
				  data += dp;\
				  end_##op:

#define ADDR_MODES( op )\
				  ADDR_MODES_( op )\
				  CASE( op - 0x04 ) /* dp */\
				  data += dp;\
				  end_##op:

				  /* 1. 8-bit Data Transmission Commands. Group I */

				  ADDR_MODES_NO_DP( 0xE8 ) /* MOV A,addr */
					  a = nz = SPC_CPU_READ( 0, data );
				  goto inc_pc_loop;

			case 0xBF:
				  {
					  /* MOV A,(X)+ */
					  int temp = x + dp;
					  x = (uint8_t) (x + 1);
					  a = nz = SPC_CPU_READ( -1, temp );
					  goto loop;
				  }

			case 0xE8: /* MOV A,imm */
				  a  = data;
				  nz = data;
				  goto inc_pc_loop;

			case 0xF9: /* MOV X,dp+Y */
				  data = (uint8_t) (data + y);
			case 0xF8: /* MOV X,dp */
				  pc++;
				  READ_DP_TIMER( 0, data, x = nz );
				  SPC_WAIT_TIMER( DP_ADDR( data ), nz, 2 );
				  goto loop;

			case 0xE9: /* MOV X,abs */
				  data = GET_LE16( pc );
				  ++pc;
				  data = SPC_CPU_READ( 0, data );
			case 0xCD: /* MOV X,imm */
				  x  = data;
				  nz = data;
				  goto inc_pc_loop;

			case 0xFB: /* MOV Y,dp+X */
				  data = (uint8_t) (data + x);
			case 0xEB: /* MOV Y,dp */
				  /* 70% from timer */
				  pc++;
				  READ_DP_TIMER( 0, data, y = nz );
				  SPC_WAIT_TIMER( DP_ADDR( data ), nz, 2 );
				  goto loop;

			case 0xEC:
				  { /* MOV Y,abs */
					  int temp = GET_LE16( pc );
					  pc += 2;
					  DSP_BEFORE_READ( temp );
					  READ_TIMER( 0, temp, y = nz );
					  SPC_WAIT_TIMER( temp, nz, 3 );
					  /* y = nz = SPC_CPU_READ( 0, temp ); */
					  goto loop;
				  }

			case 0x8D: /* MOV Y,imm */
				  y  = data;
				  nz = data;
				  goto inc_pc_loop;

				  /* 2. 8-BIT DATA TRANSMISSION COMMANDS, GROUP 2 */

				  ADDR_MODES_NO_DP( 0xC8 ) /* MOV addr,A */
					  SPC_CPU_WRITE( 0, data, a );
				  goto inc_pc_loop;

				  {
					  int temp;
					  case 0xCC: /* MOV abs,Y */
					  temp = y;
					  goto mov_abs_temp;
					  case 0xC9: /* MOV abs,X */
					  temp = x;
mov_abs_temp:
					  SPC_CPU_WRITE( 0, GET_LE16( pc ), temp );
					  pc += 2;
					  goto loop;
				  }

			case 0xD9: /* MOV dp+Y,X */
				  data = (uint8_t) (data + y);
			case 0xD8: /* MOV dp,X */
				  SPC_CPU_WRITE( 0, data + dp, x );
				  goto inc_pc_loop;

			case 0xDB: /* MOV dp+X,Y */
				  data = (uint8_t) (data + x);
			case 0xCB: /* MOV dp,Y */
				  SPC_CPU_WRITE( 0, data + dp, y );
				  goto inc_pc_loop;

				  /* 3. 8-BIT DATA TRANSMISSION COMMANDS, GROUP 3. */

			case 0x7D: /* MOV A,X */
				  a  = x;
				  nz = x;
				  goto loop;

			case 0xDD: /* MOV A,Y */
				  a  = y;
				  nz = y;
				  goto loop;

			case 0x5D: /* MOV X,A */
				  x  = a;
				  nz = a;
				  goto loop;

			case 0xFD: /* MOV Y,A */
				  y  = a;
				  nz = a;
				  goto loop;

			case 0x9D: /* MOV X,SP */
				  x = nz = GET_SP();
				  goto loop;

			case 0xBD: /* MOV SP,X */
				  SET_SP( x );
				  goto loop;

				  /* case 0xC6: // MOV (X),A (handled by MOV addr,A in group 2) */

			case 0xAF: /* MOV (X)+,A */
				  WRITE_DP( 0, x, a + NO_READ_BEFORE_WRITE  );
				  x++;
				  goto loop;

				  /* 5. 8-BIT LOGIC OPERATION COMMANDS */

#define LOGICAL_OP( op, func )\
				  ADDR_MODES( op ) /* addr */\
				  data = SPC_CPU_READ( 0, data );\
			case op: /* imm */\
					  nz = a func##= data;\
				  goto inc_pc_loop;\
				  {   unsigned addr;\
					  case op + 0x11: /* X,Y */\
								   data = READ_DP( -2, y );\
					  addr = x + dp;\
					  goto addr_##op;\
					  case op + 0x01: /* dp,dp */\
								     data = READ_DP( -3, data );\
					  case op + 0x10:{/*dp,imm*/\
								 uint8_t const* addr2 = pc + 1;\
								 pc += 2;\
								 addr = READ_PC( addr2 ) + dp;\
							 }\
					  addr_##op:\
					  nz = data func SPC_CPU_READ( -1, addr );\
					  SPC_CPU_WRITE( 0, addr, nz );\
					  goto loop;\
				  }

				  LOGICAL_OP( 0x28, & ); /* AND */

				  LOGICAL_OP( 0x08, | ); /* OR */

				  LOGICAL_OP( 0x48, ^ ); /* EOR */

				  /* 4. 8-BIT ARITHMETIC OPERATION COMMANDS */

				  ADDR_MODES( 0x68 ) /* CMP addr */
					  data = SPC_CPU_READ( 0, data );
			case 0x68: /* CMP imm */
				  nz = a - data;
				  c = ~nz;
				  nz &= 0xFF;
				  goto inc_pc_loop;

			case 0x79: /* CMP (X),(Y) */
				  data = READ_DP( -2, y );
				  nz = READ_DP( -1, x ) - data;
				  c = ~nz;
				  nz &= 0xFF;
				  goto loop;

			case 0x69: /* CMP dp,dp */
				  data = READ_DP( -3, data );
			case 0x78: /* CMP dp,imm */
				  ++pc; /* spc_cpu_read is now a plain macro and would
				         * evaluate ++pc multiple times if inlined into
				         * the READ_DP arg. Step pc here, then pass the
				         * resulting *pc through READ_PC. */
				  nz = READ_DP( -1, READ_PC( pc ) ) - data;
				  c = ~nz;
				  nz &= 0xFF;
				  goto inc_pc_loop;

			case 0x3E: /* CMP X,dp */
				  data += dp;
				  goto cmp_x_addr;
			case 0x1E: /* CMP X,abs */
				  data = GET_LE16( pc );
				  pc++;
cmp_x_addr:
				  data = SPC_CPU_READ( 0, data );
			case 0xC8: /* CMP X,imm */
				  nz = x - data;
				  c = ~nz;
				  nz &= 0xFF;
				  goto inc_pc_loop;

			case 0x7E: /* CMP Y,dp */
				  data += dp;
				  goto cmp_y_addr;
			case 0x5E: /* CMP Y,abs */
				  data = GET_LE16( pc );
				  pc++;
cmp_y_addr:
				  data = SPC_CPU_READ( 0, data );
			case 0xAD: /* CMP Y,imm */
				  nz = y - data;
				  c = ~nz;
				  nz &= 0xFF;
				  goto inc_pc_loop;

				  {
					  /* SBC adds the complement, and is the same from there. */
					  int addr;
					  case 0x99: /* ADC (x),(y) */
					  data = READ_DP( -2, y );
					  goto adc_xy;
					  case 0xB9: /* SBC (x),(y) */
					  data = READ_DP( -2, y ) ^ 0xFF;
adc_xy:
					  pc--; /* compensate for inc later */
					  addr = x + dp;
					  goto adc_addr;
					  case 0x89: /* ADC dp,dp */
					  data = READ_DP( -3, data );
					  goto adc_dp;
					  case 0xA9: /* SBC dp,dp */
					  data = READ_DP( -3, data );
					  case 0xB8: /* SBC dp,imm */
					  data ^= 0xFF;
					  case 0x98: /* ADC dp,imm */
adc_dp:
					  addr = READ_PC( ++pc ) + dp;
adc_addr:
					  nz = SPC_CPU_READ( -1, addr );
					  goto adc_data;

					  ADDR_MODES( 0xA8 ) /* SBC addr */
						  data = SPC_CPU_READ( 0, data );
					  case 0xA8: /* SBC imm */
					  data ^= 0xFF;
					  goto adc_a;

					  ADDR_MODES( 0x88 ) /* ADC addr */
						  data = SPC_CPU_READ( 0, data );
					  case 0x88: /* ADC imm */
adc_a:
					  addr = -1; /* A */
					  nz = a;
adc_data: {
		  int flags;

		  flags = (int) data ^ nz;
		  nz += (int) data + (c >> 8 & 1);
		  flags ^= nz;

		  psw = (psw & ~(V40 | H08)) |
			  (flags >> 1 & H08) |
			  ((flags + 0x80) >> 2 & V40);
		  c = nz;
		  if ( addr < 0 )
		  {
			  a = (uint8_t) nz;
			  goto inc_pc_loop;
		  }
		  SPC_CPU_WRITE( 0, addr, /*(uint8_t)*/ nz );
		  goto inc_pc_loop;
	  }

				  }

				  /* 6. ADDITION & SUBTRACTION COMMANDS */

#define INC_DEC_REG( reg, op )\
				  nz  = reg op;\
				  reg = (uint8_t) nz;\
				  goto loop;

			case 0xBC: INC_DEC_REG( a, + 1 ) /* INC A */
			case 0x3D: INC_DEC_REG( x, + 1 ) /* INC X */
			case 0xFC: INC_DEC_REG( y, + 1 ) /* INC Y */

			case 0x9C: INC_DEC_REG( a, - 1 ) /* DEC A */
			case 0x1D: INC_DEC_REG( x, - 1 ) /* DEC X */
			case 0xDC: INC_DEC_REG( y, - 1 ) /* DEC Y */

			case 0x9B: /* DEC dp+X */
			case 0xBB: /* INC dp+X */
				   data = (uint8_t) (data + x);
			case 0x8B: /* DEC dp */
			case 0xAB: /* INC dp */
				   data += dp;
				   nz = (OPCODE() >> 4 & 2) - 1;
				   goto inc_abs;
			case 0x8C: /* DEC abs */
			case 0xAC: /* INC abs */
				   data = GET_LE16( pc );
				   nz = (OPCODE() >> 4 & 2) - 1;
				   pc++;
inc_abs:
				   nz += SPC_CPU_READ( -1, data );
				   SPC_CPU_WRITE( 0, data, /*(uint8_t)*/ nz );
				   goto inc_pc_loop;

				   /* 7. SHIFT, ROTATION COMMANDS */

			case 0x5C: /* LSR A */
				   c = 0;
			case 0x7C: /* ROR A */
               {
                  nz = (c >> 1 & 0x80) | (a >> 1);
                  c = a << 8;
                  a = nz;
                  goto loop;
               }

			case 0x1C: /* ASL A */
				  c = 0;
			case 0x3C:
				  {/* ROL A */
					  int temp = c >> 8 & 1;
					  c = a << 1;
					  nz = c | temp;
					  a = (uint8_t) nz;
					  goto loop;
				  }

			case 0x0B: /* ASL dp */
				  c = 0;
				  data += dp;
				  goto rol_mem;
			case 0x1B: /* ASL dp+X */
				  c = 0;
			case 0x3B: /* ROL dp+X */
				  data = (uint8_t) (data + x);
			case 0x2B: /* ROL dp */
				  data += dp;
				  goto rol_mem;
			case 0x0C: /* ASL abs */
				  c = 0;
			case 0x2C: /* ROL abs */
				  data = GET_LE16( pc );
				  pc++;
rol_mem:
				  nz = c >> 8 & 1;
				  nz |= (c = SPC_CPU_READ( -1, data ) << 1);
				  SPC_CPU_WRITE( 0, data, /*(uint8_t)*/ nz );
				  goto inc_pc_loop;

			case 0x4B: /* LSR dp */
				  c = 0;
				  data += dp;
				  goto ror_mem;
			case 0x5B: /* LSR dp+X */
				  c = 0;
			case 0x7B: /* ROR dp+X */
				  data = (uint8_t) (data + x);
			case 0x6B: /* ROR dp */
				  data += dp;
				  goto ror_mem;
			case 0x4C: /* LSR abs */
				  c = 0;
			case 0x6C: /* ROR abs */
				  data = GET_LE16( pc );
				  pc++;
ror_mem: {
		 int temp = SPC_CPU_READ( -1, data );
		 nz = (c >> 1 & 0x80) | (temp >> 1);
		 c = temp << 8;
		 SPC_CPU_WRITE( 0, data, nz );
		 goto inc_pc_loop;
	 }

			case 0x9F: /* XCN */
	 nz = a = (a >> 4) | (uint8_t) (a << 4);
	 goto loop;

	 /* 8. 16-BIT TRANSMISION COMMANDS */

			case 0xBA: /* MOVW YA,dp */
	 a = READ_DP( -2, data );
	 nz = (a & 0x7F) | (a >> 1);
	 y = READ_DP( 0, (uint8_t) (data + 1) );
	 nz |= y;
	 goto inc_pc_loop;

			case 0xDA: /* MOVW dp,YA */
	 WRITE_DP( -1, data, a );
	 WRITE_DP( 0, (uint8_t) (data + 1), y + NO_READ_BEFORE_WRITE  );
	 goto inc_pc_loop;

	 /* 9. 16-BIT OPERATION COMMANDS */

			case 0x3A: /* INCW dp */
			case 0x1A:{/* DECW dp */
					  int temp = (OPCODE() >> 4 & 2) - 1; /* +1 for INCW, -1 for DECW */
					  /* low byte */
					  data += dp;
					  temp += SPC_CPU_READ( -3, data );
					  nz = ((temp >> 1) | temp) & 0x7F;
					  SPC_CPU_WRITE( -2, data, /*(uint8_t)*/ temp );

					  /* high byte */
					  data = (uint8_t) (data + 1) + dp;
					  temp = (uint8_t) ((temp >> 8) + SPC_CPU_READ( -1, data ));
					  nz |= temp;
					  SPC_CPU_WRITE( 0, data, temp );

					  goto inc_pc_loop;
				  }

			case 0x7A: /* ADDW YA,dp */
			case 0x9A:
				  {/* SUBW YA,dp */
					  int result, flags;
					  const int subw = OPCODE() == 0x9A;
					  int lo = READ_DP( -2, data );
					  int hi = READ_DP( 0, (uint8_t) (data + 1) );

					  if ( subw )
					  {
						  lo = (lo ^ 0xFF) + 1;
						  hi ^= 0xFF;
					  }

					  lo += a;
					  result = y + hi + (lo >> 8);
					  flags = hi ^ y ^ result;

					  psw = (psw & ~(V40 | H08)) |
						  (flags >> 1 & H08) |
						  ((flags + 0x80) >> 2 & V40);
					  c = result;
					  a = (uint8_t) lo;
					  result = (uint8_t) result;
					  y = result;
					  nz = (((lo >> 1) | lo) & 0x7F) | result;

					  goto inc_pc_loop;
				  }

			case 0x5A:
				  { /* CMPW YA,dp */
					  int temp;
					  temp = a - READ_DP( -1, data );
					  nz = ((temp >> 1) | temp) & 0x7F;
					  temp = y + (temp >> 8);
					  temp -= READ_DP( 0, (uint8_t) (data + 1) );
					  nz |= temp;
					  c  = ~temp;
					  nz &= 0xFF;
					  goto inc_pc_loop;
				  }

				   /* 10. MULTIPLICATION & DIVISON COMMANDS */

			case 0xCF: { /* MUL YA */
					   unsigned temp = y * a;
					   a = (uint8_t) temp;
					   nz = ((temp >> 1) | temp) & 0x7F;
					   y = temp >> 8;
					   nz |= y;
					   goto loop;
				   }

			case 0x9E: /* DIV YA,X */
				   {
					   unsigned ya = y * 0x100 + a;

					   psw &= ~(H08 | V40);

					   if ( y >= x )
						   psw |= V40;

					   if ( (y & 15) >= (x & 15) )
						   psw |= H08;

					   if ( y < x * 2 )
					   {
						   a = ya / x;
						   y = ya - a * x;
					   }
					   else
					   {
						   a = 255 - (ya - x * 0x200) / (256 - x);
						   y = x   + (ya - x * 0x200) % (256 - x);
					   }

					   nz = (uint8_t) a;
					   a = (uint8_t) a;

					   goto loop;
				   }

				   /* 11. DECIMAL COMPENSATION COMMANDS */

			case 0xDF: /* DAA */
				   if ( a > 0x99 || c & 0x100 )
				   {
					   a += 0x60;
					   c = 0x100;
				   }

				   if ( (a & 0x0F) > 9 || psw & H08 )
					   a += 0x06;

				   nz = a;
				   a = (uint8_t) a;
				   goto loop;

			case 0xBE: /* DAS */
				   if ( a > 0x99 || !(c & 0x100) )
				   {
					   a -= 0x60;
					   c = 0;
				   }

				   if ( (a & 0x0F) > 9 || !(psw & H08) )
					   a -= 0x06;

				   nz = a;
				   a = (uint8_t) a;
				   goto loop;

				   /* 12. BRANCHING COMMANDS */

			case 0x2F: /* BRA rel */
				   pc += (int8_t) data;
				   goto inc_pc_loop;
 
			case 0x30: /* BMI */
				   BRANCH( (nz & NZ_NEG_MASK) )

			case 0x10: /* BPL */
					   BRANCH( !(nz & NZ_NEG_MASK) )

			case 0xB0: /* BCS */
					   BRANCH( c & 0x100 )

			case 0x90: /* BCC */
					   BRANCH( !(c & 0x100) )

			case 0x70: /* BVS */
					   BRANCH( psw & V40 )

			case 0x50: /* BVC */
					   BRANCH( !(psw & V40) )

#define CBRANCH( cond )\
					   {\
						   pc++;\
						   if ( cond )\
							   goto cbranch_taken_loop;\
						   rel_time -= 2;\
						   goto inc_pc_loop;\
					   }

			case 0x03: /* BBS dp.bit,rel */
			case 0x23:
			case 0x43:
			case 0x63:
			case 0x83:
			case 0xA3:
			case 0xC3:
			case 0xE3:
					   nth = OPCODE() >> 5;
					   CBRANCH( READ_DP( -4, data ) >> nth & 1 )

			case 0x13: /* BBC dp.bit,rel */
			case 0x33:
			case 0x53:
			case 0x73:
			case 0x93:
			case 0xB3:
			case 0xD3:
			case 0xF3:
					   nth = OPCODE() >> 5;
					   CBRANCH( !(READ_DP( -4, data ) >> nth & 1) )

			case 0xDE: /* CBNE dp+X,rel */
												   data = (uint8_t) (data + x);
												   /* fall through */
			case 0x2E:{ /* CBNE dp,rel */
					  int temp;
					  /* 61% from timer */
					  READ_DP_TIMER( -4, data, temp );
					  CBRANCH( temp != a )
				  }

			case 0x6E: { /* DBNZ dp,rel */
					   unsigned temp = READ_DP( -4, data ) - 1;
					   WRITE_DP( -3, (uint8_t) data, /*(uint8_t)*/ temp + NO_READ_BEFORE_WRITE  );
					   CBRANCH( temp )
				   }

			case 0xFE: /* DBNZ Y,rel */
				   y = (uint8_t) (y - 1);
				   BRANCH( y )

			case 0x1F: /* JMP [abs+X] */
					   SET_PC( GET_LE16( pc ) + x );
					   /* fall through */
			case 0x5F: /* JMP abs */
					   SET_PC( GET_LE16( pc ) );
					   goto loop;

					   /* 13. SUB-ROUTINE CALL RETURN COMMANDS */

			case 0x0F:{/* BRK */
					  int temp;
					  int ret_addr = GET_PC();
					  DSP_BEFORE_READ( 0xFFDE );
					  SET_PC( READ_PROG16( 0xFFDE ) ); /* vector address verified */
					  PUSH16( ret_addr );
					  GET_PSW( temp );
					  psw = (psw | B10) & ~I04;
					  PUSH( temp );
					  goto loop;
				  }

			case 0x4F:{/* PCALL offset */
					  int ret_addr = GET_PC() + 1;
					  SET_PC( 0xFF00 | data );
					  PUSH16( ret_addr );
					  goto loop;
				  }

			case 0x01: /* TCALL n */
			case 0x11:
			case 0x21:
			case 0x31:
			case 0x41:
			case 0x51:
			case 0x61:
			case 0x71:
			case 0x81:
			case 0x91:
			case 0xA1:
			case 0xB1:
			case 0xC1:
			case 0xD1:
			case 0xE1:
			case 0xF1: {
					   int ret_addr = GET_PC();
					   const int entry = 0xFFDE - (OPCODE() >> 3);
					   DSP_BEFORE_READ( 0xFFDE );
					   SET_PC( READ_PROG16( entry ) );
					   PUSH16( ret_addr );
					   goto loop;
				   }

				   /* 14. STACK OPERATION COMMANDS */

				   {
					   int temp;
					   case 0x7F: /* RET1 */
					   temp = *sp;
					   SET_PC( GET_LE16( sp + 1 ) );
					   sp += 3;
					   goto set_psw;
					   case 0x8E: /* POP PSW */
					   POP( temp );
set_psw:
					   SET_PSW( temp );
					   goto loop;
				   }

			case 0x0D: { /* PUSH PSW */
					   int temp;
					   GET_PSW( temp );
					   PUSH( temp );
					   goto loop;
				   }

			case 0x2D: /* PUSH A */
				   PUSH( a );
				   goto loop;

			case 0x4D: /* PUSH X */
				   PUSH( x );
				   goto loop;

			case 0x6D: /* PUSH Y */
				   PUSH( y );
				   goto loop;

			case 0xAE: /* POP A */
				   POP( a );
				   goto loop;

			case 0xCE: /* POP X */
				   POP( x );
				   goto loop;

			case 0xEE: /* POP Y */
				   POP( y );
				   goto loop;

				   /* 15. BIT OPERATION COMMANDS */

			case 0x02: /* SET1 */
			case 0x22:
			case 0x42:
			case 0x62:
			case 0x82:
			case 0xA2:
			case 0xC2:
			case 0xE2:
			case 0x12: /* CLR1 */
			case 0x32:
			case 0x52:
			case 0x72:
			case 0x92:
			case 0xB2:
			case 0xD2:
			case 0xF2:
               {
                  int bit = 1 << (OPCODE() >> 5);
                  int mask = ~bit;
                  if ( OPCODE() & 0x10 )
                     bit = 0;
                  data += dp;
                  SPC_CPU_WRITE( 0, data, (SPC_CPU_READ( -1, data ) & mask) | bit );
                  goto inc_pc_loop;
               }

			case 0x0E: /* TSET1 abs */
			case 0x4E: /* TCLR1 abs */
				   data = GET_LE16( pc );
				   {
					   const int tset = OPCODE() == 0x0E;
					   unsigned temp = SPC_CPU_READ( -2, data );
					   pc += 2;
					   nz = (uint8_t) (a - temp);
					   temp &= ~a;
					   if ( tset )
						   temp |= a;
					   SPC_CPU_WRITE( 0, data, temp );
				   }
				   goto loop;

			case 0x4A: /* AND1 C,mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW, tmp_spc_cpu_mem_bit);
				   c &= tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

			case 0x6A: /* AND1 C,/mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW, tmp_spc_cpu_mem_bit);
				   c &= ~tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

			case 0x0A: /* OR1 C,mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW - 1, tmp_spc_cpu_mem_bit);
				   c |= tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

			case 0x2A: /* OR1 C,/mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW - 1, tmp_spc_cpu_mem_bit);
				   c |= ~tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

			case 0x8A: /* EOR1 C,mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW - 1, tmp_spc_cpu_mem_bit);
				   c ^= tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

			case 0xEA: /* NOT1 mem.bit */
				   data = GET_LE16( pc );
				   pc += 2;
				   {
					   unsigned temp = SPC_CPU_READ( -1, data & 0x1FFF );
					   temp ^= 1 << (data >> 13);
					   SPC_CPU_WRITE( 0, data & 0x1FFF, temp );
				   }
				   goto loop;

			case 0xCA: /* MOV1 mem.bit,C */
				   data = GET_LE16( pc );
				   pc += 2;
				   {
					   unsigned temp, bit;
					   temp = SPC_CPU_READ( -2, data & 0x1FFF );
					   bit = data >> 13;
					   temp = (temp & ~(1 << bit)) | ((c >> 8 & 1) << bit);
					   SPC_CPU_WRITE( 0, data & 0x1FFF, temp + NO_READ_BEFORE_WRITE  );
				   }
				   goto loop;

			case 0xAA: /* MOV1 C,mem.bit */
               spc_CPU_mem_bit(pc, SPC_NOW, tmp_spc_cpu_mem_bit);
				   c = tmp_spc_cpu_mem_bit;
				   pc += 2;
				   goto loop;

				   /* 16. PROGRAM PSW FLAG OPERATION COMMANDS */

			case 0x60: /* CLRC */
				   c = 0;
				   goto loop;

			case 0x80: /* SETC */
				   c = ~0;
				   goto loop;

			case 0xED: /* NOTC */
				   c ^= 0x100;
				   goto loop;

			case 0xE0: /* CLRV */
				   psw &= ~(V40 | H08);
				   goto loop;

			case 0x20: /* CLRP */
				   dp = 0;
				   goto loop;

			case 0x40: /* SETP */
				   dp = 0x100;
				   goto loop;

			case 0xA0: /* EI */
				   psw |= I04;
				   goto loop;

			case 0xC0: /* DI */
				   psw &= ~I04;
				   goto loop;

				   /* 17. OTHER COMMANDS */

			case 0x00: /* NOP */
				   goto loop;

			case 0xFF:
				   { /* STOP */
					   /* handle PC wrap-around */
					   unsigned addr = GET_PC() - 1;
					   if ( addr >= 0x10000 )
					   {
						   addr &= 0xFFFF;
						   SET_PC( addr );
						   /* dprintf( "SPC: PC wrapped around\n" ); */
						   goto loop;
					   }
				   }
				  /* fall through */
			case 0xEF: /* SLEEP */
				  --pc;
				  rel_time = 0;
				  goto stop;
		} /* switch */
	}   
out_of_time:
	rel_time -= m.cycle_table [*pc]; /* undo partial execution of opcode */
stop:

	/* Uncache registers */
	m.cpu_regs.pc = (uint16_t) GET_PC();
	m.cpu_regs.sp = ( uint8_t) GET_SP();
	m.cpu_regs.a  = ( uint8_t) a;
	m.cpu_regs.x  = ( uint8_t) x;
	m.cpu_regs.y  = ( uint8_t) y;
	spc_flags.apart = 1;
	spc_flags.psw   = psw;
	spc_flags.c     = c;
	spc_flags.dp    = dp;
	spc_flags.nz    = nz;
	m.spc_time = end_time + rel_time;
	return &m.smp_regs[0][R_CPUIO0];
}

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

/* Waits of the SPC700.
 *
 * Most of what a sound program does is to look at the ports and at a timer, in
 * calls of a few functions, until there is something in one of them.  One round of
 * that has more instructions than there is time for in a scanline, which is about
 * as long as a run is.  So it is taken down once, over as many runs as it takes,
 * with the registers before each instruction and how long that took.  If the
 * registers are the same after it, and it wrote nothing that was not there before,
 * the next round does the same: then the SPC700 is parked.
 *
 * It goes on when the SNES writes something else to a port, and before the first
 * read that a timer has something for.  Nothing else changes what it reads, but for
 * the echo: it is not parked where that could be written to what it uses.
 *
 * Until then nobody sees how far it is, so a run and the end of a line do nothing
 * but keep the time.  The SPC700, the timers and the DSP are behind then, and catch
 * up when it goes on, or at the end of the frame.  The DSP has more samples to do at
 * a time for that too.
 *
 * None of this is in a state.  That has everything as it is without it. */
#define SPC_ROUND	64	/* the most instructions, with those on the way to it */
#define SPC_NO_TIMER	0xff

enum { SPC_FREE, SPC_TAKEN_DOWN, SPC_PARKED };

typedef struct
{
	spc_regs_t regs;  /* before it */
	uint8_t need;     /* the time that there has to be for it */
	uint8_t took;
	uint8_t timer;    /* that it reads and finds nothing in, or SPC_NO_TIMER */
} spc_step_t;

static struct
{
	int mode;
	int count;        /* of steps */
	int at;           /* the next one, when it is parked */
	int length;       /* time of a round */
	int again;        /* how many times it began anew */
	int timers;       /* a bit for each that is read */
	int until;        /* the last time before a timer has something */
	int asked;        /* the time that it was last to run to */
	int behind;       /* the ends of lines are still to be done */
	uint32_t pages [8];       /* 256 bytes of RAM each, that are read */
	spc_step_t step [SPC_ROUND];

	/* When to look for one: in a while, and that doubles each time there is
	   none; or at once where the last one was */
	int lines;
	int pause;
	int known;
	int low, high;
	uint16_t where [SPC_ROUND];
} spc_wait;

#define SPC_PAUSE	4
#define SPC_PAUSE_MAX	64

static void spc_wait_free( void )
{
	spc_wait.mode   = SPC_FREE;
	spc_wait.behind = 0;
}

static void spc_wait_begin( void )
{
	spc_wait.mode  = SPC_TAKEN_DOWN;
	spc_wait.count = 0;
	memset( spc_wait.pages, 0, sizeof spc_wait.pages );
}

/* At the end of a line: is it time to look for a wait? */
static void spc_wait_look( void )
{
	const int pc = m.cpu_regs.pc;
	int i;

	if ( spc_wait.mode != SPC_FREE || allow_time_overflow )
		return;
	if ( pc >= spc_wait.low && pc <= spc_wait.high )
		for ( i = 0; i < spc_wait.known; i++ )
			if ( spc_wait.where [i] == pc )
			{
				spc_wait.lines = 0;
				break;
			}
	if ( --spc_wait.lines >= 0 )
		return;
	spc_wait.again = 0;
	spc_wait_begin();
}

/* This is not one. */
static void spc_wait_none( void )
{
	spc_wait.mode  = SPC_FREE;
	spc_wait.pause = spc_wait.pause * 2 > SPC_PAUSE_MAX ? SPC_PAUSE_MAX : spc_wait.pause * 2;
	if ( !spc_wait.pause )
		spc_wait.pause = SPC_PAUSE;
	spc_wait.lines = spc_wait.pause;
}

#define SPC_NEVER	0x4000	/* or not for so long that it can be looked at again then */

/* The time from now when a timer has something that can be read, which can be past */
static int spc_timer_ready( const Timer *t )
{
	if ( t->counter )
		return 0;
	if ( !t->enabled )
		return SPC_NEVER;
	return t->next_time - m.spc_time + TIMER_MUL( t, IF_0_THEN_256( t->period - t->divider ) - 1 );
}

/* What an instruction accesses, and how it goes on */
typedef struct
{
	int read, read2;  /* addresses, or -1 */
	int when;         /* the first is read, from the end */
	int write;
	int writes;       /* bytes */
	int branch;       /* 1 if it is taken, 0 if not, or -1 */
} spc_access_t;

/* 0 if the instruction is none of those that a wait has. */
static int spc_wait_access( spc_access_t *s, int opcode, const uint8_t *next )
{
	const spc_regs_t *const r = &m.cpu_regs;
	const int dp = (r->psw & P20) ? 0x100 : 0;

	s->read   = s->read2 = s->write = s->branch = -1;
	s->when   = 0;
	s->writes = 1;
	switch ( opcode )
	{
		/* NOP, CLRC, SETC, NOTC, CLRP, SETP, what works on registers, and
		 * the second operand is a number */
		case 0x00: case 0x60: case 0x80: case 0xED: case 0x20: case 0x40:
		case 0x7D: case 0xDD: case 0x5D: case 0xFD: case 0x1C: case 0x5C: case 0x3C: case 0x7C:
		case 0xBC: case 0x9C: case 0x3D: case 0x1D: case 0xFC: case 0xDC:
		case 0xE8: case 0xCD: case 0x8D: case 0x68: case 0xC8: case 0xAD:
		case 0x28: case 0x08: case 0x48: case 0x88: case 0xA8:
		case 0x5F:
			return 1;

		/* MOV, CMP, AND, OR, EOR, ADC and SBC with dp */
		case 0xE4: case 0xEB: case 0xF8: case 0x64: case 0x3E: case 0x7E:
		case 0x24: case 0x04: case 0x44: case 0x84: case 0xA4:
			s->read = dp + next [0];
			return 1;

		/* and abs */
		case 0xE5: case 0xEC: case 0xE9: case 0x65: case 0x1E: case 0x5E:
		case 0x25: case 0x05: case 0x45: case 0x85: case 0xA5:
			s->read = GET_LE16( next );
			return 1;

		case 0xF4: case 0xFB: /* MOV dp+X */
			s->read = dp + ((next [0] + r->x) & 0xFF);
			return 1;

		case 0xF5: case 0xF6: /* MOV A,abs+X and abs+Y */
			s->read = GET_LE16( next ) + (opcode == 0xF5 ? r->x : r->y);
			return s->read < ROM_ADDR;

		case 0x78: /* CMP dp,#imm */
			s->read = dp + next [1];
			s->when = -1;
			return 1;

		case 0x69: /* CMP dp,dp */
			s->read  = dp + next [1];
			s->when  = -1;
			s->read2 = dp + next [0];
			return 1;

		case 0xC4: case 0xCB: case 0xD8: /* MOV dp */
			s->write = dp + next [0];
			return 1;

		case 0xC5: case 0xCC: case 0xC9: /* MOV abs */
			s->write = GET_LE16( next );
			return 1;

		case 0xFA: /* MOV dp,dp */
			s->read = dp + next [0];
			s->when = -2;
			/* fall through */
		case 0x8F: /* MOV dp,#imm */
			s->write = dp + next [1];
			return 1;

		case 0x3F: /* CALL */
			s->write  = 0xFF + r->sp;
			s->writes = 2;
			return r->sp >= 2;

		case 0x2D: case 0x4D: case 0x6D: case 0x0D: /* PUSH */
			s->write = 0x100 + r->sp;
			return r->sp >= 2;

		case 0x6F: /* RET */
			s->read2 = 0x102 + r->sp;
			/* fall through */
		case 0xAE: case 0xCE: case 0xEE: /* POP */
			s->read = 0x101 + r->sp;
			return r->sp < 0xFE;

		case 0x2F: s->branch = 1; return 1;
		case 0x10: s->branch = !(r->psw & N80); return 1;
		case 0x30: s->branch = !!(r->psw & N80); return 1;
		case 0x50: s->branch = !(r->psw & V40); return 1;
		case 0x70: s->branch = !!(r->psw & V40); return 1;
		case 0x90: s->branch = !(r->psw & C01); return 1;
		case 0xB0: s->branch = !!(r->psw & C01); return 1;
		case 0xD0: s->branch = !(r->psw & Z02); return 1;
		case 0xF0: s->branch = !!(r->psw & Z02); return 1;

		case 0x03: case 0x23: case 0x43: case 0x63: /* BBS */
		case 0x83: case 0xA3: case 0xC3: case 0xE3:
		case 0x13: case 0x33: case 0x53: case 0x73: /* BBC */
		case 0x93: case 0xB3: case 0xD3: case 0xF3:
		case 0x2E: /* CBNE dp */
			s->read   = dp + next [0];
			s->when   = -4;
			s->branch = 2; /* that depends on it */
			return 1;
	}
	return 0;
}

/* Time goes by.  The timers have theirs from now on. */
static void spc_pass( int time )
{
	m.spc_time += time;
}

/* The next line begins at this time, and that is 0 then.  All times are from there. */
static void spc_pass_line( int end_time )
{
	m.spc_time           -= end_time;
	m.dsp_time           -= end_time;
	m.timers [0].next_time -= end_time;
	m.timers [1].next_time -= end_time;
	m.timers [2].next_time -= end_time;
}

#define SPC_IS_PORT( addr )	(((addr) & ~3) == 0xF0 + R_CPUIO0)

/* The echo buffer goes from page ESA on, and round the end of RAM.  With a length of
 * 0 it has one sample. */
static int spc_echo_hits( int page )
{
	int bytes = (dsp_m.regs [R_EDL] & 0x0F) * 0x800, i;

	if ( bytes < dsp_m.echo_length )
		bytes = dsp_m.echo_length;
	for ( i = 0; !i || i < bytes >> 8; i++, page++ )
		if ( spc_wait.pages [page >> 5 & 7] >> (page & 31) & 1 )
			return 1;
	return 0;
}

/* The steps from this one on are a round. */
static void spc_wait_park( int first )
{
	int i;

	/* What the SNES writes to a port is in RAM as well. */
	spc_wait.pages [0] |= 1;
	if ( !(dsp_m.regs [R_FLG] & 0x20) &&
			(spc_echo_hits( dsp_m.t_esa ) || spc_echo_hits( dsp_m.regs [R_ESA] )) )
	{
		spc_wait_none();
		return;
	}
	spc_wait.count -= first;
	memmove( spc_wait.step, &spc_wait.step [first], spc_wait.count * sizeof spc_wait.step [0] );
	spc_wait.mode   = SPC_PARKED;
	spc_wait.at     = 0;
	spc_wait.length = 0;
	spc_wait.timers = 0;
	spc_wait.pause  = 0;
	spc_wait.lines  = SPC_PAUSE;
	spc_wait.known  = spc_wait.count;
	spc_wait.low    = 0xFFFF;
	spc_wait.high   = 0;
	for ( i = 0; i < spc_wait.count; i++ )
	{
		const spc_step_t *const s = &spc_wait.step [i];
		const int at = s->regs.pc;

		spc_wait.length += s->took;
		if ( s->timer != SPC_NO_TIMER )
			spc_wait.timers |= 1 << s->timer;
		spc_wait.where [i] = (uint16_t) at;
		if ( spc_wait.low > at )
			spc_wait.low = at;
		if ( spc_wait.high < at )
			spc_wait.high = at;
	}
}

/* Runs one instruction and takes it down.  0 if that was the end of it, one way or
 * the other. */
static int spc_wait_step( void )
{
	spc_step_t *const s = &spc_wait.step [spc_wait.count];
	const int pc     = m.cpu_regs.pc;
	const int opcode = m.ram.ram [pc];
	const int need   = m.cycle_table [opcode];
	const uint8_t *const next = &m.ram.ram [pc + 1];
	int read [2], i, time, was = 0;
	spc_access_t a;

	spc_flags_together();

	/* A round ends where it goes back to something. */
	if ( spc_wait.count && pc <= spc_wait.step [spc_wait.count - 1].regs.pc )
		for ( i = spc_wait.count; --i >= 0; )
			if ( spc_wait.step [i].regs.pc == pc
					&& !memcmp( &spc_wait.step [i].regs, &m.cpu_regs, sizeof m.cpu_regs ) )
			{
				spc_wait_park( i );
				return 0;
			}
	if ( spc_wait.count == SPC_ROUND || pc >= 0xFFF0 || !spc_wait_access( &a, opcode, next ) )
	{
		spc_wait_none();
		return 0;
	}

	s->regs  = m.cpu_regs;
	s->need  = (uint8_t) need;
	s->timer = SPC_NO_TIMER;
	spc_wait.pages [pc >> 13] |= (uint32_t) 1 << (pc >> 8 & 31);
	spc_wait.pages [(pc + 2) >> 13] |= (uint32_t) 1 << ((pc + 2) >> 8 & 31);

	read [0] = a.read;
	read [1] = a.read2;
	for ( i = 0; i < 2; i++ )
	{
		const int reg = read [i] - 0xF0;

		if ( read [i] < 0 )
			continue;
		if ( (unsigned) reg >= 0x10 )
			spc_wait.pages [read [i] >> 13] |= (uint32_t) 1 << (read [i] >> 8 & 31);
		else if ( !i && reg >= R_T0OUT )
		{
			const int ready = spc_timer_ready( &m.timers [reg - R_T0OUT] );

			s->timer = (uint8_t) (reg - R_T0OUT);
			if ( need + a.when >= ready )
			{
				/* It has something: that is not for nothing. */
				spc_wait_free();
				spc_wait.lines = 0;
				return 0;
			}
		}
		else if ( !SPC_IS_PORT( read [i] ) && reg != R_F8 && reg != R_F9 )
		{
			spc_wait_none();
			return 0;
		}
	}
	if ( a.write >= 0 )
	{
		if ( (a.write >= 0xF0 && a.write < 0x100 && !SPC_IS_PORT( a.write )) || a.write >= ROM_ADDR )
		{
			spc_wait_none();
			return 0;
		}
		was = GET_LE16( &m.ram.ram [a.write] );
		spc_wait.pages [a.write >> 13] |= (uint32_t) 1 << (a.write >> 8 & 31);
	}

	time = m.spc_time;
	if ( a.branch < 0 )
		spc_run_( time + need );
	else
	{
		/* These are shorter if they go on, and then there could be time for
		 * another one. */
		int to = pc + 2;

		if ( a.branch == 2 )
		{
			int temp = m.ram.ram [a.read];

			if ( s->timer != SPC_NO_TIMER )
			{
				const int when = m.spc_time + need + a.when;

				if ( when >= m.timers [s->timer].next_time )
					spc_run_timer_( &m.timers [s->timer], when );
				temp = 0;
			}
			else if ( a.read >= 0xF0 && a.read < 0x100 )
				temp = m.smp_regs [1] [a.read - 0xF0];
			if ( opcode == 0x2E )
				a.branch = temp != m.cpu_regs.a;
			else
				a.branch = (temp >> (opcode >> 5) & 1) != (opcode >> 4 & 1);
			to++;
		}
		if ( a.branch )
			to += (int8_t) m.ram.ram [to - 1];
		m.cpu_regs.pc = to & 0xFFFF;
		spc_pass( a.branch ? need : need - 2 );
	}
	time = m.spc_time - time;
	s->took = (uint8_t) time;
	spc_wait.count++;

	if ( a.write >= 0 )
	{
		const int now = GET_LE16( &m.ram.ram [a.write] );

		if ( a.writes == 2 ? now != was : (uint8_t) now != (uint8_t) was )
		{
			/* It could be there the next time. */
			if ( ++spc_wait.again > 3 )
			{
				spc_wait_none();
				return 0;
			}
			spc_wait_begin();
		}
	}
	return 1;
}

/* Goes on with the rounds, for as long as there is time and the timers have
 * nothing. */
static void spc_wait_go_on( int end_time )
{
	const spc_step_t *s = &spc_wait.step [spc_wait.at];
	int end = end_time - m.spc_time;
	int first = SPC_NEVER, time = 0, i;

	for ( i = 0; i < TIMER_COUNT; i++ )
		if ( spc_wait.timers >> i & 1 )
		{
			const int ready = spc_timer_ready( &m.timers [i] );

			if ( first > ready )
				first = ready;
		}
	first--; /* the reads are before the time that it has something */
	spc_wait.until = m.spc_time + first;
	spc_wait.asked = end_time;
	if ( first < end )
	{
		end = first;
		spc_wait_free();
		spc_wait.lines = 0;
	}

	/* A branch that is not taken needs two more than it takes. */
	if ( end - 2 >= spc_wait.length )
		time = (end - 2) / spc_wait.length * spc_wait.length;
	while ( time + s->need <= end )
	{
		time += s->took;
		if ( ++spc_wait.at == spc_wait.count )
			spc_wait.at = 0;
		s = &spc_wait.step [spc_wait.at];
	}

	m.cpu_regs      = s->regs;
	spc_flags.apart = 0;
	spc_pass( time );
}

/* The timers go up to where the SPC700 is. */
static void spc_run_timers( void )
{
	int i;

	for ( i = 0; i < TIMER_COUNT; i++ )
	{
		if ( m.spc_time >= m.timers[i].next_time )
			spc_run_timer_( &m.timers [i], m.spc_time );
	}
}

/* And so does the DSP, at the end of a line. */
static void spc_end_line( void )
{
	spc_run_timers();
	if ( m.dsp_time <= m.spc_time - MAX_REG_TIME )
	{
		int due = (m.spc_time - MAX_REG_TIME - m.dsp_time) / CLOCKS_PER_SAMPLE + 1;

		if ( due <= dsp_late.count )
		{
			/* A write in this line has counted them, which can be one more. */
			if ( !DSP_LATE_CODE( m.cpu_regs.pc ) )
				dsp_catch_up();
			return;
		}
		if ( due < DSP_LATE_MAX && dsp_late.pause <= 0 )
		{
			/* What it reads is marked for as long as it is behind. */
			const int late = dsp_late.count;

			if ( (late ? DSP_LATE_CODE( m.cpu_regs.pc ) : dsp_late_begin()) && dsp_late_add( due - late ) )
				return;
			if ( !late )
			{
				dsp_late_done();
				dsp_late.pause = 2;
			}
		}
		if ( dsp_late.in_time | dsp_late.take_echo )
		{
			due -= dsp_late.count;
			dsp_catch_up();
		}
		else
			dsp_late_done();
		dsp_late.pause--;
		m.dsp_time += due * CLOCKS_PER_SAMPLE;
		if ( due )
			dsp_run( due );
	}
}

/* Does the ends of lines that were left out.  The last one began the time at 0. */
static void spc_wait_lines( void )
{
	if ( !spc_wait.behind )
		return;
	spc_wait.behind = 0;
	spc_wait_go_on( 0 );
	spc_end_line();
}

/* Everything is as it would be without a wait. */
static void spc_wait_catch_up( void )
{
	if ( spc_wait.mode == SPC_PARKED )
	{
		const int asked = spc_wait.asked;

		spc_wait_lines();
		spc_wait_go_on( asked );
	}
}

static S9X_NOINLINE_HOT uint8_t* spc_run_wait_( int end_time )
{
	while ( spc_wait.mode == SPC_TAKEN_DOWN )
	{
		if ( m.spc_time + m.cycle_table [m.ram.ram [m.cpu_regs.pc]] > end_time )
			return &m.smp_regs [0] [R_CPUIO0];
		if ( !spc_wait_step() )
			break;
	}
	if ( spc_wait.mode == SPC_PARKED )
	{
		spc_wait_lines();
		spc_wait_go_on( end_time );
	}
	if ( spc_wait.mode == SPC_FREE && m.spc_time + m.cycle_table [m.ram.ram [m.cpu_regs.pc]] <= end_time )
		return spc_run_( end_time );
	return &m.smp_regs [0] [R_CPUIO0];
}

/* Runs the SPC700 up to a time, and returns its ports.  The SNES asks for this
 * many times a line, and often there is not even one instruction to run. */
static INLINE uint8_t* spc_run_until_( int end_time )
{
	if ( m.spc_time + m.cycle_table [m.ram.ram [m.cpu_regs.pc]] > end_time && !allow_time_overflow )
		return &m.smp_regs[0][R_CPUIO0];
	if ( spc_wait.mode != SPC_FREE )
	{
		if ( spc_wait.mode != SPC_PARKED || end_time > spc_wait.until )
			return spc_run_wait_( end_time );
		spc_wait.asked = end_time;
		return &m.smp_regs[0][R_CPUIO0];
	}
	return spc_run_( end_time );
}

/* The SNES writes to a port at this time. */
static INLINE void spc_write_port( int time, int port, uint8_t byte )
{
	uint8_t *const at = &spc_run_until_( time ) [0x10 + port];

	/* What it reads or has written is something else now. */
	if ( spc_wait.mode != SPC_FREE && (*at != byte || m.ram.ram [0xF4 + port] != byte) )
	{
		spc_wait_catch_up();
		spc_wait_free();
	}
	*at = byte;
	m.ram.ram [0xF4 + port] = byte;
}

/* Runs SPC to end_time and starts a new time frame at 0.

   Catches CPU/timer/DSP up to end_time. The DSP writes its samples into
   landing_buffer at dsp_m.out (advanced by dsp_set_output). At end of
   frame the libretro driver pulls everything written via S9xMixSamples,
   which delivers (dsp_m.out - landing_buffer) mono samples and resets
   the cursor for the next frame. There is no per-frame integer-sample
   alignment to maintain - the frontend's resampler handles whatever
   count we deliver via Dynamic Rate Control. */

static void spc_end_frame( int end_time )
{
	if ( spc_wait.mode == SPC_PARKED && end_time <= spc_wait.until )
	{
		spc_pass_line( end_time );
		spc_wait.until  -= end_time;
		spc_wait.asked   = 0;
		spc_wait.behind  = 1;
		return;
	}

	/* Catch CPU up to as close to end as possible. If final instruction
	   would exceed end, does NOT execute it and leaves m.spc_time < end. */

	if ( end_time > m.spc_time )
		spc_run_until_( end_time );

	spc_pass_line( end_time );
	spc_wait.until -= end_time;
	spc_wait.asked  = 0;

	/* Catch timers and DSP up to CPU */
	spc_end_line();

	spc_wait_look();
}

/* Support SNES_MEMORY_APURAM */

uint8_t * spc_apuram(void)
{
	return m.ram.ram;
}

/* Sets tempo, where tempo_unit = normal, tempo_unit / 2 = half speed, etc. */

static void spc_set_tempo( int t )
{
	int timer2_shift, other_shift;
	m.tempo = t;
	timer2_shift = 4; /* 64 kHz */
	other_shift  = 3; /*  8 kHz */
	
	m.timers [2].prescaler = timer2_shift;
	m.timers [1].prescaler = timer2_shift + other_shift;
	m.timers [0].prescaler = timer2_shift + other_shift;
}

static void spc_reset_common( int timer_counter_init )
{
	int i;

	spc_wait_free();
	dsp_kept.count  = 0;
	dsp_kept.voices = 0;
	dsp_late_done();
	for ( i = 0; i < TIMER_COUNT; i++ )
		m.smp_regs[1][R_T0OUT + i] = timer_counter_init;
	
	/* Run IPL ROM */
	memset( &m.cpu_regs, 0, sizeof(m.cpu_regs));
	spc_flags.apart = 0;
	m.cpu_regs.pc = ROM_ADDR;
	
	m.smp_regs[0][R_TEST   ] = 0x0A;
	m.smp_regs[0][R_CONTROL] = 0xB0; /* ROM enabled, clear ports */
	for ( i = 0; i < PORT_COUNT; i++ )
		m.smp_regs[1][R_CPUIO0 + i] = 0;
	
	/* reset time registers */
	m.spc_time      = 0;
	m.dsp_time      = 0;
	m.dsp_time = CLOCKS_PER_SAMPLE + 1;
	
	for ( i = 0; i < TIMER_COUNT; i++ )
	{
		Timer* t = &m.timers [i];
		t->next_time = 1;
		t->divider   = 0;
		t->counter   = 0;
	}
	
	/* Registers were just loaded. Applies these new values. */
	spc_enable_rom( m.smp_regs[0][R_CONTROL] & 0x80 );

	/*	Timer registers have been loaded. Applies these to the timers. Does not 
		reset timer prescalers or dividers. */
	for ( i = 0; i < TIMER_COUNT; i++ )
	{
		Timer* t = &m.timers [i];
		t->period  = IF_0_THEN_256( m.smp_regs[0][R_T0TARGET + i] );
		t->enabled = m.smp_regs[0][R_CONTROL] >> i & 1;
		t->counter = m.smp_regs[1][R_T0OUT + i] & 0x0F;
	}
	
	spc_set_tempo( m.tempo );
}

/*	Resets SPC to power-on state. This resets your output buffer, so you must
	call set_output() after this. */

/* clear_ram is 0 when a state is about to replace all of RAM. */
static void spc_reset (int clear_ram)
{
	m.cpu_regs.pc  = 0xFFC0;
	m.cpu_regs.a   = 0x00;
	m.cpu_regs.x   = 0x00;
	m.cpu_regs.y   = 0x00;
	m.cpu_regs.psw = 0x02;
	m.cpu_regs.sp  = 0xEF;
	if ( clear_ram )
		memset( m.ram.ram, 0x00, 0x10000 );
	else
		memset( &m.ram.ram[0xF0], 0x00, REG_COUNT );

	/*	RAM was just loaded from SPC, with $F0-$FF containing SMP registers
		and timer counts. Copies these to proper registers. */
	m.rom_enabled = dsp_m.rom_enabled = 0;

	/* Loads registers from unified 16-byte format */
	memcpy( m.smp_regs[0], &m.ram.ram[0xF0], REG_COUNT );
	memcpy( m.smp_regs[1], m.smp_regs[0], REG_COUNT );
	
	/* These always read back as 0 */
	m.smp_regs[1][R_TEST    ] = 0;
	m.smp_regs[1][R_CONTROL ] = 0;
	m.smp_regs[1][R_T0TARGET] = 0;
	m.smp_regs[1][R_T1TARGET] = 0;
	m.smp_regs[1][R_T2TARGET] = 0;
	
	/* Put STOP instruction around memory to catch PC underflow/overflow */
	memset( m.ram.padding1, CPU_PAD_FILL, sizeof m.ram.padding1 );
	memset( m.ram.padding2, CPU_PAD_FILL, sizeof m.ram.padding2 );

	spc_reset_common( 0x0F );
	dsp_reset();
}


/*	Emulates pressing reset switch on SNES. This resets your output buffer, so
	you must call set_output() after this. */

static void spc_soft_reset (void)
{
	spc_reset_common( 0 );
	dsp_soft_reset();
}

void NO_OPTIMIZE spc_copy_state( unsigned char** io, dsp_copy_func_t copy )
{
	int i, when;
	const int spc_time = m.spc_time;
	spc_state_copy_t copier;
	copier.func = copy;
	copier.buf = io;
	
	/*	Make state data more readable by putting 64K RAM, 16 SMP registers,
		then DSP (with its 128 registers) first */

	/* RAM */
	spc_enable_rom( 0 ); /* will get re-enabled if necessary in regs_loaded() below */
	spc_copier_copy(&copier, m.ram.ram, 0x10000 );
	
	{
		/* SMP registers */
		uint8_t regs [REG_COUNT], regs_in [REG_COUNT];

		memcpy( regs, m.smp_regs[0], REG_COUNT );
		memcpy( regs_in, m.smp_regs[1], REG_COUNT );

		spc_copier_copy(&copier, regs, sizeof(regs));
		spc_copier_copy(&copier, regs_in, sizeof(regs_in));

		memcpy( m.smp_regs[0], regs, REG_COUNT);
		memcpy( m.smp_regs[1], regs_in, REG_COUNT );

		spc_enable_rom( m.smp_regs[0][R_CONTROL] & 0x80 );
	}
	
	/* CPU registers */
	spc_flags_together();
	SPC_COPY( uint16_t, m.cpu_regs.pc );
	SPC_COPY(  uint8_t, m.cpu_regs.a );
	SPC_COPY(  uint8_t, m.cpu_regs.x );
	SPC_COPY(  uint8_t, m.cpu_regs.y );
	SPC_COPY(  uint8_t, m.cpu_regs.psw );
	SPC_COPY(  uint8_t, m.cpu_regs.sp );
	spc_copier_extra(&copier);
	
	SPC_COPY( int16_t, m.spc_time );
	/* In a state the others are from there. */
	when = m.dsp_time - spc_time;
	SPC_COPY( int16_t, when );
	m.dsp_time = m.spc_time + when;

	/* DSP */
	dsp_copy_state( io, copy );
	
	/* Timers */
	for ( i = 0; i < TIMER_COUNT; i++ )
	{
		Timer *t;

		t = &m.timers [i];
		t->period  = IF_0_THEN_256( m.smp_regs[0][R_T0TARGET + i] );
		t->enabled = m.smp_regs[0][R_CONTROL] >> i & 1;
		when = t->next_time - spc_time;
		SPC_COPY( int16_t, when );
		t->next_time = m.spc_time + when;
		SPC_COPY( uint8_t, t->divider );
		SPC_COPY( uint8_t, t->counter );
		spc_copier_extra(&copier);
	}

	spc_set_tempo( m.tempo );

	spc_copier_extra(&copier);
}

/***********************************************************************************
 APU
***********************************************************************************/

#define APU_NUMERATOR_NTSC		15664
#define APU_DENOMINATOR_NTSC		328125
#define APU_NUMERATOR_PAL		34176
#define APU_DENOMINATOR_PAL		709379

/* SPC landing buffer.

   Sized for the worst-case PAL frame at the highest effective SPC rate
   (ticks=4 speedup, ~651 stereo = 1302 mono); 4096 mono shorts gives
   ~3x headroom. Static so there's no malloc bookkeeping, no err path
   on init, and the pointer is never NULL - which lets every other
   audio path drop its NULL guards. The DSP writes here all frame; at
   end of frame S9xDrainAudio hands the libretro driver a pointer
   straight into this buffer (zero-copy delivery). */
#define LANDING_BUFFER_FRAMES	2048
static int16_t		landing_buffer[LANDING_BUFFER_FRAMES * 2];

static int32_t		reference_time;
static uint32_t		spc_remainder;

static int		timing_hack_denominator = TEMPO_UNIT;
/* NTSC to begin with, see S9xInitAPU, and what the game needs when that is
   loaded, in S9xAPUTimingSetSpeedup. */
static uint32_t		ratio_numerator;
static uint32_t		ratio_denominator;
static uint32_t		ratio_inverse;
static int		ratio_shift;

/* The time of the CPU in parts of a clock of the sound CPU, ratio_denominator to
 * one, and in clocks.  That is asked for in every line and for every access to
 * the ports, so it is a multiplication.  With ratio_inverse rounded up it is off by
 * less than parts / (1 << ratio_shift), of which it takes 1 / ratio_denominator to
 * matter: that is for parts of 1 << 31 or more. */
static INLINE uint32_t apu_parts (int32_t cpucycles)
{
	return (ratio_numerator * (uint32_t) (cpucycles - reference_time) + spc_remainder);
}

static INLINE uint32_t apu_clocks (uint32_t parts)
{
	if (parts >> 31)
		return (parts / ratio_denominator);
	return ((uint32_t) (((uint64_t) parts * ratio_inverse) >> ratio_shift));
}

#define S9X_APU_GET_CLOCK(cpucycles)	((int) apu_clocks(apu_parts(cpucycles)))

/* ratio_inverse is (1 << ratio_shift) / ratio_denominator, with all of its 32 bits
 * in use.  It would take one more for a denominator that is a power of two, which
 * none of them is, with any speedup. */
static void apu_set_ratio (uint32_t numerator, uint32_t denominator)
{
	ratio_numerator   = numerator;
	ratio_denominator = denominator;
	ratio_shift       = 32;
	while (denominator >>= 1)
		ratio_shift++;
	ratio_inverse     = (uint32_t) ((((uint64_t) 1 << ratio_shift) + ratio_denominator - 1) / ratio_denominator);
}

/***********************************************************************************
	APU AUDIO PATH

	bsnes-style: SPC's DSP writes stereo pairs into landing_buffer over the
	frame; at end of frame, S9xDrainAudio hands the caller a pointer to
	those samples and resets the DSP cursor for the next frame's writes.
	The frontend's resampler handles conversion from the SPC's native rate
	(declared via retro_get_system_av_info, using S9xGetAudioSampleRate
	below) to the host audio rate.

	Zero-copy delivery: the libretro driver passes the returned pointer
	straight into audio_batch_cb. RetroArch's audio_batch_cb is documented
	as synchronous - it queues into the frontend's own buffer before
	returning - so the pointer only needs to remain valid for the duration
	of that call. Since the DSP never runs between S9xDrainAudio's cursor
	reset and audio_batch_cb's read (DSP catch-up only happens inside
	S9xAPUExecute, which the libretro driver does not call during
	audio_upload_samples), the data stays intact.

	No internal resampler. No per-frame integer-sample alignment, no
	"extra_buf" overflow carry, no SPC_SAMPLE_COUNT bookkeeping. Whatever
	count of samples DSP produced this frame, that count goes to the
	frontend, which absorbs the per-frame variation via Dynamic Rate
	Control (which is exactly what DRC is for).

	Mute handling lives in the libretro driver: when muted it sends a
	pre-zeroed silence buffer of the appropriate size instead of calling
	S9xDrainAudio - keeping the frontend's audio clock fed without
	requiring apu.c to know about mute.
 ***********************************************************************************/

const short *S9xDrainAudio (int *count_out)
{
	int written = (int)(dsp_m.out - landing_buffer);
	if (written < 0)
		written = 0;

	*count_out = written;

	/* Reset DSP cursor to the head of landing_buffer for the next frame.
	   The caller still holds a valid pointer to the just-produced samples;
	   audio_batch_cb consumes them synchronously and the DSP doesn't run
	   again until the next retro_run, so there's no aliasing concern. */
	dsp_set_output(landing_buffer, LANDING_BUFFER_FRAMES * 2);

	return landing_buffer;
}

/* SPC's natural audio output rate.

   The SPC700 / S-DSP samples at exactly 32 kHz nominally, but the SNES
   master clock relationship gives 32040 Hz (NTSC) as the SPC's true
   per-second sample count. snes9x has historically used 32040.0 as the
   single canonical value across NTSC and PAL, since the SPC clock is
   not derived from the video clock and runs at the same rate in both
   regions. */
#define SNES_AUDIO_FREQ 32040

/* Effective SPC output sample rate for the current cart.

   For carts with no APU speedup hack (the vast majority), this is just
   SNES_AUDIO_FREQ. For carts that use the speedup hack
   (S9xAPUTimingSetSpeedup with ticks > 0; ~70 game IDs in memmap.c)
   the SPC runs at TEMPO_UNIT / timing_hack_denominator times its
   normal rate and produces samples at the same multiplier. The
   libretro driver reports this as info->timing.sample_rate so the
   frontend resampler handles the conversion to host audio rate. */
unsigned S9xGetAudioSampleRate (void)
{
	/* Integer round-to-nearest of SNES_AUDIO_FREQ * TEMPO_UNIT / denominator.
	 * SNES_AUDIO_FREQ * TEMPO_UNIT == 32040 * 0x100 == 8202240 fits in 32 bits
	 * and the denominator is in 1..TEMPO_UNIT, so the result is exact and
	 * bit-identical to the former (unsigned)(32040.0 * TEMPO_UNIT / d + 0.5)
	 * for every denominator -- and keeps the audio path free of floating point. */
	unsigned denom = (unsigned) timing_hack_denominator;
	return ((unsigned) (SNES_AUDIO_FREQ * TEMPO_UNIT) + denom / 2) / denom;
}

void S9xInitSound (void)
{
	/* landing_buffer is a static array; nothing to allocate. Just hand
	   the DSP its initial cursor pointing at the start. */
	dsp_set_output(landing_buffer, LANDING_BUFFER_FRAMES * 2);
}

uint8_t S9xInitAPU (void)
{
    unsigned i;

    static const uint8_t APUROM[64] =
    {
        0xCD, 0xEF, 0xBD, 0xE8, 0x00, 0xC6, 0x1D, 0xD0,
        0xFC, 0x8F, 0xAA, 0xF4, 0x8F, 0xBB, 0xF5, 0x78,
        0xCC, 0xF4, 0xD0, 0xFB, 0x2F, 0x19, 0xEB, 0xF4,
        0xD0, 0xFC, 0x7E, 0xF4, 0xD0, 0x0B, 0xE4, 0xF5,
        0xCB, 0xF4, 0xD7, 0x00, 0xFC, 0xD0, 0xF3, 0xAB,
        0x01, 0x10, 0xEF, 0x7E, 0xF4, 0x10, 0xEB, 0xBA,
        0xF6, 0xDA, 0x00, 0xBA, 0xF4, 0xC4, 0xF4, 0xDD,
        0x5D, 0xD0, 0xDB, 0x1F, 0x00, 0x00, 0xC0, 0xFF
    };

    /* Must be called once before using */
    static const uint8_t cycle_table [128] =
    {   /*   01   23   45   67   89   AB   CD   EF */
        0x28,0x47,0x34,0x36,0x26,0x54,0x54,0x68, /* 0 */
        0x48,0x47,0x45,0x56,0x55,0x65,0x22,0x46, /* 1 */
        0x28,0x47,0x34,0x36,0x26,0x54,0x54,0x74, /* 2 */
        0x48,0x47,0x45,0x56,0x55,0x65,0x22,0x38, /* 3 */
        0x28,0x47,0x34,0x36,0x26,0x44,0x54,0x66, /* 4 */
        0x48,0x47,0x45,0x56,0x55,0x45,0x22,0x43, /* 5 */
        0x28,0x47,0x34,0x36,0x26,0x44,0x54,0x75, /* 6 */
        0x48,0x47,0x45,0x56,0x55,0x55,0x22,0x36, /* 7 */
        0x28,0x47,0x34,0x36,0x26,0x54,0x52,0x45, /* 8 */
        0x48,0x47,0x45,0x56,0x55,0x55,0x22,0xC5, /* 9 */
        0x38,0x47,0x34,0x36,0x26,0x44,0x52,0x44, /* A */
        0x48,0x47,0x45,0x56,0x55,0x55,0x22,0x34, /* B */
        0x38,0x47,0x45,0x47,0x25,0x64,0x52,0x49, /* C */
        0x48,0x47,0x56,0x67,0x45,0x55,0x22,0x83, /* D */
        0x28,0x47,0x34,0x36,0x24,0x53,0x43,0x40, /* E */
        0x48,0x47,0x45,0x56,0x34,0x54,0x22,0x60, /* F */
    };

	dsp_init_gauss();

	memset( &m, 0, sizeof m );
	dsp_init( m.ram.ram );
	
	m.tempo = TEMPO_UNIT;
	
	/*	Most SPC music doesn't need ROM, and almost all the rest only 
		rely on these two bytes */

	m.rom [0x3E] = 0xFF;
	m.rom [0x3F] = 0xC0;
	
	
	/* unpack cycle table */
	for (i = 0; i < 128; i++ )
	{
		int n = cycle_table [i];
		m.cycle_table [i * 2 + 0] = n >> 4;
		m.cycle_table [i * 2 + 1] = n & 0x0F;
	}

	allow_time_overflow = FALSE;

	dsp_m.rom = m.rom;
	dsp_m.hi_ram = m.hi_ram;
	
	spc_reset( 1 );


	memcpy( m.rom, APUROM, sizeof m.rom );

	apu_set_ratio(APU_NUMERATOR_NTSC, APU_DENOMINATOR_NTSC);
	return TRUE;
}

/* Emulated port read at specified time */

uint8_t S9xAPUReadPort (int port)	{ return ((uint8_t) spc_run_until_(S9X_APU_GET_CLOCK(CPU.Cycles))[port]); }

/* Emulated port write at specified time */

void S9xAPUWritePort (int port, uint8_t byte)
{
	spc_write_port( S9X_APU_GET_CLOCK(CPU.Cycles), port, byte );
}

void S9xAPUSetReferenceTime (int32_t cpucycles)
{
	reference_time = cpucycles;
}

void S9xAPUExecute (void)
{
	/* Per-scanline timing rebase. The catch-up itself is usually a no-op
	   because S9xAPUReadPort/S9xAPUWritePort already drove spc_run_until_
	   to current cycle, but this is also the only path that advances the
	   SPC when a game has no port traffic for many lines. The reference-
	   time reset that follows keeps the multiply in S9X_APU_GET_CLOCK
	   from overflowing uint32_t (per-frame products would). The libretro
	   driver is the sole caller path; sample drainage happens once at
	   end-of-frame in retro_run, not from inside this function. */
	const uint32_t	parts  = apu_parts(CPU.Cycles);
	const uint32_t	clocks = apu_clocks(parts);

	spc_end_frame((int) clocks);

	spc_remainder  = parts - clocks * ratio_denominator;
	reference_time = CPU.Cycles;
}

/* At the end of a frame, before anything is done with the sound or the state.  How
 * far the timers are depends on what was left out, and a state should not. */
void S9xAPUEndFrame (void)
{
	spc_wait_catch_up();
	dsp_catch_up();
	spc_run_timers();
}

void S9xAPUTimingSetSpeedup (int ticks)
{
	if (ticks != 0)
	{
		char buf[128];
		snprintf(buf, sizeof(buf),
			 "Setting APU speedup hack to %d ticks", ticks);
		S9xMessage(S9X_MSG_INFO, S9X_CATEGORY_APU, buf);
	}

	timing_hack_denominator = TEMPO_UNIT - ticks;
	spc_set_tempo(timing_hack_denominator);

	apu_set_ratio(Settings.PAL ? APU_NUMERATOR_PAL : APU_NUMERATOR_NTSC,
			(uint32_t) (Settings.PAL ? APU_DENOMINATOR_PAL : APU_DENOMINATOR_NTSC) * timing_hack_denominator / TEMPO_UNIT);
}

void S9xAPUAllowTimeOverflow (uint8_t allow)
{
	allow_time_overflow = allow;
}

static void apu_reset (int clear_ram)
{
	reference_time = 0;
	spc_remainder = 0;
	spc_reset( clear_ram );

	dsp_set_output(landing_buffer, LANDING_BUFFER_FRAMES * 2);
}

void S9xResetAPU (void)
{
	apu_reset( 1 );
}

void S9xSoftResetAPU (void)
{
	reference_time = 0;
	spc_remainder = 0;
	spc_soft_reset();

	dsp_set_output(landing_buffer, LANDING_BUFFER_FRAMES * 2);
}

static void NO_OPTIMIZE from_apu_to_state (uint8_t **buf, void *var, size_t size)
{
	memcpy(*buf, var, size);
	*buf += size;
}

static void NO_OPTIMIZE to_apu_from_state (uint8_t **buf, void *var, size_t size)
{
	memcpy(var, *buf, size);
	*buf += size;
}

/* work around optimization bug in android GCC
   similar to this: http://jeffq.com/blog/over-aggressive-gcc-optimization-can-cause-sigbus-crash-when-using-memcpy-with-the-android-ndk/ */
#if defined(ANDROID) || defined(__QNX__)
void __attribute__((optimize(0))) S9xAPUSaveState (uint8_t *block)
#else
void S9xAPUSaveState (uint8_t *block)
#endif
{
	uint8_t *ptr = block;

	spc_copy_state(&ptr, from_apu_to_state);

	SET_LE32(ptr, reference_time);
	ptr += sizeof(int32_t);
	SET_LE32(ptr, spc_remainder);
	ptr += sizeof(int32_t);

	/* zero out the rest of the save state block */
	memset(ptr, 0, SPC_SAVE_STATE_BLOCK_SIZE - (ptr - block));
}

#if defined(ANDROID) || defined(__QNX__)
void __attribute__((optimize(0))) S9xAPULoadState (const uint8_t *block)
#else
void S9xAPULoadState (const uint8_t *block)
#endif
{
	/* The copy functions are shared with saving, and only read here. */
	uint8_t *ptr = (uint8_t *) block;

	apu_reset( 0 );

	spc_copy_state(&ptr, to_apu_from_state);

	reference_time = GET_LE32(ptr);
	ptr += sizeof(int32_t);
	spc_remainder = GET_LE32(ptr);
	ptr += sizeof(int32_t);
}
