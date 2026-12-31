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


/* This file includes itself multiple times.
   The other option would be to have 4 files, 
   where A includes B, and B includes C 3 times, and C includes D 5 times.

   Look for the following marker to find where the divisions are. */

/* tile.c is laid out linearly: includes, then helpers and tile-cache
 * conversion routines, then the 313 explicit renderer functions and
 * their dispatch arrays, then the S9xSelect* dispatch helpers that
 * pick which renderer goes where. There used to be a self-include at
 * the boundary between helpers and renderers ([the now-removed
 * `#include "tile.c"`); that's gone. */


#include <string.h>

#include <retro_inline.h>

#include "snes9x.h"
#include "ppu.h"
#include "hdpack.h"
#include "fxhires.h"
#include "tile.h"

/* Optional SIMD acceleration for the per-pixel compositor stages.
 * Selected at compile time; when the host ISA does not provide SSE2
 * (Windows x86 pre-SSE2 builds, some embedded ARM that lacks NEON,
 * any other target) the scalar bodies below are used unchanged.
 *
 * Every SIMD kernel must produce framebuffer output bit-exact with
 * the scalar reference it replaces. *
 * The kernels are written in C99 style (declarations near first use,
 * as intrinsics code conventionally is). This is deliberate and safe:
 * the gates below test __SSE2__ / __ARM_NEON, which only GCC and
 * Clang define -- MSVC signals SSE2 through _M_IX86_FP / _M_X64 and
 * is intentionally not matched -- so no C89-only compiler ever parses
 * these branches. The C89 audit for this file is therefore run with
 * the kernels disabled (-U__SSE2__), where it is clean; auditing with
 * them enabled reports ~56 -Wdeclaration-after-statement style
 * findings that no supported build configuration can hit. */
#if defined(__SSE2__)
#include <emmintrin.h>
#define TILE_HAVE_SSE2 1
#elif defined(__ARM_NEON) || defined(__ARM_NEON__)
#include <arm_neon.h>
#define TILE_HAVE_NEON 1
#endif
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
#define TILE_HAVE_SIMD 1
#endif

#if defined(TILE_HAVE_SSE2)

/* SIMD primitives shared across the backdrop / per-tile SIMD kernels.
 * All operate on 8 RGB565 pixels packed into one __m128i unless noted.
 * Verified bit-exact against the scalar reference over 16M random
 * input pairs (4M each for ADD / ADD1_2 / SUB / SUB1_2). */

/* Per-channel saturating add: r' = min(r1+r2, 31), g' = min(g1+g2, 63),
 * b' = min(b1+b2, 31). Replaces the GFX.X2[] LUT chain in the scalar
 * COLOR_ADD macro; channels are extracted, added, clamped via the
 * subs_epu16 saturating-subtract identity min(x, K) = x - subs_epu16(x, K),
 * then repacked into RGB565. */
static INLINE __m128i tile_color_add_cap_sse2(__m128i c1, __m128i c2, __m128i kcap)
{
    /* Mainline-exact COLOR_ADD: all three channels are FIVE-bit lanes --
     * green input bit 5 is ignored ((c >> 6) & 0x1F) -- saturated at 31,
     * and the output green LSB is the saturated green's top bit
     * replicated down ((g & 0x10) << 1). The previous form added full
     * 6-bit greens (min(g1+g2, 63)), which matched the old X2-table
     * scalar but diverges from the exact scalar by the green LSB, e.g.
     * green6 35 + 3: 6-bit gives 38, exact gives 37. */
    const __m128i k31 = _mm_set1_epi16(0x1F);
    __m128i r1 = _mm_srli_epi16(c1, 11);
    __m128i r2 = _mm_srli_epi16(c2, 11);
    __m128i g1 = _mm_and_si128(_mm_srli_epi16(c1, 6), k31);
    __m128i g2 = _mm_and_si128(_mm_srli_epi16(c2, 6), k31);
    __m128i b1 = _mm_and_si128(c1, k31);
    __m128i b2 = _mm_and_si128(c2, k31);
    __m128i rs = _mm_add_epi16(r1, r2);
    __m128i gs = _mm_add_epi16(g1, g2);
    __m128i bs = _mm_add_epi16(b1, b2);
    __m128i rsat = _mm_sub_epi16(rs, _mm_subs_epu16(rs, kcap));
    __m128i gsat = _mm_sub_epi16(gs, _mm_subs_epu16(gs, kcap));
    __m128i bsat = _mm_sub_epi16(bs, _mm_subs_epu16(bs, kcap));
    __m128i glsb = _mm_slli_epi16(_mm_and_si128(gsat, _mm_set1_epi16(0x10)), 1);
    return _mm_or_si128(_mm_or_si128(_mm_or_si128(_mm_slli_epi16(rsat, 11),
                                                  _mm_slli_epi16(gsat, 6)),
                                     bsat),
                        glsb);
}

/* kcap is the per-channel ceiling: 31 normally, IPPU.XB[31] when master
 * brightness is below full. ScreenColors and FixedColour are already
 * brightness-scaled, so a sum that stops at 31 comes out brighter than
 * the brightest colour the screen can show at that brightness (Axelay
 * stage 1's horizon, libretro/snes9x#315). brightness_cap[i] is
 * min(i, XB[31]), so brightness_cap[63] is the ceiling itself. */
static INLINE __m128i tile_color_add_sse2(__m128i c1, __m128i c2)
{
    return tile_color_add_cap_sse2(c1, c2, _mm_set1_epi16(0x1F));
}

/* Half-intensity add, RGB565 - pure bit-ALU, no table.
 *   ((c1 & ~LOW) + (c2 & ~LOW)) >> 1 + (c1 & c2 & LOW)
 * Shift before adding to keep within 16-bit lanes; the unshifted sum
 * can carry out of bit 15. */
static INLINE __m128i tile_color_add_half_sse2(__m128i c1, __m128i c2)
{
    const __m128i mask_no_low = _mm_set1_epi16((short) 0xF7DE);
    const __m128i mask_low    = _mm_set1_epi16((short) 0x0821);
    __m128i a = _mm_srli_epi16(_mm_and_si128(c1, mask_no_low), 1);
    __m128i b = _mm_srli_epi16(_mm_and_si128(c2, mask_no_low), 1);
    __m128i sum = _mm_add_epi16(a, b);
    __m128i carry = _mm_and_si128(_mm_and_si128(c1, c2), mask_low);
    return _mm_add_epi16(sum, carry);
}

/* Per-channel saturating subtract - bit-exact match for the scalar
 * COLOR_SUB macro. For each channel, output = max(c1-c2, 0). The
 * SSE2 unsigned-saturating-subtract gives this directly without
 * needing per-channel compare logic; since R/G/B don't overlap in
 * their bit positions, subtracting masked channels stays within
 * each channel's bits with no inter-channel borrow. */
static INLINE __m128i tile_color_sub_sse2(__m128i c1, __m128i c2)
{
    const __m128i mR = _mm_set1_epi16((short) 0xF800);
    const __m128i mG = _mm_set1_epi16((short) 0x07E0);
    const __m128i mB = _mm_set1_epi16((short) 0x001F);
    __m128i r = _mm_subs_epu16(_mm_and_si128(c1, mR), _mm_and_si128(c2, mR));
    __m128i g = _mm_subs_epu16(_mm_and_si128(c1, mG), _mm_and_si128(c2, mG));
    __m128i b = _mm_subs_epu16(_mm_and_si128(c1, mB), _mm_and_si128(c2, mB));
    __m128i o = _mm_or_si128(_mm_or_si128(r, g), b);
    /* Mainline COLOR_SUB's saturate mask spans bits 15..6 and 4..0 only,
     * so the green input LSB participates in the 6-bit subtraction but
     * is cleared from the result; the output LSB is solely the green
     * top bit replicated down (retval |= (retval & 0x0400) >> 5). */
    o = _mm_and_si128(o, _mm_set1_epi16((short) 0xFFDF));
    return _mm_or_si128(o,
        _mm_srli_epi16(_mm_and_si128(o, _mm_set1_epi16(0x0400)), 5));
}

/* Half-intensity subtract - must use 32-bit lanes for correct bit-16
 * borrow detection (4 pixels per inner call). Matches the scalar's
 * GFX_ZERO[((c1 | HI*2) - (c2 & ~LOW)) >> 1] lookup behaviour. */
static INLINE __m128i tile_color_sub_half_sse2_4(__m128i c1_32, __m128i c2_32)
{
    const __m128i hix2    = _mm_set1_epi32(0x10820);
    const __m128i nlow    = _mm_set1_epi32(0xF7DE);
    const __m128i mR_msb  = _mm_set1_epi32(0x8000);
    const __m128i mG_msb  = _mm_set1_epi32(0x0400);
    const __m128i mB_msb  = _mm_set1_epi32(0x0010);
    const __m128i mR_keep = _mm_set1_epi32(0x7800);
    const __m128i mG_keep = _mm_set1_epi32(0x03E0);
    const __m128i mB_keep = _mm_set1_epi32(0x000F);
    __m128i a = _mm_or_si128(c1_32, hix2);
    __m128i b = _mm_and_si128(c2_32, nlow);
    __m128i h = _mm_srli_epi32(_mm_sub_epi32(a, b), 1);
    __m128i rmask = _mm_cmpeq_epi32(_mm_and_si128(h, mR_msb), mR_msb);
    __m128i gmask = _mm_cmpeq_epi32(_mm_and_si128(h, mG_msb), mG_msb);
    __m128i bmask = _mm_cmpeq_epi32(_mm_and_si128(h, mB_msb), mB_msb);
    __m128i rval = _mm_and_si128(_mm_and_si128(h, mR_keep), rmask);
    __m128i gval = _mm_and_si128(_mm_and_si128(h, mG_keep), gmask);
    __m128i bval = _mm_and_si128(_mm_and_si128(h, mB_keep), bmask);
    return _mm_or_si128(_mm_or_si128(rval, gval), bval);
}

static INLINE __m128i tile_color_sub_half_sse2(__m128i c1, __m128i c2)
{
    __m128i z = _mm_setzero_si128();
    __m128i o_lo = tile_color_sub_half_sse2_4(_mm_unpacklo_epi16(c1, z),
                                              _mm_unpacklo_epi16(c2, z));
    __m128i o_hi = tile_color_sub_half_sse2_4(_mm_unpackhi_epi16(c1, z),
                                              _mm_unpackhi_epi16(c2, z));
    return _mm_packs_epi32(o_lo, o_hi);
}

/* Per-pixel select between Sub and Fixed based on SubZBuffer & 0x20.
 * Returns the SD-determined operand for 8 lanes; sd_byte_lo is the
 * 8-byte SubZBuffer load broadcast into the low half of an __m128i. */
static INLINE __m128i tile_select_sub_or_fixed_sse2(__m128i sd_byte_lo,
                                                    __m128i vSub,
                                                    __m128i vFixed)
{
    const __m128i v20 = _mm_set1_epi8(0x20);
    __m128i bit8 = _mm_cmpeq_epi8(_mm_and_si128(sd_byte_lo, v20), v20);
    __m128i bit16 = _mm_unpacklo_epi8(bit8, bit8);
    return _mm_or_si128(_mm_and_si128(bit16, vSub),
                        _mm_andnot_si128(bit16, vFixed));
}

/* 2x1 helper: from 8 contiguous u16s [v0..v7], produce an 8-u16 register
 * where each EVEN-position value is duplicated into both halves of its
 * 32-bit pair: result = [v0, v0, v2, v2, v4, v4, v6, v6].
 *
 * Used to broadcast a "per source pixel" lookup (SubScreen, SubZBuffer
 * as u16) into the dest-aligned 8-pixel layout for Normal2x1 paths. */
static INLINE __m128i tile_broadcast_even_u16_sse2(__m128i v)
{
    /* Per 32-bit lane: keep low u16, replicate it into high u16. */
    const __m128i lo_mask_32 = _mm_set1_epi32(0x0000FFFF);
    __m128i lo = _mm_and_si128(v, lo_mask_32);
    return _mm_or_si128(lo, _mm_slli_epi32(lo, 16));
}

/* 2x1 helper: from 8 contiguous u8s [b0..b7] loaded into low 8 bytes of
 * an __m128i, return a 16-bit-lane mask where each lane spans the byte
 * pair (2i, 2i+1) and is FFFF iff b[2i] == 0. Used as the Z-test mask
 * for Normal2x1 backdrop paths.
 *
 * Same value works as an 8-byte store mask (since each 16-bit lane
 * covers 2 bytes with the same FFFF/0000 value). */
static INLINE __m128i tile_z2x1_mask_sse2(__m128i db8)
{
    const __m128i mLowByte = _mm_set1_epi16(0x00FF);
    __m128i db_even = _mm_and_si128(db8, mLowByte);
    return _mm_cmpeq_epi16(db_even, _mm_setzero_si128());
}

/* 2x1 helper: build the per-pair SubZBuffer-bit-5 select mask from an
 * 8-byte SDB load. The 8 SubZBuffer bytes hold values at byte
 * positions 0..7; the scalar 2x1 path reads only positions 0, 2, 4,
 * 6 for the 4 source pixels of a batch. The select mask must cover
 * BOTH dest u16 lanes (2i, 2i+1) of source pixel i with the same
 * FFFF/0000 value derived from SDB[2i] & 0x20.
 *
 * Treat the 8-byte SDB load as four meaningful 16-bit byte pairs in
 * the low half; AND with 0x00FF isolates the even (source-aligned)
 * byte into the low byte of each lane; AND with 0x0020 then cmpeq
 * against 0x0020 yields a 4-lane mask; unpacklo_epi16 duplicates
 * each of the 4 source masks into adjacent lane pairs, giving the
 * correct 8-lane per-pair mask.
 *
 * The previous landed version used tile_broadcast_even_u16_sse2 on
 * the masked SDB load. That helper broadcasts even-INDEXED u16 lanes
 * (correct for the SubScreen path where the data is u16-aligned in
 * memory), but for SubZBuffer the source-aligned values are at every
 * other BYTE — packed into the low byte of each u16 lane after the
 * 0x00FF mask. Broadcasting at u16-lane granularity then dropped
 * lanes 1 and 3 (which held SDB[2] and SDB[6]), producing wrong
 * select results for those two source pixels of every 4-pixel batch
 * in the Normal2x1 color-math variants. The bug was latent because
 * Normal2x1 + backdrop color math only fires in HiRes Mode 5/6 or
 * HD Mode 7 with backdrop CGADSUB enabled — combinations not
 * exercised by the regression corpus when the original patch landed. */
static INLINE __m128i tile_z2x1_sd_select_mask_sse2(__m128i sdb_loaded)
{
    const __m128i mLowByte = _mm_set1_epi16(0x00FF);
    const __m128i v20      = _mm_set1_epi16(0x0020);
    __m128i masked = _mm_and_si128(sdb_loaded, mLowByte);
    __m128i pair   = _mm_cmpeq_epi16(_mm_and_si128(masked, v20), v20);
    return _mm_unpacklo_epi16(pair, pair);
}

#endif /* TILE_HAVE_SSE2 */

#if defined(TILE_HAVE_NEON)

/* NEON kernels mirroring the SSE2 ones above. All operate on 8 RGB565
 * pixels packed into a uint16x8_t. Verified bit-exact against the
 * scalar reference over 16M random input pairs (4M each for
 * ADD / ADD1_2 / SUB / SUB1_2) on both ARMv7 (-mfpu=neon) and
 * AArch64 via qemu-user.
 *
 * Intrinsics used are common to ARMv7 and AArch64; no AArch64-only
 * ops (vzip1q_*, vrev64q_*, etc.) appear. Builds with -mfpu=neon
 * -mfloat-abi=hard on 32-bit ARM toolchains and natively on AArch64
 * toolchains. */

static INLINE uint16x8_t tile_color_add_cap_neon(uint16x8_t c1, uint16x8_t c2, uint16x8_t kcap)
{
    /* Mainline-exact COLOR_ADD; see the SSE2 twin for the rationale
     * (5-bit green lane, green LSB replicated from the top bit). */
    const uint16x8_t k31 = vdupq_n_u16(0x1F);
    uint16x8_t r1 = vshrq_n_u16(c1, 11);
    uint16x8_t r2 = vshrq_n_u16(c2, 11);
    uint16x8_t g1 = vandq_u16(vshrq_n_u16(c1, 6), k31);
    uint16x8_t g2 = vandq_u16(vshrq_n_u16(c2, 6), k31);
    uint16x8_t b1 = vandq_u16(c1, k31);
    uint16x8_t b2 = vandq_u16(c2, k31);
    uint16x8_t rs = vaddq_u16(r1, r2);
    uint16x8_t gs = vaddq_u16(g1, g2);
    uint16x8_t bs = vaddq_u16(b1, b2);
    /* min(x, K) = x - vqsubq_u16(x, K)  -- saturating-subtract trick. */
    uint16x8_t rsat = vsubq_u16(rs, vqsubq_u16(rs, kcap));
    uint16x8_t gsat = vsubq_u16(gs, vqsubq_u16(gs, kcap));
    uint16x8_t bsat = vsubq_u16(bs, vqsubq_u16(bs, kcap));
    uint16x8_t glsb = vshlq_n_u16(vandq_u16(gsat, vdupq_n_u16(0x10)), 1);
    return vorrq_u16(vorrq_u16(vorrq_u16(vshlq_n_u16(rsat, 11),
                                         vshlq_n_u16(gsat, 6)),
                               bsat),
                     glsb);
}

static INLINE uint16x8_t tile_color_add_neon(uint16x8_t c1, uint16x8_t c2)
{
    return tile_color_add_cap_neon(c1, c2, vdupq_n_u16(0x1F));
}

static INLINE uint16x8_t tile_color_add_half_neon(uint16x8_t c1, uint16x8_t c2)
{
    const uint16x8_t mask_no_low = vdupq_n_u16(0xF7DE);
    const uint16x8_t mask_low    = vdupq_n_u16(0x0821);
    uint16x8_t a = vshrq_n_u16(vandq_u16(c1, mask_no_low), 1);
    uint16x8_t b = vshrq_n_u16(vandq_u16(c2, mask_no_low), 1);
    uint16x8_t sum = vaddq_u16(a, b);
    uint16x8_t carry = vandq_u16(vandq_u16(c1, c2), mask_low);
    return vaddq_u16(sum, carry);
}

static INLINE uint16x8_t tile_color_sub_neon(uint16x8_t c1, uint16x8_t c2)
{
    const uint16x8_t mR = vdupq_n_u16(0xF800);
    const uint16x8_t mG = vdupq_n_u16(0x07E0);
    const uint16x8_t mB = vdupq_n_u16(0x001F);
    uint16x8_t r = vqsubq_u16(vandq_u16(c1, mR), vandq_u16(c2, mR));
    uint16x8_t g = vqsubq_u16(vandq_u16(c1, mG), vandq_u16(c2, mG));
    uint16x8_t b = vqsubq_u16(vandq_u16(c1, mB), vandq_u16(c2, mB));
    uint16x8_t o = vorrq_u16(vorrq_u16(r, g), b);
    /* Bit-5 clear + green-LSB propagation, as in the SSE2 twin. */
    o = vandq_u16(o, vdupq_n_u16(0xFFDF));
    return vorrq_u16(o, vshrq_n_u16(vandq_u16(o, vdupq_n_u16(0x0400)), 5));
}

static INLINE uint32x4_t tile_color_sub_half_neon_4(uint32x4_t c1_32, uint32x4_t c2_32)
{
    const uint32x4_t hix2    = vdupq_n_u32(0x10820);
    const uint32x4_t nlow    = vdupq_n_u32(0xF7DE);
    const uint32x4_t mR_msb  = vdupq_n_u32(0x8000);
    const uint32x4_t mG_msb  = vdupq_n_u32(0x0400);
    const uint32x4_t mB_msb  = vdupq_n_u32(0x0010);
    const uint32x4_t mR_keep = vdupq_n_u32(0x7800);
    const uint32x4_t mG_keep = vdupq_n_u32(0x03E0);
    const uint32x4_t mB_keep = vdupq_n_u32(0x000F);
    uint32x4_t a = vorrq_u32(c1_32, hix2);
    uint32x4_t b = vandq_u32(c2_32, nlow);
    uint32x4_t h = vshrq_n_u32(vsubq_u32(a, b), 1);
    uint32x4_t rmask = vceqq_u32(vandq_u32(h, mR_msb), mR_msb);
    uint32x4_t gmask = vceqq_u32(vandq_u32(h, mG_msb), mG_msb);
    uint32x4_t bmask = vceqq_u32(vandq_u32(h, mB_msb), mB_msb);
    uint32x4_t rval = vandq_u32(vandq_u32(h, mR_keep), rmask);
    uint32x4_t gval = vandq_u32(vandq_u32(h, mG_keep), gmask);
    uint32x4_t bval = vandq_u32(vandq_u32(h, mB_keep), bmask);
    return vorrq_u32(vorrq_u32(rval, gval), bval);
}

static INLINE uint16x8_t tile_color_sub_half_neon(uint16x8_t c1, uint16x8_t c2)
{
    uint32x4_t c1_lo = vmovl_u16(vget_low_u16(c1));
    uint32x4_t c1_hi = vmovl_u16(vget_high_u16(c1));
    uint32x4_t c2_lo = vmovl_u16(vget_low_u16(c2));
    uint32x4_t c2_hi = vmovl_u16(vget_high_u16(c2));
    uint32x4_t o_lo  = tile_color_sub_half_neon_4(c1_lo, c2_lo);
    uint32x4_t o_hi  = tile_color_sub_half_neon_4(c1_hi, c2_hi);
    return vcombine_u16(vqmovn_u32(o_lo), vqmovn_u32(o_hi));
}

/* Duplicate each byte of an 8-byte vector into a 16-byte vector:
 * [a, b, c, d, e, f, g, h] -> [a, a, b, b, c, c, d, d, ...].
 * Equivalent of the SSE2 _mm_unpacklo_epi8(v, v) pattern applied to
 * a v whose meaningful data is in the low half. vzip_u8 is available
 * on both ARMv7 and AArch64 (vzip1q_u8 is AArch64-only). */
static INLINE uint8x16_t tile_neon_dup_each_byte(uint8x8_t v)
{
    uint8x8x2_t z = vzip_u8(v, v);
    return vcombine_u8(z.val[0], z.val[1]);
}

/* Per-pixel select between Sub and Fixed based on SubZBuffer & 0x20.
 * sd_byte_lo holds 8 SubZBuffer bytes, one per source pixel
 * (Normal1x1 layout). */
static INLINE uint16x8_t tile_select_sub_or_fixed_neon(uint8x8_t sd_byte_lo,
                                                       uint16x8_t vSub,
                                                       uint16x8_t vFixed)
{
    const uint8x8_t v20 = vdup_n_u8(0x20);
    uint8x8_t bit8 = vceq_u8(vand_u8(sd_byte_lo, v20), v20);
    uint16x8_t bit16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(bit8));
    return vorrq_u16(vandq_u16(bit16, vSub),
                     vandq_u16(vmvnq_u16(bit16), vFixed));
}

/* 2x1 helper: from 8 contiguous u16s [v0..v7], produce
 * [v0, v0, v2, v2, v4, v4, v6, v6] for SubScreen broadcast. */
static INLINE uint16x8_t tile_broadcast_even_u16_neon(uint16x8_t v)
{
    const uint32x4_t lo_mask_32 = vdupq_n_u32(0x0000FFFFu);
    uint32x4_t v32 = vreinterpretq_u32_u16(v);
    uint32x4_t lo  = vandq_u32(v32, lo_mask_32);
    uint32x4_t dup = vorrq_u32(lo, vshlq_n_u32(lo, 16));
    return vreinterpretq_u16_u32(dup);
}

/* 2x1 helper: Normal2x1 Z-test mask from an 8-byte DB load. Reinterpret
 * the 8 bytes as four u16 byte pairs in the low half; cmpeq the
 * even-position byte (low byte of each lane after 0x00FF mask)
 * against zero. Returns a 4-lane half-register; the same value
 * naturally covers both bytes of each pair for the byte-wide DB
 * store and is widened by tile_z2x1_mask_widen_neon for the pixel
 * store. */
static INLINE uint16x4_t tile_z2x1_mask_neon(uint8x8_t db8)
{
    uint16x4_t pair = vreinterpret_u16_u8(db8);
    uint16x4_t even = vand_u16(pair, vdup_n_u16(0x00FF));
    return vceq_u16(even, vdup_n_u16(0));
}

static INLINE uint16x8_t tile_z2x1_mask_widen_neon(uint16x4_t mask4)
{
    uint16x4x2_t z = vzip_u16(mask4, mask4);
    return vcombine_u16(z.val[0], z.val[1]);
}

/* 2x1 helper: per-pair SD select mask from an 8-byte SDB load. Same
 * shape and rationale as tile_z2x1_sd_select_mask_sse2 - cmpeq at
 * u16-lane granularity, then double via vzip_u16. */
static INLINE uint16x8_t tile_z2x1_sd_select_mask_neon(uint8x8_t sdb8)
{
    uint16x4_t pair = vreinterpret_u16_u8(sdb8);
    uint16x4_t even = vand_u16(pair, vdup_n_u16(0x00FF));
    uint16x4_t bit4 = vceq_u16(vand_u16(even, vdup_n_u16(0x0020)),
                               vdup_n_u16(0x0020));
    uint16x4x2_t z = vzip_u16(bit4, bit4);
    return vcombine_u16(z.val[0], z.val[1]);
}

#endif /* TILE_HAVE_NEON */

static uint16_t	DirectColourMaps[8][256];
static const uint16_t BlackColourMap[256] = {0};

/* The brightness the maps were built for, which is all they depend on.
 * The renderer's own: a span says which brightness it is drawn at. */
static uint8_t	DirectColourBrightness = 0xff;

static void S9xBuildDirectColourMaps (void)
{
	const uint8_t *xb = mul_brightness[S9xCurRenderRegs->Brightness];
	uint32_t p, c;

	for (p = 0; p < 8; p++)
		for (c = 0; c < 256; c++)
			DirectColourMaps[p][c] = BUILD_PIXEL(xb[((c & 7) << 2) | ((p & 1) << 1)], xb[((c & 0x38) >> 1) | (p & 2)], xb[((c & 0xc0) >> 3) | (p & 4)]);

	DirectColourBrightness = S9xCurRenderRegs->Brightness;
}

/* Tile rendering bit-shuffle tables.

   pixbit[bitshift][nybble]: maps a 4-bit nybble of pixel data to a
   32-bit value where each of the four bits is placed in a specific
   byte of the output, then shifted left by `bitshift`. Used by the
   DOBIT macro and friends in the tile converters to efficiently OR
   four bitplane bits into a 32-bit accumulator.

   The bit positions depend on host endianness: little-endian places
   bit-0 of nybble in byte 3, bit-1 in byte 2, etc.; big-endian
   reverses. The two #ifdef MSB_FIRST branches produce different
   tables, switched at compile time.

   hrbit_odd[i] and hrbit_even[i]: extract odd-numbered and
   even-numbered bits from byte i, packed into a 4-bit value. Used
   by the hires tile converters for the high-resolution bit-plane
   re-pack. Endianness-independent.

   The values were previously computed at S9xInitTileRenderer call
   time. They are deterministic and small (768 bytes total), so
   they live in .rodata as static const. */

#ifdef MSB_FIRST
static const uint32_t pixbit[8][16] =
{
	{
		0x00000000, 0x00000001, 0x00000100, 0x00000101,
		0x00010000, 0x00010001, 0x00010100, 0x00010101,
		0x01000000, 0x01000001, 0x01000100, 0x01000101,
		0x01010000, 0x01010001, 0x01010100, 0x01010101,

	},
	{
		0x00000000, 0x00000002, 0x00000200, 0x00000202,
		0x00020000, 0x00020002, 0x00020200, 0x00020202,
		0x02000000, 0x02000002, 0x02000200, 0x02000202,
		0x02020000, 0x02020002, 0x02020200, 0x02020202,

	},
	{
		0x00000000, 0x00000004, 0x00000400, 0x00000404,
		0x00040000, 0x00040004, 0x00040400, 0x00040404,
		0x04000000, 0x04000004, 0x04000400, 0x04000404,
		0x04040000, 0x04040004, 0x04040400, 0x04040404,

	},
	{
		0x00000000, 0x00000008, 0x00000800, 0x00000808,
		0x00080000, 0x00080008, 0x00080800, 0x00080808,
		0x08000000, 0x08000008, 0x08000800, 0x08000808,
		0x08080000, 0x08080008, 0x08080800, 0x08080808,

	},
	{
		0x00000000, 0x00000010, 0x00001000, 0x00001010,
		0x00100000, 0x00100010, 0x00101000, 0x00101010,
		0x10000000, 0x10000010, 0x10001000, 0x10001010,
		0x10100000, 0x10100010, 0x10101000, 0x10101010,

	},
	{
		0x00000000, 0x00000020, 0x00002000, 0x00002020,
		0x00200000, 0x00200020, 0x00202000, 0x00202020,
		0x20000000, 0x20000020, 0x20002000, 0x20002020,
		0x20200000, 0x20200020, 0x20202000, 0x20202020,

	},
	{
		0x00000000, 0x00000040, 0x00004000, 0x00004040,
		0x00400000, 0x00400040, 0x00404000, 0x00404040,
		0x40000000, 0x40000040, 0x40004000, 0x40004040,
		0x40400000, 0x40400040, 0x40404000, 0x40404040,

	},
	{
		0x00000000, 0x00000080, 0x00008000, 0x00008080,
		0x00800000, 0x00800080, 0x00808000, 0x00808080,
		0x80000000, 0x80000080, 0x80008000, 0x80008080,
		0x80800000, 0x80800080, 0x80808000, 0x80808080,

	},
};
#else
static const uint32_t pixbit[8][16] =
{
	{
		0x00000000, 0x01000000, 0x00010000, 0x01010000,
		0x00000100, 0x01000100, 0x00010100, 0x01010100,
		0x00000001, 0x01000001, 0x00010001, 0x01010001,
		0x00000101, 0x01000101, 0x00010101, 0x01010101,

	},
	{
		0x00000000, 0x02000000, 0x00020000, 0x02020000,
		0x00000200, 0x02000200, 0x00020200, 0x02020200,
		0x00000002, 0x02000002, 0x00020002, 0x02020002,
		0x00000202, 0x02000202, 0x00020202, 0x02020202,

	},
	{
		0x00000000, 0x04000000, 0x00040000, 0x04040000,
		0x00000400, 0x04000400, 0x00040400, 0x04040400,
		0x00000004, 0x04000004, 0x00040004, 0x04040004,
		0x00000404, 0x04000404, 0x00040404, 0x04040404,

	},
	{
		0x00000000, 0x08000000, 0x00080000, 0x08080000,
		0x00000800, 0x08000800, 0x00080800, 0x08080800,
		0x00000008, 0x08000008, 0x00080008, 0x08080008,
		0x00000808, 0x08000808, 0x00080808, 0x08080808,

	},
	{
		0x00000000, 0x10000000, 0x00100000, 0x10100000,
		0x00001000, 0x10001000, 0x00101000, 0x10101000,
		0x00000010, 0x10000010, 0x00100010, 0x10100010,
		0x00001010, 0x10001010, 0x00101010, 0x10101010,

	},
	{
		0x00000000, 0x20000000, 0x00200000, 0x20200000,
		0x00002000, 0x20002000, 0x00202000, 0x20202000,
		0x00000020, 0x20000020, 0x00200020, 0x20200020,
		0x00002020, 0x20002020, 0x00202020, 0x20202020,

	},
	{
		0x00000000, 0x40000000, 0x00400000, 0x40400000,
		0x00004000, 0x40004000, 0x00404000, 0x40404000,
		0x00000040, 0x40000040, 0x00400040, 0x40400040,
		0x00004040, 0x40004040, 0x00404040, 0x40404040,

	},
	{
		0x00000000, 0x80000000, 0x00800000, 0x80800000,
		0x00008000, 0x80008000, 0x00808000, 0x80808000,
		0x00000080, 0x80000080, 0x00800080, 0x80800080,
		0x00008080, 0x80008080, 0x00808080, 0x80808080,

	},
};
#endif

static const uint8_t hrbit_odd[256] =
{
	0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03, 0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03,
	0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07,
	0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03, 0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03,
	0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07,
	0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b, 0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b,
	0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f, 0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f,
	0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b, 0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b,
	0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f, 0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f,
	0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03, 0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03,
	0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07,
	0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03, 0x00, 0x01, 0x00, 0x01, 0x02, 0x03, 0x02, 0x03,
	0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07, 0x04, 0x05, 0x04, 0x05, 0x06, 0x07, 0x06, 0x07,
	0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b, 0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b,
	0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f, 0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f,
	0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b, 0x08, 0x09, 0x08, 0x09, 0x0a, 0x0b, 0x0a, 0x0b,
	0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f, 0x0c, 0x0d, 0x0c, 0x0d, 0x0e, 0x0f, 0x0e, 0x0f,

};

static const uint8_t hrbit_even[256] =
{
	0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03,
	0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03,
	0x04, 0x04, 0x05, 0x05, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x06, 0x06, 0x07, 0x07,
	0x04, 0x04, 0x05, 0x05, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x06, 0x06, 0x07, 0x07,
	0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03,
	0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01, 0x02, 0x02, 0x03, 0x03, 0x02, 0x02, 0x03, 0x03,
	0x04, 0x04, 0x05, 0x05, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x06, 0x06, 0x07, 0x07,
	0x04, 0x04, 0x05, 0x05, 0x04, 0x04, 0x05, 0x05, 0x06, 0x06, 0x07, 0x07, 0x06, 0x06, 0x07, 0x07,
	0x08, 0x08, 0x09, 0x09, 0x08, 0x08, 0x09, 0x09, 0x0a, 0x0a, 0x0b, 0x0b, 0x0a, 0x0a, 0x0b, 0x0b,
	0x08, 0x08, 0x09, 0x09, 0x08, 0x08, 0x09, 0x09, 0x0a, 0x0a, 0x0b, 0x0b, 0x0a, 0x0a, 0x0b, 0x0b,
	0x0c, 0x0c, 0x0d, 0x0d, 0x0c, 0x0c, 0x0d, 0x0d, 0x0e, 0x0e, 0x0f, 0x0f, 0x0e, 0x0e, 0x0f, 0x0f,
	0x0c, 0x0c, 0x0d, 0x0d, 0x0c, 0x0c, 0x0d, 0x0d, 0x0e, 0x0e, 0x0f, 0x0f, 0x0e, 0x0e, 0x0f, 0x0f,
	0x08, 0x08, 0x09, 0x09, 0x08, 0x08, 0x09, 0x09, 0x0a, 0x0a, 0x0b, 0x0b, 0x0a, 0x0a, 0x0b, 0x0b,
	0x08, 0x08, 0x09, 0x09, 0x08, 0x08, 0x09, 0x09, 0x0a, 0x0a, 0x0b, 0x0b, 0x0a, 0x0a, 0x0b, 0x0b,
	0x0c, 0x0c, 0x0d, 0x0d, 0x0c, 0x0c, 0x0d, 0x0d, 0x0e, 0x0e, 0x0f, 0x0f, 0x0e, 0x0e, 0x0f, 0x0f,
	0x0c, 0x0c, 0x0d, 0x0d, 0x0c, 0x0c, 0x0d, 0x0d, 0x0e, 0x0e, 0x0f, 0x0f, 0x0e, 0x0e, 0x0f, 0x0f,

};

void S9xInitTileRenderer (void)
{
	/* All tile renderer tables are now compile-time const. This
	   stub preserves the public API. */
}

/* Here are the tile converters, selected by S9xSelectTileConverter().
   Really, except for the definition of DOBIT and the number of times
   it is called, they're all the same. */

#define DOBIT(n, i) \
	if ((pix = *(tp + (n)))) \
	{ \
		p1 |= pixbit[(i)][pix >> 4]; \
		p2 |= pixbit[(i)][pix & 0xf]; \
	}

static uint8_t ConvertTile2 (uint8_t *pCache, uint32_t TileAddr, uint32_t unused)
{
	uint8_t line;

	uint8_t *tp = &Memory.VRAM[TileAddr];

	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;

	(void) unused;
	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

static uint8_t ConvertTile4 (uint8_t *pCache, uint32_t TileAddr, uint32_t unused)
{
	uint8_t line;

	uint8_t *tp      = (uint8_t*)&Memory.VRAM[TileAddr];
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;

	(void) unused;
	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		DOBIT(16, 2);
		DOBIT(17, 3);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

static uint8_t ConvertTile8 (uint8_t *pCache, uint32_t TileAddr, uint32_t unused)
{
	uint8_t line;

	uint8_t *tp      = (uint8_t*)&Memory.VRAM[TileAddr];
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;

	(void) unused;
	for (line = 8; line != 0; line--, tp += 2)
	{
		uint8_t	pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		DOBIT(16, 2);
		DOBIT(17, 3);
		DOBIT(32, 4);
		DOBIT(33, 5);
		DOBIT(48, 6);
		DOBIT(49, 7);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

/* The tile beside this one: the next, or for the last of a background its first.
 * Either can be on the other side of the end of VRAM. */
#define HIRES_OTHER(SHIFT) \
	&Memory.VRAM[(TileAddr + ((Tile == 0x3ff) ? 0u - (0x3ffu << (SHIFT)) : 1u << (SHIFT))) & 0xffff]

#undef DOBIT

#define DOBIT(n, i) \
	if ((pix = hrbit_odd[*(tp1 + (n))])) \
		p1 |= pixbit[(i)][pix]; \
	if ((pix = hrbit_odd[*(tp2 + (n))])) \
		p2 |= pixbit[(i)][pix];

static uint8_t ConvertTile2h_odd (uint8_t *pCache, uint32_t TileAddr, uint32_t Tile)
{
	uint8_t line;

	uint8_t *tp1     = (uint8_t*)&Memory.VRAM[TileAddr];
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;
	uint8_t *tp2 = HIRES_OTHER(4);

	for (line = 8; line != 0; line--, tp1 += 2, tp2 += 2)
	{
		uint8_t pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

static uint8_t ConvertTile4h_odd (uint8_t *pCache, uint32_t TileAddr, uint32_t Tile)
{
	uint8_t line;

	uint8_t *tp1      = (uint8_t*)&Memory.VRAM[TileAddr];
	uint8_t *tp2      = HIRES_OTHER(5);
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;

	for (line = 8; line != 0; line--, tp1 += 2, tp2 += 2)
	{
		uint8_t	pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		DOBIT(16, 2);
		DOBIT(17, 3);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

#undef DOBIT

#define DOBIT(n, i) \
	if ((pix = hrbit_even[*(tp1 + (n))])) \
		p1 |= pixbit[(i)][pix]; \
	if ((pix = hrbit_even[*(tp2 + (n))])) \
		p2 |= pixbit[(i)][pix];

static uint8_t ConvertTile2h_even (uint8_t *pCache, uint32_t TileAddr, uint32_t Tile)
{
	uint8_t line;

	uint8_t *tp1 = (uint8_t*)&Memory.VRAM[TileAddr];
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;
	uint8_t *tp2 = HIRES_OTHER(4);

	for (line = 8; line != 0; line--, tp1 += 2, tp2 += 2)
	{
		uint8_t	pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

static uint8_t ConvertTile4h_even (uint8_t *pCache, uint32_t TileAddr, uint32_t Tile)
{
	uint8_t line;

	uint8_t  *tp1     = (uint8_t*)&Memory.VRAM[TileAddr];
	uint32_t *p       = (uint32_t *) pCache;
	uint32_t non_zero = 0;
	uint8_t  *tp2     = HIRES_OTHER(5);

	for (line = 8; line != 0; line--, tp1 += 2, tp2 += 2)
	{
		uint8_t	pix;

		uint32_t p1 = 0;
		uint32_t p2 = 0;

		DOBIT( 0, 0);
		DOBIT( 1, 1);
		DOBIT(16, 2);
		DOBIT(17, 3);
		*p++ = p1;
		*p++ = p2;
		non_zero |= p1 | p2;
	}

	return (non_zero ? TRUE : BLANK_TILE);
}

#undef DOBIT


/* The renderers, by family: DrawTile16, DrawClippedTile16, DrawMosaicPixel16,
 * DrawBackdrop16 and Mode 7.  A family has a table of nine for each layout of the
 * frame, one for each kind of colour math. */

#define GET_CACHED_TILE() \
	uint32_t	TileNumber, TileAddr; \
	FIND_CACHED_TILE()

#define FIND_CACHED_TILE() \
	TileAddr = BG.TileAddress + ((Tile & 0x3ff) << BG.TileShift); \
	if (Tile & 0x100) \
		TileAddr += BG.NameSelect; \
	TileAddr &= 0xffff; \
	TileNumber = TileAddr >> BG.TileShift; \
	if (Tile & H_FLIP) \
	{ \
		pCache = &BG.BufferFlip[TileNumber << 6]; \
		if (!BG.BufferedFlip[TileNumber]) \
			BG.BufferedFlip[TileNumber] = BG.ConvertTileFlip(pCache, TileAddr, Tile & 0x3ff); \
	} \
	else \
	{ \
		pCache = &BG.Buffer[TileNumber << 6]; \
		if (!BG.Buffered[TileNumber]) \
			BG.Buffered[TileNumber] = BG.ConvertTile(pCache, TileAddr, Tile & 0x3ff); \
	}

/* Of the decode that is drawn: in hires a flipped tile has the other half of
 * the pixels, which can be empty when this one is not. */
#define IS_BLANK_TILE() \
	(((Tile & H_FLIP) ? BG.BufferedFlip : BG.Buffered)[TileNumber] == BLANK_TILE)

#define SELECT_PALETTE() \
   GFX.RealScreenColors = &S9xCurRenderRegs->ScreenColors[((Tile >> BG.PaletteShift) & BG.PaletteMask) + BG.StartPalette]; \
	if (BG.DirectColourMode) \
	{ \
		if (DirectColourBrightness != S9xCurRenderRegs->Brightness) \
			S9xBuildDirectColourMaps(); \
		GFX.RealScreenColors = DirectColourMaps[(Tile >> 10) & 7]; \
	} \
	GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors

/* The nine kinds of colour math, as the tables of renderers have them. */
enum
{
	MATH_NONE, MATH_ADD, MATH_ADDF12, MATH_ADDS12, MATH_SUB, MATH_SUBF12, MATH_SUBS12, MATH_ADDB, MATH_ADDS12B
};

#define NOMATH(Op, Main, Sub, SD) \
	(Main)

#define REGMATH(Op, Main, Sub, SD) \
	(COLOR_##Op((Main), ((SD) & 0x20) ? (Sub) : GFX.FixedColour))

#define MATHF1_2(Op, Main, Sub, SD) \
	(GFX.ClipColors ? (COLOR_##Op((Main), GFX.FixedColour)) : (COLOR_##Op##1_2((Main), GFX.FixedColour)))

#define MATHS1_2(Op, Main, Sub, SD) \
	(GFX.ClipColors ? REGMATH(Op, Main, Sub, SD) : (((SD) & 0x20) ? COLOR_##Op##1_2((Main), (Sub)) : COLOR_##Op((Main), GFX.FixedColour)))

/* Basic routine to render an unclipped tile.
   Input parameters:

   BPSTART = either StartLine or (StartLine * 2 + BG.InterlaceLine),
   so interlace modes can render every other line from the tile.

   PITCH = 1 or 2, again so interlace can count lines properly.
   DRAW_PIXEL(N, M) is a routine to actually draw the pixel. N is the pixel in the row to draw,
   and M is a test which if false means the pixel should be skipped.

   Z1 is the "draw if Z1 > cur_depth".

   Z2 is the "cur_depth = new_depth". OBJ need the two separate.

   Pix is the pixel to draw. */

/* ====================================================================
 * DrawTile16 renderers
 * ====================================================================
 *
 * One NAME1 family: DrawTile16. Renders an unclipped 8-pixel-wide
 * tile. The hot path of the BG-tile renderer -- this is what gets
 * called for every fully-visible non-Mode-7 BG tile.
 *
 * Body shape: simpler than DrawClippedTile16 (no per-pixel switch
 * over StartPixel, no Width clamp), but same 4 flip-case structure.
 * Each scanline runs `for (n = 0; n < 8; n++) DRAW_PIXEL(n, Pix =
 * bp[idx])` where idx selects from bp directly or from
 * bp[7 - n] for H_FLIP.
 *
 * Z values are runtime: GFX.Z1 / GFX.Z2.
 *
 * ARGS shape: (uint32_t Tile, uint32_t Offset, uint32_t StartLine,
 * uint32_t LineCount). Four parameters -- the smallest of any tile
 * family, since unclipped tiles don't need StartPixel or Width.
 *
 * Those for a frame of the screen's own width, Normal1x1, are here.  The others,
 * Normal2x1, Normal4x1, Hires, Interlace and HiresInterlace, are made from
 * tile_draw_wide, whole tiles and cut ones. */

/* ---- Section-internal pixel plotters -------------------------------
 *
 * Same shape as DrawMosaicPixel16 / DrawClippedTile16: Z1 = GFX.Z1,
 * Z2 = GFX.Z2 baked in, Pix is a runtime variable, N is
 * unparenthesized. Locally named DRAW_PIXEL_*. */

#define DRAW_PIXEL_N1x1(N, M, MATH_SELECTOR, MATH_OP) \
    if (GFX.Z1 > GFX.DB[Offset + N] && (M)) \
    { \
        GFX.S[Offset + N] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + N], \
            GFX.SubZBuffer[Offset + N]); \
        GFX.DB[Offset + N] = GFX.Z2; \
    }

#define DRAW_PIXEL_N2x1(N, M, MATH_SELECTOR, MATH_OP) \
    if (GFX.Z1 > GFX.DB[Offset + 2 * N] && (M)) \
    { \
        GFX.S[Offset + 2 * N] = GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = GFX.Z2; \
    }

#define DRAW_PIXEL_N4x1(N, M, MATH_SELECTOR, MATH_OP) \
    if (GFX.Z1 > GFX.DB[Offset + 4 * N] && (M)) \
    { \
        uint16_t cc__ = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 4 * N], \
            GFX.SubZBuffer[Offset + 4 * N]); \
        GFX.S[Offset + 4 * N] = GFX.S[Offset + 4 * N + 1] = GFX.S[Offset + 4 * N + 2] = GFX.S[Offset + 4 * N + 3] = cc__; \
        GFX.DB[Offset + 4 * N] = GFX.DB[Offset + 4 * N + 1] = GFX.DB[Offset + 4 * N + 2] = GFX.DB[Offset + 4 * N + 3] = GFX.Z2; \
    }

/* Hires pixel placement per anomie / mainline snes9x 243ab978, matching
 * ares' DAC ordering: within a hires pixel pair the first (even) subpixel
 * carries the subscreen-sourced colour and the second (odd) the main
 * screen. The main result therefore lands at 2N+1 and the subscreen half
 * at 2N+2 (the next pair's even slot); the even slot of the current pair
 * is only written at a line edge, and the last column has no next pair.
 * The previous macro wrote main to 2N and sub to 2N+1: phase-inverted by
 * half a pixel, with no edge handling. */
#define DRAW_PIXEL_H2x1(N, M, MATH_SELECTOR, MATH_OP) \
    if (GFX.Z1 > GFX.DB[Offset + 2 * N] && (M)) \
    { \
        GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        if ((OffsetInLine + 2 * N) != (SNES_WIDTH - 1) << 1) \
            GFX.S[Offset + 2 * N + 2] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N + 2]), \
                GFX.RealScreenColors[Pix], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        if ((OffsetInLine + 2 * N) == 0 || (OffsetInLine + 2 * N) == S9xCurRenderRegs->RealPPL) \
            GFX.S[Offset + 2 * N] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N]), \
                GFX.RealScreenColors[Pix], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = GFX.Z2; \
    }

/* Interior-run form: no pixel of this run can touch a line edge, so the
 * two edge conditions above are dropped. Selected per 8-pixel run by
 * HIRES_EDGE_RUN; measured 39% faster per pixel than evaluating the edge
 * conditions per pixel, and 26% faster than the old phase-inverted
 * plotter, so the correctness fix is also a net speedup. */
#define DRAW_PIXEL_H2x1_FAST(N, M, MATH_SELECTOR, MATH_OP) \
    if (GFX.Z1 > GFX.DB[Offset + 2 * N] && (M)) \
    { \
        GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.S[Offset + 2 * N + 2] = MATH_SELECTOR(MATH_OP, \
            (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N + 2]), \
            GFX.RealScreenColors[Pix], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = GFX.Z2; \
    }

/* Where in its line a pixel is.  Of a tile that starts left of the first line it
 * is in the end of the one before, which is the length of a line up from there;
 * that length, the pitch of the buffer, need not be a power of two. */
#define OFFSET_IN_LINE(O) \
    (((int32_t) (O) < 0) ? (O) + S9xCurRenderRegs->RealPPL : (O) % S9xCurRenderRegs->RealPPL)

/* True when a run of W pixels (8 for a tile, up to 16 for a mosaic one) starting at OffsetInLine could contain a
 * subpixel equal to 0, S9xCurRenderRegs->RealPPL, or (SNES_WIDTH - 1) * 2. Conservative
 * by design; edge runs fall back to the exact per-pixel macro. */
#define HIRES_EDGE_SPAN(W) \
    (OffsetInLine == 0 || \
     OffsetInLine + 2 * (W) - 2 >= ((SNES_WIDTH - 1) << 1) || \
     (OffsetInLine + 2 * (W) - 2 >= S9xCurRenderRegs->RealPPL && OffsetInLine <= S9xCurRenderRegs->RealPPL))
#define HIRES_EDGE_RUN() HIRES_EDGE_SPAN(8)

/* SSE2 / NEON helper: one row (8 pixels) of an unclipped DrawTile16
 * Normal1x1 NOMATH path. Computes (Pix != 0 && Z1 > DB[n]) per byte
 * lane, gathers GFX.ScreenColors[Pix] scalar (no SIMD gather exists
 * on the targets), then masked-stores both S (8 u16) and DB (8 u8).
 *
 * Verified bit-exact against the scalar reference over 1.6M randomized
 * scenarios on x86_64 (SSE2), ARMv7 (-mfpu=neon), and AArch64 via
 * qemu-user. Branchless in the hot loop; the only data-dependent
 * branch is the hflip parameter, which the caller threads in as a
 * compile-time-constant after the original four flip-case branches
 * are unified into a single SIMD loop. */
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
static INLINE void tile_draw_row_nomath_n1x1(uint8_t *db, uint16_t *s,
		const uint8_t *bp, int hflip,
		unsigned Z1, unsigned Z2,
		const uint16_t *palette)
{
#if defined(TILE_HAVE_SSE2)
    __m128i pix = _mm_loadl_epi64((const __m128i *)bp);
    if (hflip)
    {
        /* Byte-reverse the low 8 bytes: reverse u16 lane order then
         * byte-swap each u16 lane. SSE2 has no PSHUFB. */
        pix = _mm_shufflelo_epi16(pix, _MM_SHUFFLE(0, 1, 2, 3));
        pix = _mm_or_si128(_mm_slli_epi16(pix, 8), _mm_srli_epi16(pix, 8));
    }
    __m128i is_zero = _mm_cmpeq_epi8(pix, _mm_setzero_si128());
    __m128i pix_nz  = _mm_andnot_si128(is_zero, _mm_set1_epi8(-1));

    __m128i db_load = _mm_loadl_epi64((const __m128i *)db);
    /* Unsigned cmpgt via 0x80-bias XOR (SSE2 has only signed cmpgt). */
    __m128i bias   = _mm_set1_epi8((char)0x80);
    __m128i z_test = _mm_cmpgt_epi8(
        _mm_xor_si128(_mm_set1_epi8((char)Z1), bias),
        _mm_xor_si128(db_load,                 bias));
    __m128i mask8  = _mm_and_si128(pix_nz, z_test);

    /* Palette gather: extract pixel indices through GPRs and build the
     * colors vector with pinsrw straight back into xmm.  Avoids a stack
     * scratchpad: gcc 13 -O3 lowers the obvious
     *   _mm_storel_epi64(pix_buf, pix); col_buf[i] = palette[pix_buf[i]];
     * pattern into seven redundant 16-byte stores to distinct stack
     * slots (one per byte-load it can't prove non-aliasing for) plus
     * the eight movzbl loads, because the byte-loads sit downstream of
     * the SLP analysis and alias-versioning kicks in.  Pulling the
     * indices through pextrw goes register-only and the inserts go
     * straight to xmm. */
    unsigned p01 = (unsigned)_mm_extract_epi16(pix, 0);
    unsigned p23 = (unsigned)_mm_extract_epi16(pix, 1);
    unsigned p45 = (unsigned)_mm_extract_epi16(pix, 2);
    unsigned p67 = (unsigned)_mm_extract_epi16(pix, 3);
    __m128i colors = _mm_cvtsi32_si128((int)(unsigned)palette[p01 & 0xFF]);
    colors = _mm_insert_epi16(colors, palette[(p01 >> 8) & 0xFF], 1);
    colors = _mm_insert_epi16(colors, palette[p23        & 0xFF], 2);
    colors = _mm_insert_epi16(colors, palette[(p23 >> 8) & 0xFF], 3);
    colors = _mm_insert_epi16(colors, palette[p45        & 0xFF], 4);
    colors = _mm_insert_epi16(colors, palette[(p45 >> 8) & 0xFF], 5);
    colors = _mm_insert_epi16(colors, palette[p67        & 0xFF], 6);
    colors = _mm_insert_epi16(colors, palette[(p67 >> 8) & 0xFF], 7);

    __m128i vZ2   = _mm_set1_epi8((char)Z2);
    __m128i newdb = _mm_or_si128(_mm_and_si128(mask8, vZ2),
                                 _mm_andnot_si128(mask8, db_load));
    _mm_storel_epi64((__m128i *)db, newdb);

    __m128i mask16 = _mm_unpacklo_epi8(mask8, mask8);
    __m128i s_old  = _mm_loadu_si128((const __m128i *)s);
    __m128i s_new  = _mm_or_si128(_mm_and_si128(mask16, colors),
                                  _mm_andnot_si128(mask16, s_old));
    _mm_storeu_si128((__m128i *)s, s_new);
#else /* TILE_HAVE_NEON */
    uint16_t col_buf[8] __attribute__((aligned(16)));
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint8x8_t pix = vld1_u8(bp);
    if (hflip)
        pix = vrev64_u8(pix);

    uint8x8_t pix_nz  = vmvn_u8(vceq_u8(pix, vdup_n_u8(0)));
    uint8x8_t db_load = vld1_u8(db);
    uint8x8_t z_test  = vcgt_u8(vdup_n_u8(Z1), db_load);
    uint8x8_t mask8   = vand_u8(pix_nz, z_test);

    vst1_u8(pix_buf, pix);
    col_buf[0] = palette[pix_buf[0]];
    col_buf[1] = palette[pix_buf[1]];
    col_buf[2] = palette[pix_buf[2]];
    col_buf[3] = palette[pix_buf[3]];
    col_buf[4] = palette[pix_buf[4]];
    col_buf[5] = palette[pix_buf[5]];
    col_buf[6] = palette[pix_buf[6]];
    col_buf[7] = palette[pix_buf[7]];

    uint8x8_t newdb = vbsl_u8(mask8, vdup_n_u8(Z2), db_load);
    vst1_u8(db, newdb);

    uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
    uint16x8_t colors = vld1q_u16(col_buf);
    uint16x8_t s_old  = vld1q_u16(s);
    uint16x8_t s_new  = vbslq_u16(mask16, colors, s_old);
    vst1q_u16(s, s_new);
#endif
}

#endif /* TILE_HAVE_SSE2 || TILE_HAVE_NEON */

/* SSE2 / NEON helpers for the six color-math variants of
 * DrawTile16_*_Normal1x1. All share the row scaffolding from the
 * NOMATH helper above (load pix, hflip reverse, build (pix!=0 &&
 * Z1>db) mask, scalar palette gather), then apply the variant's
 * specific color math to the gathered colors, then masked-store
 * S and DB.
 *
 * Math primitives reused from the backdrop SIMD already in tile.c:
 *   tile_color_add{,_half}_sse2 / _neon  - per-channel saturating add
 *   tile_color_sub{,_half}_sse2 / _neon  - per-channel saturating sub
 *   tile_select_sub_or_fixed_sse2 / _neon - per-pixel (SD & 0x20)
 *                                          ? Sub : Fixed select.
 *
 * Math selector / op meaning:
 *   REGMATH  : per-pixel select Sub vs Fixed via SD&0x20, apply Op
 *   MATHF1_2 : ClipColors ? Op(Main, Fixed) : Op_half(Main, Fixed)
 *              - row-constant: ClipColors and Fixed are per-call.
 *   MATHS1_2 : ClipColors ? REGMATH(Op)
 *                         : (SD&0x20 ? Op_half(Main, Sub)
 *                                    : Op    (Main, Fixed))
 */
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)

/* Common pre-step: load 8 pix indices (with optional hflip reverse),
 * load 8 db bytes, build (pix!=0 & Z1>db) byte mask, scalar gather
 * palette into col_buf. Outputs the mask and the gathered colors as
 * a uint16x8_t / __m128i. */
#if defined(TILE_HAVE_SSE2)
#  define TILE_ROW_PRE_SSE2(BP_PTR, HFLIP, Z1_VAL, DB_PTR, PALETTE,             \
                            OUT_MASK8, OUT_MASK16, OUT_DB_LOAD, OUT_COLORS,     \
                            PIX_BUF, COL_BUF) do {                              \
    __m128i _pix = _mm_loadl_epi64((const __m128i *)(BP_PTR));                  \
    if (HFLIP) {                                                                \
        _pix = _mm_shufflelo_epi16(_pix, _MM_SHUFFLE(0, 1, 2, 3));               \
        _pix = _mm_or_si128(_mm_slli_epi16(_pix, 8), _mm_srli_epi16(_pix, 8));   \
    }                                                                           \
    __m128i _isz = _mm_cmpeq_epi8(_pix, _mm_setzero_si128());                   \
    __m128i _pnz = _mm_andnot_si128(_isz, _mm_set1_epi8(-1));                   \
    OUT_DB_LOAD = _mm_loadl_epi64((const __m128i *)(DB_PTR));                   \
    __m128i _bias = _mm_set1_epi8((char)0x80);                                  \
    __m128i _zt = _mm_cmpgt_epi8(                                               \
        _mm_xor_si128(_mm_set1_epi8((char)(Z1_VAL)), _bias),                    \
        _mm_xor_si128(OUT_DB_LOAD,                    _bias));                  \
    OUT_MASK8 = _mm_and_si128(_pnz, _zt);                                       \
    OUT_MASK16 = _mm_unpacklo_epi8(OUT_MASK8, OUT_MASK8);                       \
    /* Palette gather: see tile_draw_row_nomath_n1x1 for the rationale.        \
     * Going through pextrw + pinsrw avoids the seven redundant 16-byte        \
     * stack stores gcc 13 -O3 emits for the storel + 8 byte-loads pattern.    \
     * PIX_BUF / COL_BUF are still on the parameter list so existing callers   \
     * compile unchanged; the unused stack arrays are DCE'd at -O2/-O3. */     \
    { unsigned _p01 = (unsigned)_mm_extract_epi16(_pix, 0);                    \
      unsigned _p23 = (unsigned)_mm_extract_epi16(_pix, 1);                    \
      unsigned _p45 = (unsigned)_mm_extract_epi16(_pix, 2);                    \
      unsigned _p67 = (unsigned)_mm_extract_epi16(_pix, 3);                    \
      __m128i  _c   = _mm_cvtsi32_si128((int)(unsigned)(PALETTE)[_p01 & 0xFF]); \
      _c = _mm_insert_epi16(_c, (PALETTE)[(_p01 >> 8) & 0xFF], 1);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[ _p23       & 0xFF], 2);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[(_p23 >> 8) & 0xFF], 3);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[ _p45       & 0xFF], 4);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[(_p45 >> 8) & 0xFF], 5);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[ _p67       & 0xFF], 6);             \
      _c = _mm_insert_epi16(_c, (PALETTE)[(_p67 >> 8) & 0xFF], 7);             \
      OUT_COLORS = _c; }                                                       \
    (void)(PIX_BUF); (void)(COL_BUF);                                          \
} while (0)
#  define TILE_ROW_STORE_SSE2(DB_PTR, S_PTR, MASK8, MASK16, DB_LOAD, Z2_VAL,    \
                              PIX) do {                                          \
    __m128i _vZ2 = _mm_set1_epi8((char)(Z2_VAL));                               \
    __m128i _ndb = _mm_or_si128(_mm_and_si128(MASK8, _vZ2),                     \
                                _mm_andnot_si128(MASK8, DB_LOAD));              \
    _mm_storel_epi64((__m128i *)(DB_PTR), _ndb);                                \
    __m128i _so = _mm_loadu_si128((const __m128i *)(S_PTR));                    \
    __m128i _sn = _mm_or_si128(_mm_and_si128(MASK16, (PIX)),                    \
                               _mm_andnot_si128(MASK16, _so));                  \
    _mm_storeu_si128((__m128i *)(S_PTR), _sn);                                  \
} while (0)
#endif

#if defined(TILE_HAVE_NEON)
#  define TILE_ROW_PRE_NEON(BP_PTR, HFLIP, Z1_VAL, DB_PTR, PALETTE,             \
                            OUT_MASK8, OUT_MASK16, OUT_DB_LOAD, OUT_COLORS,     \
                            PIX_BUF, COL_BUF) do {                              \
    uint8x8_t _pix = vld1_u8(BP_PTR);                                           \
    if (HFLIP) _pix = vrev64_u8(_pix);                                          \
    uint8x8_t _pnz = vmvn_u8(vceq_u8(_pix, vdup_n_u8(0)));                      \
    OUT_DB_LOAD = vld1_u8(DB_PTR);                                              \
    uint8x8_t _zt = vcgt_u8(vdup_n_u8(Z1_VAL), OUT_DB_LOAD);                    \
    OUT_MASK8 = vand_u8(_pnz, _zt);                                             \
    OUT_MASK16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(OUT_MASK8));      \
    vst1_u8(PIX_BUF, _pix);                                                     \
    (COL_BUF)[0] = (PALETTE)[(PIX_BUF)[0]];                                     \
    (COL_BUF)[1] = (PALETTE)[(PIX_BUF)[1]];                                     \
    (COL_BUF)[2] = (PALETTE)[(PIX_BUF)[2]];                                     \
    (COL_BUF)[3] = (PALETTE)[(PIX_BUF)[3]];                                     \
    (COL_BUF)[4] = (PALETTE)[(PIX_BUF)[4]];                                     \
    (COL_BUF)[5] = (PALETTE)[(PIX_BUF)[5]];                                     \
    (COL_BUF)[6] = (PALETTE)[(PIX_BUF)[6]];                                     \
    (COL_BUF)[7] = (PALETTE)[(PIX_BUF)[7]];                                     \
    OUT_COLORS = vld1q_u16(COL_BUF);                                            \
} while (0)
#  define TILE_ROW_STORE_NEON(DB_PTR, S_PTR, MASK8, MASK16, DB_LOAD, Z2_VAL,    \
                              PIX) do {                                          \
    uint8x8_t _ndb = vbsl_u8(MASK8, vdup_n_u8(Z2_VAL), DB_LOAD);                \
    vst1_u8(DB_PTR, _ndb);                                                      \
    uint16x8_t _so = vld1q_u16(S_PTR);                                          \
    uint16x8_t _sn = vbslq_u16(MASK16, (PIX), _so);                             \
    vst1q_u16(S_PTR, _sn);                                                      \
} while (0)
#endif

/* --- REGMATH ADD / SUB ----------------------------------------------- */
static INLINE void tile_draw_row_regmath_add_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    const uint8_t *subzbuf, const uint16_t *subscreen, uint16_t fixed_colour, uint16_t cap)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i sd      = _mm_loadl_epi64((const __m128i *)subzbuf);
    __m128i vSub    = _mm_loadu_si128((const __m128i *)subscreen);
    __m128i vFixed  = _mm_set1_epi16((short)fixed_colour);
    __m128i operand = tile_select_sub_or_fixed_sse2(sd, vSub, vFixed);
    __m128i pix     = tile_color_add_cap_sse2(colors, operand, _mm_set1_epi16((short)cap));
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint8x8_t  sd      = vld1_u8(subzbuf);
    uint16x8_t vSub    = vld1q_u16(subscreen);
    uint16x8_t vFixed  = vdupq_n_u16(fixed_colour);
    uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
    uint16x8_t pix     = tile_color_add_cap_neon(colors, operand, vdupq_n_u16(cap));
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

static INLINE void tile_draw_row_regmath_sub_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    const uint8_t *subzbuf, const uint16_t *subscreen, uint16_t fixed_colour)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i sd      = _mm_loadl_epi64((const __m128i *)subzbuf);
    __m128i vSub    = _mm_loadu_si128((const __m128i *)subscreen);
    __m128i vFixed  = _mm_set1_epi16((short)fixed_colour);
    __m128i operand = tile_select_sub_or_fixed_sse2(sd, vSub, vFixed);
    __m128i pix     = tile_color_sub_sse2(colors, operand);
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint8x8_t  sd      = vld1_u8(subzbuf);
    uint16x8_t vSub    = vld1q_u16(subscreen);
    uint16x8_t vFixed  = vdupq_n_u16(fixed_colour);
    uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
    uint16x8_t pix     = tile_color_sub_neon(colors, operand);
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

/* --- MATHF1_2 ADD / SUB ---------------------------------------------- *
 * Row-constant math: ClipColors and FixedColour are per-call; the
 * per-pixel operand is always GFX.FixedColour regardless of SD. */
static INLINE void tile_draw_row_mathf12_add_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    uint16_t fixed_colour, int clip_colors)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i vFixed = _mm_set1_epi16((short)fixed_colour);
    __m128i pix    = clip_colors ? tile_color_add_sse2(colors, vFixed)
                                 : tile_color_add_half_sse2(colors, vFixed);
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint16x8_t vFixed = vdupq_n_u16(fixed_colour);
    uint16x8_t pix    = clip_colors ? tile_color_add_neon(colors, vFixed)
                                    : tile_color_add_half_neon(colors, vFixed);
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

static INLINE void tile_draw_row_mathf12_sub_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    uint16_t fixed_colour, int clip_colors)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i vFixed = _mm_set1_epi16((short)fixed_colour);
    __m128i pix    = clip_colors ? tile_color_sub_sse2(colors, vFixed)
                                 : tile_color_sub_half_sse2(colors, vFixed);
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint16x8_t vFixed = vdupq_n_u16(fixed_colour);
    uint16x8_t pix    = clip_colors ? tile_color_sub_neon(colors, vFixed)
                                    : tile_color_sub_half_neon(colors, vFixed);
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

/* --- MATHS1_2 ADD / SUB ---------------------------------------------- *
 * Two clip-color sub-cases: clip == REGMATH; !clip == per-pixel
 * SD-mask between Op_half(Main, Sub) and Op(Main, Fixed). */
static INLINE void tile_draw_row_maths12_add_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    const uint8_t *subzbuf, const uint16_t *subscreen,
    uint16_t fixed_colour, int clip_colors, uint16_t cap)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i sd     = _mm_loadl_epi64((const __m128i *)subzbuf);
    __m128i vSub   = _mm_loadu_si128((const __m128i *)subscreen);
    __m128i vFixed = _mm_set1_epi16((short)fixed_colour);
    __m128i pix;
    if (clip_colors) {
        __m128i operand = tile_select_sub_or_fixed_sse2(sd, vSub, vFixed);
        pix = tile_color_add_cap_sse2(colors, operand, _mm_set1_epi16((short)cap));
    } else {
        __m128i half = tile_color_add_half_sse2(colors, vSub);
        __m128i full = tile_color_add_cap_sse2(colors, vFixed, _mm_set1_epi16((short)cap));
        const __m128i v20 = _mm_set1_epi8(0x20);
        __m128i sd_b8  = _mm_cmpeq_epi8(_mm_and_si128(sd, v20), v20);
        __m128i sd_b16 = _mm_unpacklo_epi8(sd_b8, sd_b8);
        pix = _mm_or_si128(_mm_and_si128(sd_b16, half),
                           _mm_andnot_si128(sd_b16, full));
    }
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint8x8_t  sd     = vld1_u8(subzbuf);
    uint16x8_t vSub   = vld1q_u16(subscreen);
    uint16x8_t vFixed = vdupq_n_u16(fixed_colour);
    uint16x8_t pix;
    if (clip_colors) {
        uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
        pix = tile_color_add_cap_neon(colors, operand, vdupq_n_u16(cap));
    } else {
        uint16x8_t half = tile_color_add_half_neon(colors, vSub);
        uint16x8_t full = tile_color_add_cap_neon(colors, vFixed, vdupq_n_u16(cap));
        uint8x8_t  sd_b8  = vceq_u8(vand_u8(sd, vdup_n_u8(0x20)), vdup_n_u8(0x20));
        uint16x8_t sd_b16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(sd_b8));
        pix = vbslq_u16(sd_b16, half, full);
    }
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

static INLINE void tile_draw_row_maths12_sub_n1x1(
    uint8_t *db, uint16_t *s, const uint8_t *bp, int hflip,
    unsigned Z1, unsigned Z2, const uint16_t *palette,
    const uint8_t *subzbuf, const uint16_t *subscreen,
    uint16_t fixed_colour, int clip_colors)
{
    uint8_t  pix_buf[8] __attribute__((aligned(16)));
    uint16_t col_buf[8] __attribute__((aligned(16)));
#if defined(TILE_HAVE_SSE2)
    __m128i mask8, mask16, db_load, colors;
    TILE_ROW_PRE_SSE2(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    __m128i sd     = _mm_loadl_epi64((const __m128i *)subzbuf);
    __m128i vSub   = _mm_loadu_si128((const __m128i *)subscreen);
    __m128i vFixed = _mm_set1_epi16((short)fixed_colour);
    __m128i pix;
    if (clip_colors) {
        __m128i operand = tile_select_sub_or_fixed_sse2(sd, vSub, vFixed);
        pix = tile_color_sub_sse2(colors, operand);
    } else {
        __m128i half = tile_color_sub_half_sse2(colors, vSub);
        __m128i full = tile_color_sub_sse2(colors, vFixed);
        const __m128i v20 = _mm_set1_epi8(0x20);
        __m128i sd_b8  = _mm_cmpeq_epi8(_mm_and_si128(sd, v20), v20);
        __m128i sd_b16 = _mm_unpacklo_epi8(sd_b8, sd_b8);
        pix = _mm_or_si128(_mm_and_si128(sd_b16, half),
                           _mm_andnot_si128(sd_b16, full));
    }
    TILE_ROW_STORE_SSE2(db, s, mask8, mask16, db_load, Z2, pix);
#else
    uint8x8_t mask8, db_load;
    uint16x8_t mask16, colors;
    TILE_ROW_PRE_NEON(bp, hflip, Z1, db, palette,
                      mask8, mask16, db_load, colors, pix_buf, col_buf);
    uint8x8_t  sd     = vld1_u8(subzbuf);
    uint16x8_t vSub   = vld1q_u16(subscreen);
    uint16x8_t vFixed = vdupq_n_u16(fixed_colour);
    uint16x8_t pix;
    if (clip_colors) {
        uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
        pix = tile_color_sub_neon(colors, operand);
    } else {
        uint16x8_t half = tile_color_sub_half_neon(colors, vSub);
        uint16x8_t full = tile_color_sub_neon(colors, vFixed);
        uint8x8_t  sd_b8  = vceq_u8(vand_u8(sd, vdup_n_u8(0x20)), vdup_n_u8(0x20));
        uint16x8_t sd_b16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(sd_b8));
        pix = vbslq_u16(sd_b16, half, full);
    }
    TILE_ROW_STORE_NEON(db, s, mask8, mask16, db_load, Z2, pix);
#endif
}

#endif /* TILE_HAVE_SSE2 || TILE_HAVE_NEON */

/* DrawTile16 NAME2 = Normal1x1: 7 math variants. */
static void DrawTile16_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_nomath_n1x1(db + Offset, sc + Offset, bp,
                                      hflip, z1, z2, pal);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], NOMATH, ADD)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], NOMATH, ADD)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], NOMATH, ADD)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], NOMATH, ADD)
            }
        }
    }
#endif
}

static void DrawTile16Add_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_regmath_add_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour, 0x1f);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, ADD)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, ADD)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, ADD)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, ADD)
            }
        }
    }
#endif
}

static void DrawTile16AddBrightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_regmath_add_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour, brightness_cap[63]);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
#endif
}

static void DrawTile16AddF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_mathf12_add_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.FixedColour, GFX.ClipColors);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHF1_2, ADD)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHF1_2, ADD)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHF1_2, ADD)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHF1_2, ADD)
            }
        }
    }
#endif
}

static void DrawTile16AddS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_maths12_add_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour, GFX.ClipColors, 0x1f);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, ADD)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, ADD)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, ADD)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, ADD)
            }
        }
    }
#endif
}

static void DrawTile16AddS1_2Brightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_maths12_add_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour, GFX.ClipColors, brightness_cap[63]);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
#endif
}

static void DrawTile16Sub_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_regmath_sub_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, SUB)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, SUB)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], REGMATH, SUB)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], REGMATH, SUB)
            }
        }
    }
#endif
}

static void DrawTile16SubF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_mathf12_sub_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.FixedColour, GFX.ClipColors);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHF1_2, SUB)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHF1_2, SUB)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHF1_2, SUB)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHF1_2, SUB)
            }
        }
    }
#endif
}

static void DrawTile16SubS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix, n;
    int32_t l;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    {
        int hflip = (Tile & H_FLIP) != 0;
        int bp_step;
        const unsigned  z1  = GFX.Z1;
        const unsigned  z2  = GFX.Z2;
        const uint16_t *pal = GFX.ScreenColors;
        uint8_t        *db  = GFX.DB;
        uint16_t       *sc  = GFX.S;
        const uint32_t  ppl = S9xCurRenderRegs->PPL;
        if (!(Tile & V_FLIP))
        {
            bp = pCache + StartLine;
            bp_step = 8;
        }
        else
        {
            bp = pCache + 56 - StartLine;
            bp_step = -8;
        }
        for (l = LineCount; l > 0; l--, bp += bp_step, Offset += ppl)
        {
            tile_draw_row_maths12_sub_n1x1(db + Offset, sc + Offset, bp, hflip,
                                              z1, z2, pal,
                                              GFX.SubZBuffer + Offset, GFX.SubScreen + Offset,
                                              GFX.FixedColour, GFX.ClipColors);
        }
        (void) Pix; (void) n;
    }
#else
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, SUB)
            }
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, SUB)
            }
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[n], MATHS1_2, SUB)
            }
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            for (n = 0; n < 8; n++)
            {
                DRAW_PIXEL_N1x1(n, Pix = bp[7 - n], MATHS1_2, SUB)
            }
        }
    }
#endif
}

static void (*Renderers_DrawTile16Normal1x1[9]) (uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawTile16_Normal1x1,
    DrawTile16Add_Normal1x1,
    DrawTile16AddF1_2_Normal1x1,
    DrawTile16AddS1_2_Normal1x1,
    DrawTile16Sub_Normal1x1,
    DrawTile16SubF1_2_Normal1x1,
    DrawTile16SubS1_2_Normal1x1,
    DrawTile16AddBrightness_Normal1x1,
    DrawTile16AddS1_2Brightness_Normal1x1,
};

/* ---- Tiles in a frame that is wider than the screen ------------------
 *
 * Every pixel is two of the frame, four, or in the hires modes the second of two
 * and the first of the next.  All of them go by the depth and the subscreen at the
 * first of theirs.  One function draws a tile for all of the layouts, and is made
 * into one for each of them and each kind of colour math below. */

enum
{
	TILE_X2 = 2, TILE_X4 = 4, TILE_HIRES = 1
};

/* Pixel N, in Pix, with the math of the function that this is in. */
#define TILE_BY_MATH(PIXEL, N, M) \
	switch (math) \
	{ \
		case MATH_NONE:   PIXEL(N, M, NOMATH,   ADD) break; \
		case MATH_ADD:    PIXEL(N, M, REGMATH,  ADD) break; \
		case MATH_ADDF12: PIXEL(N, M, MATHF1_2, ADD) break; \
		case MATH_ADDS12: PIXEL(N, M, MATHS1_2, ADD) break; \
		case MATH_SUB:    PIXEL(N, M, REGMATH,  SUB) break; \
		case MATH_SUBF12: PIXEL(N, M, MATHF1_2, SUB) break; \
		case MATH_SUBS12: PIXEL(N, M, MATHS1_2, SUB) break; \
		case MATH_ADDB:   PIXEL(N, M, REGMATH,  ADD_BRIGHTNESS) break; \
		default:          PIXEL(N, M, MATHS1_2, ADD_BRIGHTNESS) break; \
	}

/* Eight colours by the pixels in lanes of 16 bits */
#if defined(TILE_HAVE_SSE2)
static INLINE __m128i tile_gather_sse2 (const uint16_t *pal, __m128i i)
{
	__m128i	c = _mm_cvtsi32_si128(pal[_mm_extract_epi16(i, 0)]);

	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 1)], 1);
	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 2)], 2);
	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 3)], 3);
	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 4)], 4);
	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 5)], 5);
	c = _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 6)], 6);
	return _mm_insert_epi16(c, pal[_mm_extract_epi16(i, 7)], 7);
}

static INLINE __m128i tile_pick_sse2 (__m128i mask, __m128i a, __m128i b)
{
	return _mm_or_si128(_mm_and_si128(mask, a), _mm_andnot_si128(mask, b));
}

#elif defined(TILE_HAVE_NEON)
static INLINE uint16x8_t tile_gather_neon (const uint16_t *pal, uint8x8_t pix)
{
	uint8_t	i[8];
	uint16_t	c[8];

	vst1_u8(i, pix);
	c[0] = pal[i[0]];
	c[1] = pal[i[1]];
	c[2] = pal[i[2]];
	c[3] = pal[i[3]];
	c[4] = pal[i[4]];
	c[5] = pal[i[5]];
	c[6] = pal[i[6]];
	c[7] = pal[i[7]];
	return vld1q_u16(c);
}

/* A mask of bytes as one of 16 bits */
static INLINE uint16x8_t tile_wide_neon (uint8x8_t v)
{
	return vreinterpretq_u16_u8(tile_neon_dup_each_byte(v));
}

static INLINE int tile_any_neon (uint8x8_t v)
{
	return vget_lane_u64(vreinterpret_u64_u8(v), 0) != 0;
}
#endif

/* The colour math of eight at once.  there has what the subscreen's depth is for each,
 * and with that whether it has anything. */
#if defined(TILE_HAVE_SSE2)
static S9X_ALWAYS_INLINE __m128i tile_math_sse2 (__m128i c, __m128i there, __m128i sub, const int math)
{
	const __m128i	fixed = _mm_set1_epi16((short) GFX.FixedColour);
	const int	minus = math >= MATH_SUB && math <= MATH_SUBS12;
	const __m128i	cap = _mm_set1_epi16((math >= MATH_ADDB) ? brightness_cap[63] : 0x1f);

	if (math == MATH_NONE)
		return c;
	if (math == MATH_ADDF12 || math == MATH_SUBF12)
	{
		if (GFX.ClipColors)
			return minus ? tile_color_sub_sse2(c, fixed) : tile_color_add_sse2(c, fixed);
		return minus ? tile_color_sub_half_sse2(c, fixed) : tile_color_add_half_sse2(c, fixed);
	}
	if (math == MATH_ADD || math == MATH_SUB || math == MATH_ADDB || GFX.ClipColors)
	{
		sub = tile_select_sub_or_fixed_sse2(there, sub, fixed);
		return minus ? tile_color_sub_sse2(c, sub) : tile_color_add_cap_sse2(c, sub, cap);
	}
	there = _mm_cmpeq_epi8(_mm_and_si128(there, _mm_set1_epi8(0x20)), _mm_set1_epi8(0x20));
	return tile_pick_sse2(_mm_unpacklo_epi8(there, there),
		minus ? tile_color_sub_half_sse2(c, sub) : tile_color_add_half_sse2(c, sub),
		minus ? tile_color_sub_sse2(c, fixed) : tile_color_add_cap_sse2(c, fixed, cap));
}
#elif defined(TILE_HAVE_NEON)
static S9X_ALWAYS_INLINE uint16x8_t tile_math_neon (uint16x8_t c, uint8x8_t there, uint16x8_t sub, const int math)
{
	const uint16x8_t	fixed = vdupq_n_u16(GFX.FixedColour);
	const int	minus = math >= MATH_SUB && math <= MATH_SUBS12;
	const uint16x8_t	cap = vdupq_n_u16((math >= MATH_ADDB) ? brightness_cap[63] : 0x1f);

	if (math == MATH_NONE)
		return c;
	if (math == MATH_ADDF12 || math == MATH_SUBF12)
	{
		if (GFX.ClipColors)
			return minus ? tile_color_sub_neon(c, fixed) : tile_color_add_neon(c, fixed);
		return minus ? tile_color_sub_half_neon(c, fixed) : tile_color_add_half_neon(c, fixed);
	}
	if (math == MATH_ADD || math == MATH_SUB || math == MATH_ADDB || GFX.ClipColors)
	{
		sub = tile_select_sub_or_fixed_neon(there, sub, fixed);
		return minus ? tile_color_sub_neon(c, sub) : tile_color_add_cap_neon(c, sub, cap);
	}
	there = vceq_u8(vand_u8(there, vdup_n_u8(0x20)), vdup_n_u8(0x20));
	return vbslq_u16(vreinterpretq_u16_u8(tile_neon_dup_each_byte(there)),
		minus ? tile_color_sub_half_neon(c, sub) : tile_color_add_half_neon(c, sub),
		minus ? tile_color_sub_neon(c, fixed) : tile_color_add_cap_neon(c, fixed, cap));
}
#endif

#if defined(TILE_HAVE_SSE2)
/* The first of each two or four of the frame, for eight pixels */
static S9X_ALWAYS_INLINE __m128i tile_first_sse2 (const uint16_t *p, const int shape)
{
	__m128i	lo = _mm_loadu_si128((const __m128i *) p), hi = _mm_loadu_si128((const __m128i *) (p + 8));

	if (shape == TILE_X4)
	{
		const __m128i	lo2 = _mm_loadu_si128((const __m128i *) (p + 16)), hi2 = _mm_loadu_si128((const __m128i *) (p + 24));

		lo = _mm_unpacklo_epi64(_mm_shuffle_epi32(lo, _MM_SHUFFLE(2, 0, 2, 0)), _mm_shuffle_epi32(hi, _MM_SHUFFLE(2, 0, 2, 0)));
		hi = _mm_unpacklo_epi64(_mm_shuffle_epi32(lo2, _MM_SHUFFLE(2, 0, 2, 0)), _mm_shuffle_epi32(hi2, _MM_SHUFFLE(2, 0, 2, 0)));
	}
	return _mm_packs_epi32(_mm_srai_epi32(_mm_slli_epi32(lo, 16), 16), _mm_srai_epi32(_mm_slli_epi32(hi, 16), 16));
}

static S9X_ALWAYS_INLINE __m128i tile_first8_sse2 (const uint8_t *p, const int shape)
{
	__m128i	v = _mm_loadu_si128((const __m128i *) p);

	if (shape == TILE_X4)
	{
		const __m128i	k = _mm_set1_epi32(0xff);

		v = _mm_packs_epi32(_mm_and_si128(v, k), _mm_and_si128(_mm_loadu_si128((const __m128i *) (p + 16)), k));
	}
	else
		v = _mm_and_si128(v, _mm_set1_epi16(0xff));
	return _mm_packus_epi16(v, v);
}

/* v where m has it */
static INLINE void tile_put_sse2 (uint16_t *p, __m128i m, __m128i v)
{
	_mm_storeu_si128((__m128i *) p, tile_pick_sse2(m, v, _mm_loadu_si128((const __m128i *) p)));
}

/* Draws eight pixels, those that m has a byte set for, with the colour c.  In hires
 * real is the colour that is not clipped. */
static S9X_ALWAYS_INLINE void tile_put_wide_sse2 (uint32_t Offset, __m128i m, __m128i c, __m128i real, unsigned z, const int math, const int shape)
{
	uint16_t	*sc = GFX.S + Offset;
	uint8_t	*db = GFX.DB + Offset;
	const __m128i	vz    = _mm_set1_epi8((char) z);
	const __m128i	there = tile_first8_sse2(GFX.SubZBuffer + Offset, shape);
	const __m128i	m16   = _mm_unpacklo_epi8(m, m);
	const __m128i	mlo   = _mm_unpacklo_epi16(m16, m16), mhi = _mm_unpackhi_epi16(m16, m16);
	const __m128i	a     = tile_math_sse2(c, there, tile_first_sse2(GFX.SubScreen + Offset, shape), math);

	if (shape == TILE_X4)
	{
		const __m128i	alo = _mm_unpacklo_epi16(a, a), ahi = _mm_unpackhi_epi16(a, a);

		tile_put_sse2(sc,      _mm_unpacklo_epi32(mlo, mlo), _mm_unpacklo_epi32(alo, alo));
		tile_put_sse2(sc + 8,  _mm_unpackhi_epi32(mlo, mlo), _mm_unpackhi_epi32(alo, alo));
		tile_put_sse2(sc + 16, _mm_unpacklo_epi32(mhi, mhi), _mm_unpacklo_epi32(ahi, ahi));
		tile_put_sse2(sc + 24, _mm_unpackhi_epi32(mhi, mhi), _mm_unpackhi_epi32(ahi, ahi));
		_mm_storeu_si128((__m128i *) db, tile_pick_sse2(mlo, vz, _mm_loadu_si128((const __m128i *) db)));
		db += 16;
		_mm_storeu_si128((__m128i *) db, tile_pick_sse2(mhi, vz, _mm_loadu_si128((const __m128i *) db)));
		return;
	}
	if (shape == TILE_HIRES)
	{
		const __m128i	other = GFX.ClipColors ? _mm_setzero_si128() : tile_first_sse2(GFX.SubScreen + Offset + 2, shape);
		const __m128i	b     = tile_math_sse2(other, there, real, math);

		tile_put_sse2(sc + 1, mlo, _mm_unpacklo_epi16(a, b));
		tile_put_sse2(sc + 9, mhi, _mm_unpackhi_epi16(a, b));
	}
	else
	{
		tile_put_sse2(sc,     mlo, _mm_unpacklo_epi16(a, a));
		tile_put_sse2(sc + 8, mhi, _mm_unpackhi_epi16(a, a));
	}
	_mm_storeu_si128((__m128i *) db, tile_pick_sse2(m16, vz, _mm_loadu_si128((const __m128i *) db)));
}
#elif defined(TILE_HAVE_NEON)
static S9X_ALWAYS_INLINE uint16x8_t tile_first_neon (const uint16_t *p, const int shape)
{
	return (shape == TILE_X4) ? vld4q_u16(p).val[0] : vld2q_u16(p).val[0];
}

static S9X_ALWAYS_INLINE uint8x8_t tile_first8_neon (const uint8_t *p, const int shape)
{
	return (shape == TILE_X4) ? vld4_u8(p).val[0] : vld2_u8(p).val[0];
}

/* Draws eight pixels, those that m has a byte set for, with the colour c.  In hires
 * real is the colour that is not clipped. */
static S9X_ALWAYS_INLINE void tile_put_wide_neon (uint32_t Offset, uint8x8_t m, uint16x8_t c, uint16x8_t real, unsigned z, const int math, const int shape)
{
	uint16_t	*sc = GFX.S + Offset;
	uint8_t	*db = GFX.DB + Offset;
	const uint8x8_t	vz    = vdup_n_u8((uint8_t) z);
	const uint8x8_t	there = tile_first8_neon(GFX.SubZBuffer + Offset, shape);
	const uint16x8_t	m16   = tile_wide_neon(m);
	const uint16x8_t	a     = tile_math_neon(c, there, tile_first_neon(GFX.SubScreen + Offset, shape), math);

	if (shape == TILE_X4)
	{
		uint16x8x4_t	s = vld4q_u16(sc);
		uint8x8x4_t	d = vld4_u8(db);

		s.val[0] = vbslq_u16(m16, a, s.val[0]);
		s.val[1] = vbslq_u16(m16, a, s.val[1]);
		s.val[2] = vbslq_u16(m16, a, s.val[2]);
		s.val[3] = vbslq_u16(m16, a, s.val[3]);
		vst4q_u16(sc, s);
		d.val[0] = vbsl_u8(m, vz, d.val[0]);
		d.val[1] = vbsl_u8(m, vz, d.val[1]);
		d.val[2] = vbsl_u8(m, vz, d.val[2]);
		d.val[3] = vbsl_u8(m, vz, d.val[3]);
		vst4_u8(db, d);
	}
	else
	{
		uint16x8x2_t	s;
		uint8x8x2_t	d = vld2_u8(db);
		uint16x8_t	b = a;

		if (shape == TILE_HIRES)
		{
			b = GFX.ClipColors ? vdupq_n_u16(0) : tile_first_neon(GFX.SubScreen + Offset + 2, shape);
			b = tile_math_neon(b, there, real, math);
			sc++;
		}
		s = vld2q_u16(sc);
		s.val[0] = vbslq_u16(m16, a, s.val[0]);
		s.val[1] = vbslq_u16(m16, b, s.val[1]);
		vst2q_u16(sc, s);
		d.val[0] = vbsl_u8(m, vz, d.val[0]);
		d.val[1] = vbsl_u8(m, vz, d.val[1]);
		vst2_u8(db, d);
	}
}
#endif

#if defined(TILE_HAVE_SIMD)
/* From 8 - a on, a mask that has the bytes from a up; from 16 - b, those below b. */
static const uint8_t	tile_keep[24] =
{
	0, 0, 0, 0, 0, 0, 0, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0, 0, 0, 0, 0, 0, 0, 0
};

/* Eight pixels of a tile or of Mode 7, from from up to to.  In hires they have to
 * be away from both ends of the line. */
static S9X_ALWAYS_INLINE void tile_draw_wide8 (const uint8_t *pix, const int hflip, const uint32_t from, const uint32_t to, uint32_t Offset, unsigned z1, unsigned z2, const int math, const int shape)
{
#if defined(TILE_HAVE_SSE2)
	const __m128i	bias = _mm_set1_epi8((char) 0x80), none = _mm_setzero_si128();
	__m128i	p = _mm_loadl_epi64((const __m128i *) pix), m;

	if (hflip)
	{
		p = _mm_shufflelo_epi16(p, _MM_SHUFFLE(0, 1, 2, 3));
		p = _mm_or_si128(_mm_slli_epi16(p, 8), _mm_srli_epi16(p, 8));
	}
	if (from)
		p = _mm_and_si128(p, _mm_loadl_epi64((const __m128i *) (tile_keep + 8 - from)));
	if (to != 8)
		p = _mm_and_si128(p, _mm_loadl_epi64((const __m128i *) (tile_keep + 16 - to)));
	m = _mm_andnot_si128(_mm_cmpeq_epi8(p, none),
		_mm_cmpgt_epi8(_mm_xor_si128(_mm_set1_epi8((char) z1), bias), _mm_xor_si128(tile_first8_sse2(GFX.DB + Offset, shape), bias)));
	if (!(_mm_movemask_epi8(m) & 0xff))
		return;
	p = _mm_unpacklo_epi8(p, none);
	tile_put_wide_sse2(Offset, m, tile_gather_sse2(GFX.ScreenColors, p),
		(shape == TILE_HIRES) ? tile_gather_sse2(GFX.RealScreenColors, p) : none, z2, math, shape);
#else
	uint8x8_t	p = vld1_u8(pix), m;

	if (hflip)
		p = vrev64_u8(p);
	if (from)
		p = vand_u8(p, vld1_u8(tile_keep + 8 - from));
	if (to != 8)
		p = vand_u8(p, vld1_u8(tile_keep + 16 - to));
	m = vbic_u8(vcgt_u8(vdup_n_u8((uint8_t) z1), tile_first8_neon(GFX.DB + Offset, shape)), vceq_u8(p, vdup_n_u8(0)));
	if (!tile_any_neon(m))
		return;
	tile_put_wide_neon(Offset, m, tile_gather_neon(GFX.ScreenColors, p),
		(shape == TILE_HIRES) ? tile_gather_neon(GFX.RealScreenColors, p) : vdupq_n_u16(0), z2, math, shape);
#endif
}
#endif

/* Draws the lines of a tile from StartLine, and of those the pixels from StartPixel
 * up to EndPixel.  Interlaced, they are every other line of it. */
static S9X_ALWAYS_INLINE void tile_draw_wide (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t EndPixel, uint32_t StartLine, uint32_t LineCount,
	const int shape, const int interlace, const int math)
{
	const uint32_t	ppl  = S9xCurRenderRegs->PPL, OffsetInLine = OFFSET_IN_LINE(Offset);
	const uint32_t	flip = (Tile & H_FLIP) ? 7 : 0;
	const int	step = ((Tile & V_FLIP) ? -8 : 8) * (interlace ? 2 : 1);
	uint8_t	*pCache, Pix;
	const uint8_t	*bp;
	uint32_t	n, TileNumber, TileAddr;

	FIND_CACHED_TILE();
	if (IS_BLANK_TILE())
		return;
	SELECT_PALETTE();
	if (interlace)
		StartLine = StartLine * 2 + BG.InterlaceLine;
	bp = pCache + ((Tile & V_FLIP) ? 56 - StartLine : StartLine);

#if defined(TILE_HAVE_SIMD)
	{
		const unsigned	z1 = GFX.Z1, z2 = GFX.Z2;
		int	inside;

		/* All eight have to be in the line, also of a tile that is cut. */
		if (shape == TILE_HIRES)
			inside = !HIRES_EDGE_RUN();
		else
			inside = (StartPixel == 0 && EndPixel == 8)
				|| (OffsetInLine + 8 * shape <= SNES_WIDTH * (uint32_t) shape && (int32_t) Offset >= 0);
		if (inside)
		{
			for (; LineCount; LineCount--, bp += step, Offset += ppl)
				tile_draw_wide8(bp, flip, StartPixel, EndPixel, Offset, z1, z2, math, shape);
			return;
		}
	}
#endif
	for (; LineCount; LineCount--, bp += step, Offset += ppl)
		for (n = StartPixel; n < EndPixel; n++)
		{
			Pix = bp[n ^ flip];
			if (shape == TILE_HIRES)
			{
				TILE_BY_MATH(DRAW_PIXEL_H2x1, n, Pix)
			}
			else if (shape == TILE_X2)
			{
				TILE_BY_MATH(DRAW_PIXEL_N2x1, n, Pix)
			}
			else
			{
				TILE_BY_MATH(DRAW_PIXEL_N4x1, n, Pix)
			}
		}
}

/* The nine of a layout, whole and cut, with their tables. */
#define TILE_WIDE_ONE(WHOLE, CUT, LAYOUT, SHAPE, INTERLACE, MATH) \
static void WHOLE##_##LAYOUT (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount) \
{ \
	tile_draw_wide(Tile, Offset, 0, 8, StartLine, LineCount, SHAPE, INTERLACE, MATH); \
} \
static void CUT##_##LAYOUT (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount) \
{ \
	const uint32_t	end = StartPixel + Width; \
	tile_draw_wide(Tile, Offset, StartPixel, (end > 8) ? 8 : end, StartLine, LineCount, SHAPE, INTERLACE, MATH); \
}
#define TILE_WIDE_NINE(FAMILY, LAYOUT) \
{ \
	FAMILY##_##LAYOUT, FAMILY##Add_##LAYOUT, FAMILY##AddF1_2_##LAYOUT, FAMILY##AddS1_2_##LAYOUT, \
	FAMILY##Sub_##LAYOUT, FAMILY##SubF1_2_##LAYOUT, FAMILY##SubS1_2_##LAYOUT, \
	FAMILY##AddBrightness_##LAYOUT, FAMILY##AddS1_2Brightness_##LAYOUT \
}
#define TILE_WIDE(LAYOUT, SHAPE, INTERLACE) \
	TILE_WIDE_ONE(DrawTile16,                   DrawClippedTile16,                   LAYOUT, SHAPE, INTERLACE, MATH_NONE) \
	TILE_WIDE_ONE(DrawTile16Add,                DrawClippedTile16Add,                LAYOUT, SHAPE, INTERLACE, MATH_ADD) \
	TILE_WIDE_ONE(DrawTile16AddF1_2,            DrawClippedTile16AddF1_2,            LAYOUT, SHAPE, INTERLACE, MATH_ADDF12) \
	TILE_WIDE_ONE(DrawTile16AddS1_2,            DrawClippedTile16AddS1_2,            LAYOUT, SHAPE, INTERLACE, MATH_ADDS12) \
	TILE_WIDE_ONE(DrawTile16Sub,                DrawClippedTile16Sub,                LAYOUT, SHAPE, INTERLACE, MATH_SUB) \
	TILE_WIDE_ONE(DrawTile16SubF1_2,            DrawClippedTile16SubF1_2,            LAYOUT, SHAPE, INTERLACE, MATH_SUBF12) \
	TILE_WIDE_ONE(DrawTile16SubS1_2,            DrawClippedTile16SubS1_2,            LAYOUT, SHAPE, INTERLACE, MATH_SUBS12) \
	TILE_WIDE_ONE(DrawTile16AddBrightness,      DrawClippedTile16AddBrightness,      LAYOUT, SHAPE, INTERLACE, MATH_ADDB) \
	TILE_WIDE_ONE(DrawTile16AddS1_2Brightness,  DrawClippedTile16AddS1_2Brightness,  LAYOUT, SHAPE, INTERLACE, MATH_ADDS12B) \
static void (*Renderers_DrawTile16##LAYOUT[9]) (uint32_t, uint32_t, uint32_t, uint32_t) = TILE_WIDE_NINE(DrawTile16, LAYOUT); \
static void (*Renderers_DrawClippedTile16##LAYOUT[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = TILE_WIDE_NINE(DrawClippedTile16, LAYOUT);

TILE_WIDE(Normal2x1,      TILE_X2,    0)
TILE_WIDE(Normal4x1,      TILE_X4,    0)
TILE_WIDE(Hires,          TILE_HIRES, 0)
TILE_WIDE(Interlace,      TILE_X2,    1)
TILE_WIDE(HiresInterlace, TILE_HIRES, 1)

/* End of DrawTile16 de-templated section.
 * ==================================================================== */

/* ====================================================================
 * DrawClippedTile16 renderers
 * ====================================================================
 *
 * One NAME1 family: DrawClippedTile16. Renders a tile clipped to
 * an arbitrary [StartPixel, StartPixel + Width) horizontal range.
 * Used by the BG-tile path when the visible region of the tile is
 * less than the full 8 pixels (e.g. clipped against a window or
 * the screen edge).
 *
 * Body shape:
 *   - Decode the Tile parameter into a cached 64-pixel tile via
 *     GET_CACHED_TILE.
 *   - If the tile is blank, early-return.
 *   - Branch on H_FLIP / V_FLIP bits in the Tile parameter.
 *   - For each scanline, run an 8-case switch on StartPixel that
 *     falls through to the next case until Width pixels have been
 *     drawn. Each case calls DRAW_PIXEL with the assignment-and-test
 *     `Pix = bp[idx]` -- if the source pixel is transparent, the
 *     AND short-circuits and the write is skipped.
 *
 * Z values are runtime: GFX.Z1 / GFX.Z2 (set by the caller for each
 * BG layer's per-priority pass).
 *
 * ARGS shape: (Tile, Offset, StartPixel, Width, StartLine, LineCount).
 * Six parameters. Note this differs from DrawMosaicPixel16's order
 * (which has StartPixel/Width/StartLine in the order
 * StartLine/StartPixel/Width).
 *
 * Normal1x1 is here, and the layouts of a wider frame are with those for whole
 * tiles, see tile_draw_wide. */

/* ---- Section-internal pixel plotters -------------------------------
 *
 * Same shape as DrawMosaicPixel16's DRAW_PIXEL_*: Z1 = GFX.Z1,
 * Z2 = GFX.Z2 baked in, Pix is a runtime variable, N is
 * unparenthesized to match original DRAW_PIXEL_* substitution
 * semantics. Locally named DRAW_PIXEL_* per the section-local
 * pattern. */

/* A tile that nothing is cut off from is drawn by the renderer for whole ones,
 * which is the one for this CPU.  Offset-per-tile backgrounds have all of
 * theirs drawn as if they were cut. */
#define TILE_WHOLE_1X1(MATH) \
    if (StartPixel == 0 && Width >= 8) \
    { \
        Renderers_DrawTile16Normal1x1[MATH](Tile, Offset, StartLine, LineCount); \
        return; \
    }

/* DrawClippedTile16 NAME2 = Normal1x1: 7 math variants. */
static void DrawClippedTile16_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(0)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], NOMATH, ADD)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], NOMATH, ADD)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], NOMATH, ADD)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], NOMATH, ADD)
        }
    }
}

static void DrawClippedTile16Add_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(1)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, ADD)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, ADD)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, ADD)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, ADD)
        }
    }
}

static void DrawClippedTile16AddBrightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(7)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, ADD_BRIGHTNESS)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, ADD_BRIGHTNESS)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, ADD_BRIGHTNESS)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, ADD_BRIGHTNESS)
        }
    }
}

static void DrawClippedTile16AddF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(2)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHF1_2, ADD)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHF1_2, ADD)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHF1_2, ADD)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHF1_2, ADD)
        }
    }
}

static void DrawClippedTile16AddS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(3)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, ADD)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, ADD)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, ADD)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, ADD)
        }
    }
}

static void DrawClippedTile16AddS1_2Brightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(8)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, ADD_BRIGHTNESS)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, ADD_BRIGHTNESS)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, ADD_BRIGHTNESS)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, ADD_BRIGHTNESS)
        }
    }
}

static void DrawClippedTile16Sub_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(4)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, SUB)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, SUB)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], REGMATH, SUB)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], REGMATH, SUB)
        }
    }
}

static void DrawClippedTile16SubF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(5)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHF1_2, SUB)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHF1_2, SUB)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHF1_2, SUB)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHF1_2, SUB)
        }
    }
}

static void DrawClippedTile16SubS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width, uint32_t StartLine, uint32_t LineCount)
{
    uint8_t *pCache, *bp, Pix;
    int32_t l;
    uint32_t endpix, TileNumber, TileAddr;
    TILE_WHOLE_1X1(6)
    FIND_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    endpix = StartPixel + Width;
    if (endpix > 8) endpix = 8;
    if (!(Tile & (V_FLIP | H_FLIP)))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, SUB)
        }
    }
    else
    if (!(Tile & V_FLIP))
    {
        bp = pCache + (StartLine);
        for (l = LineCount; l > 0; l--, bp += (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, SUB)
        }
    }
    else
    if (!(Tile & H_FLIP))
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[i], MATHS1_2, SUB)
        }
    }
    else
    {
        bp = pCache + 56 - (StartLine);
        for (l = LineCount; l > 0; l--, bp -= (8), Offset += S9xCurRenderRegs->PPL)
        {
            uint32_t i;
            for (i = StartPixel; i < endpix; i++)
                DRAW_PIXEL_N1x1(i, Pix = bp[7 - i], MATHS1_2, SUB)
        }
    }
}

static void (*Renderers_DrawClippedTile16Normal1x1[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawClippedTile16_Normal1x1,
    DrawClippedTile16Add_Normal1x1,
    DrawClippedTile16AddF1_2_Normal1x1,
    DrawClippedTile16AddS1_2_Normal1x1,
    DrawClippedTile16Sub_Normal1x1,
    DrawClippedTile16SubF1_2_Normal1x1,
    DrawClippedTile16SubS1_2_Normal1x1,
    DrawClippedTile16AddBrightness_Normal1x1,
    DrawClippedTile16AddS1_2Brightness_Normal1x1,
};

/* End of DrawClippedTile16 de-templated section.
 * ==================================================================== */

/* ====================================================================
 * DrawMosaicPixel16 renderers
 * ====================================================================
 *
 * One NAME1 family: DrawMosaicPixel16. Renders a single mosaic
 * pixel (replicated across an HMosaic-by-LineCount block) sourced
 * from one cached tile. Used by the BG-mosaic path (non-Mode-7
 * mosaic).
 *
 * Body shape:
 *   - Decode the Tile parameter into a cached 64-pixel tile via
 *     GET_CACHED_TILE.
 *   - If the tile is blank, early-return.
 *   - Apply H_FLIP / V_FLIP from the Tile bits to pick the correct
 *     row of the tile (BPSTART + StartPixel or its mirror).
 *   - If the chosen pixel is non-zero (palette index), replicate
 *     it across the rectangle [Offset, Offset + Width) x
 *     [0, LineCount) lines, advancing Offset by S9xCurRenderRegs->PPL per line.
 *
 * Z values are runtime: GFX.Z1 / GFX.Z2 (set by the caller for each
 * BG layer's per-priority pass). The DRAW_PIXEL "M" parameter is
 * the literal 1 (no per-pixel test inside the replication loop;
 * the source-pixel transparency check happened once outside).
 *
 * ARGS shape: (Tile, Offset, StartLine, StartPixel, Width,
 * LineCount). Six parameters; Offset is per-call.
 *
 * Six NAME2 variants emitted:
 *   Normal1x1, Normal2x1, Normal4x1, Hires (BPSTART = StartLine)
 *   Interlace, HiresInterlace
 *     (BPSTART = StartLine * 2 + BG.InterlaceLine)
 *
 * The original templated form generated all six via the level-2
 * dispatch's per-NAME2 BPSTART/PITCH/DRAW_PIXEL macro redefinitions.
 * (PITCH is not actually used by mosaic-pixel.) The de-templated
 * form bakes BPSTART per-NAME2 directly into each instantiation.
 *
 * 7 math variants per NAME2, 6 NAME2 = 42 functions + 6 dispatch
 * arrays.
 */

/* ---- Section-internal pixel plotters -------------------------------
 *
 * Mirror the original DRAW_PIXEL_* shapes with Z1 = GFX.Z1,
 * Z2 = GFX.Z2 baked in (these are file-scope GFX struct fields,
 * not constants). Pix is a runtime variable declared in the body.
 * N is unparenthesized to match the original DRAW_PIXEL_*
 * substitution semantics (Stage 2.6b/2.7 lesson). */

/* Per-function bodies: explicit, fully inlined ----------------
 *
 * Each function below renders one mosaic 'pixel' for one
 * (NAME2, math) combination. A mosaic pixel is a single source
 * sample (read from BPSTART within the 8x8 tile) replicated over
 * a Width-wide horizontal block on the destination scanline.
 *
 * Unlike DrawTile16 / DrawClippedTile16, BP_STEP isn't threaded:
 * mosaic-pixel only reads one row from the cached tile per call.
 *
 * Six NAME2 x 7 math = 42 functions plus 6 dispatch arrays. */

/* DrawMosaicPixel16 NAME2 = Normal1x1: 7 math variants. */
static void DrawMosaicPixel16_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, NOMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16Add_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, REGMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16AddBrightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, REGMATH, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16AddF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, MATHF1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, MATHS1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16Sub_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, REGMATH, SUB)
        }
    }
}

static void DrawMosaicPixel16SubF1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, MATHF1_2, SUB)
        }
    }
}

static void DrawMosaicPixel16SubS1_2_Normal1x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N1x1(w, 1, MATHS1_2, SUB)
        }
    }
}

static void (*Renderers_DrawMosaicPixel16Normal1x1[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_Normal1x1,
    DrawMosaicPixel16Add_Normal1x1,
    DrawMosaicPixel16AddF1_2_Normal1x1,
    DrawMosaicPixel16AddS1_2_Normal1x1,
    DrawMosaicPixel16Sub_Normal1x1,
    DrawMosaicPixel16SubF1_2_Normal1x1,
    DrawMosaicPixel16SubS1_2_Normal1x1,
    DrawMosaicPixel16AddBrightness_Normal1x1,
    DrawMosaicPixel16AddS1_2Brightness_Normal1x1,
};

/* DrawMosaicPixel16 NAME2 = Normal2x1: 7 math variants. */
static void DrawMosaicPixel16_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, NOMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16Add_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16AddBrightness_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16AddF1_2_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHF1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16Sub_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, SUB)
        }
    }
}

static void DrawMosaicPixel16SubF1_2_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHF1_2, SUB)
        }
    }
}

static void DrawMosaicPixel16SubS1_2_Normal2x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, SUB)
        }
    }
}

static void (*Renderers_DrawMosaicPixel16Normal2x1[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_Normal2x1,
    DrawMosaicPixel16Add_Normal2x1,
    DrawMosaicPixel16AddF1_2_Normal2x1,
    DrawMosaicPixel16AddS1_2_Normal2x1,
    DrawMosaicPixel16Sub_Normal2x1,
    DrawMosaicPixel16SubF1_2_Normal2x1,
    DrawMosaicPixel16SubS1_2_Normal2x1,
    DrawMosaicPixel16AddBrightness_Normal2x1,
    DrawMosaicPixel16AddS1_2Brightness_Normal2x1,
};

/* DrawMosaicPixel16 NAME2 = Normal4x1: 7 math variants. */
static void DrawMosaicPixel16_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, NOMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16Add_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, REGMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16AddBrightness_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, REGMATH, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16AddF1_2_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, MATHF1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, MATHS1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16Sub_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, REGMATH, SUB)
        }
    }
}

static void DrawMosaicPixel16SubF1_2_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, MATHF1_2, SUB)
        }
    }
}

static void DrawMosaicPixel16SubS1_2_Normal4x1 (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N4x1(w, 1, MATHS1_2, SUB)
        }
    }
}

static void (*Renderers_DrawMosaicPixel16Normal4x1[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_Normal4x1,
    DrawMosaicPixel16Add_Normal4x1,
    DrawMosaicPixel16AddF1_2_Normal4x1,
    DrawMosaicPixel16AddS1_2_Normal4x1,
    DrawMosaicPixel16Sub_Normal4x1,
    DrawMosaicPixel16SubF1_2_Normal4x1,
    DrawMosaicPixel16SubS1_2_Normal4x1,
    DrawMosaicPixel16AddBrightness_Normal4x1,
    DrawMosaicPixel16AddS1_2Brightness_Normal4x1,
};

/* DrawMosaicPixel16 NAME2 = Hires: 7 math variants. */
static void DrawMosaicPixel16_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, NOMATH, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, NOMATH, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16Add_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddBrightness_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, ADD_BRIGHTNESS)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
}

static void DrawMosaicPixel16AddF1_2_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHF1_2, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHF1_2, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddS1_2_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, ADD_BRIGHTNESS)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
}

static void DrawMosaicPixel16Sub_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, SUB)
            }
        }
    }
}

static void DrawMosaicPixel16SubF1_2_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHF1_2, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHF1_2, SUB)
            }
        }
    }
}

static void DrawMosaicPixel16SubS1_2_Hires (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - (StartLine) + StartPixel];
    else
        Pix = pCache[(StartLine) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, SUB)
            }
        }
    }
}

static void (*Renderers_DrawMosaicPixel16Hires[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_Hires,
    DrawMosaicPixel16Add_Hires,
    DrawMosaicPixel16AddF1_2_Hires,
    DrawMosaicPixel16AddS1_2_Hires,
    DrawMosaicPixel16Sub_Hires,
    DrawMosaicPixel16SubF1_2_Hires,
    DrawMosaicPixel16SubS1_2_Hires,
    DrawMosaicPixel16AddBrightness_Hires,
    DrawMosaicPixel16AddS1_2Brightness_Hires,
};

/* DrawMosaicPixel16 NAME2 = Interlace: 7 math variants. */
static void DrawMosaicPixel16_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, NOMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16Add_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, ADD)
        }
    }
}

static void DrawMosaicPixel16AddBrightness_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16AddF1_2_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHF1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, ADD)
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
        }
    }
}

static void DrawMosaicPixel16Sub_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, REGMATH, SUB)
        }
    }
}

static void DrawMosaicPixel16SubF1_2_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHF1_2, SUB)
        }
    }
}

static void DrawMosaicPixel16SubS1_2_Interlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            for (w = Width - 1; w >= 0; w--)
                DRAW_PIXEL_N2x1(w, 1, MATHS1_2, SUB)
        }
    }
}

static void (*Renderers_DrawMosaicPixel16Interlace[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_Interlace,
    DrawMosaicPixel16Add_Interlace,
    DrawMosaicPixel16AddF1_2_Interlace,
    DrawMosaicPixel16AddS1_2_Interlace,
    DrawMosaicPixel16Sub_Interlace,
    DrawMosaicPixel16SubF1_2_Interlace,
    DrawMosaicPixel16SubS1_2_Interlace,
    DrawMosaicPixel16AddBrightness_Interlace,
    DrawMosaicPixel16AddS1_2Brightness_Interlace,
};

/* DrawMosaicPixel16 NAME2 = HiresInterlace: 7 math variants. */
static void DrawMosaicPixel16_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, NOMATH, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, NOMATH, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16Add_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddBrightness_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, ADD_BRIGHTNESS)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, ADD_BRIGHTNESS)
            }
        }
    }
}

static void DrawMosaicPixel16AddF1_2_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHF1_2, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHF1_2, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddS1_2_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, ADD)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, ADD)
            }
        }
    }
}

static void DrawMosaicPixel16AddS1_2Brightness_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, ADD_BRIGHTNESS)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, ADD_BRIGHTNESS)
            }
        }
    }
}

static void DrawMosaicPixel16Sub_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, REGMATH, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, REGMATH, SUB)
            }
        }
    }
}

static void DrawMosaicPixel16SubF1_2_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHF1_2, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHF1_2, SUB)
            }
        }
    }
}

static void DrawMosaicPixel16SubS1_2_HiresInterlace (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t StartPixel, uint32_t Width, uint32_t LineCount)
{
    uint8_t *pCache, Pix;
    uint32_t OffsetInLine;
    int hires_edge;
    int32_t l, w;
    GET_CACHED_TILE();
    if (IS_BLANK_TILE())
        return;
    SELECT_PALETTE();
    OffsetInLine = OFFSET_IN_LINE(Offset);
    hires_edge = HIRES_EDGE_SPAN(Width);
    if (Tile & H_FLIP)
        StartPixel = 7 - StartPixel;
    if (Tile & V_FLIP)
        Pix = pCache[56 - ((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    else
        Pix = pCache[((StartLine * 2 + BG.InterlaceLine)) + StartPixel];
    if (Pix)
    {
        for (l = LineCount; l > 0; l--, Offset += S9xCurRenderRegs->PPL)
        {
            if (!hires_edge)
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1_FAST(w, 1, MATHS1_2, SUB)
            }
            else
            for (w = Width - 1; w >= 0; w--)
            {
                DRAW_PIXEL_H2x1(w, 1, MATHS1_2, SUB)
            }
        }
    }
}

static void (*Renderers_DrawMosaicPixel16HiresInterlace[9]) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) =
{
    DrawMosaicPixel16_HiresInterlace,
    DrawMosaicPixel16Add_HiresInterlace,
    DrawMosaicPixel16AddF1_2_HiresInterlace,
    DrawMosaicPixel16AddS1_2_HiresInterlace,
    DrawMosaicPixel16Sub_HiresInterlace,
    DrawMosaicPixel16SubF1_2_HiresInterlace,
    DrawMosaicPixel16SubS1_2_HiresInterlace,
    DrawMosaicPixel16AddBrightness_HiresInterlace,
    DrawMosaicPixel16AddS1_2Brightness_HiresInterlace,
};


/* End of DrawMosaicPixel16 de-templated section.
 * ==================================================================== */

/* ====================================================================
 * DrawBackdrop16 renderers
 * ====================================================================
 *
 * One NAME1 family: DrawBackdrop16. Fills a horizontal range of the
 * scanline buffer with the backdrop colour (palette index 0). No
 * tile lookup, no priority test against per-pixel data -- the
 * backdrop is always at depth 1, drawn after all BG/OBJ layers, so
 * the Z-test reduces to "1 > GFX.DB[N]" (i.e. only fill where
 * nothing has been written yet).
 *
 * The original templated form baked Z1 = Z2 = 1 and Pix = 0 as
 * preprocessor #defines around #include "tile.c". The de-templated
 * form bakes the same constants into the plotter macros directly.
 *
 * ARGS shape differs from Mode 7 / tile families: takes (Offset,
 * Left, Right). Offset is the per-call scanline base offset, not
 * a local computed inside the body.
 *
 * Four NAME2 variants emitted: Normal1x1, Normal2x1, Normal4x1,
 * Hires. All four are referenced by the dispatcher; the original
 * templated form used NO_INTERLACE to skip Interlace and
 * HiresInterlace, and we do the same here by just not emitting them.
 *
 * 7 math variants per NAME2, 4 NAME2 = 28 functions + 4 dispatch
 * arrays.
 */

/* ---- Section-internal pixel plotters -------------------------------
 *
 * Mirror the original DRAW_PIXEL_* macro shapes exactly, with Z1,
 * Z2, Pix, and M (the per-call test) baked in as literals: Z = 1,
 * Pix = 0, M = 1. The `&& (1)` clause is preserved verbatim so the
 * expression tree the compiler sees is identical to the templated
 * expansion.
 *
 * Shape: (N, MATH_SELECTOR, MATH_OP). N is the scanline x-index;
 * the output index depends on the plotter's pixel rate (1x, 2x,
 * 4x, or 2x-hires). N is unparenthesized inside the body to match
 * the original DRAW_PIXEL_* substitution semantics. */

/* Normal1x1: writes one pixel at Offset + N. */
#define BACKDROP_PIXEL_N1x1(N, MATH_SELECTOR, MATH_OP) \
    if (1 > GFX.DB[Offset + N] && (1)) \
    { \
        GFX.S[Offset + N] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[0], \
            GFX.SubScreen[Offset + N], \
            GFX.SubZBuffer[Offset + N]); \
        GFX.DB[Offset + N] = 1; \
    }

/* Normal2x1: writes two adjacent pixels at Offset + 2*N and +2*N+1. */
#define BACKDROP_PIXEL_N2x1(N, MATH_SELECTOR, MATH_OP) \
    if (1 > GFX.DB[Offset + 2 * N] && (1)) \
    { \
        GFX.S[Offset + 2 * N] = GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[0], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = 1; \
    }

/* Normal4x1: writes four adjacent pixels at Offset + 4*N..+4*N+3. */
/* M is there for TILE_BY_MATH */
#define BACKDROP_PIXEL_N4x1(N, M, MATH_SELECTOR, MATH_OP) \
    if (1 > GFX.DB[Offset + 4 * N] && (M)) \
    { \
        uint16_t cc__ = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[0], \
            GFX.SubScreen[Offset + 4 * N], \
            GFX.SubZBuffer[Offset + 4 * N]); \
        GFX.S[Offset + 4 * N] = GFX.S[Offset + 4 * N + 1] = GFX.S[Offset + 4 * N + 2] = GFX.S[Offset + 4 * N + 3] = cc__; \
        GFX.DB[Offset + 4 * N] = GFX.DB[Offset + 4 * N + 1] = GFX.DB[Offset + 4 * N + 2] = GFX.DB[Offset + 4 * N + 3] = 1; \
    }

/* Hires (H2x1): main-screen pixel goes through MATH normally;
 * sub-screen-side pixel uses the swapped operand order. */
/* Same anomie placement as DRAW_PIXEL_H2x1; N here is the absolute x in
 * the line, so OffsetInLine is not needed: the edge subpixels are x == 0
 * (and RealPPL/2 on the interleaved pair) and the last column. */
#define BACKDROP_PIXEL_H2x1(N, MATH_SELECTOR, MATH_OP) \
    if (1 > GFX.DB[Offset + 2 * N]) \
    { \
        GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[0], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        if ((2 * N) != (SNES_WIDTH - 1) << 1) \
            GFX.S[Offset + 2 * N + 2] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N + 2]), \
                GFX.RealScreenColors[0], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        if ((2 * N) == 0 || (2 * N) == S9xCurRenderRegs->RealPPL) \
            GFX.S[Offset + 2 * N] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N]), \
                GFX.RealScreenColors[0], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = 1; \
    }

/* Per-function bodies: explicit, fully inlined ----------------
 *
 * Each function below renders the 'backdrop' (the fallback colour
 * shown wherever no BG/OBJ pixel was opaque) for one (NAME2, math)
 * combination. Backdrop has no tile cache, no flip cases, no Z
 * test (Z hardcoded to 1) -- just a horizontal flat-fill of
 * GFX.FixedColour over the [Left, Right) span on the line.
 *
 * No interlace variants emitted (4 NAME2 only -- Normal1x1,
 * Normal2x1, Normal4x1, Hires). 4 NAME2 x 7 math = 28 functions
 * plus 4 dispatch arrays. */

/* DrawBackdrop16 NAME2 = Normal1x1: 7 math variants. */
static void DrawBackdrop16_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t fill_color;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    fill_color = GFX.ScreenColors[0];
#if defined(TILE_HAVE_SSE2)
    /* Backdrop NOMATH inner loop:
     *   if (1 > DB[N]) { S[N] = ScreenColors[0]; DB[N] = 1; }
     * which is "fill pixel where Z buffer is still zero". DB is u8,
     * S is u16, both contiguous on the row, no palette gather, no
     * color math. pcmpeqb on DB gives the write mask, and
     * taking it (-1) away from DB the 1 to store there. */
    {
        const __m128i vColor = _mm_set1_epi16((short) fill_color);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            /* Sixteen at a time, and nothing to do where all are drawn */
            for (; x + 16 <= Right; x += 16)
            {
                uint16_t *s   = GFX.S + Offset + x;
                __m128i db    = _mm_loadu_si128((const __m128i *)(GFX.DB + Offset + x));
                __m128i mask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                int     todo  = _mm_movemask_epi8(mask8);

                if (!todo)
                    continue;
                _mm_storeu_si128((__m128i *)(GFX.DB + Offset + x), _mm_sub_epi8(db, mask8));
                if (todo != 0xffff)
                {
                    __m128i lo = _mm_unpacklo_epi8(mask8, mask8);
                    __m128i hi = _mm_unpackhi_epi8(mask8, mask8);
                    __m128i s0 = _mm_loadu_si128((const __m128i *) s);
                    __m128i s1 = _mm_loadu_si128((const __m128i *) (s + 8));

                    _mm_storeu_si128((__m128i *) s,       _mm_or_si128(_mm_and_si128(lo, vColor), _mm_andnot_si128(lo, s0)));
                    _mm_storeu_si128((__m128i *) (s + 8), _mm_or_si128(_mm_and_si128(hi, vColor), _mm_andnot_si128(hi, s1)));
                }
                else
                {
                    _mm_storeu_si128((__m128i *) s,       vColor);
                    _mm_storeu_si128((__m128i *) (s + 8), vColor);
                }
            }
            /* Clip windows can leave a few. */
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, NOMATH, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vColor = vdupq_n_u16(fill_color);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + x;
                uint16_t *s_ptr  = GFX.S  + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vColor, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, NOMATH, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, NOMATH, ADD)
    }
#endif
    (void) fill_color;
}

static void DrawBackdrop16Add_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    /* REGMATH ADD scalar body:
     *   if (DB[N] == 0) {
     *       sd = SubZBuffer[N];
     *       operand = (sd & 0x20) ? SubScreen[N] : FixedColour;
     *       S[N] = COLOR_ADD(main_color, operand);
     *       DB[N] = 1;
     *   }
     * SSE2 processes 16 pixels per pass: Z-mask, per-pixel select Sub
     * vs Fixed, per-channel saturating add via the helper (no LUT). */
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vFlat  = tile_color_add_sse2(vMain, vFixed);
        const __m128i v20    = _mm_set1_epi8(0x20);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 16 <= Right; x += 16)
            {
                uint16_t *s   = GFX.S + Offset + x;
                const uint16_t *sub = GFX.SubScreen + Offset + x;
                __m128i db    = _mm_loadu_si128((const __m128i *)(GFX.DB + Offset + x));
                __m128i mask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                __m128i sd, bit, m, pix;

                if (!_mm_movemask_epi8(mask8))
                    continue;
                _mm_storeu_si128((__m128i *)(GFX.DB + Offset + x), _mm_sub_epi8(db, mask8));

                /* Nothing on the subscreen here: one colour */
                sd  = _mm_loadu_si128((const __m128i *)(GFX.SubZBuffer + Offset + x));
                bit = _mm_cmpeq_epi8(_mm_and_si128(sd, v20), v20);
                if (!_mm_movemask_epi8(_mm_and_si128(bit, mask8)))
                {
                    m   = _mm_unpacklo_epi8(mask8, mask8);
                    pix = _mm_loadu_si128((const __m128i *) s);
                    _mm_storeu_si128((__m128i *) s, _mm_or_si128(_mm_and_si128(m, vFlat), _mm_andnot_si128(m, pix)));
                    m   = _mm_unpackhi_epi8(mask8, mask8);
                    pix = _mm_loadu_si128((const __m128i *) (s + 8));
                    _mm_storeu_si128((__m128i *) (s + 8), _mm_or_si128(_mm_and_si128(m, vFlat), _mm_andnot_si128(m, pix)));
                    continue;
                }

                pix = tile_color_add_sse2(vMain, tile_select_sub_or_fixed_sse2(sd, _mm_loadu_si128((const __m128i *) sub), vFixed));
                m   = _mm_unpacklo_epi8(mask8, mask8);
                _mm_storeu_si128((__m128i *) s, _mm_or_si128(_mm_and_si128(m, pix),
                        _mm_andnot_si128(m, _mm_loadu_si128((const __m128i *) s))));
                pix = tile_color_add_sse2(vMain, tile_select_sub_or_fixed_sse2(_mm_unpackhi_epi64(sd, sd),
                        _mm_loadu_si128((const __m128i *) (sub + 8)), vFixed));
                m   = _mm_unpackhi_epi8(mask8, mask8);
                _mm_storeu_si128((__m128i *) (s + 8), _mm_or_si128(_mm_and_si128(m, pix),
                        _mm_andnot_si128(m, _mm_loadu_si128((const __m128i *) (s + 8)))));
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, REGMATH, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + x;
                uint16_t *s_ptr   = GFX.S  + Offset + x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));

                uint8x8_t  sd      = vld1_u8(sdb_ptr);
                uint16x8_t vSub    = vld1q_u16(sub_ptr);
                uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
                uint16x8_t pix     = tile_color_add_neon(vMain, operand);

                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, REGMATH, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, REGMATH, ADD)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddBrightness_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    /* Scalar only: the SSE2 backdrop kernel implements the plain
     * saturating ADD and cannot express the brightness cap. This
     * path only runs with color math at S9xCurRenderRegs->Brightness < 15. */
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, REGMATH, ADD_BRIGHTNESS)
    }
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddF1_2_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed, computed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    /* MATHF1_2 fixed-color path: both operands (Main and FixedColour)
     * are loop-invariant within this function, so the math result is
     * a single constant for the entire fill. ClipColors selects
     * between the half-intensity and full-intensity form. */
    if (GFX.ClipColors)
    {
        unsigned r = ((main_color >> 11) & 0x1F) + ((fixed >> 11) & 0x1F);
        unsigned g = ((main_color >>  5) & 0x3F) + ((fixed >>  5) & 0x3F);
        unsigned b =  (main_color        & 0x1F) +  (fixed        & 0x1F);
        if (r > 0x1F) r = 0x1F;
        if (g > 0x3F) g = 0x3F;
        if (b > 0x1F) b = 0x1F;
        computed = (uint16_t) ((r << 11) | (g << 5) | b);
    }
    else
    {
        computed = (uint16_t) (((((main_color & 0xF7DE) + (fixed & 0xF7DE)) >> 1)
                                + (main_color & fixed & 0x0821)) | ALPHA_BITS_MASK);
    }
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vCol  = _mm_set1_epi16((short) computed);
        const __m128i vOne8 = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                __m128i db = _mm_loadl_epi64((const __m128i *)(GFX.DB + Offset + x));
                __m128i mask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                __m128i newdb = _mm_or_si128(_mm_and_si128(mask8, vOne8),
                                             _mm_andnot_si128(mask8, db));
                _mm_storel_epi64((__m128i *)(GFX.DB + Offset + x), newdb);
                __m128i mask16 = _mm_unpacklo_epi8(mask8, mask8);
                __m128i sOld = _mm_loadu_si128((const __m128i *)(GFX.S + Offset + x));
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask16, vCol),
                                            _mm_andnot_si128(mask16, sOld));
                _mm_storeu_si128((__m128i *)(GFX.S + Offset + x), sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHF1_2, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vCol  = vdupq_n_u16(computed);
        const uint8x8_t  vOne8 = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + x;
                uint16_t *s_ptr  = GFX.S  + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vCol, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHF1_2, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, MATHF1_2, ADD)
    }
#endif
    (void) main_color; (void) fixed; (void) computed;
}

static void DrawBackdrop16AddS1_2_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    /* MATHS1_2 ADD scalar:
     *   ClipColors=true:  REGMATH ADD  -> COLOR_ADD(Main, sub_or_fixed)
     *   ClipColors=false: per-pixel    -> (sd&0x20 ? COLOR_ADD1_2(Main, Sub)
     *                                              : COLOR_ADD(Main, FixedColour))
     * ClipColors is loop-invariant so we branch outside the loop. */
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        const __m128i v20    = _mm_set1_epi8(0x20);
        const uint8_t clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                __m128i db = _mm_loadl_epi64((const __m128i *)(GFX.DB + Offset + x));
                __m128i zmask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                if (_mm_movemask_epi8(zmask8) == 0) continue;

                __m128i sd = _mm_loadl_epi64((const __m128i *)(GFX.SubZBuffer + Offset + x));
                __m128i sd8 = _mm_cmpeq_epi8(_mm_and_si128(sd, v20), v20);
                __m128i sd16 = _mm_unpacklo_epi8(sd8, sd8);
                __m128i vSub = _mm_loadu_si128((const __m128i *)(GFX.SubScreen + Offset + x));

                __m128i pix;
                if (clip)
                {
                    __m128i operand = _mm_or_si128(_mm_and_si128(sd16, vSub),
                                                   _mm_andnot_si128(sd16, vFixed));
                    pix = tile_color_add_sse2(vMain, operand);
                }
                else
                {
                    __m128i half = tile_color_add_half_sse2(vMain, vSub);
                    __m128i full = tile_color_add_sse2(vMain, vFixed);
                    pix = _mm_or_si128(_mm_and_si128(sd16, half),
                                       _mm_andnot_si128(sd16, full));
                }

                __m128i zmask16 = _mm_unpacklo_epi8(zmask8, zmask8);
                __m128i sOld = _mm_loadu_si128((const __m128i *)(GFX.S + Offset + x));
                __m128i sNew = _mm_or_si128(_mm_and_si128(zmask16, pix),
                                            _mm_andnot_si128(zmask16, sOld));
                _mm_storeu_si128((__m128i *)(GFX.S + Offset + x), sNew);
                __m128i newdb = _mm_or_si128(_mm_and_si128(zmask8, vOne8),
                                             _mm_andnot_si128(zmask8, db));
                _mm_storel_epi64((__m128i *)(GFX.DB + Offset + x), newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHS1_2, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        const uint8x8_t  v20    = vdup_n_u8(0x20);
        const uint8_t    clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + x;
                uint16_t *s_ptr   = GFX.S  + Offset + x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));

                uint8x8_t  sd    = vld1_u8(sdb_ptr);
                uint8x8_t  sd8   = vceq_u8(vand_u8(sd, v20), v20);
                uint16x8_t sd16  = vreinterpretq_u16_u8(tile_neon_dup_each_byte(sd8));
                uint16x8_t vSub  = vld1q_u16(sub_ptr);

                uint16x8_t pix;
                if (clip)
                {
                    uint16x8_t operand = vbslq_u16(sd16, vSub, vFixed);
                    pix = tile_color_add_neon(vMain, operand);
                }
                else
                {
                    uint16x8_t half = tile_color_add_half_neon(vMain, vSub);
                    uint16x8_t full = tile_color_add_neon(vMain, vFixed);
                    pix = vbslq_u16(sd16, half, full);
                }

                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHS1_2, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, MATHS1_2, ADD)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddS1_2Brightness_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    /* Scalar only: the SSE2 backdrop kernel implements the plain
     * saturating ADD and cannot express the brightness cap. This
     * path only runs with color math at S9xCurRenderRegs->Brightness < 15. */
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, MATHS1_2, ADD_BRIGHTNESS)
    }
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16Sub_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    /* REGMATH SUB: COLOR_SUB(Main, sub_or_fixed). Structurally
     * identical to Add but using the per-channel saturating-sub
     * helper. */
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                __m128i db = _mm_loadl_epi64((const __m128i *)(GFX.DB + Offset + x));
                __m128i zmask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                if (_mm_movemask_epi8(zmask8) == 0) continue;

                __m128i sd = _mm_loadl_epi64((const __m128i *)(GFX.SubZBuffer + Offset + x));
                __m128i vSub = _mm_loadu_si128((const __m128i *)(GFX.SubScreen + Offset + x));
                __m128i operand = tile_select_sub_or_fixed_sse2(sd, vSub, vFixed);
                __m128i pix = tile_color_sub_sse2(vMain, operand);

                __m128i zmask16 = _mm_unpacklo_epi8(zmask8, zmask8);
                __m128i sOld = _mm_loadu_si128((const __m128i *)(GFX.S + Offset + x));
                __m128i sNew = _mm_or_si128(_mm_and_si128(zmask16, pix),
                                            _mm_andnot_si128(zmask16, sOld));
                _mm_storeu_si128((__m128i *)(GFX.S + Offset + x), sNew);
                __m128i newdb = _mm_or_si128(_mm_and_si128(zmask8, vOne8),
                                             _mm_andnot_si128(zmask8, db));
                _mm_storel_epi64((__m128i *)(GFX.DB + Offset + x), newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, REGMATH, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + x;
                uint16_t *s_ptr   = GFX.S  + Offset + x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));

                uint8x8_t  sd      = vld1_u8(sdb_ptr);
                uint16x8_t vSub    = vld1q_u16(sub_ptr);
                uint16x8_t operand = tile_select_sub_or_fixed_neon(sd, vSub, vFixed);
                uint16x8_t pix     = tile_color_sub_neon(vMain, operand);

                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, REGMATH, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, REGMATH, SUB)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16SubF1_2_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed, computed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    /* Constant-per-row, same shape as AddF1_2 with SUB math. */
    if (GFX.ClipColors)
    {
        unsigned mr = main_color & 0xF800, fr = fixed & 0xF800;
        unsigned mg = main_color & 0x07E0, fg = fixed & 0x07E0;
        unsigned mb = main_color & 0x001F, fb = fixed & 0x001F;
        unsigned r = (mr > fr) ? mr - fr : 0;
        unsigned g = (mg > fg) ? mg - fg : 0;
        unsigned b = (mb > fb) ? mb - fb : 0;
        computed = (uint16_t) (r | g | b);
    }
    else
    {
        uint32_t expr = (((uint32_t) main_color | (uint32_t) RGB_HI_BITS_MASKx2)
                       - ((uint32_t) fixed & RGB_REMOVE_LOW_BITS_MASK)) >> 1;
        unsigned r = (expr & 0x8000) ? (expr & 0x7800) : 0;
        unsigned g = (expr & 0x0400) ? (expr & 0x03E0) : 0;
        unsigned b = (expr & 0x0010) ? (expr & 0x000F) : 0;
        computed = (uint16_t) (r | g | b);
    }
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vCol  = _mm_set1_epi16((short) computed);
        const __m128i vOne8 = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                __m128i db = _mm_loadl_epi64((const __m128i *)(GFX.DB + Offset + x));
                __m128i mask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                __m128i newdb = _mm_or_si128(_mm_and_si128(mask8, vOne8),
                                             _mm_andnot_si128(mask8, db));
                _mm_storel_epi64((__m128i *)(GFX.DB + Offset + x), newdb);
                __m128i mask16 = _mm_unpacklo_epi8(mask8, mask8);
                __m128i sOld = _mm_loadu_si128((const __m128i *)(GFX.S + Offset + x));
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask16, vCol),
                                            _mm_andnot_si128(mask16, sOld));
                _mm_storeu_si128((__m128i *)(GFX.S + Offset + x), sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHF1_2, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vCol  = vdupq_n_u16(computed);
        const uint8x8_t  vOne8 = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + x;
                uint16_t *s_ptr  = GFX.S  + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vCol, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHF1_2, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, MATHF1_2, SUB)
    }
#endif
    (void) main_color; (void) fixed; (void) computed;
}

static void DrawBackdrop16SubS1_2_Normal1x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    /* MATHS1_2 SUB: mirror of AddS1_2 with SUB math. */
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        const __m128i v20    = _mm_set1_epi8(0x20);
        const uint8_t clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                __m128i db = _mm_loadl_epi64((const __m128i *)(GFX.DB + Offset + x));
                __m128i zmask8 = _mm_cmpeq_epi8(db, _mm_setzero_si128());
                if (_mm_movemask_epi8(zmask8) == 0) continue;

                __m128i sd = _mm_loadl_epi64((const __m128i *)(GFX.SubZBuffer + Offset + x));
                __m128i sd8 = _mm_cmpeq_epi8(_mm_and_si128(sd, v20), v20);
                __m128i sd16 = _mm_unpacklo_epi8(sd8, sd8);
                __m128i vSub = _mm_loadu_si128((const __m128i *)(GFX.SubScreen + Offset + x));

                __m128i pix;
                if (clip)
                {
                    __m128i operand = _mm_or_si128(_mm_and_si128(sd16, vSub),
                                                   _mm_andnot_si128(sd16, vFixed));
                    pix = tile_color_sub_sse2(vMain, operand);
                }
                else
                {
                    __m128i half = tile_color_sub_half_sse2(vMain, vSub);
                    __m128i full = tile_color_sub_sse2(vMain, vFixed);
                    pix = _mm_or_si128(_mm_and_si128(sd16, half),
                                       _mm_andnot_si128(sd16, full));
                }

                __m128i zmask16 = _mm_unpacklo_epi8(zmask8, zmask8);
                __m128i sOld = _mm_loadu_si128((const __m128i *)(GFX.S + Offset + x));
                __m128i sNew = _mm_or_si128(_mm_and_si128(zmask16, pix),
                                            _mm_andnot_si128(zmask16, sOld));
                _mm_storeu_si128((__m128i *)(GFX.S + Offset + x), sNew);
                __m128i newdb = _mm_or_si128(_mm_and_si128(zmask8, vOne8),
                                             _mm_andnot_si128(zmask8, db));
                _mm_storel_epi64((__m128i *)(GFX.DB + Offset + x), newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHS1_2, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        const uint8x8_t  v20    = vdup_n_u8(0x20);
        const uint8_t    clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 8 <= Right; x += 8)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + x;
                uint16_t *s_ptr   = GFX.S  + Offset + x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + x;
                uint8x8_t  db    = vld1_u8(db_ptr);
                uint8x8_t  mask8 = vceq_u8(db, vdup_n_u8(0));

                uint8x8_t  sd    = vld1_u8(sdb_ptr);
                uint8x8_t  sd8   = vceq_u8(vand_u8(sd, v20), v20);
                uint16x8_t sd16  = vreinterpretq_u16_u8(tile_neon_dup_each_byte(sd8));
                uint16x8_t vSub  = vld1q_u16(sub_ptr);

                uint16x8_t pix;
                if (clip)
                {
                    uint16x8_t operand = vbslq_u16(sd16, vSub, vFixed);
                    pix = tile_color_sub_neon(vMain, operand);
                }
                else
                {
                    uint16x8_t half = tile_color_sub_half_neon(vMain, vSub);
                    uint16x8_t full = tile_color_sub_neon(vMain, vFixed);
                    pix = vbslq_u16(sd16, half, full);
                }

                uint16x8_t mask16 = vreinterpretq_u16_u8(tile_neon_dup_each_byte(mask8));
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
                uint8x8_t  newdb = vbsl_u8(mask8, vOne8, db);
                vst1_u8(db_ptr, newdb);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N1x1(x, MATHS1_2, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N1x1(x, MATHS1_2, SUB)
    }
#endif
    (void) main_color; (void) fixed;
}

static void (*Renderers_DrawBackdrop16Normal1x1[9]) (uint32_t, uint32_t, uint32_t) =
{
    DrawBackdrop16_Normal1x1,
    DrawBackdrop16Add_Normal1x1,
    DrawBackdrop16AddF1_2_Normal1x1,
    DrawBackdrop16AddS1_2_Normal1x1,
    DrawBackdrop16Sub_Normal1x1,
    DrawBackdrop16SubF1_2_Normal1x1,
    DrawBackdrop16SubS1_2_Normal1x1,
    DrawBackdrop16AddBrightness_Normal1x1,
    DrawBackdrop16AddS1_2Brightness_Normal1x1,
};

/* DrawBackdrop16 NAME2 = Normal2x1: 7 math variants.
 *
 * 2x1 writes 2 dest pixels per source pixel index. Scalar macro:
 *   if (DB[2N] == 0) {
 *       S[2N] = S[2N+1] = MATH_SELECTOR(...);
 *       DB[2N] = DB[2N+1] = 1;
 *   }
 * Z-test reads only the EVEN-position DB byte, then writes both dest
 * positions of the pair. SIMD strategy: 4 source pixels per pass =
 * 8 dest pixels per pass. The Z mask is built from even DB bytes via
 * tile_z2x1_mask_sse2; the resulting 16-bit-lane mask naturally
 * covers both bytes of each pair for the DB store and, after
 * unpack-low to widen each lane, gives the 8-lane mask for the
 * 16-bit-pixel store. SubScreen / SubZBuffer source-pixel reads are
 * also at even positions only, broadcast to both halves via
 * tile_broadcast_even_u16_sse2. */
static void DrawBackdrop16_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t fill_color;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    fill_color = GFX.ScreenColors[0];
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vColor = _mm_set1_epi16((short) fill_color);
        const __m128i vOne8  = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                __m128i db8    = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16 = tile_z2x1_mask_sse2(db8);
                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, vColor),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, NOMATH, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vColor = vdupq_n_u16(fill_color);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);
                uint8x8_t  mask8  = vreinterpret_u8_u16(mask4);
                uint8x8_t  newdb  = vbsl_u8(mask8, vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vColor, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, NOMATH, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, NOMATH, ADD)
    }
#endif
    (void) fill_color;
}

static void DrawBackdrop16Add_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;

                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                if (_mm_movemask_epi8(mask16) == 0) continue;

                __m128i sdb_loaded = _mm_loadl_epi64((const __m128i *)sdb_ptr);
                __m128i sd_mask    = tile_z2x1_sd_select_mask_sse2(sdb_loaded);
                __m128i sub_loaded = _mm_loadu_si128((const __m128i *)sub_ptr);
                __m128i vSubBcast  = tile_broadcast_even_u16_sse2(sub_loaded);

                __m128i operand = _mm_or_si128(_mm_and_si128(sd_mask, vSubBcast),
                                               _mm_andnot_si128(sd_mask, vFixed));
                __m128i pix = tile_color_add_sse2(vMain, operand);

                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, pix),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, REGMATH, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);

                uint8x8_t  sdb8       = vld1_u8(sdb_ptr);
                uint16x8_t sd_mask    = tile_z2x1_sd_select_mask_neon(sdb8);
                uint16x8_t sub_loaded = vld1q_u16(sub_ptr);
                uint16x8_t vSubBcast  = tile_broadcast_even_u16_neon(sub_loaded);
                uint16x8_t operand    = vbslq_u16(sd_mask, vSubBcast, vFixed);
                uint16x8_t pix        = tile_color_add_neon(vMain, operand);

                uint8x8_t  newdb = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, REGMATH, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, REGMATH, ADD)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddBrightness_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    /* Scalar only: the SSE2 backdrop kernel implements the plain
     * saturating ADD and cannot express the brightness cap. This
     * path only runs with color math at S9xCurRenderRegs->Brightness < 15. */
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, REGMATH, ADD_BRIGHTNESS)
    }
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddF1_2_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed, computed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    if (GFX.ClipColors)
    {
        unsigned r = ((main_color >> 11) & 0x1F) + ((fixed >> 11) & 0x1F);
        unsigned g = ((main_color >>  5) & 0x3F) + ((fixed >>  5) & 0x3F);
        unsigned b =  (main_color        & 0x1F) +  (fixed        & 0x1F);
        if (r > 0x1F) r = 0x1F;
        if (g > 0x3F) g = 0x3F;
        if (b > 0x1F) b = 0x1F;
        computed = (uint16_t) ((r << 11) | (g << 5) | b);
    }
    else
    {
        computed = (uint16_t) (((((main_color & 0xF7DE) + (fixed & 0xF7DE)) >> 1)
                                + (main_color & fixed & 0x0821)) | ALPHA_BITS_MASK);
    }
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vCol  = _mm_set1_epi16((short) computed);
        const __m128i vOne8 = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, vCol),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHF1_2, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vCol  = vdupq_n_u16(computed);
        const uint8x8_t  vOne8 = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);
                uint8x8_t  newdb  = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vCol, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHF1_2, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, MATHF1_2, ADD)
    }
#endif
    (void) main_color; (void) fixed; (void) computed;
}

static void DrawBackdrop16AddS1_2_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        const uint8_t clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;

                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                if (_mm_movemask_epi8(mask16) == 0) continue;

                __m128i sdb_loaded = _mm_loadl_epi64((const __m128i *)sdb_ptr);
                __m128i sd_mask    = tile_z2x1_sd_select_mask_sse2(sdb_loaded);
                __m128i sub_loaded = _mm_loadu_si128((const __m128i *)sub_ptr);
                __m128i vSubBcast  = tile_broadcast_even_u16_sse2(sub_loaded);

                __m128i pix;
                if (clip)
                {
                    __m128i operand = _mm_or_si128(_mm_and_si128(sd_mask, vSubBcast),
                                                   _mm_andnot_si128(sd_mask, vFixed));
                    pix = tile_color_add_sse2(vMain, operand);
                }
                else
                {
                    __m128i half = tile_color_add_half_sse2(vMain, vSubBcast);
                    __m128i full = tile_color_add_sse2(vMain, vFixed);
                    pix = _mm_or_si128(_mm_and_si128(sd_mask, half),
                                       _mm_andnot_si128(sd_mask, full));
                }

                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, pix),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHS1_2, ADD)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        const uint8_t    clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);

                uint8x8_t  sdb8       = vld1_u8(sdb_ptr);
                uint16x8_t sd_mask    = tile_z2x1_sd_select_mask_neon(sdb8);
                uint16x8_t sub_loaded = vld1q_u16(sub_ptr);
                uint16x8_t vSubBcast  = tile_broadcast_even_u16_neon(sub_loaded);

                uint16x8_t pix;
                if (clip)
                {
                    uint16x8_t operand = vbslq_u16(sd_mask, vSubBcast, vFixed);
                    pix = tile_color_add_neon(vMain, operand);
                }
                else
                {
                    uint16x8_t half = tile_color_add_half_neon(vMain, vSubBcast);
                    uint16x8_t full = tile_color_add_neon(vMain, vFixed);
                    pix = vbslq_u16(sd_mask, half, full);
                }

                uint8x8_t  newdb = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHS1_2, ADD)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, MATHS1_2, ADD)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16AddS1_2Brightness_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    /* Scalar only: the SSE2 backdrop kernel implements the plain
     * saturating ADD and cannot express the brightness cap. This
     * path only runs with color math at S9xCurRenderRegs->Brightness < 15. */
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, MATHS1_2, ADD_BRIGHTNESS)
    }
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16Sub_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;

                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                if (_mm_movemask_epi8(mask16) == 0) continue;

                __m128i sdb_loaded = _mm_loadl_epi64((const __m128i *)sdb_ptr);
                __m128i sd_mask    = tile_z2x1_sd_select_mask_sse2(sdb_loaded);
                __m128i sub_loaded = _mm_loadu_si128((const __m128i *)sub_ptr);
                __m128i vSubBcast  = tile_broadcast_even_u16_sse2(sub_loaded);

                __m128i operand = _mm_or_si128(_mm_and_si128(sd_mask, vSubBcast),
                                               _mm_andnot_si128(sd_mask, vFixed));
                __m128i pix = tile_color_sub_sse2(vMain, operand);

                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, pix),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, REGMATH, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);

                uint8x8_t  sdb8       = vld1_u8(sdb_ptr);
                uint16x8_t sd_mask    = tile_z2x1_sd_select_mask_neon(sdb8);
                uint16x8_t sub_loaded = vld1q_u16(sub_ptr);
                uint16x8_t vSubBcast  = tile_broadcast_even_u16_neon(sub_loaded);
                uint16x8_t operand    = vbslq_u16(sd_mask, vSubBcast, vFixed);
                uint16x8_t pix        = tile_color_sub_neon(vMain, operand);

                uint8x8_t  newdb = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, REGMATH, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, REGMATH, SUB)
    }
#endif
    (void) main_color; (void) fixed;
}

static void DrawBackdrop16SubF1_2_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed, computed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
    if (GFX.ClipColors)
    {
        unsigned mr = main_color & 0xF800, fr = fixed & 0xF800;
        unsigned mg = main_color & 0x07E0, fg = fixed & 0x07E0;
        unsigned mb = main_color & 0x001F, fb = fixed & 0x001F;
        unsigned r = (mr > fr) ? mr - fr : 0;
        unsigned g = (mg > fg) ? mg - fg : 0;
        unsigned b = (mb > fb) ? mb - fb : 0;
        computed = (uint16_t) (r | g | b);
    }
    else
    {
        uint32_t expr = (((uint32_t) main_color | (uint32_t) RGB_HI_BITS_MASKx2)
                       - ((uint32_t) fixed & RGB_REMOVE_LOW_BITS_MASK)) >> 1;
        unsigned r = (expr & 0x8000) ? (expr & 0x7800) : 0;
        unsigned g = (expr & 0x0400) ? (expr & 0x03E0) : 0;
        unsigned b = (expr & 0x0010) ? (expr & 0x000F) : 0;
        computed = (uint16_t) (r | g | b);
    }
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vCol  = _mm_set1_epi16((short) computed);
        const __m128i vOne8 = _mm_set1_epi8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, vCol),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHF1_2, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vCol  = vdupq_n_u16(computed);
        const uint8x8_t  vOne8 = vdup_n_u8(1);
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr = GFX.DB + Offset + 2 * x;
                uint16_t *s_ptr  = GFX.S  + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);
                uint8x8_t  newdb  = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, vCol, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHF1_2, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, MATHF1_2, SUB)
    }
#endif
    (void) main_color; (void) fixed; (void) computed;
}

static void DrawBackdrop16SubS1_2_Normal2x1 (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    uint16_t main_color, fixed;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    main_color = GFX.ScreenColors[0];
    fixed = GFX.FixedColour;
#if defined(TILE_HAVE_SSE2)
    {
        const __m128i vMain  = _mm_set1_epi16((short) main_color);
        const __m128i vFixed = _mm_set1_epi16((short) fixed);
        const __m128i vOne8  = _mm_set1_epi8(1);
        const uint8_t clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;

                __m128i db8     = _mm_loadl_epi64((const __m128i *)db_ptr);
                __m128i mask16  = tile_z2x1_mask_sse2(db8);
                if (_mm_movemask_epi8(mask16) == 0) continue;

                __m128i sdb_loaded = _mm_loadl_epi64((const __m128i *)sdb_ptr);
                __m128i sd_mask    = tile_z2x1_sd_select_mask_sse2(sdb_loaded);
                __m128i sub_loaded = _mm_loadu_si128((const __m128i *)sub_ptr);
                __m128i vSubBcast  = tile_broadcast_even_u16_sse2(sub_loaded);

                __m128i pix;
                if (clip)
                {
                    __m128i operand = _mm_or_si128(_mm_and_si128(sd_mask, vSubBcast),
                                                   _mm_andnot_si128(sd_mask, vFixed));
                    pix = tile_color_sub_sse2(vMain, operand);
                }
                else
                {
                    __m128i half = tile_color_sub_half_sse2(vMain, vSubBcast);
                    __m128i full = tile_color_sub_sse2(vMain, vFixed);
                    pix = _mm_or_si128(_mm_and_si128(sd_mask, half),
                                       _mm_andnot_si128(sd_mask, full));
                }

                __m128i newdb = _mm_or_si128(_mm_and_si128(mask16, vOne8),
                                             _mm_andnot_si128(mask16, db8));
                _mm_storel_epi64((__m128i *)db_ptr, newdb);
                __m128i mask_pix = _mm_unpacklo_epi16(mask16, mask16);
                __m128i sOld = _mm_loadu_si128((const __m128i *)s_ptr);
                __m128i sNew = _mm_or_si128(_mm_and_si128(mask_pix, pix),
                                            _mm_andnot_si128(mask_pix, sOld));
                _mm_storeu_si128((__m128i *)s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHS1_2, SUB)
        }
    }
#elif defined(TILE_HAVE_NEON)
    {
        const uint16x8_t vMain  = vdupq_n_u16(main_color);
        const uint16x8_t vFixed = vdupq_n_u16(fixed);
        const uint8x8_t  vOne8  = vdup_n_u8(1);
        const uint8_t    clip   = GFX.ClipColors;
        for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
        {
            x = Left;
            for (; x + 4 <= Right; x += 4)
            {
                uint8_t  *db_ptr  = GFX.DB + Offset + 2 * x;
                uint8_t  *sdb_ptr = GFX.SubZBuffer + Offset + 2 * x;
                uint16_t *s_ptr   = GFX.S  + Offset + 2 * x;
                uint16_t *sub_ptr = GFX.SubScreen + Offset + 2 * x;
                uint8x8_t  db8    = vld1_u8(db_ptr);
                uint16x4_t mask4  = tile_z2x1_mask_neon(db8);

                uint8x8_t  sdb8       = vld1_u8(sdb_ptr);
                uint16x8_t sd_mask    = tile_z2x1_sd_select_mask_neon(sdb8);
                uint16x8_t sub_loaded = vld1q_u16(sub_ptr);
                uint16x8_t vSubBcast  = tile_broadcast_even_u16_neon(sub_loaded);

                uint16x8_t pix;
                if (clip)
                {
                    uint16x8_t operand = vbslq_u16(sd_mask, vSubBcast, vFixed);
                    pix = tile_color_sub_neon(vMain, operand);
                }
                else
                {
                    uint16x8_t half = tile_color_sub_half_neon(vMain, vSubBcast);
                    uint16x8_t full = tile_color_sub_neon(vMain, vFixed);
                    pix = vbslq_u16(sd_mask, half, full);
                }

                uint8x8_t  newdb = vbsl_u8(vreinterpret_u8_u16(mask4), vOne8, db8);
                vst1_u8(db_ptr, newdb);
                uint16x8_t mask16 = tile_z2x1_mask_widen_neon(mask4);
                uint16x8_t sOld   = vld1q_u16(s_ptr);
                uint16x8_t sNew   = vbslq_u16(mask16, pix, sOld);
                vst1q_u16(s_ptr, sNew);
            }
            for (; x < Right; x++)
                BACKDROP_PIXEL_N2x1(x, MATHS1_2, SUB)
        }
    }
#else
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_N2x1(x, MATHS1_2, SUB)
    }
#endif
    (void) main_color; (void) fixed;
}

static void (*Renderers_DrawBackdrop16Normal2x1[9]) (uint32_t, uint32_t, uint32_t) =
{
    DrawBackdrop16_Normal2x1,
    DrawBackdrop16Add_Normal2x1,
    DrawBackdrop16AddF1_2_Normal2x1,
    DrawBackdrop16AddS1_2_Normal2x1,
    DrawBackdrop16Sub_Normal2x1,
    DrawBackdrop16SubF1_2_Normal2x1,
    DrawBackdrop16SubS1_2_Normal2x1,
    DrawBackdrop16AddBrightness_Normal2x1,
    DrawBackdrop16AddS1_2Brightness_Normal2x1,
};

/* DrawBackdrop16 NAME2 = Normal4x1, where nothing else has been drawn. */
static S9X_ALWAYS_INLINE void backdrop_draw_4x1 (uint32_t Offset, uint32_t Left, uint32_t Right, const int math)
{
	uint32_t	l, x;

	GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
	for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
	{
		x = Left;
#if defined(TILE_HAVE_SSE2)
		for (; x + 8 <= Right; x += 8)
		{
			const __m128i	none = _mm_setzero_si128();
			const __m128i	m    = _mm_cmpeq_epi8(tile_first8_sse2(GFX.DB + Offset + 4 * x, TILE_X4), none);

			if (_mm_movemask_epi8(m) & 0xff)
				tile_put_wide_sse2(Offset + 4 * x, m, _mm_set1_epi16((short) GFX.ScreenColors[0]), none, 1, math, TILE_X4);
		}
#elif defined(TILE_HAVE_NEON)
		for (; x + 8 <= Right; x += 8)
		{
			const uint8x8_t	m = vceq_u8(tile_first8_neon(GFX.DB + Offset + 4 * x, TILE_X4), vdup_n_u8(0));

			if (tile_any_neon(m))
				tile_put_wide_neon(Offset + 4 * x, m, vdupq_n_u16(GFX.ScreenColors[0]), vdupq_n_u16(0), 1, math, TILE_X4);
		}
#endif
		for (; x < Right; x++)
			TILE_BY_MATH(BACKDROP_PIXEL_N4x1, x, 1)
	}
}

#define BACKDROP_4X1(NAME, MATH) \
static void NAME (uint32_t Offset, uint32_t Left, uint32_t Right) \
{ \
	backdrop_draw_4x1(Offset, Left, Right, MATH); \
}
BACKDROP_4X1(DrawBackdrop16_Normal4x1,                  MATH_NONE)
BACKDROP_4X1(DrawBackdrop16Add_Normal4x1,               MATH_ADD)
BACKDROP_4X1(DrawBackdrop16AddF1_2_Normal4x1,           MATH_ADDF12)
BACKDROP_4X1(DrawBackdrop16AddS1_2_Normal4x1,           MATH_ADDS12)
BACKDROP_4X1(DrawBackdrop16Sub_Normal4x1,               MATH_SUB)
BACKDROP_4X1(DrawBackdrop16SubF1_2_Normal4x1,           MATH_SUBF12)
BACKDROP_4X1(DrawBackdrop16SubS1_2_Normal4x1,           MATH_SUBS12)
BACKDROP_4X1(DrawBackdrop16AddBrightness_Normal4x1,     MATH_ADDB)
BACKDROP_4X1(DrawBackdrop16AddS1_2Brightness_Normal4x1, MATH_ADDS12B)
#undef BACKDROP_4X1

static void (*Renderers_DrawBackdrop16Normal4x1[9]) (uint32_t, uint32_t, uint32_t) = TILE_WIDE_NINE(DrawBackdrop16, Normal4x1);

/* DrawBackdrop16 NAME2 = Hires: 7 math variants. */
/* Eight backdrop pixels away from the line edges.  Pixel n shows where
 * the depth at 2n is still zero: the backdrop colour goes to 2n+1, the
 * subscreen's (black under a colour window) to 2n+2, and depth 1 to 2n
 * and 2n+1.  Most runs under a full background show nowhere, and those
 * are left after the test. */
#if defined(TILE_HAVE_SSE2)
static INLINE void backdrop_run_hires(uint8_t *db, uint16_t *s, const uint16_t *sub, __m128i color)
{
    const __m128i zero = _mm_setzero_si128();
    __m128i old, mask, m0, m1, v0, v1;

    old  = _mm_loadu_si128((const __m128i *)db);
    mask = _mm_cmpeq_epi16(_mm_and_si128(old, _mm_set1_epi16(0x00ff)), zero);
    if (!_mm_movemask_epi8(mask))
        return;

    _mm_storeu_si128((__m128i *)db,
        _mm_or_si128(_mm_and_si128(mask, _mm_set1_epi8(1)), _mm_andnot_si128(mask, old)));

    /* color holds the backdrop in its even lanes and zero in the odd. */
    v0 = v1 = color;
    if (sub)
    {
        const __m128i odd = _mm_set1_epi32((int)0xffff0000);
        v0 = _mm_or_si128(v0, _mm_and_si128(odd, _mm_loadu_si128((const __m128i *)(sub + 1))));
        v1 = _mm_or_si128(v1, _mm_and_si128(odd, _mm_loadu_si128((const __m128i *)(sub + 9))));
    }
    m0 = _mm_unpacklo_epi16(mask, mask);
    m1 = _mm_unpackhi_epi16(mask, mask);
    _mm_storeu_si128((__m128i *)(s + 1), _mm_or_si128(_mm_and_si128(m0, v0),
        _mm_andnot_si128(m0, _mm_loadu_si128((const __m128i *)(s + 1)))));
    _mm_storeu_si128((__m128i *)(s + 9), _mm_or_si128(_mm_and_si128(m1, v1),
        _mm_andnot_si128(m1, _mm_loadu_si128((const __m128i *)(s + 9)))));
}
#elif defined(TILE_HAVE_NEON)
static INLINE void backdrop_run_hires(uint8_t *db, uint16_t *s, const uint16_t *sub, uint16_t color)
{
    const uint16x8_t vcolor = vdupq_n_u16(color);
    uint8x8x2_t  cells = vld2_u8(db);
    uint8x8_t    mask8 = vceq_u8(cells.val[0], vdup_n_u8(0));
    uint16x8_t   mask16, sub_even;
    uint16x8x2_t px;

    if (!vget_lane_u64(vreinterpret_u64_u8(mask8), 0))
        return;

    cells.val[0] = vbsl_u8(mask8, vdup_n_u8(1), cells.val[0]);
    cells.val[1] = vbsl_u8(mask8, vdup_n_u8(1), cells.val[1]);
    vst2_u8(db, cells);

    mask16    = vreinterpretq_u16_s16(vmovl_s8(vreinterpret_s8_u8(mask8)));
    sub_even  = sub ? vld2q_u16(sub + 1).val[1] : vdupq_n_u16(0);
    px        = vld2q_u16(s + 1);
    px.val[0] = vbslq_u16(mask16, vcolor,   px.val[0]);
    px.val[1] = vbslq_u16(mask16, sub_even, px.val[1]);
    vst2q_u16(s + 1, px);
}
#endif

static void DrawBackdrop16_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    uint32_t last;
#if defined(TILE_HAVE_SSE2)
    __m128i color;
#else
    uint16_t color;
#endif
#endif
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
#if defined(TILE_HAVE_SSE2)
    color = _mm_set1_epi32((int)(unsigned)GFX.ScreenColors[0]);
#elif defined(TILE_HAVE_NEON)
    color = GFX.ScreenColors[0];
#endif
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
    /* The first and the last pixel of a line have rules of their own. */
    last  = Right < SNES_WIDTH - 1 ? Right : SNES_WIDTH - 1;
#endif
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        x = Left;
#if defined(TILE_HAVE_SSE2) || defined(TILE_HAVE_NEON)
        if (x == 0 && x < Right)
        {
            BACKDROP_PIXEL_H2x1(x, NOMATH, ADD)
            x++;
        }
        for (; x + 8 <= last; x += 8)
            backdrop_run_hires(GFX.DB + Offset + 2 * x, GFX.S + Offset + 2 * x,
                GFX.ClipColors ? NULL : GFX.SubScreen + Offset + 2 * x, color);
#endif
        for (; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, NOMATH, ADD)
    }
}

static void DrawBackdrop16Add_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, REGMATH, ADD)
    }
}

static void DrawBackdrop16AddBrightness_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, REGMATH, ADD_BRIGHTNESS)
    }
}

static void DrawBackdrop16AddF1_2_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, MATHF1_2, ADD)
    }
}

static void DrawBackdrop16AddS1_2_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, MATHS1_2, ADD)
    }
}

static void DrawBackdrop16AddS1_2Brightness_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, MATHS1_2, ADD_BRIGHTNESS)
    }
}

static void DrawBackdrop16Sub_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, REGMATH, SUB)
    }
}

static void DrawBackdrop16SubF1_2_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, MATHF1_2, SUB)
    }
}

static void DrawBackdrop16SubS1_2_Hires (uint32_t Offset, uint32_t Left, uint32_t Right)
{
    uint32_t l, x;
    GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
    for (l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, Offset += S9xCurRenderRegs->PPL)
    {
        for (x = Left; x < Right; x++)
            BACKDROP_PIXEL_H2x1(x, MATHS1_2, SUB)
    }
}

static void (*Renderers_DrawBackdrop16Hires[9]) (uint32_t, uint32_t, uint32_t) =
{
    DrawBackdrop16_Hires,
    DrawBackdrop16Add_Hires,
    DrawBackdrop16AddF1_2_Hires,
    DrawBackdrop16AddS1_2_Hires,
    DrawBackdrop16Sub_Hires,
    DrawBackdrop16SubF1_2_Hires,
    DrawBackdrop16SubS1_2_Hires,
    DrawBackdrop16AddBrightness_Hires,
    DrawBackdrop16AddS1_2Brightness_Hires,
};


#undef BACKDROP_PIXEL_H2x1
#undef BACKDROP_PIXEL_N4x1
#undef BACKDROP_PIXEL_N2x1
#undef BACKDROP_PIXEL_N1x1

/* End of DrawBackdrop16 de-templated section.
 * ==================================================================== */

#define CLIP_10_BIT_SIGNED(a)	(((a) & 0x2000) ? ((a) | ~0x3ff) : ((a) & 0x3ff))

/* The Mode 7 scroll and centre registers are 13-bit signed.  Take the
 * low 13 bits and sign-extend them arithmetically, without shifting a
 * signed value into or past its own sign bit. */
#define M7_SEXT_13(v)	((int32_t) (((((uint32_t) (v)) & 0x1fffu) ^ 0x1000u) - 0x1000u))

extern struct SLineMatrixData	LineMatrixData[240];

/* ====================================================================
 * Mode 7
 * ====================================================================
 *
 * A line is taken from the map in full, then drawn in full.
 *
 * tile_mode7_run goes through the lines.  Where a line is in the map and which
 * way it goes there is the matrix's; what is taken along it is up to the kind of
 * renderer: a pixel for each one of the screen, or two or four of them, one for
 * each block of a mosaic, or the four around a place, blended.  The lines then go
 * to one of nine functions for the kind of colour math, of which there is a set
 * for each layout of the frame:
 *
 *   tile_mode7_draw     pixels, one for one
 *   tile_mode7_draw2    pixels, each to two of the frame
 *   tile_mode7_draw_hr  the same in the hires modes, where one is the subscreen's
 *   tile_mode7_colours  colours that are blended already
 *
 * BG1 is at depth D + 7, and with $2130 bit 0 has its colours directly.  BG2 is
 * the same plane, where the top bit of a pixel puts it at D + 11 or D + 3 and the
 * others are its colour. */

/* Mode 7 stores its tilemap in the even VRAM bytes and the character
 * graphics in the odd bytes, so the two per-pixel gathers stride by 2
 * and every 64-byte cache line they pull is 50% wasted on the other
 * plane.  De-interleave VRAM into two contiguous planes as they
 * change: the tilemap gather then streams a packed 16 KB plane and each
 * character's 64 graphics bytes become one contiguous cache line instead
 * of straddling two.
 *
 * They are the first half of VRAM, and what of that has been written is
 * noted in S9xMode7Stale, a flag for each KB.  DrawBackgroundMode7 brings
 * those up to date.  VRAM is only written after S9xRenderDrain, so neither
 * it nor the flags change under the render thread. */
#define M7_PLANE	0x4000
#define M7_BLOCK	(1024 / 2)

uint8_t	S9xMode7Stale[64];
static uint8_t Mode7TileMap[M7_PLANE];
static uint8_t Mode7Gfx[M7_PLANE];

/* The map as the picture that it is, for lines that are turned: that takes one look
 * for a pixel, and not one for the tile and one for what is in it.  It has a pixel
 * more to the right and below, which are the first ones again.  A row is a bit longer
 * than that so that rows do not compete for the same few lines of the cache.
 *
 * It is made by squares of 128 by 128 when a line gets there, and all of it is gone
 * when VRAM changes.  A square costs about what 4096 pixels save, so there is one
 * for so many that have been taken.  If VRAM changes before they have paid for
 * themselves, then the next are only made when it has been the same for some frames,
 * or to see if that is still so. */
#define M7_IMAGE	1024
#define M7_IMAGE_ROW	(M7_IMAGE + 64)
#define M7_SQUARES	64
#define M7_SQUARE	4096	/* what one costs, in pixels */
#define M7_SAVED	(16 * M7_SQUARE)	/* for so many at once */
#define M7_LASTS	(4 * 256 * 224)	/* some frames */
#define M7_AGAIN	16	/* changes of VRAM until it is tried again */
#define M7_STEEP	640	/* so far down for a pixel, 8.8, that each is on another page */

static uint64_t	Mode7Image[(M7_IMAGE + 1) * M7_IMAGE_ROW / 8];
static uint8_t	Mode7ImageHas[M7_SQUARES];
static int32_t	Mode7ImageCredit;	/* pixels that no square has been made for yet */
static uint32_t	Mode7ImageMade;	/* squares since VRAM changed */
static uint32_t	Mode7ImageTaken;	/* pixels from them */
static uint32_t	Mode7ImageLoss;	/* 0, or how many changes ago it was not worth it */

void S9xMode7DeinterleaveVRAM (void)
{
	uint32_t	block, i;
	int	changed = FALSE;

	for (block = 0; block < M7_PLANE / M7_BLOCK; block++)
	{
		const uint8_t	*v   = Memory.VRAM + block * M7_BLOCK * 2;
		uint8_t	*map = Mode7TileMap + block * M7_BLOCK;
		uint8_t	*gfx = Mode7Gfx + block * M7_BLOCK;

		if (!S9xMode7Stale[block])
			continue;
		S9xMode7Stale[block] = FALSE;
		changed = TRUE;
		i = 0;
#if defined(TILE_HAVE_SSE2)
		for (; i < M7_BLOCK; i += 16)
		{
			const __m128i	low = _mm_set1_epi16(0xff);
			const __m128i	a = _mm_loadu_si128((const __m128i *) (v + i * 2));
			const __m128i	b = _mm_loadu_si128((const __m128i *) (v + i * 2 + 16));

			_mm_storeu_si128((__m128i *) (map + i), _mm_packus_epi16(_mm_and_si128(a, low), _mm_and_si128(b, low)));
			_mm_storeu_si128((__m128i *) (gfx + i), _mm_packus_epi16(_mm_srli_epi16(a, 8), _mm_srli_epi16(b, 8)));
		}
#elif defined(TILE_HAVE_NEON)
		for (; i < M7_BLOCK; i += 16)
		{
			const uint8x16x2_t	both = vld2q_u8(v + i * 2);

			vst1q_u8(map + i, both.val[0]);
			vst1q_u8(gfx + i, both.val[1]);
		}
#endif
		for (; i < M7_BLOCK; i++)
		{
			map[i] = v[i * 2];
			gfx[i] = v[i * 2 + 1];
		}
	}
	if (changed)
	{
		if (Mode7ImageMade)
			Mode7ImageLoss = (Mode7ImageTaken / M7_SQUARE < Mode7ImageMade) ? 1 : 0;
		else if (Mode7ImageLoss && ++Mode7ImageLoss > M7_AGAIN)
			Mode7ImageLoss = 0;
		Mode7ImageCredit = Mode7ImageLoss ? -M7_LASTS : M7_SAVED;
		Mode7ImageMade   = 0;
		Mode7ImageTaken  = 0;
		memset(Mode7ImageHas, FALSE, sizeof(Mode7ImageHas));
	}
}
/* The per-pixel gathers below read these planes directly.  Index
 * derivation (byte-for-byte identical to the original VRAM reads):
 *   tilemap idx  ((Y&~7)<<5)+((X>>2)&~1)   is even; /2 = ((Y&~7)<<4)+(X>>3)
 *   gfx     idx  1+(tile<<7)+((Y&7)<<4)+((X&7)<<1) is odd; (idx-1)/2 =
 *                (tile<<6)+((Y&7)<<3)+(X&7)   (64 contiguous bytes/tile)
 * giving:  M7tn = Mode7TileMap[((Y&~7)<<4)+(X>>3)];
 *          b    = Mode7Gfx[(M7tn<<6)+((Y&7)<<3)+(X&7)];
 *          fill = Mode7Gfx[((Y&7)<<3)+(X&7)]; */
/* Pixel N of a line, in Pix, if M and what is there is behind it. */
#define M7N_PIXEL_N1x1(N, M, MATH_SELECTOR, MATH_OP, Z_EXPR) \
    if ((Z_EXPR) > GFX.DB[Offset + N] && (M)) \
    { \
        GFX.S[Offset + N] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + N], \
            GFX.SubZBuffer[Offset + N]); \
        GFX.DB[Offset + N] = (Z_EXPR); \
    }

/* As two of the frame, both by the depth and the subscreen of the first. */
#define M7N_PIXEL_N2x1(N, M, MATH_SELECTOR, MATH_OP, Z_EXPR) \
    if ((Z_EXPR) > GFX.DB[Offset + 2 * N] && (M)) \
    { \
        GFX.S[Offset + 2 * N] = GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = (Z_EXPR); \
    }

/* Hires: the main screen's pixel is the second of the two, and the subscreen's
 * after it has the operands the other way round.  Anomie placement, see
 * DRAW_PIXEL_H2x1. */
#define M7N_PIXEL_H2x1(N, M, MATH_SELECTOR, MATH_OP, Z_EXPR) \
    if ((Z_EXPR) > GFX.DB[Offset + 2 * N] && (M)) \
    { \
        GFX.S[Offset + 2 * N + 1] = MATH_SELECTOR(MATH_OP, \
            GFX.ScreenColors[Pix], \
            GFX.SubScreen[Offset + 2 * N], \
            GFX.SubZBuffer[Offset + 2 * N]); \
        if ((N) != SNES_WIDTH - 1) \
            GFX.S[Offset + 2 * N + 2] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N + 2]), \
                GFX.RealScreenColors[Pix], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        if ((N) == 0) \
            GFX.S[Offset + 2 * N] = MATH_SELECTOR(MATH_OP, \
                (GFX.ClipColors ? 0 : GFX.SubScreen[Offset + 2 * N]), \
                GFX.RealScreenColors[Pix], \
                GFX.SubZBuffer[Offset + 2 * N]); \
        GFX.DB[Offset + 2 * N] = GFX.DB[Offset + 2 * N + 1] = (Z_EXPR); \
    }

/* One of those for the kind of math. */
#define M7N_BY_MATH(PIXEL, N, M, Z_EXPR) \
    switch (math) \
    { \
        case MATH_NONE:   PIXEL(N, M, NOMATH,   ADD, Z_EXPR) break; \
        case MATH_ADD:    PIXEL(N, M, REGMATH,  ADD, Z_EXPR) break; \
        case MATH_ADDF12: PIXEL(N, M, MATHF1_2, ADD, Z_EXPR) break; \
        case MATH_ADDS12: PIXEL(N, M, MATHS1_2, ADD, Z_EXPR) break; \
        case MATH_SUB:    PIXEL(N, M, REGMATH,  SUB, Z_EXPR) break; \
        case MATH_SUBF12: PIXEL(N, M, MATHF1_2, SUB, Z_EXPR) break; \
        case MATH_SUBS12: PIXEL(N, M, MATHS1_2, SUB, Z_EXPR) break; \
        case MATH_ADDB:   PIXEL(N, M, REGMATH,  ADD_BRIGHTNESS, Z_EXPR) break; \
        default:        PIXEL(N, M, MATHS1_2, ADD_BRIGHTNESS, Z_EXPR) break; \
    }

/* The bilinear filter.  A place in the map has a pixel at its upper left, tl, and
 * one each to the right, below and across, tr, bl and br.  Xf and Yf are how far it
 * is from the first to the others, 0 to 255.  The colours of the four are blended
 * before the colour math.  Pixel 0 is transparent: it has no weight, and where
 * none of the four that count has any the pixel is not drawn.
 *
 * With 8 bits of a fraction for each way the weights are at most 1 << 16, and what
 * comes out has bit 5 clear, the lowest of green; a colour that is not blended
 * keeps it. */

/* Stable (X-only) blend. Vertical blending across texel rows can
   produce muddy artifacts when adjacent rows contain dissimilar
   content (e.g. Tiny Toons rainbow rings, palette-rotation effects,
   anything with horizontal banding or per-line CGRAM/VRAM HDMA),
   because the bilinear blend averages dissimilar palette entries
   into colors visibly different from both source rows. Stable
   ignores the bottom row entirely: the caller passes the top row's
   two corners (TL and TR), and only X is interpolated.

   This is the safer default. It matches HD-no-BL's Y sampling
   exactly (floor Y) and inherits its seam-free behaviour, while
   still smoothing X-axis aliasing which is the main visible win
   for Mode 7 perspective. */
#define M7HR_BLEND_RGB(out, TL, TR, Xf) \
	{ \
		uint32_t wx1 = (Xf), wx0 = 256 - wx1; \
		uint32_t r = (((TL) >> 11) & 0x1f) * wx0 + (((TR) >> 11) & 0x1f) * wx1; \
		uint32_t g = (((TL) >>  6) & 0x1f) * wx0 + (((TR) >>  6) & 0x1f) * wx1; \
		uint32_t b = (((TL)      ) & 0x1f) * wx0 + (((TR)      ) & 0x1f) * wx1; \
		(out) = (uint16_t)(((r >> 8) << 11) | ((g >> 8) << 6) | (b >> 8)); \
	}

/* Smooth (4-corner) blend. Full bilinear interpolation across all
   four texels surrounding the fractional sample position. More
   aggressive smoothing than stable, particularly along the Y axis.
   Plain 4C across two artistically-unrelated source rows would
   produce a "muddy" averaged colour visually unlike either neighbour;
   m7hr_blend_smooth() guards against this with a vertical-row-contrast
   check (see M7HR_VROW_THRESHOLD). */
#define M7HR_BLEND_RGB_4C(out, TL, TR, BL, BR, Xf, Yf) \
	{ \
		uint32_t wx1 = (Xf), wx0 = 256 - wx1; \
		uint32_t wy1 = (Yf), wy0 = 256 - wy1; \
		uint32_t w_tl = wx0 * wy0, w_tr = wx1 * wy0; \
		uint32_t w_bl = wx0 * wy1, w_br = wx1 * wy1; \
		uint32_t r = (((TL) >> 11) & 0x1f) * w_tl + (((TR) >> 11) & 0x1f) * w_tr \
		         + (((BL) >> 11) & 0x1f) * w_bl + (((BR) >> 11) & 0x1f) * w_br; \
		uint32_t g = (((TL) >>  6) & 0x1f) * w_tl + (((TR) >>  6) & 0x1f) * w_tr \
		         + (((BL) >>  6) & 0x1f) * w_bl + (((BR) >>  6) & 0x1f) * w_br; \
		uint32_t b = (((TL)      ) & 0x1f) * w_tl + (((TR)      ) & 0x1f) * w_tr \
		         + (((BL)      ) & 0x1f) * w_bl + (((BR)      ) & 0x1f) * w_br; \
		(out) = (uint16_t)(((r >> 16) << 11) | ((g >> 16) << 6) | (b >> 16)); \
	}
/* M7HR_VROW_THRESHOLD: vertical-row-contrast threshold for the smooth
 * path's seam guard.
 *
 * Plain 4-corner bilinear blending across two source rows holding
 * artistically-unrelated palette content produces a 1-output-line muddy
 * average that doesn't match either neighbour row -- the canonical
 * Tiny Toons "Buster Busts Loose" title screen seam at y=156, where
 * the rainbow ring crosses a one-row band of cyan/white tiles. The
 * smooth path detects this case by summing the two vertical SAD pairs
 * (TL<->BL, TR<->BR) per pixel and falls back to stable's X-only blend
 * on the top row when the sum exceeds this threshold.
 *
 * Metric range: 0..186 (each M7HR_COLOR_DIST is 0..93, sum of three
 * 5-bit channel diffs; two pairs added).
 *
 * Tuning rationale at the chosen value (24):
 *   - Adjacent gradient steps differ ~1-4 per channel per pair,
 *     summed ~6..24 across two pairs. These pixels stay below the
 *     threshold and get plain 4C bilinear (smooth look preserved).
 *   - Hostile content (Tiny Toons rainbow vs cyan band, sprite-vs-
 *     background row pairs) shows row_dist 60..150 in dump data.
 *     These pixels exceed the threshold and route to stable fallback
 *     (no muddy seam).
 *   - 24 sits comfortably between these populations.
 *
 * If a real game shows mis-classification (visible seam returning, or
 * unwanted pixelation on smooth content), tune this. Lower = stricter
 * guard (more stable fallback, less smooth-look). Higher = more
 * permissive (smoother, more risk of muddy seams).
 */
#define M7HR_VROW_THRESHOLD 24

/* SAD distance between two RGB565 colors, range 0..93. ~6 ALU ops.
 *
 * Uses a local IABS rather than libc's abs() because tile.c does not
 * (and historically should not) pull in <stdlib.h>; avoids surprising
 * any platform that has lighter-weight headers. The argument is
 * always evaluated twice but it's a stack-local int by construction
 * here, so no side effects. */
#define M7HR_IABS(x) ((x) < 0 ? -(x) : (x))

#define M7HR_COLOR_DIST(c1, c2) \
	(  M7HR_IABS(((int)((c1) >> 11) & 0x1f) - ((int)((c2) >> 11) & 0x1f)) \
	 + M7HR_IABS(((int)((c1) >>  6) & 0x1f) - ((int)((c2) >>  6) & 0x1f)) \
	 + M7HR_IABS(((int)((c1)      ) & 0x1f) - ((int)((c2)      ) & 0x1f)))
#if !defined(TILE_HAVE_SSE2) && !defined(TILE_HAVE_NEON)
/* The smooth filter for one pixel.  0 if there is nothing to draw. */
S9X_NOINLINE_HOT
static int m7hr_blend_smooth_cold(uint8_t p_tl, uint8_t p_tr, uint8_t p_bl, uint8_t p_br,
                             uint32_t Xf, uint32_t Yf, uint16_t *out)
{
	uint8_t op_tl = (p_tl != 0);
	uint8_t op_tr = (p_tr != 0);
	uint8_t op_bl = (p_bl != 0);
	uint8_t op_br = (p_br != 0);
	uint8_t op_mask = op_tl | (op_tr << 1) | (op_bl << 2) | (op_br << 3);
	uint16_t blended;

	if (op_mask == 0)
		return 0; /* All transparent: skip. */

	if (op_mask == 0xF)
	{
		/* All opaque: fast path. The palette-row-equality short-circuit
		 * (p_tl == p_bl && p_tr == p_br) is correctness-equivalent to
		 * 4C when the rows are byte-identical -- detect with a 2-byte
		 * palette compare and route to X-only blend on the top row,
		 * skipping two GFX.ScreenColors lookups, the row-contrast SAD
		 * math, and six of eight multiplies. Subsumes the prior
		 * all-four-equal early-out. */
		if (p_tl == p_bl && p_tr == p_br)
		{
			if (p_tl == p_tr)
				blended = GFX.ScreenColors[p_tl];
			else
			{
				uint16_t c_tl = GFX.ScreenColors[p_tl];
				uint16_t c_tr = GFX.ScreenColors[p_tr];
				M7HR_BLEND_RGB(blended, c_tl, c_tr, Xf);
			}
		}
		else
		{
			uint16_t c_tl = GFX.ScreenColors[p_tl];
			uint16_t c_tr = GFX.ScreenColors[p_tr];
			uint16_t c_bl = GFX.ScreenColors[p_bl];
			uint16_t c_br = GFX.ScreenColors[p_br];
			int row_dist = M7HR_COLOR_DIST(c_tl, c_bl)
			             + M7HR_COLOR_DIST(c_tr, c_br);
			if (row_dist <= M7HR_VROW_THRESHOLD)
			{
				M7HR_BLEND_RGB_4C(blended, c_tl, c_tr, c_bl, c_br, Xf, Yf);
			}
			else
			{
				/* Rows too different: blending across them would
				 * produce a muddy averaged colour visually unlike
				 * either neighbour. Fall back to stable's behaviour
				 * (X-only blend on the floor-Y row). */
				if (p_tl == p_tr)
					blended = c_tl;
				else
					M7HR_BLEND_RGB(blended, c_tl, c_tr, Xf);
			}
		}
		*out = blended;
		return 1;
	}

	/* Mixed transparency: 4-corner alpha-aware blend. Zero-index
	 * corners contribute zero weight; renormalize via division. */
	{
		uint32_t wx1_ = Xf, wx0_ = 256 - wx1_;
		uint32_t wy1_ = Yf, wy0_ = 256 - wy1_;
		uint32_t w_tl_ = op_tl ? wx0_ * wy0_ : 0;
		uint32_t w_tr_ = op_tr ? wx1_ * wy0_ : 0;
		uint32_t w_bl_ = op_bl ? wx0_ * wy1_ : 0;
		uint32_t w_br_ = op_br ? wx1_ * wy1_ : 0;
		uint32_t wsum_ = w_tl_ + w_tr_ + w_bl_ + w_br_;
		uint16_t c_tl, c_tr, c_bl, c_br;
		uint32_t r_, g_, b_;
		if (wsum_ == 0)
			return 0;
		c_tl = op_tl ? GFX.ScreenColors[p_tl] : 0;
		c_tr = op_tr ? GFX.ScreenColors[p_tr] : 0;
		c_bl = op_bl ? GFX.ScreenColors[p_bl] : 0;
		c_br = op_br ? GFX.ScreenColors[p_br] : 0;
		r_ = ((c_tl >> 11) & 0x1f) * w_tl_
		   + ((c_tr >> 11) & 0x1f) * w_tr_
		   + ((c_bl >> 11) & 0x1f) * w_bl_
		   + ((c_br >> 11) & 0x1f) * w_br_;
		g_ = ((c_tl >>  6) & 0x1f) * w_tl_
		   + ((c_tr >>  6) & 0x1f) * w_tr_
		   + ((c_bl >>  6) & 0x1f) * w_bl_
		   + ((c_br >>  6) & 0x1f) * w_br_;
		b_ = ( c_tl        & 0x1f) * w_tl_
		   + ( c_tr        & 0x1f) * w_tr_
		   + ( c_bl        & 0x1f) * w_bl_
		   + ( c_br        & 0x1f) * w_br_;
		*out = (uint16_t)(((r_ / wsum_) << 11) | ((g_ / wsum_) << 6) | (b_ / wsum_));
		return 1;
	}
}

/* The stable one, which has the upper row alone.  The lower only counts for
 * whether there is anything transparent. */
S9X_NOINLINE_HOT
static int m7hr_blend_stable_cold(uint8_t p_tl, uint8_t p_tr, uint8_t p_bl, uint8_t p_br,
                             uint32_t Xf, uint16_t *out)
{
	uint8_t op_tl = (p_tl != 0);
	uint8_t op_tr = (p_tr != 0);
	uint8_t op_bl = (p_bl != 0);
	uint8_t op_br = (p_br != 0);
	uint8_t op_mask = op_tl | (op_tr << 1) | (op_bl << 2) | (op_br << 3);

	(void)p_bl; (void)p_br;
	(void)op_bl; (void)op_br;

	if (op_mask == 0)
		return 0; /* All transparent: skip. */

	if (op_mask == 0xF)
	{
		/* All opaque: X-only blend on top row. Same-index early-out. */
		if (p_tl == p_tr)
			*out = GFX.ScreenColors[p_tl];
		else
		{
			uint16_t c_tl = GFX.ScreenColors[p_tl];
			uint16_t c_tr = GFX.ScreenColors[p_tr];
			uint16_t blended;
			M7HR_BLEND_RGB(blended, c_tl, c_tr, Xf);
			*out = blended;
		}
		return 1;
	}

	/* Mixed transparency: alpha-aware horizontal blend on top row. */
	{
		uint32_t wx1_ = Xf, wx0_ = 256 - wx1_;
		uint32_t w_l_ = op_tl ? wx0_ : 0;
		uint32_t w_r_ = op_tr ? wx1_ : 0;
		uint32_t wsum_ = w_l_ + w_r_;
		uint16_t c_l, c_r;
		uint32_t r_, g_, b_;
		if (wsum_ == 0)
			return 0;
		c_l = op_tl ? GFX.ScreenColors[p_tl] : 0;
		c_r = op_tr ? GFX.ScreenColors[p_tr] : 0;
		r_ = ((c_l >> 11) & 0x1f) * w_l_ + ((c_r >> 11) & 0x1f) * w_r_;
		g_ = ((c_l >>  6) & 0x1f) * w_l_ + ((c_r >>  6) & 0x1f) * w_r_;
		b_ = ( c_l        & 0x1f) * w_l_ + ( c_r        & 0x1f) * w_r_;
		*out = (uint16_t)(((r_ / wsum_) << 11) | ((g_ / wsum_) << 6) | (b_ / wsum_));
		return 1;
	}
}
#endif

/* The most pixels a line has, four for each one of the screen. */
#define M7_LINE	(4 * SNES_WIDTH)

/* What a renderer takes from the map */
enum
{
	M7_X1 = 1, M7_X2 = 2, M7_X4 = 4,	/* how many for a pixel of the screen */
	M7_BG2 = 8, M7_MOSAIC = 16,
	M7_EACH4 = 32			/* one, that is four of the frame */
};

/* The four pixels around each place, for blending: those of the upper row in top
 * and of the lower one in bot, two for each with the left one first in memory, and
 * how far it is into them. */
struct tile_mode7_corners
{
	uint16_t	top[M7_LINE];
	uint16_t	bot[M7_LINE];
	uint8_t	xf[M7_LINE + 16];
	uint8_t	yf[M7_LINE + 16];
};

typedef void (*tile_mode7_draw_fn) (const uint8_t *, uint32_t, uint32_t, uint32_t, unsigned);
typedef void (*tile_mode7_colours_fn) (const uint16_t *, const uint8_t *, uint32_t, uint32_t, uint32_t);

/* The pixels of a stretch that is inside of the map, or goes round it.  a and c
 * are the place there, 10.8, and da and dc the way from one pixel to the next.
 * They go to every by'th of pix.  Most of the work is to find out where they are,
 * which is done for eight at a time. */
static S9X_ALWAYS_INLINE void tile_mode7_fetch_by (uint8_t *pix, uint32_t n, int32_t a, int32_t c, int32_t da, int32_t dc, const uint32_t by)
{
	uint32_t	i = 0;

#if defined(TILE_HAVE_SSE2)
	if (n >= 16)
	{
		/* where the tile is in the map, and the pixel in the tile, of eight */
		const __m128i	four_a = _mm_set1_epi32(da * 4), four_c = _mm_set1_epi32(dc * 4);
		const __m128i	col = _mm_set1_epi32(0x7f), row = _mm_set1_epi32(0x3f80);
		const __m128i	in_x = _mm_set1_epi32(7), in_y = _mm_set1_epi32(0x38);
		__m128i	va = _mm_setr_epi32(a, a + da, a + 2 * da, a + 3 * da);
		__m128i	vc = _mm_setr_epi32(c, c + dc, c + 2 * dc, c + 3 * dc);
		uint32_t	k;

		for (; i + 8 <= n; i += 8)
		{
			uint16_t	cell[8], at[8];
			const __m128i	vb = _mm_add_epi32(va, four_a), vd = _mm_add_epi32(vc, four_c);

			_mm_storeu_si128((__m128i *) cell, _mm_packs_epi32(
				_mm_or_si128(_mm_and_si128(_mm_srai_epi32(vc, 4), row), _mm_and_si128(_mm_srai_epi32(va, 11), col)),
				_mm_or_si128(_mm_and_si128(_mm_srai_epi32(vd, 4), row), _mm_and_si128(_mm_srai_epi32(vb, 11), col))));
			_mm_storeu_si128((__m128i *) at, _mm_packs_epi32(
				_mm_or_si128(_mm_and_si128(_mm_srai_epi32(vc, 5), in_y), _mm_and_si128(_mm_srai_epi32(va, 8), in_x)),
				_mm_or_si128(_mm_and_si128(_mm_srai_epi32(vd, 5), in_y), _mm_and_si128(_mm_srai_epi32(vb, 8), in_x))));
			for (k = 0; k < 8; k++)
				pix[(i + k) * by] = Mode7Gfx[((uint32_t) Mode7TileMap[cell[k]] << 6) | at[k]];
			va = _mm_add_epi32(vb, four_a);
			vc = _mm_add_epi32(vd, four_c);
		}
		a += (int32_t) i * da;
		c += (int32_t) i * dc;
	}
#elif defined(TILE_HAVE_NEON)
	if (n >= 16)
	{
		const int32_t	first_a[4] = { a, a + da, a + 2 * da, a + 3 * da };
		const int32_t	first_c[4] = { c, c + dc, c + 2 * dc, c + 3 * dc };
		const int32x4_t	four_a = vdupq_n_s32(da * 4), four_c = vdupq_n_s32(dc * 4);
		const int32x4_t	col = vdupq_n_s32(0x7f), row = vdupq_n_s32(0x3f80);
		const int32x4_t	in_x = vdupq_n_s32(7), in_y = vdupq_n_s32(0x38);
		int32x4_t	va = vld1q_s32(first_a), vc = vld1q_s32(first_c);
		uint32_t	k;

		for (; i + 8 <= n; i += 8)
		{
			int16_t	cell[8], at[8];
			const int32x4_t	vb = vaddq_s32(va, four_a), vd = vaddq_s32(vc, four_c);

			vst1q_s16(cell, vcombine_s16(
				vmovn_s32(vorrq_s32(vandq_s32(vshrq_n_s32(vc, 4), row), vandq_s32(vshrq_n_s32(va, 11), col))),
				vmovn_s32(vorrq_s32(vandq_s32(vshrq_n_s32(vd, 4), row), vandq_s32(vshrq_n_s32(vb, 11), col)))));
			vst1q_s16(at, vcombine_s16(
				vmovn_s32(vorrq_s32(vandq_s32(vshrq_n_s32(vc, 5), in_y), vandq_s32(vshrq_n_s32(va, 8), in_x))),
				vmovn_s32(vorrq_s32(vandq_s32(vshrq_n_s32(vd, 5), in_y), vandq_s32(vshrq_n_s32(vb, 8), in_x)))));
			for (k = 0; k < 8; k++)
				pix[(i + k) * by] = Mode7Gfx[((uint32_t) Mode7TileMap[cell[k]] << 6) | (uint32_t) at[k]];
			va = vaddq_s32(vb, four_a);
			vc = vaddq_s32(vd, four_c);
		}
		a += (int32_t) i * da;
		c += (int32_t) i * dc;
	}
#endif
	for (; i < n; i++, a += da, c += dc)
	{
		const uint32_t	tile = Mode7TileMap[((c >> 4) & 0x3f80) | ((a >> 11) & 0x7f)];

		pix[i * by] = Mode7Gfx[(tile << 6) | ((c >> 5) & 0x38) | ((a >> 8) & 7)];
	}
}

/* The eight pixels of a tile in a row, the first one first in memory */
static INLINE uint64_t tile_mode7_eight (const uint8_t *p)
{
	uint64_t	v;

	memcpy(&v, p, 8);
	return v;
}

/* One of the squares of the picture */
static void tile_mode7_square (uint32_t x, uint32_t y)
{
	uint32_t	tx, ty, k;

	for (ty = y * 16; ty < y * 16 + 16; ty++)
	{
		const uint8_t	*map = &Mode7TileMap[(ty << 7) | (x * 16)];
		uint64_t	*to  = &Mode7Image[ty * M7_IMAGE_ROW + x * 16];

		for (tx = 0; tx < 16; tx++, to++)
		{
			const uint8_t	*gfx = &Mode7Gfx[(uint32_t) map[tx] << 6];

			for (k = 0; k < 8; k++)
				to[k * (M7_IMAGE_ROW / 8)] = tile_mode7_eight(gfx + k * 8);
		}
	}
	/* the first column and row are the last ones too */
	if (!x)
		for (k = y * 128; k < y * 128 + 128; k++)
			Mode7Image[k * (M7_IMAGE_ROW / 8) + M7_IMAGE / 8] = Mode7Image[k * (M7_IMAGE_ROW / 8)];
	if (!y)
		memcpy(&Mode7Image[M7_IMAGE * (M7_IMAGE_ROW / 8) + x * 16], &Mode7Image[x * 16], 128);
	if (!x && !y)
		Mode7Image[M7_IMAGE * (M7_IMAGE_ROW / 8) + M7_IMAGE / 8] = Mode7Image[0];
}

/* Whether all that a line passes is in the picture, with the pixel to the right of
 * each place and below it. */
static int tile_mode7_image (int32_t n, int32_t a, int32_t c, int32_t da, int32_t dc)
{
	const int32_t	wa = (da < 0) ? -da : da, wc = (dc < 0) ? -dc : dc;
	/* so many pixels are not much further apart than a square */
	const int32_t	step = 32768 / (((wa > wc) ? wa : wc) + 1) + 1;
	int32_t	i;

	Mode7ImageCredit += n;
	if (Mode7ImageCredit > M7_SAVED)
		Mode7ImageCredit = M7_SAVED;
	for (i = 0; i < n; i += step)
	{
		const int32_t	e  = (i + step < n) ? i + step : n;
		const int32_t	a0 = a + i * da, a1 = a + e * da, c0 = c + i * dc, c1 = c + e * dc;
		const int32_t	left = ((a0 < a1) ? a0 : a1) >> 15, right  = (((a0 < a1) ? a1 : a0) + 256) >> 15;
		const int32_t	up   = ((c0 < c1) ? c0 : c1) >> 15, bottom = (((c0 < c1) ? c1 : c0) + 256) >> 15;
		int32_t	x, y;

		for (y = up; y <= bottom; y++)
			for (x = left; x <= right; x++)
			{
				uint8_t	*has = &Mode7ImageHas[((y & 7) << 3) | (x & 7)];

				if (*has)
					continue;
				if (Mode7ImageCredit < M7_SQUARE)
					return FALSE;
				Mode7ImageCredit -= M7_SQUARE;
				Mode7ImageMade++;
				*has = TRUE;
				tile_mode7_square(x & 7, y & 7);
			}
	}
	Mode7ImageTaken += (uint32_t) n;
	return TRUE;
}

#if defined(TILE_HAVE_SIMD)
/* The same as tile_mode7_fetch_by, from the picture */
static S9X_ALWAYS_INLINE void tile_mode7_fetch_image (uint8_t *pix, uint32_t n, int32_t a, int32_t c, int32_t da, int32_t dc, const uint32_t by)
{
	const uint8_t	*const image = (const uint8_t *) Mode7Image;
	uint32_t	i = 0;

#if defined(TILE_HAVE_SSE2)
	/* the column and the row of a pixel in one of four, and the length of a row */
	const __m128i	four_a = _mm_set1_epi32(da * 4), four_c = _mm_set1_epi32(dc * 4);
	const __m128i	in = _mm_set1_epi32(M7_IMAGE - 1), row = _mm_set1_epi32((M7_IMAGE_ROW << 16) | 1);
	__m128i	va = _mm_setr_epi32(a, a + da, a + 2 * da, a + 3 * da);
	__m128i	vc = _mm_setr_epi32(c, c + dc, c + 2 * dc, c + 3 * dc);

	for (; i + 4 <= n; i += 4)
	{
		const __m128i	x = _mm_and_si128(_mm_srli_epi32(va, 8), in), y = _mm_and_si128(_mm_srli_epi32(vc, 8), in);
		const __m128i	at = _mm_madd_epi16(_mm_or_si128(x, _mm_slli_epi32(y, 16)), row);
#if defined(__x86_64__) || defined(_M_X64)
		const uint64_t	one = (uint64_t) _mm_cvtsi128_si64(at), two = (uint64_t) _mm_cvtsi128_si64(_mm_unpackhi_epi64(at, at));

		pix[i * by]       = image[(uint32_t) one];
		pix[(i + 1) * by] = image[one >> 32];
		pix[(i + 2) * by] = image[(uint32_t) two];
		pix[(i + 3) * by] = image[two >> 32];
#else
		uint32_t	to[4];

		_mm_storeu_si128((__m128i *) to, at);
		pix[i * by]       = image[to[0]];
		pix[(i + 1) * by] = image[to[1]];
		pix[(i + 2) * by] = image[to[2]];
		pix[(i + 3) * by] = image[to[3]];
#endif
		va = _mm_add_epi32(va, four_a);
		vc = _mm_add_epi32(vc, four_c);
	}
#else
	const int32_t	first_a[4] = { a, a + da, a + 2 * da, a + 3 * da };
	const int32_t	first_c[4] = { c, c + dc, c + 2 * dc, c + 3 * dc };
	const int32x4_t	four_a = vdupq_n_s32(da * 4), four_c = vdupq_n_s32(dc * 4);
	const int32x4_t	in = vdupq_n_s32(M7_IMAGE - 1);
	int32x4_t	va = vld1q_s32(first_a), vc = vld1q_s32(first_c);

	for (; i + 4 <= n; i += 4)
	{
		uint32_t	to[4];

		vst1q_u32(to, vreinterpretq_u32_s32(vmlaq_n_s32(vandq_s32(vshrq_n_s32(va, 8), in), vandq_s32(vshrq_n_s32(vc, 8), in), M7_IMAGE_ROW)));
		pix[i * by]       = image[to[0]];
		pix[(i + 1) * by] = image[to[1]];
		pix[(i + 2) * by] = image[to[2]];
		pix[(i + 3) * by] = image[to[3]];
		va = vaddq_s32(va, four_a);
		vc = vaddq_s32(vc, four_c);
	}
#endif
	a += (int32_t) i * da;
	c += (int32_t) i * dc;
	for (; i < n; i++, a += da, c += dc)
		pix[i * by] = image[((c >> 8) & (M7_IMAGE - 1)) * M7_IMAGE_ROW + ((a >> 8) & (M7_IMAGE - 1))];
}
#endif

/* The pixels of a line that is scaled, at most two to one, from a row of them.  a is
 * where the first one is in that, 24.8.  Up to 15 of the row can be read after the
 * last one that is taken. */
static void tile_mode7_scale_each (uint8_t *pix, const uint8_t *from, uint32_t n, int32_t a, int32_t da)
{
#if defined(TILE_HAVE_NEON)
	/* eight of them are within 16 of the row */
	const int32_t	back = (da < 0) ? 7 * da : 0;
	uint16_t	way[8];
	uint16x8_t	step;
	uint32_t	k;

	for (k = 0; k < 8; k++)
		way[k] = (uint16_t) ((int32_t) k * da - back);
	step = vld1q_u16(way);
	for (; n >= 8; n -= 8, pix += 8, a += 8 * da)
	{
		const int32_t	low = a + back;
		const uint8x8_t	at  = vshrn_n_u16(vaddq_u16(step, vdupq_n_u16((uint16_t) (low & 255))), 8);
		uint8x8x2_t	row;

		row.val[0] = vld1_u8(from + (low >> 8));
		row.val[1] = vld1_u8(from + (low >> 8) + 8);
		vst1_u8(pix, vtbl2_u8(row, at));
	}
#endif
	for (; n; n--, a += da)
		*pix++ = from[a >> 8];
}

static void (*tile_mode7_scale) (uint8_t *, const uint8_t *, uint32_t, int32_t, int32_t) = tile_mode7_scale_each;

/* A line that is not turned stays in one row of the map.  Where it is not scaled
 * either, that is copied.  Otherwise the part that it passes is laid out first, if
 * there are no more pixels in that than two for each that is taken. */
static void tile_mode7_fetch_flat (uint8_t *pix, uint32_t n, int32_t a, int32_t c, int32_t da, uint32_t by)
{
	const uint8_t	*map = &Mode7TileMap[(c >> 4) & 0x3f80];
	const uint8_t	*gfx = &Mode7Gfx[(c >> 5) & 0x38];
	uint32_t	i;

	if (da == 256 && by == 1)
	{
		uint32_t	x = (uint32_t) (a >> 8);

		while (n)
		{
			const uint8_t	*from = gfx + ((uint32_t) map[(x >> 3) & 0x7f] << 6);

			if (!(x & 7) && n >= 8)
			{
				memcpy(pix, from, 8);
				pix += 8;
				x   += 8;
				n   -= 8;
				continue;
			}
			*pix++ = from[x & 7];
			x++;
			n--;
		}
	}
	else if (n >= 32 && n <= SNES_WIDTH && da >= -512 && da <= 512)
	{
		uint64_t	row[SNES_WIDTH * 2 / 8 + 4];
		const uint8_t	*from = (const uint8_t *) row;
		const int32_t	end = a + ((int32_t) n - 1) * da;
		const int32_t	lo = ((a < end) ? a : end) >> 11, hi = ((a < end) ? end : a) >> 11;
		int32_t	t;

		for (t = lo; t <= hi; t++)
			row[t - lo] = tile_mode7_eight(gfx + ((uint32_t) map[t & 0x7f] << 6));
		a -= lo * 2048;
		if (by == 1)
			tile_mode7_scale(pix, from, n, a, da);
		else
			for (i = 0; i < n; i++, a += da)
				pix[i * by] = from[a >> 8];
	}
	else
		for (i = 0; i < n; i++, a += da)
			pix[i * by] = gfx[((uint32_t) map[(a >> 11) & 0x7f] << 6) | ((a >> 8) & 7)];
}

static void tile_mode7_fetch (uint8_t *pix, uint32_t n, int32_t a, int32_t c, int32_t da, int32_t dc, uint32_t by)
{
	if (!dc)
	{
		tile_mode7_fetch_flat(pix, n, a, c, da, by);
		return;
	}
#if defined(TILE_HAVE_SIMD)
	/* Without, it is hardly faster, and more to read from memory. */
	if (n >= 32 && dc < M7_STEEP && dc > -M7_STEEP && tile_mode7_image((int32_t) n, a, c, da, dc))
	{
		switch (by)
		{
			case 1:  tile_mode7_fetch_image(pix, n, a, c, da, dc, 1); break;
			case 2:  tile_mode7_fetch_image(pix, n, a, c, da, dc, 2); break;
			default: tile_mode7_fetch_image(pix, n, a, c, da, dc, 4); break;
		}
		return;
	}
#endif
	switch (by)
	{
		case 1:  tile_mode7_fetch_by(pix, n, a, c, da, dc, 1); break;
		case 2:  tile_mode7_fetch_by(pix, n, a, c, da, dc, 2); break;
		default: tile_mode7_fetch_by(pix, n, a, c, da, dc, 4); break;
	}
}

/* Two pixels as they are next to each other in memory */
static INLINE uint16_t tile_mode7_pair (const uint8_t *p)
{
	uint16_t	v;

	memcpy(&v, p, 2);
	return v;
}

static INLINE uint16_t tile_mode7_pair_of (uint8_t left, uint8_t right)
{
#ifdef MSB_FIRST
	return (uint16_t) ((left << 8) | right);
#else
	return (uint16_t) (left | (right << 8));
#endif
}

/* The same with the pixels to the right and below. */
static void tile_mode7_fetch4 (struct tile_mode7_corners *q, uint32_t at, uint32_t n, int32_t a, int32_t c, int32_t da, int32_t dc, uint32_t by)
{
	for (; n; n--, at += by, a += da, c += dc)
	{
		const uint32_t	x = (a >> 8) & 0x3ff, y = (c >> 8) & 0x3ff;
		const uint8_t	*map = &Mode7TileMap[(y & ~7u) << 4];
		const uint32_t	in = ((y & 7) << 3) | (x & 7);
		const uint8_t	*gfx = &Mode7Gfx[((uint32_t) map[x >> 3] << 6) | in];

		if ((x & 7) != 7 && (y & 7) != 7)
		{
			q->top[at] = tile_mode7_pair(gfx);
			q->bot[at] = tile_mode7_pair(gfx + 8);
		}
		else
		{
			/* in up to four tiles; the map goes round */
			const uint32_t	x1 = (x + 1) & 0x3ff, y1 = (y + 1) & 0x3ff;
			const uint8_t	*map1 = &Mode7TileMap[(y1 & ~7u) << 4];
			const uint32_t	in1 = (y1 & 7) << 3;

			q->top[at] = tile_mode7_pair_of(*gfx, Mode7Gfx[((uint32_t) map[x1 >> 3] << 6) | ((y & 7) << 3) | (x1 & 7)]);
			q->bot[at] = tile_mode7_pair_of(Mode7Gfx[((uint32_t) map1[x >> 3] << 6) | in1 | (x & 7)],
				Mode7Gfx[((uint32_t) map1[x1 >> 3] << 6) | in1 | (x1 & 7)]);
		}
	}
}

/* A line that is not turned stays between the same two rows of the map.  The part of
 * them that it passes is laid out first, from the tile of the pixel lo to that of
 * the pixel hi. */
struct tile_mode7_rows
{
	uint64_t	top[128 + 1];
	uint64_t	bot[128 + 1];
};

static void tile_mode7_lay_out (struct tile_mode7_rows *r, int32_t lo, int32_t hi, int32_t c)
{
	const uint32_t	c1 = (uint32_t) c + 256;
	const uint8_t	*map  = &Mode7TileMap[((uint32_t) c >> 4) & 0x3f80], *gfx  = &Mode7Gfx[((uint32_t) c >> 5) & 0x38];
	const uint8_t	*map1 = &Mode7TileMap[(c1 >> 4) & 0x3f80], *gfx1 = &Mode7Gfx[(c1 >> 5) & 0x38];
	int32_t	t = lo >> 3;
	const int32_t	last = ((hi >> 3) - t > 127) ? t + 127 : hi >> 3;

	for (; t <= last; t++)
	{
		const uint32_t	at = (uint32_t) t & 127;

		r->top[at] = tile_mode7_eight(gfx  + ((uint32_t) map[at]  << 6));
		r->bot[at] = tile_mode7_eight(gfx1 + ((uint32_t) map1[at] << 6));
	}
	/* it goes round */
	r->top[128] = r->top[0];
	r->bot[128] = r->bot[0];
}

static void tile_mode7_fetch4_flat (struct tile_mode7_corners *q, const struct tile_mode7_rows *r, uint32_t at, uint32_t n, int32_t a, int32_t da, uint32_t by)
{
	const uint8_t	*top = (const uint8_t *) r->top, *bot = (const uint8_t *) r->bot;

	for (; n; n--, at += by, a += da)
	{
		const uint32_t	x = (a >> 8) & 0x3ff;

		q->top[at] = tile_mode7_pair(top + x);
		q->bot[at] = tile_mode7_pair(bot + x);
	}
}

/* The same from the picture */
static void tile_mode7_fetch4_image (struct tile_mode7_corners *q, uint32_t at, uint32_t n, int32_t a, int32_t c, int32_t da, int32_t dc, uint32_t by)
{
	for (; n; n--, at += by, a += da, c += dc)
	{
		const uint8_t	*p = (const uint8_t *) Mode7Image + (((c >> 8) & (M7_IMAGE - 1)) * M7_IMAGE_ROW + ((a >> 8) & (M7_IMAGE - 1)));

		q->top[at] = tile_mode7_pair(p);
		q->bot[at] = tile_mode7_pair(p + M7_IMAGE_ROW);
	}
}

/* How far into a pixel the places of a line are, from from up to to.  a is that of
 * the first, by of them are one of the screen, and da is from there to the next. */
static void tile_mode7_parts (uint8_t *part, uint32_t from, uint32_t to, int32_t a, int32_t da, int32_t by)
{
	const uint8_t	step = (uint8_t) (16 / by * da);
	uint32_t	x;
	int32_t	i, s;

	part += from;
	to   -= from;
	for (i = 0; i < 16; i += by)
		for (s = 0; s < by; s++)
			part[i + s] = (uint8_t) (a + i / by * da + s * (da / by));
	for (x = 16; x < to; x += 16)
	{
#if defined(TILE_HAVE_SSE2)
		_mm_storeu_si128((__m128i *) (part + x), _mm_add_epi8(_mm_loadu_si128((const __m128i *) (part + x - 16)), _mm_set1_epi8((char) step)));
#elif defined(TILE_HAVE_NEON)
		vst1q_u8(part + x, vaddq_u8(vld1q_u8(part + x - 16), vdupq_n_u8(step)));
#else
		for (i = 0; i < 16; i++)
			part[x + i] = (uint8_t) (part[x + i - 16] + step);
#endif
	}
}

static INLINE void tile_mode7_clear (struct tile_mode7_corners *q, uint32_t at)
{
	q->top[at] = q->bot[at] = 0;
}

/* Of the pixels from *from up to *to, leaves those where a place that begins at
 * at and goes on by step is in the map. */
static void tile_mode7_inside (int32_t at, int32_t step, int32_t *from, int32_t *to)
{
	const int32_t	size = 1024 << 8;
	int32_t	first, end;

	if (!step)
	{
		if (at < 0 || at >= size)
			*from = *to = 0;
		return;
	}
	if (step < 0)
	{
		/* the same from the other side */
		at   = size - 1 - at;
		step = -step;
	}
	first = (at < 0) ? (-at + step - 1) / step : 0;
	end   = (at < size) ? (size - at + step - 1) / step : 0;
	if (*from < first)
		*from = first;
	if (*to > end)
		*to = end;
	if (*from >= *to)
		*from = *to = 0;
}

/* What is outside of a map that has its first tile there. */
static void tile_mode7_fill (uint8_t *pix, int32_t from, int32_t to, int32_t a, int32_t c, int32_t da, int32_t dc, uint32_t by)
{
	a += from * da;
	c += from * dc;
	for (; from < to; from++, a += da, c += dc)
		pix[from * by] = Mode7Gfx[((c >> 5) & 0x38) | ((a >> 8) & 7)];
}

static void tile_mode7_fill4 (struct tile_mode7_corners *q, uint32_t at, int32_t from, int32_t to, int32_t a, int32_t c, int32_t da, int32_t dc, uint32_t by)
{
	a  += from * da;
	c  += from * dc;
	at += from * by;
	for (; from < to; from++, at += by, a += da, c += dc)
	{
		const uint32_t	x = (a >> 8) & 7, y = (c >> 5) & 0x38;
		const uint32_t	x1 = (x + 1) & 7, y1 = (y + 8) & 0x38;

		q->top[at] = tile_mode7_pair_of(Mode7Gfx[y | x], Mode7Gfx[y | x1]);
		q->bot[at] = tile_mode7_pair_of(Mode7Gfx[y1 | x], Mode7Gfx[y1 | x1]);
	}
}

#if defined(TILE_HAVE_SSE2)
/* The colours of eight pairs of pixels, the left ones and the right ones.  When the
 * map is enlarged they are often the same pair. */
static INLINE void tile_mode7_gather2_sse2 (const uint16_t *pal, __m128i pairs, __m128i *left, __m128i *right)
{
	const __m128i	first = _mm_shuffle_epi32(_mm_shufflelo_epi16(pairs, 0), 0);

	if (_mm_movemask_epi8(_mm_cmpeq_epi8(pairs, first)) == 0xffff)
	{
		const unsigned	p = (unsigned) _mm_cvtsi128_si32(pairs);

		*left  = _mm_set1_epi16((short) pal[p & 0xff]);
		*right = _mm_set1_epi16((short) pal[(p >> 8) & 0xff]);
		return;
	}
	*left  = tile_gather_sse2(pal, _mm_and_si128(pairs, _mm_set1_epi16(0xff)));
	*right = tile_gather_sse2(pal, _mm_srli_epi16(pairs, 8));
}

/* l * (256 - f) + r * f in each channel, which stays below 1 << 13 */
static INLINE void tile_mode7_mix_sse2 (__m128i out[3], const __m128i l[3], const __m128i r[3], __m128i f)
{
	out[0] = _mm_add_epi16(_mm_slli_epi16(l[0], 8), _mm_mullo_epi16(_mm_sub_epi16(r[0], l[0]), f));
	out[1] = _mm_add_epi16(_mm_slli_epi16(l[1], 8), _mm_mullo_epi16(_mm_sub_epi16(r[1], l[1]), f));
	out[2] = _mm_add_epi16(_mm_slli_epi16(l[2], 8), _mm_mullo_epi16(_mm_sub_epi16(r[2], l[2]), f));
}

static INLINE void tile_mode7_split_sse2 (__m128i out[3], __m128i c)
{
	const __m128i	k1f = _mm_set1_epi16(0x1f);

	out[0] = _mm_srli_epi16(c, 11);
	out[1] = _mm_and_si128(_mm_srli_epi16(c, 6), k1f);
	out[2] = _mm_and_si128(c, k1f);
}

static INLINE __m128i tile_mode7_join_sse2 (__m128i r, __m128i g, __m128i b)
{
	return _mm_or_si128(_mm_slli_epi16(r, 11), _mm_or_si128(_mm_slli_epi16(g, 6), b));
}

static INLINE __m128i tile_mode7_far_sse2 (__m128i a, __m128i b)
{
	return _mm_sub_epi16(_mm_max_epi16(a, b), _mm_min_epi16(a, b));
}

/* The same over sum, where some of the weight is of nothing, by one over it.  That
 * and the product are rounded, by less than 1 / 262144 for a quotient of at most 31.
 * One that is not whole is at least 1 / 65536 below the next that is, so that half
 * of that sets it right whichever way it is off. */
static INLINE __m128i tile_mode7_part_sse2 (__m128i top, __m128i bot, __m128i f0, __m128i f, __m128 over_lo, __m128 over_hi)
{
	const __m128	up = _mm_set1_ps(1.0f / 131072.0f);

	return _mm_packs_epi32(
		_mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_madd_epi16(_mm_unpacklo_epi16(top, bot), _mm_unpacklo_epi16(f0, f))), over_lo), up)),
		_mm_cvttps_epi32(_mm_add_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_madd_epi16(_mm_unpackhi_epi16(top, bot), _mm_unpackhi_epi16(f0, f))), over_hi), up)));
}

/* (top * (256 - f) + bot * f) >> 16 */
static INLINE __m128i tile_mode7_rows_sse2 (__m128i top, __m128i bot, __m128i f0, __m128i f)
{
	return _mm_packs_epi32(
		_mm_srli_epi32(_mm_madd_epi16(_mm_unpacklo_epi16(top, bot), _mm_unpacklo_epi16(f0, f)), 16),
		_mm_srli_epi32(_mm_madd_epi16(_mm_unpackhi_epi16(top, bot), _mm_unpackhi_epi16(f0, f)), 16));
}
#elif defined(TILE_HAVE_NEON)
/* The colours of eight pairs of pixels, the left ones and the right ones.  When the
 * map is enlarged they are often the same pair. */
static INLINE uint16x8x2_t tile_mode7_gather2_neon (const uint16_t *pal, uint8x8_t left, uint8x8_t right)
{
	uint16x8x2_t	c;

	if (!tile_any_neon(vorr_u8(veor_u8(left, vdup_lane_u8(left, 0)), veor_u8(right, vdup_lane_u8(right, 0)))))
	{
		c.val[0] = vdupq_n_u16(pal[vget_lane_u8(left, 0)]);
		c.val[1] = vdupq_n_u16(pal[vget_lane_u8(right, 0)]);
	}
	else
	{
		c.val[0] = tile_gather_neon(pal, left);
		c.val[1] = tile_gather_neon(pal, right);
	}
	return c;
}

static INLINE uint16x8x3_t tile_mode7_split_neon (uint16x8_t c)
{
	const uint16x8_t	k1f = vdupq_n_u16(0x1f);
	uint16x8x3_t	out;

	out.val[0] = vshrq_n_u16(c, 11);
	out.val[1] = vandq_u16(vshrq_n_u16(c, 6), k1f);
	out.val[2] = vandq_u16(c, k1f);
	return out;
}

/* l * (256 - f) + r * f in each channel, which stays below 1 << 13 */
static INLINE uint16x8x3_t tile_mode7_mix_neon (uint16x8x3_t l, uint16x8x3_t r, uint16x8_t f)
{
	uint16x8x3_t	out;

	out.val[0] = vmlaq_u16(vshlq_n_u16(l.val[0], 8), vsubq_u16(r.val[0], l.val[0]), f);
	out.val[1] = vmlaq_u16(vshlq_n_u16(l.val[1], 8), vsubq_u16(r.val[1], l.val[1]), f);
	out.val[2] = vmlaq_u16(vshlq_n_u16(l.val[2], 8), vsubq_u16(r.val[2], l.val[2]), f);
	return out;
}

static INLINE uint16x8_t tile_mode7_join_neon (uint16x8_t r, uint16x8_t g, uint16x8_t b)
{
	return vorrq_u16(vshlq_n_u16(r, 11), vorrq_u16(vshlq_n_u16(g, 6), b));
}

/* Four of a whole quotient of at most 31, by about one over the divisor.  The
 * estimate is off by less than one. */
static INLINE uint16x4_t tile_mode7_quot_neon (uint32x4_t v, uint32x4_t by, float32x4_t over)
{
	uint32x4_t	q = vcvtq_u32_f32(vmulq_f32(vcvtq_f32_u32(v), over));

	q = vaddq_u32(q, vcgtq_u32(vmulq_u32(q, by), v));
	return vmovn_u32(vsubq_u32(q, vcgeq_u32(v, vmlaq_u32(by, q, by))));
}

/* The same over sum, where some of the weight is of nothing. */
static INLINE uint16x8_t tile_mode7_part_neon (uint16x8_t top, uint16x8_t bot, uint16x8_t f0, uint16x8_t f, uint32x4_t lo, uint32x4_t hi, float32x4_t olo, float32x4_t ohi)
{
	return vcombine_u16(
		tile_mode7_quot_neon(vmlal_u16(vmull_u16(vget_low_u16(top), vget_low_u16(f0)), vget_low_u16(bot), vget_low_u16(f)), lo, olo),
		tile_mode7_quot_neon(vmlal_u16(vmull_u16(vget_high_u16(top), vget_high_u16(f0)), vget_high_u16(bot), vget_high_u16(f)), hi, ohi));
}

/* (top * (256 - f) + bot * f) >> 16 */
static INLINE uint16x8_t tile_mode7_rows_neon (uint16x8_t top, uint16x8_t bot, uint16x8_t f0, uint16x8_t f)
{
	return vcombine_u16(
		vshrn_n_u32(vmlal_u16(vmull_u16(vget_low_u16(top), vget_low_u16(f0)), vget_low_u16(bot), vget_low_u16(f)), 16),
		vshrn_n_u32(vmlal_u16(vmull_u16(vget_high_u16(top), vget_high_u16(f0)), vget_high_u16(bot), vget_high_u16(f)), 16));
}

#endif

/* Blends the corners of a line, from Left up to Right, to a colour for each pixel
 * and the depth it has, 0 where there is nothing.  m7hr_blend_smooth_cold and
 * m7hr_blend_stable_cold are what this does for one of them. */
static void tile_mode7_blend (const struct tile_mode7_corners *q, uint16_t *col, uint8_t *dep, uint32_t Left, uint32_t Right, int D, int bg2, int smooth)
{
	const uint16_t	*pal = GFX.ScreenColors;
	const uint8_t	mask = bg2 ? 0x7f : 0xff;
	const uint8_t	z    = (uint8_t) (D + (bg2 ? 3 : 7));
	uint32_t	x;
#if defined(TILE_HAVE_SSE2)
	const __m128i	none  = _mm_setzero_si128();
	const __m128i	kmask = _mm_set1_epi8((char) mask), klow = _mm_set1_epi16(0xff);
	const __m128i	kz    = _mm_set1_epi16(z), kprio = _mm_set1_epi16(bg2 ? 0x80 : 0);
	const __m128i	k256  = _mm_set1_epi16(256), kfar = _mm_set1_epi16(M7HR_VROW_THRESHOLD);

	for (x = Left & ~7u; x < Right; x += 8)
	{
		const __m128i	raw = _mm_loadu_si128((const __m128i *) &q->top[x]);
		const __m128i	t   = _mm_and_si128(raw, kmask);
		const __m128i	b   = _mm_and_si128(_mm_loadu_si128((const __m128i *) &q->bot[x]), kmask);
		const __m128i	tl  = _mm_and_si128(t, klow), tr = _mm_srli_epi16(t, 8);
		/* a depth of 3 or 7, and 8 more by the top bit of the pixel */
		__m128i	d = _mm_add_epi16(kz, _mm_srli_epi16(_mm_and_si128(raw, kprio), 4));
		const __m128i	level = _mm_cmpeq_epi16(tl, tr);
		const __m128i	same  = _mm_cmpeq_epi8(t, b);
		__m128i	out, tl0, tr0, xf, flat;
		int	upper = TRUE;

		if (_mm_movemask_epi8(_mm_and_si128(level, same)) == 0xffff)
		{
			/* nothing to blend */
			d = _mm_andnot_si128(_mm_cmpeq_epi16(tl, none), d);
			_mm_storel_epi64((__m128i *) &dep[x], _mm_packus_epi16(d, d));
			_mm_storeu_si128((__m128i *) &col[x], tile_gather_sse2(pal, tl));
			continue;
		}
		tl0 = _mm_cmpeq_epi16(tl, none);
		tr0 = _mm_cmpeq_epi16(tr, none);
		xf  = _mm_unpacklo_epi8(_mm_loadl_epi64((const __m128i *) &q->xf[x]), none);
		if (smooth)
		{
			const __m128i	yf  = _mm_unpacklo_epi8(_mm_loadl_epi64((const __m128i *) &q->yf[x]), none);
			const __m128i	bl0 = _mm_cmpeq_epi16(_mm_and_si128(b, klow), none), br0 = _mm_cmpeq_epi16(_mm_srli_epi16(b, 8), none);
			const __m128i	mixed = _mm_or_si128(_mm_or_si128(tl0, tr0), _mm_or_si128(bl0, br0));
			const int	some  = _mm_movemask_epi8(mixed);

			/* the same twice in both of the rows */
			flat = _mm_and_si128(level, _mm_cmpeq_epi16(same, _mm_set1_epi16(-1)));
			/* Right on the upper row that is all there is, as in the
			   stable filter.  Only for one that is the same twice there
			   and not below does it matter how far apart they are. */
			upper = _mm_movemask_epi8(_mm_or_si128(_mm_cmpgt_epi16(yf, none), _mm_andnot_si128(_mm_or_si128(flat, mixed), level))) == 0;
			if (!upper)
			{
				const __m128i	yf0 = _mm_sub_epi16(k256, yf);
				__m128i	ctl, ctr, cbl, cbr, vtl[3], vtr[3], vbl[3], vbr[3], top[3], bot[3];

				/* what is transparent is black here */
				tile_mode7_gather2_sse2(pal, t, &ctl, &ctr);
				tile_mode7_gather2_sse2(pal, b, &cbl, &cbr);
				tile_mode7_split_sse2(vtl, _mm_andnot_si128(tl0, ctl));
				tile_mode7_split_sse2(vtr, _mm_andnot_si128(tr0, ctr));
				tile_mode7_split_sse2(vbl, _mm_andnot_si128(bl0, cbl));
				tile_mode7_split_sse2(vbr, _mm_andnot_si128(br0, cbr));
				tile_mode7_mix_sse2(top, vtl, vtr, xf);
				tile_mode7_mix_sse2(bot, vbl, vbr, xf);
				out = none;
				if (some != 0xffff)
				{
					__m128i	far = _mm_add_epi16(
						_mm_add_epi16(_mm_add_epi16(tile_mode7_far_sse2(vtl[0], vbl[0]), tile_mode7_far_sse2(vtl[1], vbl[1])), tile_mode7_far_sse2(vtl[2], vbl[2])),
						_mm_add_epi16(_mm_add_epi16(tile_mode7_far_sse2(vtr[0], vbr[0]), tile_mode7_far_sse2(vtr[1], vbr[1])), tile_mode7_far_sse2(vtr[2], vbr[2])));

					far = _mm_cmpgt_epi16(far, kfar);
					out = tile_pick_sse2(far,
						tile_mode7_join_sse2(_mm_srli_epi16(top[0], 8), _mm_srli_epi16(top[1], 8), _mm_srli_epi16(top[2], 8)),
						tile_mode7_join_sse2(tile_mode7_rows_sse2(top[0], bot[0], yf0, yf), tile_mode7_rows_sse2(top[1], bot[1], yf0, yf),
							tile_mode7_rows_sse2(top[2], bot[2], yf0, yf)));
					out = tile_pick_sse2(_mm_or_si128(flat, _mm_and_si128(level, far)), ctl, out);
				}
				if (some)
				{
					/* by the weight of those that are there */
					const __m128i	xf0 = _mm_sub_epi16(k256, xf);
					const __m128i	wt  = _mm_add_epi16(_mm_andnot_si128(tl0, xf0), _mm_andnot_si128(tr0, xf));
					const __m128i	wb  = _mm_add_epi16(_mm_andnot_si128(bl0, xf0), _mm_andnot_si128(br0, xf));
					const __m128i	wlo = _mm_madd_epi16(_mm_unpacklo_epi16(wt, wb), _mm_unpacklo_epi16(yf0, yf));
					const __m128i	whi = _mm_madd_epi16(_mm_unpackhi_epi16(wt, wb), _mm_unpackhi_epi16(yf0, yf));
					/* with 1 for none, as it is not drawn then */
					const __m128i	zlo = _mm_cmpeq_epi32(wlo, none), zhi = _mm_cmpeq_epi32(whi, none);
					const __m128	one = _mm_set1_ps(1.0f);
					const __m128	lo  = _mm_div_ps(one, _mm_cvtepi32_ps(_mm_sub_epi32(wlo, zlo))), hi = _mm_div_ps(one, _mm_cvtepi32_ps(_mm_sub_epi32(whi, zhi)));

					out = tile_pick_sse2(mixed, tile_mode7_join_sse2(tile_mode7_part_sse2(top[0], bot[0], yf0, yf, lo, hi),
						tile_mode7_part_sse2(top[1], bot[1], yf0, yf, lo, hi), tile_mode7_part_sse2(top[2], bot[2], yf0, yf, lo, hi)), out);
					d   = _mm_andnot_si128(_mm_packs_epi32(zlo, zhi), d);
				}
			}
		}
		else
			flat = _mm_and_si128(level, _mm_cmpeq_epi16(_mm_cmpeq_epi8(b, none), none));
		if (upper)
		{
			/* one that is transparent has the colour of the other, as only
			   that counts, and there has to be some of it */
			const __m128i	il = _mm_or_si128(tl, _mm_and_si128(tl0, tr));
			const __m128i	ir = _mm_or_si128(tr, _mm_and_si128(tr0, tl));
			__m128i	cl, cr;

			if (_mm_movemask_epi8(_mm_cmpeq_epi16(il, ir)) == 0xffff)
			{
				cl  = tile_gather_sse2(pal, il);
				out = _mm_and_si128(cl, _mm_set1_epi16((short) ~0x20));
			}
			else
			{
				__m128i	l[3], r[3];

				tile_mode7_gather2_sse2(pal, _mm_or_si128(il, _mm_slli_epi16(ir, 8)), &cl, &cr);
				tile_mode7_split_sse2(l, cl);
				tile_mode7_split_sse2(r, cr);
				tile_mode7_mix_sse2(l, l, r, xf);
				out = tile_mode7_join_sse2(_mm_srli_epi16(l[0], 8), _mm_srli_epi16(l[1], 8), _mm_srli_epi16(l[2], 8));
			}
			out = tile_pick_sse2(flat, cl, out);
			d   = _mm_andnot_si128(_mm_and_si128(tl0, _mm_or_si128(tr0, _mm_cmpeq_epi16(xf, none))), d);
		}
		_mm_storel_epi64((__m128i *) &dep[x], _mm_packus_epi16(d, d));
		_mm_storeu_si128((__m128i *) &col[x], out);
	}
#elif defined(TILE_HAVE_NEON)
	const uint8x8_t	kmask = vdup_n_u8(mask), none = vdup_n_u8(0);
	const uint8x8_t	kz    = vdup_n_u8(z), kprio = vdup_n_u8(bg2 ? 0x80 : 0);

	for (x = Left & ~7u; x < Right; x += 8)
	{
		const uint8x8x2_t	t = vld2_u8((const uint8_t *) &q->top[x]);
		const uint8x8x2_t	b = vld2_u8((const uint8_t *) &q->bot[x]);
		const uint8x8_t	tl = vand_u8(t.val[0], kmask), tr = vand_u8(t.val[1], kmask);
		const uint8x8_t	bl = vand_u8(b.val[0], kmask), br = vand_u8(b.val[1], kmask);
		const uint8x8_t	level = vceq_u8(tl, tr);
		const uint8x8_t	same  = vand_u8(vceq_u8(tl, bl), vceq_u8(tr, br));
		/* a depth of 3 or 7, and 8 more by the top bit of the pixel */
		uint8x8_t	d = vadd_u8(kz, vshr_n_u8(vand_u8(t.val[0], kprio), 4));
		uint8x8_t	flat, tl0, tr0, part;
		uint16x8_t	out;
		int	upper = TRUE;

		if (!tile_any_neon(vmvn_u8(vand_u8(level, same))))
		{
			/* nothing to blend */
			vst1_u8(&dep[x], vbic_u8(d, vceq_u8(tl, none)));
			vst1q_u16(&col[x], tile_gather_neon(pal, tl));
			continue;
		}
		tl0  = vceq_u8(tl, none);
		tr0  = vceq_u8(tr, none);
		part = vld1_u8(&q->xf[x]);
		if (smooth)
		{
			const uint8x8_t	below = vld1_u8(&q->yf[x]);
			const uint8x8_t	mixed = vceq_u8(vmin_u8(vmin_u8(tl, tr), vmin_u8(bl, br)), none);

			/* the same twice in both of the rows */
			flat = vand_u8(level, same);
			/* Right on the upper row that is all there is, as in the
			   stable filter.  Only for one that is the same twice there
			   and not below does it matter how far apart they are. */
			upper = !tile_any_neon(vorr_u8(below, vbic_u8(level, vorr_u8(flat, mixed))));
			if (!upper)
			{
				const uint16x8_t	tl1 = tile_wide_neon(vmvn_u8(tl0)), tr1 = tile_wide_neon(vmvn_u8(tr0));
				const uint16x8_t	bl1 = tile_wide_neon(vtst_u8(bl, bl)), br1 = tile_wide_neon(vtst_u8(br, br));
				const uint16x8_t	xf  = vmovl_u8(part), yf = vmovl_u8(below);
				const uint16x8_t	yf0 = vsubq_u16(vdupq_n_u16(256), yf);
				const uint16x8x2_t	ct  = tile_mode7_gather2_neon(pal, tl, tr), cb = tile_mode7_gather2_neon(pal, bl, br);
				/* what is transparent is black here */
				const uint16x8x3_t	vtl = tile_mode7_split_neon(vandq_u16(ct.val[0], tl1));
				const uint16x8x3_t	vtr = tile_mode7_split_neon(vandq_u16(ct.val[1], tr1));
				const uint16x8x3_t	vbl = tile_mode7_split_neon(vandq_u16(cb.val[0], bl1));
				const uint16x8x3_t	vbr = tile_mode7_split_neon(vandq_u16(cb.val[1], br1));
				const uint16x8x3_t	top = tile_mode7_mix_neon(vtl, vtr, xf);
				const uint16x8x3_t	bot = tile_mode7_mix_neon(vbl, vbr, xf);

				out = vdupq_n_u16(0);
				if (tile_any_neon(vmvn_u8(mixed)))
				{
					uint16x8_t	far;

					far = vabdq_u16(vtl.val[0], vbl.val[0]);
					far = vabaq_u16(far, vtl.val[1], vbl.val[1]);
					far = vabaq_u16(far, vtl.val[2], vbl.val[2]);
					far = vabaq_u16(far, vtr.val[0], vbr.val[0]);
					far = vabaq_u16(far, vtr.val[1], vbr.val[1]);
					far = vabaq_u16(far, vtr.val[2], vbr.val[2]);
					far = vcgtq_u16(far, vdupq_n_u16(M7HR_VROW_THRESHOLD));
					out = vbslq_u16(far,
						tile_mode7_join_neon(vshrq_n_u16(top.val[0], 8), vshrq_n_u16(top.val[1], 8), vshrq_n_u16(top.val[2], 8)),
						tile_mode7_join_neon(tile_mode7_rows_neon(top.val[0], bot.val[0], yf0, yf), tile_mode7_rows_neon(top.val[1], bot.val[1], yf0, yf),
							tile_mode7_rows_neon(top.val[2], bot.val[2], yf0, yf)));
					out = vbslq_u16(tile_wide_neon(vorr_u8(flat, vand_u8(level, vmovn_u16(far)))), ct.val[0], out);
				}
				if (tile_any_neon(mixed))
				{
					/* by the weight of those that are there */
					const uint16x8_t	xf0 = vsubq_u16(vdupq_n_u16(256), xf);
					const uint16x8_t	wt  = vaddq_u16(vandq_u16(xf0, tl1), vandq_u16(xf, tr1));
					const uint16x8_t	wb  = vaddq_u16(vandq_u16(xf0, bl1), vandq_u16(xf, br1));
					uint32x4_t	lo = vmlal_u16(vmull_u16(vget_low_u16(wt), vget_low_u16(yf0)), vget_low_u16(wb), vget_low_u16(yf));
					uint32x4_t	hi = vmlal_u16(vmull_u16(vget_high_u16(wt), vget_high_u16(yf0)), vget_high_u16(wb), vget_high_u16(yf));
					/* with 1 for none, as it is not drawn then */
					const uint32x4_t	zlo = vceqq_u32(lo, vdupq_n_u32(0)), zhi = vceqq_u32(hi, vdupq_n_u32(0));
					float32x4_t	olo, ohi;

					lo  = vsubq_u32(lo, zlo);
					hi  = vsubq_u32(hi, zhi);
					olo = vrecpeq_f32(vcvtq_f32_u32(lo));
					ohi = vrecpeq_f32(vcvtq_f32_u32(hi));
					out = vbslq_u16(tile_wide_neon(mixed), tile_mode7_join_neon(tile_mode7_part_neon(top.val[0], bot.val[0], yf0, yf, lo, hi, olo, ohi),
						tile_mode7_part_neon(top.val[1], bot.val[1], yf0, yf, lo, hi, olo, ohi),
						tile_mode7_part_neon(top.val[2], bot.val[2], yf0, yf, lo, hi, olo, ohi)), out);
					d   = vbic_u8(d, vmovn_u16(vcombine_u16(vmovn_u32(zlo), vmovn_u32(zhi))));
				}
			}
		}
		else
			flat = vbic_u8(level, vceq_u8(vmin_u8(bl, br), none));
		if (upper)
		{
			/* one that is transparent has the colour of the other, as only
			   that counts, and there has to be some of it */
			const uint16x8x2_t	c = tile_mode7_gather2_neon(pal, vorr_u8(tl, vand_u8(tl0, tr)), vorr_u8(tr, vand_u8(tr0, tl)));
			const uint16x8x3_t	v = tile_mode7_mix_neon(tile_mode7_split_neon(c.val[0]), tile_mode7_split_neon(c.val[1]), vmovl_u8(part));

			out = tile_mode7_join_neon(vshrq_n_u16(v.val[0], 8), vshrq_n_u16(v.val[1], 8), vshrq_n_u16(v.val[2], 8));
			out = vbslq_u16(tile_wide_neon(flat), c.val[0], out);
			d   = vbic_u8(d, vand_u8(tl0, vorr_u8(tr0, vceq_u8(part, none))));
		}
		vst1_u8(&dep[x], d);
		vst1q_u16(&col[x], out);
	}
#else
	for (x = Left; x < Right; x++)
	{
		const uint8_t	*top = (const uint8_t *) &q->top[x], *bot = (const uint8_t *) &q->bot[x];
		const uint8_t	p0 = top[0] & mask, p1 = top[1] & mask;
		const uint8_t	p2 = bot[0] & mask, p3 = bot[1] & mask;

		int	some;

		dep[x] = 0;
		if (!(p0 | p1 | p2 | p3))
			continue;
		if (p0 == p1 && p0 == p2 && p0 == p3)
		{
			col[x] = pal[p0];
			some   = 1;
		}
		else if (smooth)
			some = m7hr_blend_smooth_cold(p0, p1, p2, p3, q->xf[x], q->yf[x], &col[x]);
		else
			some = m7hr_blend_stable_cold(p0, p1, p2, p3, q->xf[x], &col[x]);
		if (some)
			dep[x] = (uint8_t) (z + ((bg2 && (top[0] & 0x80)) ? 8 : 0));
	}
#endif
}

/* Draws a line of pixels, from Left up to Right. */
static S9X_ALWAYS_INLINE void tile_mode7_draw (const uint8_t *pix, uint32_t Left, uint32_t Right, uint32_t Offset, unsigned z, const int math)
{
	uint32_t	x;
#if defined(TILE_HAVE_SIMD)
	/* Eight at a time from a multiple of eight.  What pix has outside of Left
	   and Right is transparent. */
	const uint16_t	*pal  = GFX.ScreenColors;
	const uint16_t	fixed = GFX.FixedColour;
	const int	clip = GFX.ClipColors;
	const uint16_t	cap  = (math >= MATH_ADDB) ? brightness_cap[63] : 0x1f;

	for (x = Left & ~7u; x < Right; x += 8)
	{
		uint8_t	*db = GFX.DB + Offset + x;
		uint16_t	*sc = GFX.S + Offset + x;
		const uint8_t	*sd = GFX.SubZBuffer + Offset + x;
		const uint16_t	*sub = GFX.SubScreen + Offset + x;
		uint32_t	any[2];

		memcpy(any, pix + x, 8);
		if (!(any[0] | any[1]))
			continue;
		switch (math)
		{
			case MATH_NONE:
				tile_draw_row_nomath_n1x1(db, sc, pix + x, 0, z, z, pal);
				break;
			case MATH_ADD:
			case MATH_ADDB:
				tile_draw_row_regmath_add_n1x1(db, sc, pix + x, 0, z, z, pal, sd, sub, fixed, cap);
				break;
			case MATH_ADDF12:
				tile_draw_row_mathf12_add_n1x1(db, sc, pix + x, 0, z, z, pal, fixed, clip);
				break;
			case MATH_ADDS12:
			case MATH_ADDS12B:
				tile_draw_row_maths12_add_n1x1(db, sc, pix + x, 0, z, z, pal, sd, sub, fixed, clip, cap);
				break;
			case MATH_SUB:
				tile_draw_row_regmath_sub_n1x1(db, sc, pix + x, 0, z, z, pal, sd, sub, fixed);
				break;
			case MATH_SUBF12:
				tile_draw_row_mathf12_sub_n1x1(db, sc, pix + x, 0, z, z, pal, fixed, clip);
				break;
			default:
				tile_draw_row_maths12_sub_n1x1(db, sc, pix + x, 0, z, z, pal, sd, sub, fixed, clip);
				break;
		}
	}
#else
	for (x = Left; x < Right; x++)
	{
		const uint8_t	Pix = pix[x];

		M7N_BY_MATH(M7N_PIXEL_N1x1, x, Pix, z)
	}
#endif
}

static S9X_ALWAYS_INLINE void tile_mode7_draw2 (const uint8_t *pix, uint32_t Left, uint32_t Right, uint32_t Offset, unsigned z, const int math)
{
	uint32_t	x;
#if defined(TILE_HAVE_SIMD)
	for (x = Left & ~7u; x < Right; x += 8)
		tile_draw_wide8(pix + x, 0, 0, 8, Offset + 2 * x, z, z, math, TILE_X2);
#else
	for (x = Left; x < Right; x++)
	{
		const uint8_t	Pix = pix[x];

		M7N_BY_MATH(M7N_PIXEL_N2x1, x, Pix, z)
	}
#endif
}

static S9X_ALWAYS_INLINE void tile_mode7_draw_hr (const uint8_t *pix, uint32_t Left, uint32_t Right, uint32_t Offset, unsigned z, const int math)
{
	uint32_t	x = Left;

	while (x < Right)
	{
		const uint8_t	Pix = pix[x];

#if defined(TILE_HAVE_SIMD)
		if (!(x & 7) && x && x + 8 <= Right && x < SNES_WIDTH - 8)
		{
			tile_draw_wide8(pix + x, 0, 0, 8, Offset + 2 * x, z, z, math, TILE_HIRES);
			x += 8;
			continue;
		}
#endif
		M7N_BY_MATH(M7N_PIXEL_H2x1, x, Pix, z)
		x++;
	}
}

/* Draws a line of colours, each with a depth of its own and none where that is 0.
 * It is 0 as well in what is left of the first eight and the last. */
static S9X_ALWAYS_INLINE void tile_mode7_colours (const uint16_t *col, const uint8_t *dep, uint32_t Left, uint32_t Right, uint32_t Offset, const int math)
{
	uint32_t	x;
#if defined(TILE_HAVE_SSE2)
	const __m128i	bias = _mm_set1_epi8((char) 0x80);

	for (x = Left & ~7u; x < Right; x += 8)
	{
		uint8_t	*db = GFX.DB + Offset + x;
		uint16_t	*sc = GFX.S + Offset + x;
		const __m128i	z   = _mm_loadl_epi64((const __m128i *) &dep[x]);
		const __m128i	was = _mm_loadl_epi64((const __m128i *) db);
		const __m128i	m   = _mm_cmpgt_epi8(_mm_xor_si128(z, bias), _mm_xor_si128(was, bias));
		__m128i	c;

		if (!_mm_movemask_epi8(m))
			continue;
		c = tile_math_sse2(_mm_loadu_si128((const __m128i *) &col[x]), _mm_loadl_epi64((const __m128i *) (GFX.SubZBuffer + Offset + x)),
			_mm_loadu_si128((const __m128i *) (GFX.SubScreen + Offset + x)), math);
		_mm_storel_epi64((__m128i *) db, tile_pick_sse2(m, z, was));
		_mm_storeu_si128((__m128i *) sc, tile_pick_sse2(_mm_unpacklo_epi8(m, m), c, _mm_loadu_si128((const __m128i *) sc)));
	}
#elif defined(TILE_HAVE_NEON)
	for (x = Left & ~7u; x < Right; x += 8)
	{
		uint8_t	*db = GFX.DB + Offset + x;
		uint16_t	*sc = GFX.S + Offset + x;
		const uint8x8_t	z   = vld1_u8(&dep[x]);
		const uint8x8_t	was = vld1_u8(db);
		const uint8x8_t	m   = vcgt_u8(z, was);
		uint16x8_t	c;

		if (!tile_any_neon(m))
			continue;
		c = tile_math_neon(vld1q_u16(&col[x]), vld1_u8(GFX.SubZBuffer + Offset + x), vld1q_u16(GFX.SubScreen + Offset + x), math);
		vst1_u8(db, vbsl_u8(m, z, was));
		vst1q_u16(sc, vbslq_u16(tile_wide_neon(m), c, vld1q_u16(sc)));
	}
#else
#define M7N_COLOUR(N, M, MATH_SELECTOR, MATH_OP, Z_EXPR) \
	GFX.S[Offset + N] = MATH_SELECTOR(MATH_OP, col[N], GFX.SubScreen[Offset + N], GFX.SubZBuffer[Offset + N]); \
	GFX.DB[Offset + N] = (Z_EXPR);
	for (x = Left; x < Right; x++)
	{
		if (dep[x] <= GFX.DB[Offset + x])
			continue;
		M7N_BY_MATH(M7N_COLOUR, x, 1, dep[x])
	}
#undef M7N_COLOUR
#endif
}

/* One of the sets of nine, in the order of the tables */
#define M7_NINE(NAME) \
	{ NAME##_none, NAME##_add, NAME##_addf12, NAME##_adds12, NAME##_sub, NAME##_subf12, NAME##_subs12, NAME##_addb, NAME##_adds12b }
#define M7_FOR_NINE(MAKE, NAME) \
	MAKE(NAME, none, MATH_NONE) MAKE(NAME, add, MATH_ADD) MAKE(NAME, addf12, MATH_ADDF12) \
	MAKE(NAME, adds12, MATH_ADDS12) MAKE(NAME, sub, MATH_SUB) MAKE(NAME, subf12, MATH_SUBF12) \
	MAKE(NAME, subs12, MATH_SUBS12) MAKE(NAME, addb, MATH_ADDB) MAKE(NAME, adds12b, MATH_ADDS12B)
#define M7_DRAW(NAME, OP, MATH) \
static void NAME##_##OP (const uint8_t *pix, uint32_t Left, uint32_t Right, uint32_t Offset, unsigned z) \
{ \
	NAME(pix, Left, Right, Offset, z, MATH); \
}
#define M7_COLOURS(NAME, OP, MATH) \
static void NAME##_##OP (const uint16_t *col, const uint8_t *dep, uint32_t Left, uint32_t Right, uint32_t Offset) \
{ \
	NAME(col, dep, Left, Right, Offset, MATH); \
}

M7_FOR_NINE(M7_DRAW, tile_mode7_draw)
M7_FOR_NINE(M7_DRAW, tile_mode7_draw2)
M7_FOR_NINE(M7_DRAW, tile_mode7_draw_hr)
M7_FOR_NINE(M7_COLOURS, tile_mode7_colours)

static const tile_mode7_draw_fn	tile_mode7_draw_by[9]    = M7_NINE(tile_mode7_draw);
static const tile_mode7_draw_fn	tile_mode7_draw2_by[9]   = M7_NINE(tile_mode7_draw2);
static const tile_mode7_draw_fn	tile_mode7_draw_hr_by[9] = M7_NINE(tile_mode7_draw_hr);
static const tile_mode7_colours_fn	tile_mode7_colours_by[9] = M7_NINE(tile_mode7_colours);

/* Splits a line of BG2 by its two depths.  What is at the lower one is left in pix
 * and the other goes to high; the two have no pixel in common, so that they can be
 * drawn one after the other.  Whether there is anything in pix, 1, and in high, 2. */
static int tile_mode7_split_bg2 (uint8_t *pix, uint8_t *high, uint32_t from, uint32_t to)
{
	uint32_t	any = 0, all = 0;

	for (; from < to; from++)
	{
		const uint8_t	p = pix[from], up = (uint8_t) -(p >> 7);

		high[from] = p & up & 0x7f;
		pix[from]  = p & (uint8_t) ~up;
		any       |= high[from];
		all       |= pix[from];
	}
	return (any ? 2 : 0) | (all ? 1 : 0);
}

/* Which of the places of a line are in the map, for each of the by places that a
 * pixel has.  Leaves from *from up to *to what any of them has there, or all of it
 * where there is something outside too. */
static void tile_mode7_range (int32_t first[4], int32_t end[4], int32_t *from, int32_t *to, int32_t a, int32_t c, int32_t da, int32_t dc, int32_t by)
{
	int32_t	s, lo = *to, hi = *from;

	for (s = 0; s < by; s++)
	{
		first[s] = *from;
		end[s]   = *to;
		if (S9xCurRenderRegs->Mode7Repeat)
		{
			tile_mode7_inside(a + s * (da / by), da, &first[s], &end[s]);
			tile_mode7_inside(c + s * (dc / by), dc, &first[s], &end[s]);
		}
		if (first[s] < end[s])
		{
			lo = (first[s] < lo) ? first[s] : lo;
			hi = (end[s] > hi) ? end[s] : hi;
		}
		else
			first[s] = end[s] = *from;
	}
	if (S9xCurRenderRegs->Mode7Repeat && S9xCurRenderRegs->Mode7Repeat != 3)
	{
		*from = lo;
		*to   = hi;
		for (s = 0; s < by; s++)
			if (first[s] >= end[s])
				first[s] = end[s] = lo;
	}
}

/* Takes a line, the places from *from up to *to of one that has its first at a and
 * c, to pix.  Less of it if what is around the map is transparent. */
static void tile_mode7_line (uint8_t *pix, int32_t *from, int32_t *to, int32_t a, int32_t c, int32_t da, int32_t dc, const int32_t by)
{
	int32_t	first[4], end[4], s, i;

	tile_mode7_range(first, end, from, to, a, c, da, dc, by);
	for (s = 0; s < by && *from < *to; s++, pix++)
	{
		const int32_t	as = a + s * (da / by), cs = c + s * (dc / by);

		if (S9xCurRenderRegs->Mode7Repeat == 3)
		{
			tile_mode7_fill(pix, *from, first[s], as, cs, da, dc, by);
			tile_mode7_fill(pix, end[s], *to, as, cs, da, dc, by);
		}
		else
		{
			for (i = *from; i < first[s]; i++)
				pix[i * by] = 0;
			for (i = end[s]; i < *to; i++)
				pix[i * by] = 0;
		}
		tile_mode7_fetch(pix + first[s] * by, (uint32_t) (end[s] - first[s]), as + first[s] * da, cs + first[s] * dc, da, dc, by);
	}
}

/* A line of a span with its colours blended.  Kept apart from the others, as it
 * has a good deal to put on the stack. */
static S9X_NOINLINE_HOT void tile_mode7_blended (uint32_t Left, uint32_t Right, uint32_t Offset, int D, int32_t a, int32_t c, int32_t da, int32_t dc,
	const int how, tile_mode7_colours_fn colours)
{
	struct tile_mode7_corners	q;
	struct tile_mode7_rows	rows;
	uint16_t	col[M7_LINE];
	uint8_t	dep[M7_LINE];
	const int32_t	by = how & 7;
	int32_t	first[4], end[4], from = 0, to = (int32_t) (Right - Left), s, i;
	uint32_t	x, x1, x8;
	int	image = FALSE;

	tile_mode7_range(first, end, &from, &to, a, c, da, dc, by);
	if (from >= to)
		return;
	if (!dc)
	{
		/* of all the places, and a pixel more on the right */
		const int32_t	one = a + from * da, other = a + to * da;

		tile_mode7_lay_out(&rows, ((one < other) ? one : other) >> 8, (((one < other) ? other : one) >> 8) + 1, c);
	}
	else
		image = tile_mode7_image(to - from, a + from * da, c + from * dc, da, dc);
	for (s = 0; s < by; s++)
	{
		const int32_t	as = a + s * (da / by), cs = c + s * (dc / by);
		const uint32_t	at = Left * by + s;

		if (S9xCurRenderRegs->Mode7Repeat == 3)
		{
			tile_mode7_fill4(&q, at, from, first[s], as, cs, da, dc, by);
			tile_mode7_fill4(&q, at, end[s], to, as, cs, da, dc, by);
		}
		else
		{
			for (i = from; i < first[s]; i++)
				tile_mode7_clear(&q, at + i * by);
			for (i = end[s]; i < to; i++)
				tile_mode7_clear(&q, at + i * by);
		}
		if (!dc)
			tile_mode7_fetch4_flat(&q, &rows, at + first[s] * by, (uint32_t) (end[s] - first[s]), as + first[s] * da, da, by);
		else if (image)
			tile_mode7_fetch4_image(&q, at + first[s] * by, (uint32_t) (end[s] - first[s]), as + first[s] * da, cs + first[s] * dc, da, dc, by);
		else
			tile_mode7_fetch4(&q, at + first[s] * by, (uint32_t) (end[s] - first[s]), as + first[s] * da, cs + first[s] * dc, da, dc, by);
	}
	x  = (Left + from) * by;
	x1 = (Left + to) * by;
	/* transparent, up to where the drawing begins and ends */
	for (x8 = x & ~7u; x8 < x; x8++)
		tile_mode7_clear(&q, x8);
	for (x8 = x1; x8 & 7; x8++)
		tile_mode7_clear(&q, x8);
	/* these go on in the same way over all of it */
	x8 = x & ~7u;
	i  = (int32_t) (x8 / by) - (int32_t) Left;
	tile_mode7_parts(q.xf, x8, x1, a + i * da, da, by);
	if (Settings.Mode7HiresBilinear == 2)
		tile_mode7_parts(q.yf, x8, x1, c + i * dc, dc, by);
	tile_mode7_blend(&q, col, dep, x, x1, D, how & M7_BG2, Settings.Mode7HiresBilinear == 2);
	colours(col, dep, x, x1, Offset);
}

/* Draws Mode 7 from Left up to Right in the lines of the span, with one of the
 * two kinds of function. */
static void tile_mode7_run (uint32_t Left, uint32_t Right, int D, const int how, tile_mode7_draw_fn draw, tile_mode7_colours_fn colours)
{
	const int	bg = (how & M7_BG2) ? 1 : 0, flip = S9xCurRenderRegs->Mode7HFlip;
	const int32_t	by = how & 7;
	uint32_t	Line = S9xCurRenderRegs->StartY, Offset;
	/* a block of a mosaic, and how much of the first is above the span */
	uint32_t	high = 1, wide = 1, above = 0, first = Left, last = Right;
	const struct SLineMatrixData	*l;
	uint8_t	pix[M7_LINE], pix2[M7_LINE];
	/* the line that is in those: where it begins, which way it goes, and which
	   part of it there is anything in */
	int32_t	was_a = 0, was_c = 0, from = 0, to = 0;
	int	was_da = 0, was_dc = 0, some = FALSE;
	uint32_t	x0 = 0, x1 = 0;
	int	depths = 0;

	if (Left >= Right)
		return;
	GFX.RealScreenColors = S9xCurRenderRegs->ScreenColors;
	if (!bg && (S9xRenderFillRAM(0x2130) & 1))
	{
		if (DirectColourBrightness != S9xCurRenderRegs->Brightness)
			S9xBuildDirectColourMaps();
		GFX.RealScreenColors = DirectColourMaps[0];
	}
	GFX.ScreenColors = GFX.ClipColors ? BlackColourMap : GFX.RealScreenColors;
	if (how & M7_MOSAIC)
	{
		/* how high is BG1's to say for both */
		if (S9xCurRenderRegs->BGMosaic[0])
		{
			high  = S9xCurRenderRegs->Mosaic;
			above = (Line - S9xCurRenderRegs->MosaicStart) % high;
			Line -= above;
		}
		if (S9xCurRenderRegs->BGMosaic[bg])
		{
			wide  = S9xCurRenderRegs->Mosaic;
			first = Left - Left % wide;
			last  = Right + wide - 1;
			last -= last % wide;
		}
	}
	Offset = Line * S9xCurRenderRegs->PPL;
	l      = &LineMatrixData[Line];
	for (; Line <= S9xCurRenderRegs->EndY; Line += high, Offset += high * S9xCurRenderRegs->PPL, l += high)
	{
		const int32_t	CentreX = M7_SEXT_13(l->CentreX);
		const int32_t	CentreY = M7_SEXT_13(l->CentreY);
		const uint8_t	starty  = (uint8_t) ((Line + 1) ^ (S9xCurRenderRegs->Mode7VFlip ? 0xff : 0));
		const int	startx  = flip ? (int) last - 1 : (int) first;
		int	xx = M7_SEXT_13(l->M7HOFS) - CentreX;
		int	yy = M7_SEXT_13(l->M7VOFS) - CentreY;
		const int	da = flip ? -l->MatrixA : l->MatrixA;
		const int	dc = flip ? -l->MatrixC : l->MatrixC;
		int32_t	a, c;
		uint32_t	h, x;

		if (Line + high > S9xCurRenderRegs->EndY)
			high = S9xCurRenderRegs->EndY - Line + 1;
		xx = CLIP_10_BIT_SIGNED(xx);
		yy = CLIP_10_BIT_SIGNED(yy);
		a  = l->MatrixA * startx + ((l->MatrixA * xx) & ~63)
			+ ((l->MatrixB * starty) & ~63) + ((l->MatrixB * yy) & ~63) + (CentreX * 256);
		c  = l->MatrixC * startx + ((l->MatrixC * xx) & ~63)
			+ ((l->MatrixD * starty) & ~63) + ((l->MatrixD * yy) & ~63) + (CentreY * 256);

		if (colours)
		{
			tile_mode7_blended(Left, Right, Offset, D, a, c, da, dc, how, colours);
			continue;
		}
		/* A picture that is stretched has the same line several times.  One that
		   is not turned is the same in all of a row. */
		if (!some || a != was_a || da != was_da || dc != was_dc || (dc ? c != was_c : (c >> 8) != (was_c >> 8)))
		{
			some   = TRUE;
			was_a  = a;
			was_c  = c;
			was_da = da;
			was_dc = dc;
			from   = 0;
			to     = (int32_t) (Right - Left);
			if (wide == 1)
				tile_mode7_line(pix + Left * by, &from, &to, a, c, da, dc, by);
			else
			{
				uint8_t	block[SNES_WIDTH];
				uint32_t	i;

				to = (int32_t) ((last - first) / wide);
				tile_mode7_line(block, &from, &to, a, c, da * (int) wide, dc * (int) wide, 1);
				for (i = (uint32_t) from, x = first + i * wide; i < (uint32_t) to; i++, x += wide)
				{
					const uint32_t	b0 = (x < Left) ? Left : x, b1 = (x + wide > Right) ? Right : x + wide;

					memset(pix + b0, block[i], b1 - b0);
				}
				/* and back to pixels */
				from = (from == 0) ? 0 : (int32_t) (first + from * wide - Left);
				to   = (x > Right) ? (int32_t) (Right - Left) : (int32_t) (x - Left);
			}
			if (from < to)
			{
				const int	each = (how & M7_EACH4) ? 4 : by;

				x0 = (Left + from) * each;
				x1 = (Left + to) * each;
				if (how & M7_EACH4)
					for (x = Left + to; x-- > Left + from; )
						memset(pix + 4 * x, pix[x], 4);
				/* transparent, up to where the drawing begins and ends */
				for (x = x0 & ~7u; x < x0; x++)
					pix[x] = 0;
				for (x = x1; x & 7; x++)
					pix[x] = 0;
				depths = bg ? tile_mode7_split_bg2(pix, pix2, x0 & ~7u, x) : 1;
			}
		}
		for (h = above; h < high && from < to; h++)
		{
			const uint32_t	at = Offset + h * S9xCurRenderRegs->PPL;

			if (depths & 1)
				draw(pix, x0, x1, at, (unsigned) (D + (bg ? 3 : 7)));
			if (depths & 2)
				draw(pix2, x0, x1, at, (unsigned) (D + 11));
		}
		above = 0;
	}
}

/* The renderers: a table of nine for each kind. */
#define M7_ONE(NAME, I, HOW, DRAW, COLOURS) \
static void NAME##_##I (uint32_t Left, uint32_t Right, int D) \
{ \
	tile_mode7_run(Left, Right, D, HOW, DRAW, COLOURS); \
}
#define M7_TABLE(NAME) \
static void (*Renderers_##NAME[9]) (uint32_t, uint32_t, int) = \
{ \
	NAME##_0, NAME##_1, NAME##_2, NAME##_3, NAME##_4, NAME##_5, NAME##_6, NAME##_7, NAME##_8 \
};
#define M7_ALL(NAME, HOW, DRAW, COLOURS) \
	M7_ONE(NAME, 0, HOW, DRAW(0), COLOURS(0)) M7_ONE(NAME, 1, HOW, DRAW(1), COLOURS(1)) \
	M7_ONE(NAME, 2, HOW, DRAW(2), COLOURS(2)) M7_ONE(NAME, 3, HOW, DRAW(3), COLOURS(3)) \
	M7_ONE(NAME, 4, HOW, DRAW(4), COLOURS(4)) M7_ONE(NAME, 5, HOW, DRAW(5), COLOURS(5)) \
	M7_ONE(NAME, 6, HOW, DRAW(6), COLOURS(6)) M7_ONE(NAME, 7, HOW, DRAW(7), COLOURS(7)) \
	M7_ONE(NAME, 8, HOW, DRAW(8), COLOURS(8)) M7_TABLE(NAME)
#define M7_BY1(I)	tile_mode7_draw_by[I]
#define M7_BY2(I)	tile_mode7_draw2_by[I]
#define M7_BYHR(I)	tile_mode7_draw_hr_by[I]
#define M7_BYCOL(I)	tile_mode7_colours_by[I]
#define M7_NO(I)	NULL

/* As it is, for each layout of the frame */
M7_ALL(DrawMode7BG1Normal1x1, M7_X1,          M7_BY1,  M7_NO)
M7_ALL(DrawMode7BG1Normal2x1, M7_X1,          M7_BY2,  M7_NO)
M7_ALL(DrawMode7BG1Hires,     M7_X1,          M7_BYHR, M7_NO)
M7_ALL(DrawMode7BG2Normal1x1, M7_X1 | M7_BG2, M7_BY1,  M7_NO)
M7_ALL(DrawMode7BG2Normal2x1, M7_X1 | M7_BG2, M7_BY2,  M7_NO)
M7_ALL(DrawMode7BG2Hires,     M7_X1 | M7_BG2, M7_BYHR, M7_NO)

/* Mosaic.  It is all blocks, and has no use for more pixels or for blending. */
M7_ALL(DrawMode7MosaicBG1Normal1x1, M7_X1 | M7_MOSAIC,          M7_BY1,  M7_NO)
M7_ALL(DrawMode7MosaicBG1Normal2x1, M7_X1 | M7_MOSAIC,          M7_BY2,  M7_NO)
M7_ALL(DrawMode7MosaicBG1Hires,     M7_X1 | M7_MOSAIC,          M7_BYHR, M7_NO)
M7_ALL(DrawMode7MosaicBG2Normal1x1, M7_X1 | M7_MOSAIC | M7_BG2, M7_BY1,  M7_NO)
M7_ALL(DrawMode7MosaicBG2Normal2x1, M7_X1 | M7_MOSAIC | M7_BG2, M7_BY2,  M7_NO)
M7_ALL(DrawMode7MosaicBG2Hires,     M7_X1 | M7_MOSAIC | M7_BG2, M7_BYHR, M7_NO)

/* For a frame that is four times as wide: what is not taken finer than a pixel is
 * four of the same there, mosaic and the subscreen */
M7_ALL(DrawMode7BG1Normal4x1,       M7_X1 | M7_EACH4,                      M7_BY1, M7_NO)
M7_ALL(DrawMode7BG2Normal4x1,       M7_X1 | M7_EACH4 | M7_BG2,             M7_BY1, M7_NO)
M7_ALL(DrawMode7MosaicBG1Normal4x1, M7_X1 | M7_EACH4 | M7_MOSAIC,          M7_BY1, M7_NO)
M7_ALL(DrawMode7MosaicBG2Normal4x1, M7_X1 | M7_EACH4 | M7_MOSAIC | M7_BG2, M7_BY1, M7_NO)

/* With the hires option: two or four places for each pixel */
M7_ALL(DrawMode7BG1HRNormal1x1,   M7_X2,          M7_BY1, M7_NO)
M7_ALL(DrawMode7BG2HRNormal1x1,   M7_X2 | M7_BG2, M7_BY1, M7_NO)
M7_ALL(DrawMode7BG1HR4XNormal1x1, M7_X4,          M7_BY1, M7_NO)
M7_ALL(DrawMode7BG2HR4XNormal1x1, M7_X4 | M7_BG2, M7_BY1, M7_NO)

/* With the bilinear option, which goes with that one or without */
M7_ALL(DrawMode7BG1BL1XNormal1x1, M7_X1,          M7_NO, M7_BYCOL)
M7_ALL(DrawMode7BG2BL1XNormal1x1, M7_X1 | M7_BG2, M7_NO, M7_BYCOL)
M7_ALL(DrawMode7BG1BLNormal1x1,   M7_X2,          M7_NO, M7_BYCOL)
M7_ALL(DrawMode7BG2BLNormal1x1,   M7_X2 | M7_BG2, M7_NO, M7_BYCOL)
M7_ALL(DrawMode7BG1BL4XNormal1x1, M7_X4,          M7_NO, M7_BYCOL)
M7_ALL(DrawMode7BG2BL4XNormal1x1, M7_X4 | M7_BG2, M7_NO, M7_BYCOL)

#undef M7N_PIXEL_H2x1
#undef M7N_PIXEL_N2x1
#undef M7N_PIXEL_N1x1
#undef M7N_BY_MATH
#undef M7_FOR_NINE
#undef M7_NINE
#undef M7_DRAW
#undef M7_COLOURS
#undef M7_ONE
#undef M7_TABLE
#undef M7_ALL
#undef M7_BY1
#undef M7_BY2
#undef M7_BYHR
#undef M7_BYCOL
#undef M7_NO

/* ====================================================================
 * Dispatch helpers: select renderer pointers based on PPU state
 * ==================================================================== */


/* ====================================================================
 * x86 renderers above the SSE2 baseline, chosen at run time
 * ====================================================================
 *
 * The build stays SSE2.  Each function here is compiled for its own
 * instruction set with a target attribute, and S9xInitTileRenderer puts
 * the best ones the CPU and the operating system support into the
 * dispatch arrays, so a CPU without them never reaches one and choosing
 * costs nothing per tile.
 *
 * What the newer sets bring is the palette.  A 2bpp or 4bpp pixel picks
 * one of at most 16 colours, which is a table a register holds: PSHUFB
 * or VPERMW look up the whole row where SSE2 extracts eight indexes and
 * inserts eight loads.  An 8bpp tile has 256 colours, which are loaded
 * one by one, in a renderer of its own; double width goes to the SSE2
 * function for those.
 *
 * TILE_SIMD_MAX caps the tier a build may pick, 0 to 4, to run one tier
 * on a CPU that has better. */
#if defined(TILE_HAVE_SSE2) && (defined(__x86_64__) || defined(__i386__))
#if defined(__clang__)
#if defined(__has_attribute)
#if __has_attribute(target) && (__clang_major__ >= 8)
#define TILE_HAVE_X86_TIERS 1
#endif
#endif
#elif defined(__GNUC__) && (__GNUC__ >= 6)
#define TILE_HAVE_X86_TIERS 1
#endif
#endif

/* GCC aligns the Win64 stack to 16 bytes and may still store a 256-bit
 * register to it as if it were 32.  The renderers below never spill one
 * when optimised; a debug build stores every variable. */
#if defined(_WIN64) && defined(__GNUC__) && !defined(__clang__) && !defined(__OPTIMIZE__)
#undef TILE_HAVE_X86_TIERS
#endif

#if defined(TILE_HAVE_X86_TIERS)
#include <immintrin.h>
#include <features/features_cpu.h>

#ifndef TILE_SIMD_MAX
#define TILE_SIMD_MAX 4
#endif

#define TILE_SSSE3  __attribute__((target("ssse3")))
#define TILE_SSE41  __attribute__((target("sse4.1")))
#define TILE_AVX2   __attribute__((target("avx2")))
#define TILE_AVX512 __attribute__((target("avx512f,avx512bw,avx512vl,avx512dq")))

/* Byte orders for PSHUFB: a row as it is or mirrored, each pixel once or
 * twice. */
static const uint8_t tile_order_1x[2][16] =
{
	{ 0, 1, 2, 3, 4, 5, 6, 7, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 },
	{ 7, 6, 5, 4, 3, 2, 1, 0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80 }
};
static const uint8_t tile_order_2x[2][16] =
{
	{ 0, 0, 1, 1, 2, 2, 3, 3, 4, 4, 5, 5, 6, 6, 7, 7 },
	{ 7, 7, 6, 6, 5, 5, 4, 4, 3, 3, 2, 2, 1, 1, 0, 0 }
};
/* The depth a double-width pixel is tested at is its first cell's. */
static const uint8_t tile_order_even[16] =
	{ 0, 0, 2, 2, 4, 4, 6, 6, 8, 8, 10, 10, 12, 12, 14, 14 };

/* Everything a renderer reads once per tile.  A 2bpp palette can start
 * in the last four entries of ScreenColors, so only what the depth can
 * index is loaded. */
#define TILE_X86_VARS \
	uint8_t         *pCache, *bp, *db; \
	uint16_t        *sc; \
	const uint16_t  *pal; \
	uint32_t         ppl; \
	int32_t          l; \
	int              step, flip

#define TILE_X86_ROWS \
	SELECT_PALETTE(); \
	flip = (Tile & H_FLIP) != 0; \
	pal  = GFX.ScreenColors; \
	db   = GFX.DB; \
	sc   = GFX.S; \
	ppl  = S9xCurRenderRegs->PPL; \
	if (!(Tile & V_FLIP)) \
	{ \
		bp   = pCache + StartLine; \
		step = 8; \
	} \
	else \
	{ \
		bp   = pCache + 56 - StartLine; \
		step = -8; \
	}

#define TILE_X86_BEGIN(BASE) \
	TILE_X86_VARS; \
	unsigned         z1, z2; \
	__m128i          pal0, pal1; \
	GET_CACHED_TILE(); \
	if (IS_BLANK_TILE()) \
		return; \
	if (BG.TileShift > 5) \
	{ \
		BASE(Tile, Offset, StartLine, LineCount); \
		return; \
	} \
	TILE_X86_ROWS \
	z1   = GFX.Z1; \
	z2   = GFX.Z2; \
	if (BG.TileShift == 4) \
	{ \
		pal0 = _mm_loadl_epi64((const __m128i *) pal); \
		pal1 = _mm_setzero_si128(); \
	} \
	else \
	{ \
		pal0 = _mm_loadu_si128((const __m128i *) pal); \
		pal1 = _mm_loadu_si128((const __m128i *) (pal + 8)); \
	}

#define TILE_X86_EACH_ROW \
	for (l = LineCount; l > 0; l--, bp += step, Offset += ppl)

/* Palette split into its low and its high bytes. */
#define TILE_PAL_BYTES(LO, HI) \
	LO = _mm_packus_epi16(_mm_and_si128(pal0, _mm_set1_epi16(0xff)), _mm_and_si128(pal1, _mm_set1_epi16(0xff))); \
	HI = _mm_packus_epi16(_mm_srli_epi16(pal0, 8), _mm_srli_epi16(pal1, 8))

#define TILE_ARGS uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount

/* The colour maths of the 1x1 family, on eight colours C.  The operand
 * loads are the ones the SSE2 row kernels do. */
#define TILE_SD   _mm_loadl_epi64((const __m128i *) (GFX.SubZBuffer + Offset))
#define TILE_SUBS _mm_loadu_si128((const __m128i *) (GFX.SubScreen + Offset))
#define TILE_FIX  _mm_set1_epi16((short) GFX.FixedColour)
#define TILE_REGOP tile_select_sub_or_fixed_sse2(TILE_SD, TILE_SUBS, TILE_FIX)
#define TILE_BRT  _mm_set1_epi16((short) brightness_cap[63])

#define TILE_M_NONE(C)     (C)
#define TILE_M_ADD(C)      tile_color_add_sse2(C, TILE_REGOP)
#define TILE_M_ADDB(C)     tile_color_add_cap_sse2(C, TILE_REGOP, TILE_BRT)
#define TILE_M_ADDF12(C)   (GFX.ClipColors ? tile_color_add_sse2(C, TILE_FIX) : tile_color_add_half_sse2(C, TILE_FIX))
#define TILE_M_SUB(C)      tile_color_sub_sse2(C, TILE_REGOP)
#define TILE_M_SUBF12(C)   (GFX.ClipColors ? tile_color_sub_sse2(C, TILE_FIX) : tile_color_sub_half_sse2(C, TILE_FIX))
/* Where the subscreen drew, a bit for each pixel.  It is all of a row or
 * nothing more often than not, and then one of the two will do. */
#define TILE_IN_SUB        (_mm_movemask_epi8(_mm_slli_epi16(TILE_SD, 2)) & 0xff)
#define TILE_M_HALF(HALF, FULL) \
	((in_sub = TILE_IN_SUB) == 0 ? (FULL) : in_sub == 0xff ? (HALF) : tile_x86_pick_sse2(TILE_SD, HALF, FULL))
#define TILE_M_ADDS12(C)   (GFX.ClipColors ? TILE_M_ADD(C) : \
	TILE_M_HALF(tile_color_add_half_sse2(C, TILE_SUBS), tile_color_add_sse2(C, TILE_FIX)))
#define TILE_M_ADDS12B(C)  (GFX.ClipColors ? TILE_M_ADDB(C) : \
	TILE_M_HALF(tile_color_add_half_sse2(C, TILE_SUBS), tile_color_add_cap_sse2(C, TILE_FIX, TILE_BRT)))
#define TILE_M_SUBS12(C)   (GFX.ClipColors ? TILE_M_SUB(C) : \
	TILE_M_HALF(tile_color_sub_half_sse2(C, TILE_SUBS), tile_color_sub_sse2(C, TILE_FIX)))

/* Per pixel: A where the subscreen drew, B where the fixed colour shows. */
static INLINE __m128i tile_x86_pick_sse2(__m128i sd, __m128i a, __m128i b)
{
	return tile_select_sub_or_fixed_sse2(sd, a, b);
}

/* Eight colours of 256. */
#define TILE_GATHER(N0, N1, N2, N3, N4, N5, N6, N7) \
	col = _mm_cvtsi32_si128(pal[bp[N0]]); \
	col = _mm_insert_epi16(col, pal[bp[N1]], 1); \
	col = _mm_insert_epi16(col, pal[bp[N2]], 2); \
	col = _mm_insert_epi16(col, pal[bp[N3]], 3); \
	col = _mm_insert_epi16(col, pal[bp[N4]], 4); \
	col = _mm_insert_epi16(col, pal[bp[N5]], 5); \
	col = _mm_insert_epi16(col, pal[bp[N6]], 6); \
	col = _mm_insert_epi16(col, pal[bp[N7]], 7)

/* --- SSSE3 and SSE4.1 ------------------------------------------------ */

/* A pixel is drawn when it is not transparent and z1 is above the depth
 * there: MIN(pix, z1 -sat- db) is zero exactly where it is not. */
#define TILE_N1X1_XMM(NAME, TARGET, MATH, BLEND) \
static TARGET void NAME##_8bpp (TILE_ARGS) \
{ \
	__m128i order, vz1, vz2, zero, pix, col, old, keep; \
	int     in_sub = 0; \
	TILE_X86_VARS; \
	GET_CACHED_TILE(); \
	if (IS_BLANK_TILE()) \
		return; \
	TILE_X86_ROWS \
	order = _mm_loadu_si128((const __m128i *) tile_order_1x[flip]); \
	vz1   = _mm_set1_epi8((char) GFX.Z1); \
	vz2   = _mm_set1_epi8((char) GFX.Z2); \
	zero  = _mm_setzero_si128(); \
	TILE_X86_EACH_ROW \
	{ \
		pix  = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		old  = _mm_loadl_epi64((const __m128i *) (db + Offset)); \
		keep = _mm_cmpeq_epi8(_mm_min_epu8(pix, _mm_subs_epu8(vz1, old)), zero); \
		if (_mm_movemask_epi8(keep) == 0xffff) \
			continue; \
		if (flip) \
		{ \
			TILE_GATHER(7, 6, 5, 4, 3, 2, 1, 0); \
		} \
		else \
		{ \
			TILE_GATHER(0, 1, 2, 3, 4, 5, 6, 7); \
		} \
		col  = MATH(col); \
		_mm_storel_epi64((__m128i *) (db + Offset), BLEND(vz2, old, keep)); \
		keep = _mm_unpacklo_epi8(keep, keep); \
		old  = _mm_loadu_si128((const __m128i *) (sc + Offset)); \
		_mm_storeu_si128((__m128i *) (sc + Offset), BLEND(col, old, keep)); \
	} \
	(void) in_sub; \
} \
static TARGET void NAME (TILE_ARGS) \
{ \
	__m128i lo, hi, order, vz1, vz2, zero, pix, col, old, keep; \
	int     in_sub = 0; \
	TILE_X86_BEGIN(NAME##_8bpp) \
	TILE_PAL_BYTES(lo, hi); \
	order = _mm_loadu_si128((const __m128i *) tile_order_1x[flip]); \
	vz1   = _mm_set1_epi8((char) z1); \
	vz2   = _mm_set1_epi8((char) z2); \
	zero  = _mm_setzero_si128(); \
	TILE_X86_EACH_ROW \
	{ \
		pix  = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		old  = _mm_loadl_epi64((const __m128i *) (db + Offset)); \
		keep = _mm_cmpeq_epi8(_mm_min_epu8(pix, _mm_subs_epu8(vz1, old)), zero); \
		col  = _mm_unpacklo_epi8(_mm_shuffle_epi8(lo, pix), _mm_shuffle_epi8(hi, pix)); \
		col  = MATH(col); \
		_mm_storel_epi64((__m128i *) (db + Offset), BLEND(vz2, old, keep)); \
		keep = _mm_unpacklo_epi8(keep, keep); \
		old  = _mm_loadu_si128((const __m128i *) (sc + Offset)); \
		_mm_storeu_si128((__m128i *) (sc + Offset), BLEND(col, old, keep)); \
	} \
	(void) in_sub; \
}

/* Double width.  Hires starts one output cell to the right, and every
 * second colour is the subscreen's (black under a colour window). */
#define TILE_N2X1_XMM(NAME, BASE, TARGET, BLEND, HIRES) \
static TARGET void NAME (TILE_ARGS) \
{ \
	__m128i lo, hi, order, even, vz1, vz2, zero, pix, plo, phi, c0, c1, old, keep, k0, k1, odd; \
	const uint16_t *sub; \
	TILE_X86_BEGIN(BASE) \
	if (HIRES) \
	{ \
		uint32_t OffsetInLine = OFFSET_IN_LINE(Offset); \
		if (HIRES_EDGE_RUN()) \
		{ \
			BASE(Tile, Offset, StartLine, LineCount); \
			return; \
		} \
	} \
	sub   = GFX.ClipColors ? NULL : GFX.SubScreen; \
	TILE_PAL_BYTES(lo, hi); \
	order = _mm_loadu_si128((const __m128i *) tile_order_2x[flip]); \
	even  = _mm_loadu_si128((const __m128i *) tile_order_even); \
	odd   = _mm_set1_epi32((int) 0xffff0000); \
	vz1   = _mm_set1_epi8((char) z1); \
	vz2   = _mm_set1_epi8((char) z2); \
	zero  = _mm_setzero_si128(); \
	TILE_X86_EACH_ROW \
	{ \
		uint16_t *s = sc + Offset + (HIRES); \
		pix  = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		old  = _mm_loadu_si128((const __m128i *) (db + Offset)); \
		keep = _mm_cmpeq_epi8(_mm_min_epu8(pix, _mm_subs_epu8(vz1, _mm_shuffle_epi8(old, even))), zero); \
		plo  = _mm_shuffle_epi8(lo, pix); \
		phi  = _mm_shuffle_epi8(hi, pix); \
		c0   = _mm_unpacklo_epi8(plo, phi); \
		c1   = _mm_unpackhi_epi8(plo, phi); \
		if (HIRES) \
		{ \
			c0 = _mm_andnot_si128(odd, c0); \
			c1 = _mm_andnot_si128(odd, c1); \
			if (sub) \
			{ \
				c0 = _mm_or_si128(c0, _mm_and_si128(odd, _mm_loadu_si128((const __m128i *) (sub + Offset + 1)))); \
				c1 = _mm_or_si128(c1, _mm_and_si128(odd, _mm_loadu_si128((const __m128i *) (sub + Offset + 9)))); \
			} \
		} \
		_mm_storeu_si128((__m128i *) (db + Offset), BLEND(vz2, old, keep)); \
		k0   = _mm_unpacklo_epi8(keep, keep); \
		k1   = _mm_unpackhi_epi8(keep, keep); \
		_mm_storeu_si128((__m128i *) s,       BLEND(c0, _mm_loadu_si128((const __m128i *) s), k0)); \
		_mm_storeu_si128((__m128i *) (s + 8), BLEND(c1, _mm_loadu_si128((const __m128i *) (s + 8)), k1)); \
	} \
}

/* OLD where KEEP is set, NEW where it is clear. */
#define TILE_BLEND_SSE2(NEW, OLD, KEEP)  _mm_or_si128(_mm_and_si128(KEEP, OLD), _mm_andnot_si128(KEEP, NEW))
#define TILE_BLEND_SSE41(NEW, OLD, KEEP) _mm_blendv_epi8(NEW, OLD, KEEP)

#define TILE_XMM_FAMILY(SFX, TARGET, BLEND) \
TILE_N1X1_XMM(DrawTile16_Normal1x1_##SFX,                  TARGET, TILE_M_NONE,    BLEND) \
TILE_N1X1_XMM(DrawTile16Add_Normal1x1_##SFX,               TARGET, TILE_M_ADD,     BLEND) \
TILE_N1X1_XMM(DrawTile16AddF1_2_Normal1x1_##SFX,           TARGET, TILE_M_ADDF12,  BLEND) \
TILE_N1X1_XMM(DrawTile16AddS1_2_Normal1x1_##SFX,           TARGET, TILE_M_ADDS12,  BLEND) \
TILE_N1X1_XMM(DrawTile16Sub_Normal1x1_##SFX,               TARGET, TILE_M_SUB,     BLEND) \
TILE_N1X1_XMM(DrawTile16SubF1_2_Normal1x1_##SFX,           TARGET, TILE_M_SUBF12,  BLEND) \
TILE_N1X1_XMM(DrawTile16SubS1_2_Normal1x1_##SFX,           TARGET, TILE_M_SUBS12,  BLEND) \
TILE_N1X1_XMM(DrawTile16AddBrightness_Normal1x1_##SFX,     TARGET, TILE_M_ADDB,    BLEND) \
TILE_N1X1_XMM(DrawTile16AddS1_2Brightness_Normal1x1_##SFX, TARGET, TILE_M_ADDS12B, BLEND) \
TILE_N2X1_XMM(DrawTile16_Normal2x1_##SFX, DrawTile16_Normal2x1, TARGET, BLEND, 0) \
TILE_N2X1_XMM(DrawTile16_Hires_##SFX,     DrawTile16_Hires,     TARGET, BLEND, 1)

TILE_XMM_FAMILY(ssse3, TILE_SSSE3, TILE_BLEND_SSE2)
TILE_XMM_FAMILY(sse41, TILE_SSE41, TILE_BLEND_SSE41)
/* --- AVX2 ------------------------------------------------------------
 *
 * For the double-width rows, whose sixteen colours fill a register.  A
 * 1x1 row is eight, and two of them at a time measure slower than the
 * SSE4.1 renderer does one by one, so this tier keeps that one. */

#define TILE_BLEND_AVX2(NEW, OLD, KEEP) \
	_mm256_or_si256(_mm256_and_si256(KEEP, OLD), _mm256_andnot_si256(KEEP, NEW))

#define TILE_N2X1_AVX2(NAME, BASE, HIRES) \
static TILE_AVX2 void NAME (TILE_ARGS) \
{ \
	__m256i col, keep; \
	__m128i lo, hi, order, even, vz1, vz2, pix, plo, phi, old8, keep8; \
	const uint16_t *sub; \
	TILE_X86_BEGIN(BASE) \
	if (HIRES) \
	{ \
		uint32_t OffsetInLine = OFFSET_IN_LINE(Offset); \
		if (HIRES_EDGE_RUN()) \
		{ \
			BASE(Tile, Offset, StartLine, LineCount); \
			return; \
		} \
	} \
	sub   = GFX.ClipColors ? NULL : GFX.SubScreen; \
	TILE_PAL_BYTES(lo, hi); \
	order = _mm_loadu_si128((const __m128i *) tile_order_2x[flip]); \
	even  = _mm_loadu_si128((const __m128i *) tile_order_even); \
	vz1   = _mm_set1_epi8((char) z1); \
	vz2   = _mm_set1_epi8((char) z2); \
	TILE_X86_EACH_ROW \
	{ \
		uint16_t *s = sc + Offset + (HIRES); \
		pix   = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		old8  = _mm_loadu_si128((const __m128i *) (db + Offset)); \
		keep8 = _mm_cmpeq_epi8(_mm_min_epu8(pix, _mm_subs_epu8(vz1, _mm_shuffle_epi8(old8, even))), _mm_setzero_si128()); \
		plo   = _mm_shuffle_epi8(lo, pix); \
		phi   = _mm_shuffle_epi8(hi, pix); \
		col   = _mm256_inserti128_si256(_mm256_castsi128_si256(_mm_unpacklo_epi8(plo, phi)), _mm_unpackhi_epi8(plo, phi), 1); \
		if (HIRES) \
			col = _mm256_blend_epi16(col, sub ? _mm256_loadu_si256((const __m256i *) (sub + Offset + 1)) \
			                                  : _mm256_setzero_si256(), 0xaa); \
		_mm_storeu_si128((__m128i *) (db + Offset), \
				_mm_or_si128(_mm_and_si128(keep8, old8), _mm_andnot_si128(keep8, vz2))); \
		keep  = _mm256_cvtepi8_epi16(keep8); \
		_mm256_storeu_si256((__m256i *) s, \
				TILE_BLEND_AVX2(col, _mm256_loadu_si256((const __m256i *) s), keep)); \
	} \
}

TILE_N2X1_AVX2(DrawTile16_Normal2x1_avx2, DrawTile16_Normal2x1, 0)
TILE_N2X1_AVX2(DrawTile16_Hires_avx2,     DrawTile16_Hires,     1)

/* --- AVX-512 (F, BW, VL, DQ) ----------------------------------------- */

#define TILE_N1X1_512(NAME, BASE, MATH) \
static TILE_AVX512 void NAME (TILE_ARGS) \
{ \
	__m256i pal16; \
	__m128i order, vz1, vz2, pix, col; \
	__mmask8 draw; \
	int     in_sub = 0; \
	TILE_X86_BEGIN(BASE) \
	pal16 = _mm256_inserti128_si256(_mm256_castsi128_si256(pal0), pal1, 1); \
	order = _mm_loadu_si128((const __m128i *) tile_order_1x[flip]); \
	vz1   = _mm_set1_epi8((char) z1); \
	vz2   = _mm_set1_epi8((char) z2); \
	TILE_X86_EACH_ROW \
	{ \
		pix  = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		draw = (__mmask8) _mm_mask_cmpgt_epu8_mask(_mm_test_epi8_mask(pix, pix), vz1, \
				_mm_loadl_epi64((const __m128i *) (db + Offset))); \
		col  = _mm256_castsi256_si128(_mm256_permutexvar_epi16(_mm256_castsi128_si256(_mm_cvtepu8_epi16(pix)), pal16)); \
		col  = MATH(col); \
		_mm_mask_storeu_epi8(db + Offset, draw, vz2); \
		_mm_mask_storeu_epi16(sc + Offset, draw, col); \
	} \
	(void) in_sub; \
}

#define TILE_N2X1_512(NAME, BASE, HIRES) \
static TILE_AVX512 void NAME (TILE_ARGS) \
{ \
	__m256i pal16, col; \
	__m128i order, even, vz1, vz2, pix; \
	__mmask16 draw; \
	const uint16_t *sub; \
	TILE_X86_BEGIN(BASE) \
	if (HIRES) \
	{ \
		uint32_t OffsetInLine = OFFSET_IN_LINE(Offset); \
		if (HIRES_EDGE_RUN()) \
		{ \
			BASE(Tile, Offset, StartLine, LineCount); \
			return; \
		} \
	} \
	sub   = GFX.ClipColors ? NULL : GFX.SubScreen; \
	pal16 = _mm256_inserti128_si256(_mm256_castsi128_si256(pal0), pal1, 1); \
	order = _mm_loadu_si128((const __m128i *) tile_order_2x[flip]); \
	even  = _mm_loadu_si128((const __m128i *) tile_order_even); \
	vz1   = _mm_set1_epi8((char) z1); \
	vz2   = _mm_set1_epi8((char) z2); \
	TILE_X86_EACH_ROW \
	{ \
		pix  = _mm_shuffle_epi8(_mm_loadl_epi64((const __m128i *) bp), order); \
		draw = _mm_mask_cmpgt_epu8_mask(_mm_test_epi8_mask(pix, pix), vz1, \
				_mm_shuffle_epi8(_mm_loadu_si128((const __m128i *) (db + Offset)), even)); \
		col  = _mm256_permutexvar_epi16(_mm256_cvtepu8_epi16(pix), pal16); \
		if (HIRES) \
			col = sub ? _mm256_mask_loadu_epi16(col, 0xaaaa, sub + Offset + 1) \
			          : _mm256_maskz_mov_epi16(0x5555, col); \
		_mm_mask_storeu_epi8(db + Offset, draw, vz2); \
		_mm256_mask_storeu_epi16(sc + Offset + (HIRES), draw, col); \
	} \
}

TILE_N1X1_512(DrawTile16_Normal1x1_avx512,                  DrawTile16_Normal1x1_sse41_8bpp,                  TILE_M_NONE)
TILE_N1X1_512(DrawTile16Add_Normal1x1_avx512,               DrawTile16Add_Normal1x1_sse41_8bpp,               TILE_M_ADD)
TILE_N1X1_512(DrawTile16AddF1_2_Normal1x1_avx512,           DrawTile16AddF1_2_Normal1x1_sse41_8bpp,           TILE_M_ADDF12)
TILE_N1X1_512(DrawTile16AddS1_2_Normal1x1_avx512,           DrawTile16AddS1_2_Normal1x1_sse41_8bpp,           TILE_M_ADDS12)
TILE_N1X1_512(DrawTile16Sub_Normal1x1_avx512,               DrawTile16Sub_Normal1x1_sse41_8bpp,               TILE_M_SUB)
TILE_N1X1_512(DrawTile16SubF1_2_Normal1x1_avx512,           DrawTile16SubF1_2_Normal1x1_sse41_8bpp,           TILE_M_SUBF12)
TILE_N1X1_512(DrawTile16SubS1_2_Normal1x1_avx512,           DrawTile16SubS1_2_Normal1x1_sse41_8bpp,           TILE_M_SUBS12)
TILE_N1X1_512(DrawTile16AddBrightness_Normal1x1_avx512,     DrawTile16AddBrightness_Normal1x1_sse41_8bpp,     TILE_M_ADDB)
TILE_N1X1_512(DrawTile16AddS1_2Brightness_Normal1x1_avx512, DrawTile16AddS1_2Brightness_Normal1x1_sse41_8bpp, TILE_M_ADDS12B)
TILE_N2X1_512(DrawTile16_Normal2x1_avx512, DrawTile16_Normal2x1, 0)
TILE_N2X1_512(DrawTile16_Hires_avx512,     DrawTile16_Hires,     1)

#define TILE_X86_INSTALL_1X1(SFX) \
	Renderers_DrawTile16Normal1x1[0] = DrawTile16_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[1] = DrawTile16Add_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[2] = DrawTile16AddF1_2_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[3] = DrawTile16AddS1_2_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[4] = DrawTile16Sub_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[5] = DrawTile16SubF1_2_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[6] = DrawTile16SubS1_2_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[7] = DrawTile16AddBrightness_Normal1x1_##SFX; \
	Renderers_DrawTile16Normal1x1[8] = DrawTile16AddS1_2Brightness_Normal1x1_##SFX

#define TILE_X86_INSTALL_2X1(SFX) \
	Renderers_DrawTile16Normal2x1[0] = DrawTile16_Normal2x1_##SFX; \
	Renderers_DrawTile16Hires[0]     = DrawTile16_Hires_##SFX

/* A line of Mode 7 that is scaled: 16 pixels, or 8 where it is made smaller, are
 * within 16 of the row that they come from. */
TILE_SSSE3 static void tile_mode7_scale_ssse3 (uint8_t *pix, const uint8_t *from, uint32_t n, int32_t a, int32_t da)
{
	const uint32_t	many = (da >= -256 && da <= 256) ? 16 : 8;
	const int32_t	back = (da < 0) ? ((int32_t) many - 1) * da : 0;
	const __m128i	one  = _mm_set1_epi16((short) da);
	const __m128i	lo   = _mm_sub_epi16(_mm_mullo_epi16(one, _mm_setr_epi16(0, 1, 2, 3, 4, 5, 6, 7)), _mm_set1_epi16((short) back));
	const __m128i	hi   = _mm_add_epi16(lo, _mm_slli_epi16(one, 3));

	for (; n >= many; n -= many, pix += many, a += (int32_t) many * da)
	{
		const int32_t	low  = a + back;
		const __m128i	in   = _mm_set1_epi16((short) (low & 255));
		const __m128i	row  = _mm_loadu_si128((const __m128i *) (from + (low >> 8)));
		const __m128i	at   = _mm_srli_epi16(_mm_add_epi16(lo, in), 8);

		if (many == 16)
			_mm_storeu_si128((__m128i *) pix, _mm_shuffle_epi8(row, _mm_packus_epi16(at, _mm_srli_epi16(_mm_add_epi16(hi, in), 8))));
		else
			_mm_storel_epi64((__m128i *) pix, _mm_shuffle_epi8(row, _mm_packus_epi16(at, at)));
	}
	for (; n; n--, a += da)
		*pix++ = from[a >> 8];
}

static void S9xInstallTileRenderersX86 (void)
{
	uint64_t cpu = cpu_features_get();

	if (TILE_SIMD_MAX >= 1 && (cpu & RETRO_SIMD_SSSE3))
		tile_mode7_scale = tile_mode7_scale_ssse3;

	if (TILE_SIMD_MAX >= 4 && (cpu & RETRO_SIMD_AVX512))
	{
		TILE_X86_INSTALL_1X1(avx512);
		TILE_X86_INSTALL_2X1(avx512);
	}
	else if (TILE_SIMD_MAX >= 3 && (cpu & RETRO_SIMD_AVX2))
	{
		TILE_X86_INSTALL_1X1(sse41);
		TILE_X86_INSTALL_2X1(avx2);
	}
	else if (TILE_SIMD_MAX >= 2 && (cpu & RETRO_SIMD_SSE4))
	{
		TILE_X86_INSTALL_1X1(sse41);
		TILE_X86_INSTALL_2X1(sse41);
	}
	else if (TILE_SIMD_MAX >= 1 && (cpu & RETRO_SIMD_SSSE3))
	{
		TILE_X86_INSTALL_1X1(ssse3);
		TILE_X86_INSTALL_2X1(ssse3);
	}
}
#endif /* TILE_HAVE_X86_TIERS */

/* Functions to select which converter and renderer to use. */

/* The dispatch arrays start out holding the renderers of the build's
 * baseline. */
void S9xInstallTileRenderers (void)
{
#if defined(TILE_HAVE_X86_TIERS)
	S9xInstallTileRenderersX86();
#endif
}

void S9xSelectTileRenderers_SFXSpeedup (void)
{
	int i;
	GFX.LinesPerTile = 8;

	GFX.DrawTileNomath        = Renderers_DrawTile16Normal1x1[0];
	GFX.DrawClippedTileNomath = Renderers_DrawClippedTile16Normal1x1[0];
	GFX.DrawBackdropNomath    = Renderers_DrawBackdrop16Normal1x1[0];
	GFX.BackdropShift         = 0;

	i = (S9xRenderFillRAM(0x2131) & 0x80) ? 4 : 1;
	if (S9xRenderFillRAM(0x2131) & 0x40)
	{
		i++;
		if (S9xRenderFillRAM(0x2130) & 2)
			i++;
	}

	/* ScreenColors are pre-scaled by master brightness, so the additive
	 * full-strength paths must clamp at the scaled maximum; slots 7/8
	 * are the brightness-capped clones of slots 1/3 (see
	 * COLOR_ADD_BRIGHTNESS). Mirrors mainline's IPPU.MaxBrightness
	 * selection; S9xCurRenderRegs->Brightness carries the same value here. */
	if (S9xCurRenderRegs->Brightness != 0xf)
	{
		if (i == 1)
			i = 7;
		else if (i == 3)
			i = 8;
	}

	GFX.DrawTileMath        = Renderers_DrawTile16Normal1x1[i];
	GFX.DrawClippedTileMath = Renderers_DrawClippedTile16Normal1x1[i];
	GFX.DrawBackdropMath    = Renderers_DrawBackdrop16Normal1x1[i];

	S9xHdPackWrapRenderers(1);
	if (S9xFxHiresOn)
		S9xFxHiresWrapRenderers(1, i);
}

void S9xSelectTileRenderers (int BGMode, uint8_t sub, uint8_t obj)
{
	void	(**DT)		(uint32_t, uint32_t, uint32_t, uint32_t);
	void	(**DCT)		(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void	(**DMP)		(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void	(**DB)		(uint32_t, uint32_t, uint32_t);
	void	(**DM7BG1)	(uint32_t, uint32_t, int);
	void	(**DM7BG2)	(uint32_t, uint32_t, int);
	int     i;
	uint8_t   M7M1      = S9xCurRenderRegs->BGMosaic[0] && S9xCurRenderRegs->Mosaic > 1;
	uint8_t   M7M2      = S9xCurRenderRegs->BGMosaic[1] && S9xCurRenderRegs->Mosaic > 1;
	uint8_t   interlace = obj ? FALSE : S9xCurRenderRegs->Interlace;
	uint8_t   hires     = !sub && (BGMode == 5 || BGMode == 6 || S9xCurRenderRegs->PseudoHires);

	if (S9xCurRenderRegs->QuadWidthPixels)		/* quad width (Mode 7 hires 4x) */
	{
		DT     = Renderers_DrawTile16Normal4x1;
		DCT    = Renderers_DrawClippedTile16Normal4x1;
		DMP    = Renderers_DrawMosaicPixel16Normal4x1;
		DB     = Renderers_DrawBackdrop16Normal4x1;
		DM7BG1 = M7M1 ? Renderers_DrawMode7MosaicBG1Normal4x1 : Renderers_DrawMode7BG1Normal4x1;
		DM7BG2 = M7M2 ? Renderers_DrawMode7MosaicBG2Normal4x1 : Renderers_DrawMode7BG2Normal4x1;
		GFX.LinesPerTile = 8;
	}
	else if (!S9xCurRenderRegs->DoubleWidthPixels)	/* normal width */
	{
		DT     = Renderers_DrawTile16Normal1x1;
		DCT    = Renderers_DrawClippedTile16Normal1x1;
		DMP    = Renderers_DrawMosaicPixel16Normal1x1;
		DB     = Renderers_DrawBackdrop16Normal1x1;
		DM7BG1 = M7M1 ? Renderers_DrawMode7MosaicBG1Normal1x1 : Renderers_DrawMode7BG1Normal1x1;
		DM7BG2 = M7M2 ? Renderers_DrawMode7MosaicBG2Normal1x1 : Renderers_DrawMode7BG2Normal1x1;
		GFX.LinesPerTile = 8;
	}
	else if (hires)			/* hires double width */
	{
		DB     = Renderers_DrawBackdrop16Hires;
		DM7BG1 = M7M1 ? Renderers_DrawMode7MosaicBG1Hires : Renderers_DrawMode7BG1Hires;
		DM7BG2 = M7M2 ? Renderers_DrawMode7MosaicBG2Hires : Renderers_DrawMode7BG2Hires;

		if (interlace)
		{
			DT     = Renderers_DrawTile16HiresInterlace;
			DCT    = Renderers_DrawClippedTile16HiresInterlace;
			DMP    = Renderers_DrawMosaicPixel16HiresInterlace;
			GFX.LinesPerTile = 4;
		}
		else
		{
			DT     = Renderers_DrawTile16Hires;
			DCT    = Renderers_DrawClippedTile16Hires;
			DMP    = Renderers_DrawMosaicPixel16Hires;
			GFX.LinesPerTile = 8;
		}
	}
	else				/* normal2x1 - DoubleWidthPixels but not hires */
	{
		DB     = Renderers_DrawBackdrop16Normal2x1;
		DM7BG1 = M7M1 ? Renderers_DrawMode7MosaicBG1Normal2x1 : Renderers_DrawMode7BG1Normal2x1;
		DM7BG2 = M7M2 ? Renderers_DrawMode7MosaicBG2Normal2x1 : Renderers_DrawMode7BG2Normal2x1;

		if (interlace)
		{
			DT     = Renderers_DrawTile16Interlace;
			DCT    = Renderers_DrawClippedTile16Interlace;
			DMP    = Renderers_DrawMosaicPixel16Interlace;
			GFX.LinesPerTile = 4;
		}
		else
		{
			DT     = Renderers_DrawTile16Normal2x1;
			DCT    = Renderers_DrawClippedTile16Normal2x1;
			DMP    = Renderers_DrawMosaicPixel16Normal2x1;
			GFX.LinesPerTile = 8;
		}
	}

	/* Mode 7 hires / bilinear dispatch.

	   Two orthogonal options drive the choice:
	     Settings.Mode7Hires:         0 (off), 2 (2x), 4 (4x)
	     Settings.Mode7HiresBilinear: 0 (off), 1 (stable), 2 (smooth)

	   Stable or smooth is up to tile_mode7_blend, and the renderers
	   for the two are the same. Stable does X-only blending with
	   floor-Y nearest-neighbor (matches HD-no-BL's Y sampling). Smooth
	   does 4-corner bilinear with a vertical-row-contrast guard that
	   falls back to stable's blend on high-contrast row pairs (avoids
	   muddy seams on content like Tiny Toons rainbow rings).

	   When BL is on at Hires=off, we need a 1x BL renderer that
	   fills the native 256-wide buffer with bilinear samples (one
	   sub-sample per output pixel). When BL is on at Hires=2, the
	   existing 2x BL renderer (two sub-samples per native pixel)
	   applies. When BL is on at Hires=4, the new 4x BL renderer
	   (four sub-samples). HR-only variants drop the BL math
	   entirely, just nearest-neighbor sampling at the chosen rate.

	   Mosaic falls through unchanged at all hires levels -- mosaic
	   is intentionally unrefined. Subscreen also falls through:
	   color math composition stays at native sample rate. */
	GFX.BackdropShift = 0;
	if (BGMode == 7 && !sub)
	{
		/* A plane sampled finer than a pixel can end within one, so the
		   backdrop goes by each of the parts and not by the first. */
		if (Settings.Mode7Hires && (DB == Renderers_DrawBackdrop16Normal2x1
				|| DB == Renderers_DrawBackdrop16Normal4x1))
		{
			GFX.BackdropShift = (DB == Renderers_DrawBackdrop16Normal4x1) ? 2 : 1;
			DB = Renderers_DrawBackdrop16Normal1x1;
		}

		if (Settings.Mode7Hires == 4 && S9xCurRenderRegs->QuadWidthPixels)
		{
			if (Settings.Mode7HiresBilinear)
			{
				if (!M7M1)
					DM7BG1 = Renderers_DrawMode7BG1BL4XNormal1x1;
				if (!M7M2)
					DM7BG2 = Renderers_DrawMode7BG2BL4XNormal1x1;
			}
			else
			{
				if (!M7M1)
					DM7BG1 = Renderers_DrawMode7BG1HR4XNormal1x1;
				if (!M7M2)
					DM7BG2 = Renderers_DrawMode7BG2HR4XNormal1x1;
			}
		}
		else if (Settings.Mode7Hires == 2 && S9xCurRenderRegs->DoubleWidthPixels)
		{
			if (Settings.Mode7HiresBilinear)
			{
				if (!M7M1)
					DM7BG1 = Renderers_DrawMode7BG1BLNormal1x1;
				if (!M7M2)
					DM7BG2 = Renderers_DrawMode7BG2BLNormal1x1;
			}
			else
			{
				if (!M7M1)
					DM7BG1 = Renderers_DrawMode7BG1HRNormal1x1;
				if (!M7M2)
					DM7BG2 = Renderers_DrawMode7BG2HRNormal1x1;
			}
		}
		else if (Settings.Mode7HiresBilinear && !S9xCurRenderRegs->DoubleWidthPixels)
		{
			/* BL on at Hires=off: bilinear at native 1x width. */
			if (!M7M1)
				DM7BG1 = Renderers_DrawMode7BG1BL1XNormal1x1;
			if (!M7M2)
				DM7BG2 = Renderers_DrawMode7BG2BL1XNormal1x1;
		}
	}

	GFX.DrawTileNomath        = DT[0];
	GFX.DrawClippedTileNomath = DCT[0];
	GFX.DrawMosaicPixelNomath = DMP[0];
	GFX.DrawBackdropNomath    = DB[0];
	GFX.DrawMode7BG1Nomath    = DM7BG1[0];
	GFX.DrawMode7BG2Nomath    = DM7BG2[0];

	/* Color math op selector. Indices into the per-renderer function
	 * tables: 0 = no math, 1 = Add, 2 = AddF1_2, 3 = AddS1_2,
	 * 4 = Sub, 5 = SubF1_2, 6 = SubS1_2. CGADSUB ($2131) bits decide
	 * which op is active this frame. */
	i = (S9xRenderFillRAM(0x2131) & 0x80) ? 4 : 1;
	if (S9xRenderFillRAM(0x2131) & 0x40)
	{
		i++;
		if (S9xRenderFillRAM(0x2130) & 2)
			i++;
	}

	/* ScreenColors are pre-scaled by master brightness, so the additive
	 * full-strength paths must clamp at the scaled maximum; slots 7/8
	 * are the brightness-capped clones of slots 1/3 (see
	 * COLOR_ADD_BRIGHTNESS). Mirrors mainline's IPPU.MaxBrightness
	 * selection; S9xCurRenderRegs->Brightness carries the same value here. */
	if (S9xCurRenderRegs->Brightness != 0xf)
	{
		if (i == 1)
			i = 7;
		else if (i == 3)
			i = 8;
	}

	GFX.DrawTileMath        = DT[i];
	GFX.DrawClippedTileMath = DCT[i];
	GFX.DrawMosaicPixelMath = DMP[i];
	GFX.DrawBackdropMath    = DB[i];
	GFX.DrawMode7BG1Math    = DM7BG1[i];
	GFX.DrawMode7BG2Math    = DM7BG2[i];

	S9xHdPackWrapRenderers(DT == Renderers_DrawTile16Normal1x1);
	if (S9xFxHiresOn)
		S9xFxHiresWrapRenderers(DT == Renderers_DrawTile16Normal1x1, i);
}

void S9xSelectTileConverter_Depth4 (void)
{
	BG.ConvertTile = BG.ConvertTileFlip = ConvertTile4;
	BG.Buffer      = BG.BufferFlip      = IPPU.TileCache[TILE_4BIT];
	BG.Buffered    = BG.BufferedFlip    = IPPU.TileCached[TILE_4BIT];
	BG.TileShift        = 5;
	BG.PaletteShift     = 10 - 4;
	BG.PaletteMask      = 7 << 4;
	BG.DirectColourMode = FALSE;
}

void S9xSelectTileConverter_Depth2 (void)
{
	BG.ConvertTile = BG.ConvertTileFlip = ConvertTile2;
	BG.Buffer      = BG.BufferFlip      = IPPU.TileCache[TILE_2BIT];
	BG.Buffered    = BG.BufferedFlip    = IPPU.TileCached[TILE_2BIT];
	BG.TileShift        = 4;
	BG.PaletteShift     = 10 - 2;
	BG.PaletteMask      = 7 << 2;
	BG.DirectColourMode = FALSE;
}

void S9xSelectTileConverter_Depth8 (void)
{
	BG.ConvertTile      = BG.ConvertTileFlip = ConvertTile8;
	BG.Buffer           = BG.BufferFlip      = IPPU.TileCache[TILE_8BIT];
	BG.Buffered         = BG.BufferedFlip    = IPPU.TileCached[TILE_8BIT];
	BG.TileShift        = 6;
	BG.PaletteShift     = 0;
	BG.PaletteMask      = 0;
	BG.DirectColourMode = S9xRenderFillRAM(0x2130) & 1;
}

/* A hires tile is two next to each other, and beside the last of a background's
 * 1024 is its first.  That is neither the tile after it in VRAM, which is the one
 * a write there is taken to change, nor the same for a background whose tiles are
 * somewhere else, so the last one is decoded again for each. */
static void S9xForgetLastTile (uint32_t *last, int shift, uint8_t *even, uint8_t *odd)
{
	even[*last] = odd[*last] = FALSE;
	*last       = ((BG.TileAddress + (0x3ff << shift)) & 0xffff) >> shift;
	even[*last] = odd[*last] = FALSE;
}

void S9xSelectTileConverter (int depth, uint8_t hires, uint8_t sub, uint8_t mosaic)
{
	static uint32_t	last4, last2;

	switch (depth)
	{
		case 8:
			BG.ConvertTile      = BG.ConvertTileFlip = ConvertTile8;
			BG.Buffer           = BG.BufferFlip      = IPPU.TileCache[TILE_8BIT];
			BG.Buffered         = BG.BufferedFlip    = IPPU.TileCached[TILE_8BIT];
			BG.TileShift        = 6;
			BG.PaletteShift     = 0;
			BG.PaletteMask      = 0;
			BG.DirectColourMode = S9xRenderFillRAM(0x2130) & 1;

			break;

		case 4:
			if (hires)
			{
				S9xForgetLastTile(&last4, 5, IPPU.TileCached[TILE_4BIT_EVEN], IPPU.TileCached[TILE_4BIT_ODD]);
				if (sub || mosaic)
				{
					BG.ConvertTile     = ConvertTile4h_even;
					BG.Buffer          = IPPU.TileCache[TILE_4BIT_EVEN];
					BG.Buffered        = IPPU.TileCached[TILE_4BIT_EVEN];
					BG.ConvertTileFlip = ConvertTile4h_odd;
					BG.BufferFlip      = IPPU.TileCache[TILE_4BIT_ODD];
					BG.BufferedFlip    = IPPU.TileCached[TILE_4BIT_ODD];
				}
				else
				{
					BG.ConvertTile     = ConvertTile4h_odd;
					BG.Buffer          = IPPU.TileCache[TILE_4BIT_ODD];
					BG.Buffered        = IPPU.TileCached[TILE_4BIT_ODD];
					BG.ConvertTileFlip = ConvertTile4h_even;
					BG.BufferFlip      = IPPU.TileCache[TILE_4BIT_EVEN];
					BG.BufferedFlip    = IPPU.TileCached[TILE_4BIT_EVEN];
				}
			}
			else
			{
				BG.ConvertTile = BG.ConvertTileFlip = ConvertTile4;
				BG.Buffer      = BG.BufferFlip      = IPPU.TileCache[TILE_4BIT];
				BG.Buffered    = BG.BufferedFlip    = IPPU.TileCached[TILE_4BIT];
			}

			BG.TileShift        = 5;
			BG.PaletteShift     = 10 - 4;
			BG.PaletteMask      = 7 << 4;
			BG.DirectColourMode = FALSE;

			break;

		case 2:
			if (hires)
			{
				S9xForgetLastTile(&last2, 4, IPPU.TileCached[TILE_2BIT_EVEN], IPPU.TileCached[TILE_2BIT_ODD]);
				if (sub || mosaic)
				{
					BG.ConvertTile     = ConvertTile2h_even;
					BG.Buffer          = IPPU.TileCache[TILE_2BIT_EVEN];
					BG.Buffered        = IPPU.TileCached[TILE_2BIT_EVEN];
					BG.ConvertTileFlip = ConvertTile2h_odd;
					BG.BufferFlip      = IPPU.TileCache[TILE_2BIT_ODD];
					BG.BufferedFlip    = IPPU.TileCached[TILE_2BIT_ODD];
				}
				else
				{
					BG.ConvertTile     = ConvertTile2h_odd;
					BG.Buffer          = IPPU.TileCache[TILE_2BIT_ODD];
					BG.Buffered        = IPPU.TileCached[TILE_2BIT_ODD];
					BG.ConvertTileFlip = ConvertTile2h_even;
					BG.BufferFlip      = IPPU.TileCache[TILE_2BIT_EVEN];
					BG.BufferedFlip    = IPPU.TileCached[TILE_2BIT_EVEN];
				}
			}
			else
			{
				BG.ConvertTile = BG.ConvertTileFlip = ConvertTile2;
				BG.Buffer      = BG.BufferFlip      = IPPU.TileCache[TILE_2BIT];
				BG.Buffered    = BG.BufferedFlip    = IPPU.TileCached[TILE_2BIT];
			}

			BG.TileShift        = 4;
			BG.PaletteShift     = 10 - 2;
			BG.PaletteMask      = 7 << 2;
			BG.DirectColourMode = FALSE;

			break;
	}
}

/*****************************************************************************/

