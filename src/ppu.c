/***********************************************************************************
  Snes9x - Portable Super Nintendo Entertainment System (TM) emulator.

  (c) Copyright 1996 - 2002  Gary Henderson (gary.henderson@ntlworld.com),
                             Jerremy Koot (jkoot@snes9x.com)

  (c) Copyright 2002 - 2004  Matthew Kendora

  (c) Copyright 2002 - 2005  Peter Bortas (peter@bortas.org)

  (c) Copyright 2004 - 2005  Joel Yliluoma (http:iki.fi/bisqwit/)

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


  Snes9x homepage: http:/www.snes9x.com/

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

#include <stdlib.h>
#include <string.h>
/* Ahead of the emulator headers: on Windows retro_atomic.h brings in
 * windows.h, and winnt.h's CONTEXT has R8 through R15 members that
 * fxinst.h claims as macros for the GSU register file. */
#include <retro_atomic.h>
#if defined(HAVE_THREADS)
#include <rthreads/rthreads.h>
#include <rthreads/retro_eventcount.h>
#include <features/features_cpu.h>
#endif
#include "snes9x.h"
#include "memmap.h"
#include "getset.h"
#include "dma.h"
#include "apu.h"
#include "fxemu.h"
#include "fxinst.h"
#include "sdd1.h"
#include "srtc.h"
#include "controls.h"
#include "crosshairs.h"
#include "display.h"
#include "sdd1emu.h"
#include "spc7110emu.h"
#include "ppu.h"
#include "msu1.h"
#include "tile.h"
#include "cpuexec.h"
#include "fxhires.h"

extern uint8_t	*HDMAMemPointers[8];

extern struct SLineData			LineData[240];
/* Bit-shuffle table for SA-1 SuperFX-style character DMA conversion.
   Indexed [depth][bit_in_byte]. Only depth=2/4/8 are valid SA-1 BG
   depths so the other rows stay zero-initialized. */
static const uint8_t dma_sa1_channels_chars[9][8] = {
	{0},
	{0},
	{0, 1, 0, 1, 0, 1, 0, 1},   /* depth 2 */
	{0},
	{0, 1, 16, 17, 0, 1, 16, 17}, /* depth 4 */
	{0},
	{0},
	{0},
	{0, 1, 16, 17, 32, 33, 48, 49} /* depth 8 */
};

extern bool reduce_sprite_flicker;

#define TILE_PLUS(t, x)	(((t) & 0xfc00) | (((t) + (x)) & 0x3ff))

uint8_t S9xGraphicsInit (void)
{
	uint32_t r, g, b;

	/* Defensive teardown: see Memory.Init() in memmap.c for the rationale.
	   If S9xGraphicsInit is re-entered without an intervening
	   S9xGraphicsDeinit (statically linked frontends), the 5 mallocs
	   below would orphan the previous buffers. S9xGraphicsDeinit is
	   idempotent. */
	S9xGraphicsDeinit();

	S9xInitTileRenderer();
	S9xInstallTileRenderers();

	GFX.DoInterlace = 0;
	GFX.InterlaceFrame = 0;
	GFX.RealPPL = GFX.Pitch >> 1;
	IPPU.OBJChanged = TRUE;
	S9xFixColourBrightness();

	GFX.X2   = (uint16_t *) malloc(sizeof(uint16_t) * 0x10000);
	GFX.ZERO = (uint16_t *) malloc(sizeof(uint16_t) * 0x10000);

#ifdef GEKKO
	GFX.ScreenSize = GFX.Pitch / 2 * SNES_HEIGHT_EXTENDED * (Settings.SupportHiRes ? 2 : 1);
#else
	GFX.ScreenSize = GFX.Pitch / 2 * SNES_HEIGHT_EXTENDED * 2;
#endif
	GFX.SubScreen  = (uint16_t *) malloc(GFX.ScreenSize * sizeof(uint16_t));
	GFX.ZBuffer    = (uint8_t *)  malloc(GFX.ScreenSize);
	GFX.SubZBuffer = (uint8_t *)  malloc(GFX.ScreenSize);

	if (!GFX.X2 || !GFX.ZERO || !GFX.SubScreen || !GFX.ZBuffer || !GFX.SubZBuffer)
	{
		S9xGraphicsDeinit();
		return (FALSE);
	}

	/* Lookup table for color addition */
	memset(GFX.X2, 0, 0x10000 * sizeof(uint16_t));
	for ( r = 0; r <= MAX_RED; r++)
	{
		uint32_t	r2 = r << 1;
		if (r2 > MAX_RED)
			r2 = MAX_RED;

		for ( g = 0; g <= MAX_GREEN; g++)
		{
			uint32_t	g2 = g << 1;
			if (g2 > MAX_GREEN)
				g2 = MAX_GREEN;

			for ( b = 0; b <= MAX_BLUE; b++)
			{
				uint32_t	b2 = b << 1;
				if (b2 > MAX_BLUE)
					b2 = MAX_BLUE;

				GFX.X2[BUILD_PIXEL2(r, g, b)] = BUILD_PIXEL2(r2, g2, b2);
				GFX.X2[BUILD_PIXEL2(r, g, b) & ~ALPHA_BITS_MASK] = BUILD_PIXEL2(r2, g2, b2);
			}
		}
	}

	/* Lookup table for 1/2 color subtraction */
	memset(GFX.ZERO, 0, 0x10000 * sizeof(uint16_t));
	for ( r = 0; r <= MAX_RED; r++)
	{
		uint32_t	r2 = r;
		if (r2 & 0x10)
			r2 &= ~0x10;
		else
			r2 = 0;

		for ( g = 0; g <= MAX_GREEN; g++)
		{
			uint32_t	g2 = g;
			if (g2 & GREEN_HI_BIT)
				g2 &= ~GREEN_HI_BIT;
			else
				g2 = 0;

			for ( b = 0; b <= MAX_BLUE; b++)
			{
				uint32_t b2 = b;

				if (b2 & 0x10)
					b2 &= ~0x10;
				else
					b2 = 0;

				GFX.ZERO[BUILD_PIXEL2(r, g, b)] = BUILD_PIXEL2(r2, g2, b2);
				GFX.ZERO[BUILD_PIXEL2(r, g, b) & ~ALPHA_BITS_MASK] = BUILD_PIXEL2(r2, g2, b2);
			}
		}
	}

	return (TRUE);
}

void S9xGraphicsDeinit (void)
{
	if (GFX.X2)
	{
		free(GFX.X2);
		GFX.X2 = NULL;
	}

	if (GFX.ZERO)
	{
		free(GFX.ZERO);
		GFX.ZERO = NULL;
	}

	if (GFX.SubScreen)  { free(GFX.SubScreen);  GFX.SubScreen  = NULL; }
	if (GFX.ZBuffer)    { free(GFX.ZBuffer);    GFX.ZBuffer    = NULL; }
	if (GFX.SubZBuffer) { free(GFX.SubZBuffer); GFX.SubZBuffer = NULL; }
}

static const int objsize_array[8][4] = {
	{8,	8,	16,	16}, /*0*/
	{8,	8,	32,	32}, /*1*/
	{8,	8,	64,	64}, /*2*/
	{16,	16,	32,	32}, /*3*/
	{16,	16,	64,	64}, /*4*/
	{32,	32,	64,	64}, /*5*/
	{16,	32,	32,	64}, /*6*/
	{16,	32,	32,	32}, /*7*/
};

void SetupOBJ (void)
{
	int	Height, Y_two, SmallWidth, SmallHeight, LargeWidth, LargeHeight, inc, startline;
	uint8_t	S, Y_one, line;

	if(S9xCurRenderRegs->OBJSizeSelect < 8)
	{
		SmallWidth	= objsize_array[S9xCurRenderRegs->OBJSizeSelect][0];
		SmallHeight	= objsize_array[S9xCurRenderRegs->OBJSizeSelect][1];
		LargeWidth	= objsize_array[S9xCurRenderRegs->OBJSizeSelect][2];
		LargeHeight	= objsize_array[S9xCurRenderRegs->OBJSizeSelect][3];
   }else{
      /* default */
      SmallWidth	= objsize_array[4][0];
      SmallHeight	= objsize_array[4][1];
      LargeWidth	= objsize_array[4][2];
      LargeHeight	= objsize_array[4][3];
   }

	inc = S9xCurRenderRegs->InterlaceOBJ ? 2 : 1;
	startline = (S9xCurRenderRegs->InterlaceOBJ && S9xCurRenderRegs->InterlaceFrame) ? 1 : 0;

	/* OK, we have three cases here. Either there's no priority, priority 
	   is normal FirstSprite, or priority is FirstSprite+Y. The first two 
	   are easy, the last is somewhat more ... interesting. 
	   
	   So we split them up. */


	if (!S9xCurRenderRegs->OAMPriorityRotation || !(S9xCurRenderRegs->OAMFlip & S9xCurRenderRegs->OAMAddr & 1)) /* normal case*/
	{
		int i, j;
		uint8_t	LineOBJ[SNES_HEIGHT_EXTENDED], FirstSprite;

		memset(LineOBJ, 0, sizeof(LineOBJ));

		for ( i = 0; i < SNES_HEIGHT_EXTENDED; i++)
		{
			GFX.OBJLines[i].RTOFlags = 0;
			GFX.OBJLines[i].Tiles = (reduce_sprite_flicker ? 60 : 34);
			for ( j = 0; j < 32; j++)
				GFX.OBJLines[i].OBJ[j].Sprite = -1;
		}

		FirstSprite = S9xCurRenderRegs->FirstSprite;
		S = FirstSprite;

		do
		{
			int HPos;
			GFX.OBJWidths[S] = SmallWidth;
			Height = SmallHeight;

			if (S9xCurRenderRegs->OBJ[S].Size)
			{
				GFX.OBJWidths[S] = LargeWidth;
				Height = LargeHeight;
			}

			HPos = S9xCurRenderRegs->OBJ[S].HPos;
			if (HPos == -256)
				HPos = 0;

			if (HPos > -GFX.OBJWidths[S] && HPos <= 256)
			{
				if (HPos < 0)
					GFX.OBJVisibleTiles[S] = (GFX.OBJWidths[S] + HPos + 7) >> 3;
				else
				if (HPos + GFX.OBJWidths[S] > 255)
					GFX.OBJVisibleTiles[S] = (256 - HPos + 7) >> 3;
				else
					GFX.OBJVisibleTiles[S] = GFX.OBJWidths[S] >> 3;

				Y_one = (uint8_t) (S9xCurRenderRegs->OBJ[S].VPos & 0xff);
				for (line = startline; line < Height; Y_one++, line += inc)
				{
					if (Y_one >= SNES_HEIGHT_EXTENDED)
						continue;

					if (LineOBJ[Y_one] >= 32)
					{
						GFX.OBJLines[Y_one].RTOFlags |= 0x40;
						continue;
					}

					GFX.OBJLines[Y_one].Tiles -= GFX.OBJVisibleTiles[S];
					if (GFX.OBJLines[Y_one].Tiles < 0)
						GFX.OBJLines[Y_one].RTOFlags |= 0x80;

					GFX.OBJLines[Y_one].OBJ[LineOBJ[Y_one]].Sprite = S;
					GFX.OBJLines[Y_one].OBJ[LineOBJ[Y_one]].Line = line;

					if (S9xCurRenderRegs->OBJ[S].VFlip)
						/* Yes, Width not Height. It so happens that the*/
						/* sprites with H=2*W flip as two WxW sprites.*/
						GFX.OBJLines[Y_one].OBJ[LineOBJ[Y_one]].Line ^= (GFX.OBJWidths[S] - 1);

					LineOBJ[Y_one]++;
				}
			}

			S = (S + 1) & 0x7f;
		} while (S != FirstSprite);
	}
	else /* evil FirstSprite+Y case*/
	{
		static uint8_t	OBJOnLine[SNES_HEIGHT_EXTENDED][128];
      uint8_t AnyOBJOnLine[SNES_HEIGHT_EXTENDED];
      memset(AnyOBJOnLine, FALSE, sizeof(AnyOBJOnLine));

		/* First, find out which sprites are on which lines*/

		for (S = 0; S < 128; S++)
		{
         int HPos = S9xCurRenderRegs->OBJ[S].HPos;
         if (HPos == -256)
            HPos = 256;

			if (S9xCurRenderRegs->OBJ[S].Size)
			{
				GFX.OBJWidths[S] = LargeWidth;
				Height = LargeHeight;
			}
         else
         {
            GFX.OBJWidths[S] = SmallWidth;
            Height = SmallHeight;
         }

			if (HPos > -GFX.OBJWidths[S] && HPos <= 256)
			{
				if (HPos < 0)
					GFX.OBJVisibleTiles[S] = (GFX.OBJWidths[S] + HPos + 7) >> 3;
				else
				if (HPos + GFX.OBJWidths[S] >= 257)
					GFX.OBJVisibleTiles[S] = (257 - HPos + 7) >> 3;
				else
					GFX.OBJVisibleTiles[S] = GFX.OBJWidths[S] >> 3;

				Y_one = (uint8_t) (S9xCurRenderRegs->OBJ[S].VPos & 0xff);
				for (line = startline; line < Height; Y_one++, line += inc)
				{
					if (Y_one >= SNES_HEIGHT_EXTENDED)
						continue;

               if (!AnyOBJOnLine[Y_one])
               {
                  memset(OBJOnLine[Y_one], 0, sizeof(OBJOnLine[Y_one]));
                  AnyOBJOnLine[Y_one] = TRUE;
               }

					if (S9xCurRenderRegs->OBJ[S].VFlip)
						/* Yes, Width not Height. It so happens that the*/
						/* sprites with H=2*W flip as two WxW sprites.*/
						OBJOnLine[Y_one][S] ^= (GFX.OBJWidths[S] - 1);
					OBJOnLine[Y_one][S] |= 0x80;
				}
			}
		}

		/* Now go through and pull out those OBJ that are actually visible.*/
		for (Y_two = 0; Y_two < SNES_HEIGHT_EXTENDED; Y_two++)
		{
			uint8_t FirstSprite;
			int	j;

			GFX.OBJLines[Y_two].RTOFlags = 0;
			GFX.OBJLines[Y_two].Tiles = (reduce_sprite_flicker ? 60 : 34);

			FirstSprite = (S9xCurRenderRegs->FirstSprite + Y_two) & 0x7f;
			S = FirstSprite;
			j = 0;

         if (AnyOBJOnLine[Y_two])
         {
            do
            {
               if (OBJOnLine[Y_two][S])
               {
                  if (j >= 32)
                  {
                     GFX.OBJLines[Y_two].RTOFlags |= 0x40;
                     break;
                  }

                  GFX.OBJLines[Y_two].Tiles -= GFX.OBJVisibleTiles[S];
                  if (GFX.OBJLines[Y_two].Tiles < 0)
                     GFX.OBJLines[Y_two].RTOFlags |= 0x80;
                  GFX.OBJLines[Y_two].OBJ[j].Sprite = S;
                  GFX.OBJLines[Y_two].OBJ[j++].Line = OBJOnLine[Y_two][S] & ~0x80;
               }

               S = (S + 1) & 0x7f;
            } while (S != FirstSprite);
         }

			if (j < 32)
				GFX.OBJLines[Y_two].OBJ[j].Sprite = -1;
		}
	}

	/* Cleared where the span is recorded instead: this runs on the
	   renderer's side, and the flag belongs to the CPU. */
}


static void DrawOBJS (int D)
{
	uint32_t Y, Offset;
	int O, S, t, x, PixWidth;
	void (*DrawTile) (uint32_t, uint32_t, uint32_t, uint32_t) = NULL;
	void (*DrawClippedTile) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = NULL;

	PixWidth = S9xCurRenderRegs->QuadWidthPixels ? 4 : (S9xCurRenderRegs->DoubleWidthPixels ? 2 : 1);
	BG.InterlaceLine = S9xCurRenderRegs->InterlaceFrame ? 8 : 0;
	GFX.Z1 = 2;

	{
	/* Batch scanline runs over which the per-line sprite state is
	 * provably identical, the same way the background dispatchers
	 * batch scroll-constant runs. Two lines are batchable when their
	 * OBJ lists carry the same sprites in the same order with each
	 * sprite's tile line advanced by exactly one, and the same tile
	 * budget. Then the entire per-sprite setup, tile-budget walk and
	 * window-clip walk are line-invariant, and every draw site can
	 * issue one LineCount=n call instead of n LineCount=1 calls. A
	 * pixel belongs to exactly one line and within that line sprites
	 * are still written in list order, so equal-priority overlap
	 * resolves identically and output is bit-exact. Vertically
	 * flipped sprites step their tile line backwards and so simply
	 * fail the probe, keeping those runs on the per-line path, as does
	 * interlace. Wider pixels change nothing here: a tile renderer
	 * writes within its own lines at any width. A sprite whose batch
	 * crosses its 8-row tile band renders as two spans, the second
	 * band-aligned with the tile row group re-derived. */
	uint32_t BatchL;
	uint8_t batch_cfg = (!S9xCurRenderRegs->Interlace && !S9xCurRenderRegs->InterlaceOBJ);

	for ( Y = S9xCurRenderRegs->StartY, Offset = Y * S9xCurRenderRegs->PPL; Y <= S9xCurRenderRegs->EndY; Y += BatchL, Offset += BatchL * S9xCurRenderRegs->PPL)
	{
		int I, tiles;

		BatchL = 1;
		if (batch_cfg)
		{
			while (Y + BatchL <= S9xCurRenderRegs->EndY && BatchL < 8 &&
			       GFX.OBJLines[Y].Tiles == GFX.OBJLines[Y + BatchL].Tiles)
			{
				int k, eq = 1;
				for (k = 0; k < 32; k++)
				{
					int sA = GFX.OBJLines[Y].OBJ[k].Sprite;
					int sB = GFX.OBJLines[Y + BatchL].OBJ[k].Sprite;
					if (sA != sB)
					{
						eq = 0;
						break;
					}
					if (sA < 0)
						break;
					if (GFX.OBJLines[Y + BatchL].OBJ[k].Line != GFX.OBJLines[Y].OBJ[k].Line + BatchL)
					{
						eq = 0;
						break;
					}
				}
				if (!eq)
					break;
				BatchL++;
			}
		}

		I = 0;
		tiles = GFX.OBJLines[Y].Tiles;

		for ( S = GFX.OBJLines[Y].OBJ[I].Sprite; S >= 0; S = (++I < 32) ? GFX.OBJLines[Y].OBJ[I].Sprite : -1)
		{
			int	BaseTile, BaseTile2, TileX, TileLine, TileInc, DrawMode, clip, next_clip, X;
			uint32_t Span1, Span2, Line0;

			tiles += GFX.OBJVisibleTiles[S];
			if (tiles <= 0)
				continue;

			Line0 = GFX.OBJLines[Y].OBJ[I].Line;
			BaseTile = (((Line0 << 1) + (S9xCurRenderRegs->OBJ[S].Name & 0xf0)) & 0xf0) | (S9xCurRenderRegs->OBJ[S].Name & 0x100) | (S9xCurRenderRegs->OBJ[S].Palette << 10);
			TileX = S9xCurRenderRegs->OBJ[S].Name & 0x0f;
			TileLine = (Line0 & 7) * 8;
			TileInc = 1;

			Span1 = 8 - (Line0 & 7);
			if (Span1 > BatchL)
				Span1 = BatchL;
			Span2 = BatchL - Span1;
			BaseTile2 = ((((Line0 + Span1) << 1) + (S9xCurRenderRegs->OBJ[S].Name & 0xf0)) & 0xf0) | (S9xCurRenderRegs->OBJ[S].Name & 0x100) | (S9xCurRenderRegs->OBJ[S].Palette << 10);

			if (S9xCurRenderRegs->OBJ[S].HFlip)
			{
				TileX = (TileX + (GFX.OBJWidths[S] >> 3) - 1) & 0x0f;
				BaseTile |= H_FLIP;
				BaseTile2 |= H_FLIP;
				TileInc = -1;
			}

			GFX.Z2 = D + S9xCurRenderRegs->OBJ[S].Priority * 4;

			DrawMode = 3;
			clip = 0;
			next_clip = -1000;
			X = S9xCurRenderRegs->OBJ[S].HPos;

			if (X == -256)
				X = 256;

			for ( t = tiles, O = Offset + X * PixWidth; X <= 256 && X < S9xCurRenderRegs->OBJ[S].HPos + GFX.OBJWidths[S]; TileX = (TileX + TileInc) & 0x0f, X += 8, O += 8 * PixWidth)
			{
				if (X < -7 || --t < 0 || X == 256)
					continue;

				for ( x = X; x < X + 8;)
				{
					if (x >= next_clip)
					{
						for (; clip < GFX.Clip[4].Count && GFX.Clip[4].Left[clip] <= x; clip++) ;
						if (clip == 0 || x >= GFX.Clip[4].Right[clip - 1])
						{
							DrawMode = 0;
							next_clip = ((clip < GFX.Clip[4].Count) ? GFX.Clip[4].Left[clip] : 1000);
						}
						else
						{
							DrawMode = GFX.Clip[4].DrawMode[clip - 1];
							next_clip = GFX.Clip[4].Right[clip - 1];
							GFX.ClipColors = !(DrawMode & 1);

							if (BG.EnableMath && (S9xCurRenderRegs->OBJ[S].Palette & 4) && (DrawMode & 2))
							{
								DrawTile = GFX.DrawTileMath;
								DrawClippedTile = GFX.DrawClippedTileMath;
							}
							else
							{
								DrawTile = GFX.DrawTileNomath;
								DrawClippedTile = GFX.DrawClippedTileNomath;
							}
						}
					}

					if (x == X && x + 8 < next_clip)
					{
						if (DrawMode)
						{
							DrawTile(BaseTile | TileX, O, TileLine, Span1);
							if (Span2)
								DrawTile(BaseTile2 | TileX, O + Span1 * S9xCurRenderRegs->PPL, 0, Span2);
						}
						x += 8;
					}
					else
					{
						int	w = (next_clip <= X + 8) ? next_clip - x : X + 8 - x;
						if (DrawMode)
						{
							DrawClippedTile(BaseTile | TileX, O, x - X, w, TileLine, Span1);
							if (Span2)
								DrawClippedTile(BaseTile2 | TileX, O + Span1 * S9xCurRenderRegs->PPL, x - X, w, 0, Span2);
						}
						x += w;
					}
				}
			}
		}
	}
	}
}

/* Whether a tile is known to have nothing to draw.  Much of a layer usually
 * is, and a renderer is a lot to call to find that out.  A tile that has not
 * been decoded yet does not count; drawing it decodes it. */
static INLINE int BackgroundTileBlank (uint32_t Tile)
{
	uint32_t	TileAddr = BG.TileAddress + ((Tile & 0x3ff) << BG.TileShift);

	return (((Tile & H_FLIP) ? BG.BufferedFlip : BG.Buffered)[(TileAddr & 0xffff) >> BG.TileShift] == BLANK_TILE);
}

static void DrawBackground (int bg, uint8_t Zh, uint8_t Zl)
{
	void (*DrawTile) (uint32_t, uint32_t, uint32_t, uint32_t);
	void (*DrawClippedTile) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

	int clip, OffsetMask, OffsetShift, PixWidth;
	uint32_t	Lines, Tile, Y;
	uint16_t	*SC0, *SC1, *SC2, *SC3;
	uint8_t HiresInterlace;

	BG.TileAddress = S9xCurRenderRegs->BG[bg].NameBase << 1;

	SC0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[bg].SCBase << 1];
	SC1 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC0 + 1024 : SC0;
	if (SC1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC1 -= 0x8000;
	SC2 = (S9xCurRenderRegs->BG[bg].SCSize & 2) ? SC1 + 1024 : SC0;
	if (SC2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC2 -= 0x8000;
	SC3 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC2 + 1024 : SC2;
	if (SC3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC3 -= 0x8000;

	OffsetMask  = (BG.TileSizeH == 16) ? 0x3ff : 0x1ff;
	OffsetShift = (BG.TileSizeV == 16) ? 4 : 3;
	PixWidth = S9xCurRenderRegs->QuadWidthPixels ? 4 : (S9xCurRenderRegs->DoubleWidthPixels ? 2 : 1);
	HiresInterlace = S9xCurRenderRegs->Interlace && S9xCurRenderRegs->DoubleWidthPixels;

	for ( clip = 0; clip < GFX.Clip[bg].Count; clip++)
	{
		GFX.ClipColors = !(GFX.Clip[bg].DrawMode[clip] & 1);

		if (BG.EnableMath && (GFX.Clip[bg].DrawMode[clip] & 2))
		{
			DrawTile = GFX.DrawTileMath;
			DrawClippedTile = GFX.DrawClippedTileMath;
		}
		else
		{
			DrawTile = GFX.DrawTileNomath;
			DrawClippedTile = GFX.DrawClippedTileNomath;
		}

		for ( Y = S9xCurRenderRegs->StartY; Y <= S9xCurRenderRegs->EndY; Y += Lines)
		{
			uint32_t Y2, VOffset, HOffset, TilemapRow, Left, Right, Offset, HPos, HTile, Width;
			uint32_t t1 = 0;
			uint32_t t2 = 16;
			uint16_t	*t;
			uint16_t  *b1 = SC0;
			uint16_t  *b2 = SC1;
			int VirtAlign;

			Y2 = HiresInterlace ? Y * 2 + S9xCurRenderRegs->InterlaceFrame : Y;
			VOffset = LineData[Y].BG[bg].VOffset + HiresInterlace;
			HOffset = LineData[Y].BG[bg].HOffset;
			VirtAlign = ((Y2 + VOffset) & 7) >> HiresInterlace;

			/* Stops at the span's last line rather than reading past it.
			   Lines is clamped to EndY below in any case, so this only
			   declines to read scanline state the span does not own --
			   state the CPU may be writing while this draws. */
			for (Lines = 1; Lines < GFX.LinesPerTile - VirtAlign
					&& Y + Lines <= S9xCurRenderRegs->EndY; Lines++)
			{
				if ((VOffset != LineData[Y + Lines].BG[bg].VOffset) || (HOffset != LineData[Y + Lines].BG[bg].HOffset))
					break;
			}

			if (Y + Lines > S9xCurRenderRegs->EndY)
				Lines = S9xCurRenderRegs->EndY - Y + 1;

			VirtAlign <<= 3;

			TilemapRow = (VOffset + Y2) >> OffsetShift;
			BG.InterlaceLine = ((VOffset + Y2) & 1) << 3;

			if ((VOffset + Y2) & 8)
			{
				t1 = 16;
				t2 = 0;
			}

			if (TilemapRow & 0x20)
			{
				b1 = SC2;
				b2 = SC3;
			}

			b1 += (TilemapRow & 0x1f) << 5;
			b2 += (TilemapRow & 0x1f) << 5;

			Left   = GFX.Clip[bg].Left[clip];
			Right  = GFX.Clip[bg].Right[clip];
			Offset = Left * PixWidth + Y * S9xCurRenderRegs->PPL;
			HPos   = (HOffset + Left) & OffsetMask;
			HTile  = HPos >> 3;

			if (BG.TileSizeH == 8)
			{
				if (HTile > 31)
					t = b2 + (HTile & 0x1f);
				else
					t = b1 + HTile;
			}
			else
			{
				if (HTile > 63)
					t = b2 + ((HTile >> 1) & 0x1f);
				else
					t = b1 + (HTile >> 1);
			}

			Width = Right - Left;

			if (HPos & 7)
			{
				uint32_t l, w;

				l = HPos & 7;
				w = 8 - l;

				if (w > Width)
					w = Width;

				Offset -= l * PixWidth;
				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				if (BG.TileSizeH == 8)
				{
					DrawClippedTile(Tile, Offset, l, w, VirtAlign, Lines);
					t++;
					if (HTile == 31)
						t = b2;
					else
					if (HTile == 63)
						t = b1;
				}
				else
				{
					if (!(Tile & H_FLIP))
						DrawClippedTile(TILE_PLUS(Tile, (HTile & 1)), Offset, l, w, VirtAlign, Lines);
					else
						DrawClippedTile(TILE_PLUS(Tile, 1 - (HTile & 1)), Offset, l, w, VirtAlign, Lines);
					t += HTile & 1;
					if (HTile == 63)
						t = b2;
					else
					if (HTile == 127)
						t = b1;
				}

				HTile++;
				Offset += 8 * PixWidth;
				Width -= w;
			}

			if (BG.TileSizeH == 8)
			{
				/* Runs of tiles up to where the tilemap goes on in the
				   other screen */
				while (Width >= 8)
				{
					uint32_t	Run = 32 - (HTile & 0x1f);

					if (Run > (Width >> 3))
						Run = Width >> 3;

					HTile = (HTile + Run) & 0x3f;
					Width -= Run << 3;

					for ( ; Run; Run--, t++, Offset += 8 * PixWidth)
					{
						Tile = READ_WORD(t);

						if (BG.TileSizeV == 16)
							Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

						if (BackgroundTileBlank(Tile))
							continue;

						GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;
						DrawTile(Tile, Offset, VirtAlign, Lines);
					}

					if (HTile == 32)
						t = b2;
					else
					if (HTile == 0)
						t = b1;
				}
			}
			else
			while (Width >= 8)
			{
				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				Tile = TILE_PLUS(Tile, (Tile & H_FLIP) ? 1 - (HTile & 1) : (HTile & 1));
				if (!BackgroundTileBlank(Tile))
					DrawTile(Tile, Offset, VirtAlign, Lines);

				t += HTile & 1;
				if (HTile == 63)
					t = b2;
				else
				if (HTile == 127)
					t = b1;

				HTile++;
				Offset += 8 * PixWidth;
				Width -= 8;
			}

			if (Width)
			{
				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				if (BG.TileSizeH == 8)
					DrawClippedTile(Tile, Offset, 0, Width, VirtAlign, Lines);
				else
				{
					if (!(Tile & H_FLIP))
						DrawClippedTile(TILE_PLUS(Tile, (HTile & 1)), Offset, 0, Width, VirtAlign, Lines);
					else
						DrawClippedTile(TILE_PLUS(Tile, 1 - (HTile & 1)), Offset, 0, Width, VirtAlign, Lines);
				}
			}
		}
	}
}

/* RealScreenColors invariant across the whole backdrop pass: backdrop
 * has no per-tile palette slice (unlike SELECT_PALETTE for regular
 * tiles) and no Direct Colour Mode (unlike Mode 7), so it's always
 * S9xCurRenderRegs->ScreenColors. Hoist out of the per-clip-region loop and out
 * of the 28 individual backdrop renderers. The renderers still pick
 * ScreenColors per-call via ClipColors ? BlackColourMap :
 * RealScreenColors, since BlackColourMap is private to tile.c. */
#define DRAW_BACKDROP_NO_MATH() \
	Offset = S9xCurRenderRegs->StartY * S9xCurRenderRegs->PPL; \
	GFX.RealScreenColors = S9xCurRenderRegs->ScreenColors; \
	for ( clip = 0; clip < GFX.Clip[5].Count; clip++) \
	{ \
		GFX.ClipColors = !(GFX.Clip[5].DrawMode[clip] & 1); \
		GFX.DrawBackdropNomath(Offset, GFX.Clip[5].Left[clip] << GFX.BackdropShift, GFX.Clip[5].Right[clip] << GFX.BackdropShift); \
	}

#define DrawBackdrop() \
	Offset = S9xCurRenderRegs->StartY * S9xCurRenderRegs->PPL; \
	GFX.RealScreenColors = S9xCurRenderRegs->ScreenColors; \
	for ( clip = 0; clip < GFX.Clip[5].Count; clip++) \
	{ \
		GFX.ClipColors = !(GFX.Clip[5].DrawMode[clip] & 1); \
		\
		if (BG.EnableMath && (GFX.Clip[5].DrawMode[clip] & 2)) \
			GFX.DrawBackdropMath(Offset, GFX.Clip[5].Left[clip] << GFX.BackdropShift, GFX.Clip[5].Right[clip] << GFX.BackdropShift); \
		else \
			GFX.DrawBackdropNomath(Offset, GFX.Clip[5].Left[clip] << GFX.BackdropShift, GFX.Clip[5].Right[clip] << GFX.BackdropShift); \
	}

static void DrawBackgroundMosaic (int bg, uint8_t Zh, uint8_t Zl)
{
	void (*DrawPix) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

	uint32_t	Tile, Y;
	uint16_t	*SC0, *SC1, *SC2, *SC3;
	int	clip, Lines, OffsetMask, OffsetShift, PixWidth, MosaicStart;
	uint8_t HiresInterlace;
	uint32_t	above_first;

	BG.TileAddress = S9xCurRenderRegs->BG[bg].NameBase << 1;

	SC0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[bg].SCBase << 1];
	SC1 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC0 + 1024 : SC0;
	if (SC1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC1 -= 0x8000;
	SC2 = (S9xCurRenderRegs->BG[bg].SCSize & 2) ? SC1 + 1024 : SC0;
	if (SC2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC2 -= 0x8000;
	SC3 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC2 + 1024 : SC2;
	if (SC3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC3 -= 0x8000;

	OffsetMask  = (BG.TileSizeH == 16) ? 0x3ff : 0x1ff;
	OffsetShift = (BG.TileSizeV == 16) ? 4 : 3;
	PixWidth = S9xCurRenderRegs->QuadWidthPixels ? 4 : (S9xCurRenderRegs->DoubleWidthPixels ? 2 : 1);
	HiresInterlace = S9xCurRenderRegs->Interlace && S9xCurRenderRegs->DoubleWidthPixels;

	/* how much of the first block is in the lines before */
	above_first = ((uint32_t) S9xCurRenderRegs->StartY - S9xCurRenderRegs->MosaicStart) % S9xCurRenderRegs->Mosaic;

	for ( clip = 0; clip < GFX.Clip[bg].Count; clip++)
	{
		GFX.ClipColors = !(GFX.Clip[bg].DrawMode[clip] & 1);

		if (BG.EnableMath && (GFX.Clip[bg].DrawMode[clip] & 2))
			DrawPix = GFX.DrawMosaicPixelMath;
		else
			DrawPix = GFX.DrawMosaicPixelNomath;

		MosaicStart = above_first;
		for ( Y = S9xCurRenderRegs->StartY - MosaicStart; Y <= S9xCurRenderRegs->EndY; Y += S9xCurRenderRegs->Mosaic)
		{
			uint32_t	Y2, VOffset, HOffset, TilemapRow,
			Left, Right, Offset, HPos, HTile, Width;
			uint16_t *t;
			int VirtAlign;
			uint32_t t1 = 0;
			uint32_t t2 = 16;
			uint16_t *b1 = SC0;
			uint16_t *b2 = SC1;

			Y2 = Y << HiresInterlace;
			VOffset = LineData[Y].BG[bg].VOffset + HiresInterlace;
			HOffset = LineData[Y].BG[bg].HOffset;

			Lines = S9xCurRenderRegs->Mosaic - MosaicStart;
			if (Y + MosaicStart + Lines > S9xCurRenderRegs->EndY)
				Lines = S9xCurRenderRegs->EndY - Y - MosaicStart + 1;

			VirtAlign = (((Y2 + VOffset) & 7) >> HiresInterlace) << 3;

			TilemapRow = (VOffset + Y2) >> OffsetShift;
			BG.InterlaceLine = ((VOffset + Y2) & 1) << 3;

			if ((VOffset + Y2) & 8)
			{
				t1 = 16;
				t2 = 0;
			}

			if (TilemapRow & 0x20)
			{
				b1 = SC2;
				b2 = SC3;
			}

			b1 += (TilemapRow & 0x1f) << 5;
			b2 += (TilemapRow & 0x1f) << 5;

			Left   = GFX.Clip[bg].Left[clip];
			Right  = GFX.Clip[bg].Right[clip];
			Offset = Left * PixWidth + (Y + MosaicStart) * S9xCurRenderRegs->PPL;
			HPos   = (HOffset + Left - (Left % S9xCurRenderRegs->Mosaic)) & OffsetMask;
			HTile  = HPos >> 3;

			if (BG.TileSizeH == 8)
			{
				if (HTile > 31)
					t = b2 + (HTile & 0x1f);
				else
					t = b1 + HTile;
			}
			else
			{
				if (HTile > 63)
					t = b2 + ((HTile >> 1) & 0x1f);
				else
					t = b1 + (HTile >> 1);
			}

			Width = Right - Left;

			HPos &= 7;

			while (Left < Right)
			{
				uint32_t	w = S9xCurRenderRegs->Mosaic - (Left % S9xCurRenderRegs->Mosaic);
				if (w > Width)
					w = Width;

				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				if (BG.TileSizeH == 8)
					DrawPix(Tile, Offset, VirtAlign, HPos & 7, w, Lines);
				else
				{
					if (!(Tile & H_FLIP))
						DrawPix(TILE_PLUS(Tile, (HTile & 1)), Offset, VirtAlign, HPos & 7, w, Lines);
					else
						DrawPix(TILE_PLUS(Tile, 1 - (HTile & 1)), Offset, VirtAlign, HPos & 7, w, Lines);
				}

				HPos += S9xCurRenderRegs->Mosaic;

				while (HPos >= 8)
				{
					HPos -= 8;

					if (BG.TileSizeH == 8)
					{
						t++;
						if (HTile == 31)
							t = b2;
						else
						if (HTile == 63)
							t = b1;
					}
					else
					{
						t += HTile & 1;
						if (HTile == 63)
							t = b2;
						else
						if (HTile == 127)
							t = b1;
					}

					HTile++;
				}

				Offset += w * PixWidth;
				Width -= w;
				Left += w;
			}

			MosaicStart = 0;
		}
	}
}

static void DrawBackgroundOffset (int bg, uint8_t Zh, uint8_t Zl, int VOffOff)
{
	void (*DrawClippedTile) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

	int clip, OffsetMask, OffsetShift, Offset2Mask, Offset2Shift,
	OffsetEnableMask, PixWidth;
	uint32_t	Tile, Y;
	uint8_t	HiresInterlace;
	uint16_t	*SC0, *SC1, *SC2, *SC3;
	uint16_t	*BPS0, *BPS1, *BPS2, *BPS3;

	BG.TileAddress = S9xCurRenderRegs->BG[bg].NameBase << 1;

	BPS0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[2].SCBase << 1];
	BPS1 = (S9xCurRenderRegs->BG[2].SCSize & 1) ? BPS0 + 1024 : BPS0;
	if (BPS1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS1 -= 0x8000;
	BPS2 = (S9xCurRenderRegs->BG[2].SCSize & 2) ? BPS1 + 1024 : BPS0;
	if (BPS2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS2 -= 0x8000;
	BPS3 = (S9xCurRenderRegs->BG[2].SCSize & 1) ? BPS2 + 1024 : BPS2;
	if (BPS3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS3 -= 0x8000;

	SC0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[bg].SCBase << 1];
	SC1 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC0 + 1024 : SC0;
	if (SC1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC1 -= 0x8000;
	SC2 = (S9xCurRenderRegs->BG[bg].SCSize & 2) ? SC1 + 1024 : SC0;
	if (SC2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC2 -= 0x8000;
	SC3 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC2 + 1024 : SC2;
	if (SC3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC3 -= 0x8000;

	OffsetMask   = (BG.TileSizeH   == 16) ? 0x3ff : 0x1ff;
	OffsetShift  = (BG.TileSizeV   == 16) ? 4 : 3;
	Offset2Mask  = (BG.OffsetSizeH == 16) ? 0x3ff : 0x1ff;
	Offset2Shift = (BG.OffsetSizeV == 16) ? 4 : 3;
	OffsetEnableMask = 0x2000 << bg;
	PixWidth = S9xCurRenderRegs->QuadWidthPixels ? 4 : (S9xCurRenderRegs->DoubleWidthPixels ? 2 : 1);
	HiresInterlace = S9xCurRenderRegs->Interlace && S9xCurRenderRegs->DoubleWidthPixels;

	for ( clip = 0; clip < GFX.Clip[bg].Count; clip++)
	{
		uint32_t BatchLines;

		GFX.ClipColors = !(GFX.Clip[bg].DrawMode[clip] & 1);

		if (BG.EnableMath && (GFX.Clip[bg].DrawMode[clip] & 2))
			DrawClippedTile = GFX.DrawClippedTileMath;
		else
			DrawClippedTile = GFX.DrawClippedTileNomath;

		for ( Y = S9xCurRenderRegs->StartY; Y <= S9xCurRenderRegs->EndY; Y += BatchLines)
		{
			uint32_t Y2, VOff, HOff, HOffsetRow, VOffsetRow,
			Left, Right, Offset, LineHOffset, Width;
			uint16_t	*s;
			uint16_t  *s1 = BPS0;
			uint16_t  *s2 = BPS1;
			int32_t VOffsetOffset;
			uint8_t left_edge;

			/* Batch scroll-constant scanline runs, like DrawBackground
			 * does. The per-column offset words come from VRAM, which
			 * cannot change inside one rendering catch-up, so within a
			 * run of lines whose offset-source (BG3) scroll and consumer
			 * scroll are all unchanged, every column's effective H/V
			 * offset is identical line to line. OPT alignment is per
			 * column, so a batch is rendered as at most two tile spans
			 * per column (split where that column crosses its 8-row tile
			 * band; the second span starts band-aligned). Hires and
			 * interlace keep the original per-line path: their Y2
			 * stepping and VirtAlign halving are not corpus-verifiable
			 * here, and they are rare in OPT modes. */
			BatchLines = 1;
			if (PixWidth == 1 && !S9xCurRenderRegs->Interlace)
			{
				while (Y + BatchLines <= S9xCurRenderRegs->EndY && BatchLines < 8 &&
				       LineData[Y].BG[2].VOffset  == LineData[Y + BatchLines].BG[2].VOffset  &&
				       LineData[Y].BG[2].HOffset  == LineData[Y + BatchLines].BG[2].HOffset  &&
				       LineData[Y].BG[bg].VOffset == LineData[Y + BatchLines].BG[bg].VOffset &&
				       LineData[Y].BG[bg].HOffset == LineData[Y + BatchLines].BG[bg].HOffset)
					BatchLines++;
			}

			Y2 = HiresInterlace ? Y * 2 + S9xCurRenderRegs->InterlaceFrame : Y;
			VOff = LineData[Y].BG[2].VOffset - 1;
			HOff = LineData[Y].BG[2].HOffset;
			HOffsetRow = VOff >> Offset2Shift;
			VOffsetRow = (VOff + VOffOff) >> Offset2Shift;


			if (HOffsetRow & 0x20)
			{
				s1 = BPS2;
				s2 = BPS3;
			}

			s1 += (HOffsetRow & 0x1f) << 5;
			s2 += (HOffsetRow & 0x1f) << 5;
			s = ((VOffsetRow & 0x20) ? BPS2 : BPS0) + ((VOffsetRow & 0x1f) << 5);
			VOffsetOffset = s - s1;

			Left  = GFX.Clip[bg].Left[clip];
			Right = GFX.Clip[bg].Right[clip];
			Offset = Left * PixWidth + Y * S9xCurRenderRegs->PPL;
			LineHOffset = LineData[Y].BG[bg].HOffset;
			left_edge = (Left < (8 - (LineHOffset & 7)));
			Width = Right - Left;

			while (Left < Right)
			{
				uint32_t	VOffset, HOffset, HPos, HTile, l, w;
				uint16_t HCellOffset, VCellOffset, *t;
				int HOffTile, VirtAlign, TilemapRow;
				uint32_t t1 = 0;
				uint32_t t2 = 16;
				uint16_t *b1 = SC0;
				uint16_t *b2 = SC1;

				if (left_edge)
				{
					/* SNES cannot do OPT for leftmost tile column*/
					VOffset = LineData[Y].BG[bg].VOffset;
					HOffset = LineHOffset;
					left_edge = FALSE;
				}
				else
				{
					HOffTile = ((HOff + Left - 1) & Offset2Mask) >> 3;

					if (BG.OffsetSizeH == 8)
					{
						if (HOffTile > 31)
							s = s2 + (HOffTile & 0x1f);
						else
							s = s1 + HOffTile;
					}
					else
					{
						if (HOffTile > 63)
							s = s2 + ((HOffTile >> 1) & 0x1f);
						else
							s = s1 + (HOffTile >> 1);
					}

					HCellOffset = READ_WORD(s);
					VCellOffset = 0;

					if (VOffOff)
						VCellOffset = READ_WORD((uint16_t *) Memory.VRAM
								+ (((s - (uint16_t *) Memory.VRAM) + VOffsetOffset) & 0x7fff));
					else if (HCellOffset & 0x8000)
					{
						VCellOffset = HCellOffset;
						HCellOffset = 0;
					}

					if (VCellOffset & OffsetEnableMask)
						VOffset = VCellOffset + 1;
					else
						VOffset = LineData[Y].BG[bg].VOffset;

					if (HCellOffset & OffsetEnableMask)
						HOffset = (HCellOffset & ~7) | (LineHOffset & 7);
					else
						HOffset = LineHOffset;
				}

				VOffset += HiresInterlace;

				VirtAlign = (((Y2 + VOffset) & 7) >> HiresInterlace) << 3;
				TilemapRow = (VOffset + Y2) >> OffsetShift;
				BG.InterlaceLine = ((VOffset + Y2) & 1) << 3;

				if ((VOffset + Y2) & 8)
				{
					t1 = 16;
					t2 = 0;
				}


				if (TilemapRow & 0x20)
				{
					b1 = SC2;
					b2 = SC3;
				}

				b1 += (TilemapRow & 0x1f) << 5;
				b2 += (TilemapRow & 0x1f) << 5;

				HPos = (HOffset + Left) & OffsetMask;
				HTile = HPos >> 3;

				if (BG.TileSizeH == 8)
				{
					if (HTile > 31)
						t = b2 + (HTile & 0x1f);
					else
						t = b1 + HTile;
				}
				else
				{
					if (HTile > 63)
						t = b2 + ((HTile >> 1) & 0x1f);
					else
						t = b1 + (HTile >> 1);
				}

				l = HPos & 7;
				w = 8 - l;

				if (w > Width)
					w = Width;

				Offset -= l * PixWidth;
				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				{
					uint32_t DrawnTile, Span1;

					if (BG.TileSizeH == 8)
						DrawnTile = Tile;
					else if (!(Tile & H_FLIP))
						DrawnTile = TILE_PLUS(Tile, (HTile & 1));
					else
						DrawnTile = TILE_PLUS(Tile, 1 - (HTile & 1));

					Span1 = 8 - ((Y2 + VOffset) & 7);
					if (Span1 > BatchLines)
						Span1 = BatchLines;

					if (!BackgroundTileBlank(DrawnTile))
						DrawClippedTile(DrawnTile, Offset, l, w, VirtAlign, Span1);

					if (Span1 < BatchLines)
					{
						/* This column's batch crosses into the next
						 * 8-row tile band: re-derive the tile entry at
						 * the band boundary (which may be a new tilemap
						 * row, or for 16-pixel-tall tiles the other half
						 * of the same entry), reload priority from the
						 * new entry, and render the remainder starting
						 * band-aligned. */
						uint32_t Yv2, Tile2, Drawn2;
						uint32_t T1 = 0, T2 = 16;
						uint16_t *B1 = SC0, *B2 = SC1, *T;
						int TmRow2;

						Yv2 = VOffset + Y2 + Span1;
						TmRow2 = (int) (Yv2 >> OffsetShift);

						if (Yv2 & 8)
						{
							T1 = 16;
							T2 = 0;
						}

						if (TmRow2 & 0x20)
						{
							B1 = SC2;
							B2 = SC3;
						}

						B1 += (TmRow2 & 0x1f) << 5;
						B2 += (TmRow2 & 0x1f) << 5;

						if (BG.TileSizeH == 8)
						{
							if (HTile > 31)
								T = B2 + (HTile & 0x1f);
							else
								T = B1 + HTile;
						}
						else
						{
							if (HTile > 63)
								T = B2 + ((HTile >> 1) & 0x1f);
							else
								T = B1 + (HTile >> 1);
						}

						Tile2 = READ_WORD(T);
						GFX.Z1 = GFX.Z2 = (Tile2 & 0x2000) ? Zh : Zl;

						if (BG.TileSizeV == 16)
							Tile2 = TILE_PLUS(Tile2, ((Tile2 & V_FLIP) ? T2 : T1));

						if (BG.TileSizeH == 8)
							Drawn2 = Tile2;
						else if (!(Tile2 & H_FLIP))
							Drawn2 = TILE_PLUS(Tile2, (HTile & 1));
						else
							Drawn2 = TILE_PLUS(Tile2, 1 - (HTile & 1));

						if (!BackgroundTileBlank(Drawn2))
							DrawClippedTile(Drawn2, Offset + Span1 * S9xCurRenderRegs->PPL, l, w, 0, BatchLines - Span1);
					}
				}

				Left += w;
				Offset += 8 * PixWidth;
				Width -= w;
			}
		}
	}
}

static void DrawBackgroundOffsetMosaic (int bg, uint8_t Zh, uint8_t Zl, int VOffOff)
{
	void (*DrawPix) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

	int clip, Lines, OffsetMask, OffsetShift, Offset2Mask, Offset2Shift,
	OffsetEnableMask, PixWidth;
	uint32_t	Tile, Y, MosaicStart, above_first;
	uint16_t	*SC0, *SC1, *SC2, *SC3, *BPS0, *BPS1, *BPS2, *BPS3;
	uint8_t HiresInterlace;

	BG.TileAddress = S9xCurRenderRegs->BG[bg].NameBase << 1;

	BPS0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[2].SCBase << 1];
	BPS1 = (S9xCurRenderRegs->BG[2].SCSize & 1) ? BPS0 + 1024 : BPS0;
	if (BPS1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS1 -= 0x8000;
	BPS2 = (S9xCurRenderRegs->BG[2].SCSize & 2) ? BPS1 + 1024 : BPS0;
	if (BPS2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS2 -= 0x8000;
	BPS3 = (S9xCurRenderRegs->BG[2].SCSize & 1) ? BPS2 + 1024 : BPS2;
	if (BPS3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		BPS3 -= 0x8000;

	SC0 = (uint16_t *) &Memory.VRAM[S9xCurRenderRegs->BG[bg].SCBase << 1];
	SC1 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC0 + 1024 : SC0;
	if (SC1 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC1 -= 0x8000;
	SC2 = (S9xCurRenderRegs->BG[bg].SCSize & 2) ? SC1 + 1024 : SC0;
	if (SC2 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC2 -= 0x8000;
	SC3 = (S9xCurRenderRegs->BG[bg].SCSize & 1) ? SC2 + 1024 : SC2;
	if (SC3 >= (uint16_t *) (Memory.VRAM + 0x10000))
		SC3 -= 0x8000;

	OffsetMask   = (BG.TileSizeH   == 16) ? 0x3ff : 0x1ff;
	OffsetShift  = (BG.TileSizeV   == 16) ? 4 : 3;
	Offset2Mask  = (BG.OffsetSizeH == 16) ? 0x3ff : 0x1ff;
	Offset2Shift = (BG.OffsetSizeV == 16) ? 4 : 3;
	OffsetEnableMask = 0x2000 << bg;
	PixWidth = S9xCurRenderRegs->QuadWidthPixels ? 4 : (S9xCurRenderRegs->DoubleWidthPixels ? 2 : 1);
	HiresInterlace = S9xCurRenderRegs->Interlace && S9xCurRenderRegs->DoubleWidthPixels;

	/* how much of the first block is in the lines before */
	above_first = ((uint32_t) S9xCurRenderRegs->StartY - S9xCurRenderRegs->MosaicStart) % S9xCurRenderRegs->Mosaic;

	for ( clip = 0; clip < GFX.Clip[bg].Count; clip++)
	{
		GFX.ClipColors = !(GFX.Clip[bg].DrawMode[clip] & 1);

		if (BG.EnableMath && (GFX.Clip[bg].DrawMode[clip] & 2))
			DrawPix = GFX.DrawMosaicPixelMath;
		else
			DrawPix = GFX.DrawMosaicPixelNomath;

		MosaicStart = above_first;
		for ( Y = S9xCurRenderRegs->StartY - MosaicStart; Y <= S9xCurRenderRegs->EndY; Y += S9xCurRenderRegs->Mosaic)
		{
			uint32_t Y2, VOff, HOff, HOffsetRow, VOffsetRow,
			Left, Right, Offset, LineHOffset, Width;
			int32_t VOffsetOffset;
			uint16_t	*s, *s1, *s2;
			uint8_t left_edge;

			Y2 = Y << HiresInterlace;
			VOff = LineData[Y].BG[2].VOffset - 1;
			HOff = LineData[Y].BG[2].HOffset;

			Lines = S9xCurRenderRegs->Mosaic - MosaicStart;
			if (Y + MosaicStart + Lines > S9xCurRenderRegs->EndY)
				Lines = S9xCurRenderRegs->EndY - Y - MosaicStart + 1;

			HOffsetRow = VOff >> Offset2Shift;
			VOffsetRow = (VOff + VOffOff) >> Offset2Shift;

			if (HOffsetRow & 0x20)
			{
				s1 = BPS2;
				s2 = BPS3;
			}
			else
			{
				s1 = BPS0;
				s2 = BPS1;
			}

			s1 += (HOffsetRow & 0x1f) << 5;
			s2 += (HOffsetRow & 0x1f) << 5;
			s = ((VOffsetRow & 0x20) ? BPS2 : BPS0) + ((VOffsetRow & 0x1f) << 5);
			VOffsetOffset = s - s1;

			Left =  GFX.Clip[bg].Left[clip];
			Right = GFX.Clip[bg].Right[clip];
			Offset = Left * PixWidth + (Y + MosaicStart) * S9xCurRenderRegs->PPL;
			LineHOffset = LineData[Y].BG[bg].HOffset;
			left_edge = (Left < (8 - (LineHOffset & 7)));
			Width = Right - Left;

			while (Left < Right)
			{
				uint32_t	VOffset, HOffset, t1, t2, HPos, HTile, w;
				uint16_t	*b1, *b2, *t;
				int VirtAlign, TilemapRow;

				if (left_edge)
				{
					/* SNES cannot do OPT for leftmost tile column*/
					VOffset = LineData[Y].BG[bg].VOffset;
					HOffset = LineHOffset;
					left_edge = FALSE;
				}
				else
				{
					uint16_t HCellOffset, VCellOffset;
					int	HOffTile = ((HOff + Left - 1) & Offset2Mask) >> 3;

					if (BG.OffsetSizeH == 8)
					{
						if (HOffTile > 31)
							s = s2 + (HOffTile & 0x1f);
						else
							s = s1 + HOffTile;
					}
					else
					{
						if (HOffTile > 63)
							s = s2 + ((HOffTile >> 1) & 0x1f);
						else
							s = s1 + (HOffTile >> 1);
					}

					HCellOffset = READ_WORD(s);
					VCellOffset = 0;

					if (VOffOff)
						VCellOffset = READ_WORD((uint16_t *) Memory.VRAM
								+ (((s - (uint16_t *) Memory.VRAM) + VOffsetOffset) & 0x7fff));
					else if (HCellOffset & 0x8000)
					{
						VCellOffset = HCellOffset;
						HCellOffset = 0;
					}

					if (VCellOffset & OffsetEnableMask)
						VOffset = VCellOffset + 1;
					else
						VOffset = LineData[Y].BG[bg].VOffset;

					if (HCellOffset & OffsetEnableMask)
						HOffset = (HCellOffset & ~7) | (LineHOffset & 7);
					else
						HOffset = LineHOffset;
				}

				if (HiresInterlace)
					VOffset++;


				VirtAlign = (((Y2 + VOffset) & 7) >> HiresInterlace) << 3;
				TilemapRow = (VOffset + Y2) >> OffsetShift;
				BG.InterlaceLine = ((VOffset + Y2) & 1) << 3;

				if ((VOffset + Y2) & 8)
				{
					t1 = 16;
					t2 = 0;
				}
				else
				{
					t1 = 0;
					t2 = 16;
				}

				if (TilemapRow & 0x20)
				{
					b1 = SC2;
					b2 = SC3;
				}
				else
				{
					b1 = SC0;
					b2 = SC1;
				}

				b1 += (TilemapRow & 0x1f) << 5;
				b2 += (TilemapRow & 0x1f) << 5;

				HPos = (HOffset + Left - (Left % S9xCurRenderRegs->Mosaic)) & OffsetMask;
				HTile = HPos >> 3;

				if (BG.TileSizeH == 8)
				{
					if (HTile > 31)
						t = b2 + (HTile & 0x1f);
					else
						t = b1 + HTile;
				}
				else
				{
					if (HTile > 63)
						t = b2 + ((HTile >> 1) & 0x1f);
					else
						t = b1 + (HTile >> 1);
				}

				w = S9xCurRenderRegs->Mosaic - (Left % S9xCurRenderRegs->Mosaic);

				if (w > Width)
					w = Width;

				Tile = READ_WORD(t);
				GFX.Z1 = GFX.Z2 = (Tile & 0x2000) ? Zh : Zl;

				if (BG.TileSizeV == 16)
					Tile = TILE_PLUS(Tile, ((Tile & V_FLIP) ? t2 : t1));

				if (BG.TileSizeH == 8)
					DrawPix(Tile, Offset, VirtAlign, HPos & 7, w, Lines);
				else
				{
					if (!(Tile & H_FLIP))
						DrawPix(TILE_PLUS(Tile, (HTile & 1)), Offset, VirtAlign, HPos & 7, w, Lines);
					else
						DrawPix(TILE_PLUS(Tile, 1 - (HTile & 1)), Offset, VirtAlign, HPos & 7, w, Lines);
				}

				Left += w;
				Offset += w * PixWidth;
				Width -= w;
			}

			MosaicStart = 0;
		}
	}
}

static INLINE void DrawBackgroundMode7 (int bg, void (*DrawMath) (uint32_t, uint32_t, int), void (*DrawNomath) (uint32_t, uint32_t, int), int D)
{
	int clip;
	/* What has been written of the map and its tiles since the last time. */
	S9xMode7DeinterleaveVRAM();
	for ( clip = 0; clip < GFX.Clip[bg].Count; clip++)
	{
		GFX.ClipColors = !(GFX.Clip[bg].DrawMode[clip] & 1);

		if (BG.EnableMath && (GFX.Clip[bg].DrawMode[clip] & 2))
			DrawMath(GFX.Clip[bg].Left[clip], GFX.Clip[bg].Right[clip], D);
		else
			DrawNomath(GFX.Clip[bg].Left[clip], GFX.Clip[bg].Right[clip], D);
	}
}

static INLINE void RenderScreen_SFXSpeedupHack(void)
{
	uint8_t	BGActive = S9xRenderFillRAM(0x212d);
	int	D = (S9xRenderFillRAM(0x2130) & 2) << 4; /* 'do math' depth flag */

	GFX.S = GFX.SubScreen;
	GFX.DB = GFX.SubZBuffer;
	GFX.Clip = IPPU.Clip[1];

	if (BGActive & 0x10)
	{
		BG.TileAddress = S9xCurRenderRegs->OBJNameBase;
		BG.NameSelect = S9xCurRenderRegs->OBJNameSelect;
		BG.EnableMath = 0;
		BG.StartPalette = 128;
		S9xSelectTileConverter_Depth4();
		S9xSelectTileRenderers_SFXSpeedup();
		DrawOBJS(D + 4);
	}

	BG.NameSelect = 0;
	S9xSelectTileRenderers_SFXSpeedup();

	#define DO_BG_DEPTH2(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = 0; \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth2(); \
			DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_DEPTH4_OFFSET0(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = 0; \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_DEPTH4_OFFSET1(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = 0; \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			BG.OffsetSizeH = BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
		}

	switch (S9xCurRenderRegs->BGMode)
	{
		case 1:
			DO_BG_DEPTH4_OFFSET0(0,  0, 4, FALSE, FALSE, 15, 11, 0);
			DO_BG_DEPTH4_OFFSET0(1,  0, 4, FALSE, FALSE, 14, 10, 0);
			DO_BG_DEPTH2(2,  0, 2, FALSE, FALSE, (S9xCurRenderRegs->BG3Priority ? 17 : 7), 3, 0);
			break;

		case 2:
			DO_BG_DEPTH4_OFFSET1(0,  0, 4, FALSE, TRUE,  15,  7, 8);
			DO_BG_DEPTH4_OFFSET1(1,  0, 4, FALSE, TRUE,  11,  3, 8);
			break;
	}

	#undef DO_BG_DEPTH2
	#undef DO_BG_DEPTH4_OFFSET0
	#undef DO_BG_DEPTH4_OFFSET1

	BG.EnableMath = 0;

	GFX.S = S9xCurRenderRegs->Screen;
	GFX.DB = GFX.ZBuffer;
	GFX.Clip = IPPU.Clip[0];
	BGActive = S9xRenderFillRAM(0x212c);
	D = 32;

	if (BGActive & 0x10)
	{
		BG.TileAddress = S9xCurRenderRegs->OBJNameBase;
		BG.NameSelect = S9xCurRenderRegs->OBJNameSelect;
		BG.EnableMath = (S9xRenderFillRAM(0x2131) & 0x10);
		BG.StartPalette = 128;
		S9xSelectTileConverter_Depth4();
		S9xSelectTileRenderers_SFXSpeedup();
		DrawOBJS(D + 4);
	}

	BG.NameSelect = 0;
	S9xSelectTileRenderers_SFXSpeedup();

	#define DO_BG_DEPTH2(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth2(); \
			DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_DEPTH4_OFFSET0(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_DEPTH4_OFFSET1(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			BG.OffsetSizeH = BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			DrawBackgroundOffset(n, D + Zh, D + Zl, voffoff); \
		}

	switch (S9xCurRenderRegs->BGMode)
	{
		case 1:
			DO_BG_DEPTH4_OFFSET0(0,  0, 4, FALSE, FALSE, 15, 11, 0);
			DO_BG_DEPTH4_OFFSET0(1,  0, 4, FALSE, FALSE, 14, 10, 0);
			DO_BG_DEPTH2(2,  0, 2, FALSE, FALSE, (S9xCurRenderRegs->BG3Priority ? 17 : 7), 3, 0);
			break;

		case 2:
			DO_BG_DEPTH4_OFFSET1(0,  0, 4, FALSE, TRUE,  15,  7, 8);
			DO_BG_DEPTH4_OFFSET1(1,  0, 4, FALSE, TRUE,  11,  3, 8);
			break;
	}

	#undef DO_BG_DEPTH2
	#undef DO_BG_DEPTH4_OFFSET0
	#undef DO_BG_DEPTH4_OFFSET1

	BG.EnableMath = (S9xRenderFillRAM(0x2131) & 0x20);
}

static INLINE void RenderScreen (uint8_t sub)
{
	uint8_t	BGActive = S9xRenderFillRAM(0x212c+sub);
	int		D;

	GFX.Clip = IPPU.Clip[sub];

	if (!sub)
	{
		GFX.S = S9xCurRenderRegs->Screen;
		if (S9xCurRenderRegs->DoInterlace && S9xCurRenderRegs->InterlaceFrame)
			GFX.S += S9xCurRenderRegs->RealPPL;
		GFX.DB = GFX.ZBuffer;
		D = 32;
	}
	else
	{
		GFX.S = GFX.SubScreen;
		GFX.DB = GFX.SubZBuffer;
		D = (S9xRenderFillRAM(0x2130) & 2) << 4; /* 'do math' depth flag */
	}

	if (BGActive & 0x10)
	{
		BG.TileAddress = S9xCurRenderRegs->OBJNameBase;
		BG.NameSelect = S9xCurRenderRegs->OBJNameSelect;
		BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & 0x10);
		BG.StartPalette = 128;
		S9xSelectTileConverter(4, FALSE, sub, FALSE);
		S9xSelectTileRenderers(S9xCurRenderRegs->BGMode, sub, TRUE);
		DrawOBJS(D + 4);
	}

	BG.NameSelect = 0;
	S9xSelectTileRenderers(S9xCurRenderRegs->BGMode, sub, FALSE);

	#define DO_BG_HIRES0_OFFSET0_D2(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth2(); \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
				DrawBackgroundMosaic(n, D + Zh, D + Zl); \
			else \
				DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_HIRES0_OFFSET0_D4(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
				DrawBackgroundMosaic(n, D + Zh, D + Zl); \
			else \
				DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_HIRES0_OFFSET0_D8(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth8(); \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
				DrawBackgroundMosaic(n, D + Zh, D + Zl); \
			else \
				DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_HIRES0_OFFSET1_D2(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth2(); \
			\
			BG.OffsetSizeH = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
			DrawBackgroundOffsetMosaic(n, D + Zh, D + Zl, voffoff); \
			else \
			DrawBackgroundOffset(n, D + Zh, D + Zl, voffoff); \
		}

	#define DO_BG_HIRES0_OFFSET1_D4(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth4(); \
			\
			BG.OffsetSizeH = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
			DrawBackgroundOffsetMosaic(n, D + Zh, D + Zl, voffoff); \
			else \
			DrawBackgroundOffset(n, D + Zh, D + Zl, voffoff); \
		}

	#define DO_BG_HIRES0_OFFSET1_D8(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			S9xSelectTileConverter_Depth8(); \
			\
			BG.OffsetSizeH = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
			\
			if (S9xCurRenderRegs->BGMosaic[n] && (S9xCurRenderRegs->Mosaic > 1)) \
			DrawBackgroundOffsetMosaic(n, D + Zh, D + Zl, voffoff); \
			else \
			DrawBackgroundOffset(n, D + Zh, D + Zl, voffoff); \
		}

	#define DO_BG_HIRES1_OFFSET0(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileAddress = S9xCurRenderRegs->BG[n].NameBase << 1; \
			S9xSelectTileConverter(depth, 1, sub, S9xCurRenderRegs->BGMosaic[n]); \
				if (S9xCurRenderRegs->BGMosaic[n]) \
					DrawBackgroundMosaic(n, D + Zh, D + Zl); \
				else \
					DrawBackground(n, D + Zh, D + Zl); \
		}

	#define DO_BG_HIRES1_OFFSET1(n, pal, depth, hires, offset, Zh, Zl, voffoff) \
		if (BGActive & (1 << n)) \
		{ \
			BG.StartPalette = pal; \
			BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & (1 << n)); \
			BG.TileSizeH = 8; \
			BG.TileSizeV = (S9xCurRenderRegs->BG[n].BGSize) ? 16 : 8; \
			BG.TileAddress = S9xCurRenderRegs->BG[n].NameBase << 1; \
			S9xSelectTileConverter(depth, hires, sub, S9xCurRenderRegs->BGMosaic[n]); \
			\
				BG.OffsetSizeH = 8; \
				BG.OffsetSizeV = (S9xCurRenderRegs->BG[2].BGSize) ? 16 : 8; \
				\
				if (S9xCurRenderRegs->BGMosaic[n]) \
					DrawBackgroundOffsetMosaic(n, D + Zh, D + Zl, voffoff); \
				else \
					DrawBackgroundOffset(n, D + Zh, D + Zl, voffoff); \
		}

	switch (S9xCurRenderRegs->BGMode)
	{
		case 0:
			DO_BG_HIRES0_OFFSET0_D2(0,  0, 2, FALSE, FALSE, 15, 11, 0);
			DO_BG_HIRES0_OFFSET0_D2(1, 32, 2, FALSE, FALSE, 14, 10, 0);
			DO_BG_HIRES0_OFFSET0_D2(2, 64, 2, FALSE, FALSE,  7,  3, 0);
			DO_BG_HIRES0_OFFSET0_D2(3, 96, 2, FALSE, FALSE,  6,  2, 0);
			break;

		case 1:
			DO_BG_HIRES0_OFFSET0_D4(0,  0, 4, FALSE, FALSE, 15, 11, 0);
			DO_BG_HIRES0_OFFSET0_D4(1,  0, 4, FALSE, FALSE, 14, 10, 0);
			DO_BG_HIRES0_OFFSET0_D2(2,  0, 2, FALSE, FALSE, (S9xCurRenderRegs->BG3Priority ? 17 : 7), 3, 0);
			break;

		case 2:
			DO_BG_HIRES0_OFFSET1_D4(0,  0, 4, FALSE, TRUE,  15,  7, 8);
			DO_BG_HIRES0_OFFSET1_D4(1,  0, 4, FALSE, TRUE,  11,  3, 8);
			break;

		case 3:
			DO_BG_HIRES0_OFFSET0_D8(0,  0, 8, FALSE, FALSE, 15,  7, 0);
			DO_BG_HIRES0_OFFSET0_D4(1,  0, 4, FALSE, FALSE, 11,  3, 0);
			break;

		case 4:
			DO_BG_HIRES0_OFFSET1_D8(0,  0, 8, FALSE, TRUE,  15,  7, 0);
			DO_BG_HIRES0_OFFSET1_D2(1,  0, 2, FALSE, TRUE,  11,  3, 0);
			break;

		case 5:
			DO_BG_HIRES1_OFFSET0(0,  0, 4, TRUE,  FALSE, 15,  7, 0);
			DO_BG_HIRES1_OFFSET0(1,  0, 2, TRUE,  FALSE, 11,  3, 0);
			break;

		case 6:
			DO_BG_HIRES1_OFFSET1(0,  0, 4, TRUE,  TRUE,  15,  7, 8);
			break;

		case 7:
			if (BGActive & 0x01)
			{
				BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & 1);
				DrawBackgroundMode7(0, GFX.DrawMode7BG1Math, GFX.DrawMode7BG1Nomath, D);
			}

			if ((S9xRenderFillRAM(0x2133) & 0x40) && (BGActive & 0x02))
			{
				BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & 2);
				DrawBackgroundMode7(1, GFX.DrawMode7BG2Math, GFX.DrawMode7BG2Nomath, D);
			}
			break;
	}

	#undef DO_BG_HIRES0_OFFSET0_D2
	#undef DO_BG_HIRES0_OFFSET0_D4
	#undef DO_BG_HIRES0_OFFSET0_D8
	#undef DO_BG_HIRES0_OFFSET1_D2
	#undef DO_BG_HIRES0_OFFSET1_D4
	#undef DO_BG_HIRES0_OFFSET1_D8
	#undef DO_BG_HIRES1_OFFSET0
	#undef DO_BG_HIRES1_OFFSET1

	BG.EnableMath = !sub && (S9xRenderFillRAM(0x2131) & 0x20);
}

/* Spans recorded but not yet drawn.
 *
 * A span ends at a scanline boundary, so a frame cannot produce more
 * than one per line; the queue is sized for a tall frame with room to
 * spare and a recorder that finds it full simply draws what is there.
 */
#define S9X_SPAN_QUEUE 272

/* The counters, by the side that writes them, each side's on cache
 * lines of its own. */
static struct
{
   uint8_t             pad0[S9X_CACHE_PAD];
   retro_atomic_size_t recorded;   /* CPU: spans published          */
   retro_atomic_size_t updates;    /* CPU: table updates published  */
   retro_atomic_int_t  frame;      /* CPU: a frame is being drawn   */
   uint8_t             pad1[S9X_CACHE_PAD];
   retro_atomic_size_t drawn;      /* renderer: spans drawn         */
   retro_atomic_size_t applied;    /* renderer: updates applied     */
   uint8_t             pad2[S9X_CACHE_PAD];
} render_sync;

#if defined(HAVE_THREADS)
/* The renderer on its own thread.
 *
 * The queue is what the two sides agree on: the CPU publishes a span by
 * advancing span_recorded, the renderer claims one by advancing
 * span_drawn, and neither reads the other's counter for anything but
 * how far the other has got.  Everything a span needs travels in it, so
 * the only ordering that matters is that the span is written before the
 * counter that publishes it, and read after the counter that claims it.
 *
 * Each side parks on an eventcount rather than spinning: the renderer
 * when it has drawn everything owed, the CPU when it needs a barrier
 * and the renderer is behind.  Notifying with nobody parked costs a
 * handful of nanoseconds, which is why it is done unconditionally. */
#define rt_recorded render_sync.recorded
#define rt_drawn    render_sync.drawn
#define rt_frame    render_sync.frame
static retro_eventcount_t  rt_work;    /* a span was published   */
static retro_eventcount_t  rt_done;    /* a span was drawn       */
static retro_atomic_int_t  rt_quit;
static sthread_t          *rt_thread;
static int                 rt_running;
static int                 rt_ahead;   /* there is a core to run ahead on */

/* When a side parks.
 *
 * Parking costs a system call and being woken costs another, and the
 * trip through the scheduler takes longer than drawing a span does: a
 * frame that parks a few times has lost what the second core gains it.
 * So neither side parks while a frame is being drawn.  The renderer
 * turns between spans for as long as rt_frame says more are coming, and
 * the CPU turns at a barrier, because the renderer is awake and working
 * on what it waits for.  Between frames, when nothing is coming until
 * the frontend asks for the next one, the renderer parks at once.
 *
 * S9X_RT_SPIN bounds the turning for the case where the other side has
 * lost its core to something else; past it a waiter parks.  That can be
 * because the two share a core, with something else on the others, and
 * then the turning is what keeps the other side from running.  So with
 * S9X_RT_MISSES of those in a frame both only turn for a moment, in that
 * frame and the S9X_RT_BUSY after it, before it is tried again.  A single
 * core never turns, since the other side cannot run while it does. */
#define S9X_RT_SPIN       0x4000
#define S9X_RT_SPIN_SHORT 0x100
#define S9X_RT_MISSES     3
#define S9X_RT_BUSY       60
static retro_atomic_int_t  rt_misses;  /* waits that were too long */
static unsigned            rt_busy;    /* frames since there were many */

/* How many scanlines the CPU records before it hands them over.  A span
 * otherwise ends where a register write ends it, and in most games none
 * does: the whole frame becomes one span at the bottom of the screen,
 * which is when it is due.  Fewer lines overlap more of the frame and
 * cut more tiles in two. */
#define S9X_RT_LINES 16

static unsigned rt_spin_limit (void)
{
   if (!rt_ahead)
      return 0;
   return (retro_atomic_load_acquire_int(&rt_misses) >= S9X_RT_MISSES)
         ? S9X_RT_SPIN_SHORT : S9X_RT_SPIN;
}
#endif

/* Palette and object-table updates waiting to be applied.
 *
 * Both tables are maintained an entry at a time by register writes and
 * read only by the renderer, and every write that matters ends the
 * span before it changes anything.  Recording the change here keeps it
 * in step with the spans either side of it, and costs an entry rather
 * than a copy of the whole table per span.  A recorder that finds the
 * ring full draws what is owed, which empties it. */
#define S9X_UPDATE_QUEUE 2048

#define S9X_UPD_PALETTE 0
#define S9X_UPD_OBJECT  1

struct SRenderUpdate
{
   struct SOBJ obj;
   uint16_t    idx;
   uint16_t    val;
   uint8_t     kind;
};

static struct SRenderUpdate upd_queue[S9X_UPDATE_QUEUE];
/* Written by the CPU, read by whoever is drawing: the entries go in
 * before the counter that publishes them and are read after the
 * counter that claims them. */
#define upd_recorded render_sync.updates
#define upd_applied  render_sync.applied
static uint16_t             rs_palette[256];
static struct SOBJ          rs_obj[128];

static struct SRenderUpdate *record_update (void)
{
   size_t rec = retro_atomic_load_relaxed_size(&upd_recorded);

   /* An entry not yet applied may not be overwritten, so a full ring
    * waits for the renderer rather than wrapping over it. */
   if (rec - retro_atomic_load_acquire_size(&upd_applied)
         >= S9X_UPDATE_QUEUE)
   {
      S9xRenderDrain();
      rec = retro_atomic_load_relaxed_size(&upd_recorded);
   }

   return &upd_queue[rec % S9X_UPDATE_QUEUE];
}

static void publish_update (void)
{
   retro_atomic_store_release_size(&upd_recorded,
         retro_atomic_load_relaxed_size(&upd_recorded) + 1);
}

void S9xRecordPaletteWrite (unsigned idx)
{
   struct SRenderUpdate *u = record_update();
   u->kind = S9X_UPD_PALETTE;
   u->idx  = (uint16_t)idx;
   u->val  = IPPU.ScreenColors[idx];
   publish_update();
}

void S9xRecordObjectWrite (unsigned idx)
{
   struct SRenderUpdate *u = record_update();
   u->kind = S9X_UPD_OBJECT;
   u->idx  = (uint16_t)idx;
   u->obj  = PPU.OBJ[idx];
   publish_update();
}

/* Used where a table is rebuilt or restored wholesale -- reset, a
 * brightness change, a loaded snapshot -- which is rare enough that
 * emptying the queue costs less than recording every entry. */
void S9xResyncRenderTables (void)
{
   S9xRenderDrain();
   memcpy(rs_palette, IPPU.ScreenColors, sizeof(rs_palette));
   memcpy(rs_obj,     PPU.OBJ,           sizeof(rs_obj));
   retro_atomic_store_release_size(&upd_applied,
         retro_atomic_load_relaxed_size(&upd_recorded));
}

static struct SRenderRegs span_queue[S9X_SPAN_QUEUE];
static unsigned           span_recorded;
static unsigned           span_drawn;

struct SRenderRegs        S9xRenderRegs;
const struct SRenderRegs *S9xCurRenderRegs = &S9xRenderRegs;

void S9xSnapshotRenderRegs (struct SRenderRegs *out)
{
   memcpy(out->ClipCounts,             PPU.ClipCounts,             6);
   memcpy(out->ClipWindowOverlapLogic, PPU.ClipWindowOverlapLogic, 6);
   memcpy(out->ClipWindow1Enable,      PPU.ClipWindow1Enable,      6);
   memcpy(out->ClipWindow2Enable,      PPU.ClipWindow2Enable,      6);
   memcpy(out->ClipWindow1Inside,      PPU.ClipWindow1Inside,      6);
   memcpy(out->ClipWindow2Inside,      PPU.ClipWindow2Inside,      6);
   out->Window1Left          = PPU.Window1Left;
   out->Window1Right         = PPU.Window1Right;
   out->Window2Left          = PPU.Window2Left;
   out->Window2Right = PPU.Window2Right;
   out->FullClipping = PPU.FullClipping;

   memcpy(out->BG,       PPU.BG,       sizeof(out->BG));
   memcpy(out->BGMosaic, PPU.BGMosaic, sizeof(out->BGMosaic));

   out->OBJNameBase         = PPU.OBJNameBase;
   out->OBJNameSelect       = PPU.OBJNameSelect;
   out->OAMAddr             = PPU.OAMAddr;
   out->BGMode              = PPU.BGMode;
   out->BG3Priority         = PPU.BG3Priority;
   out->OBJSizeSelect       = PPU.OBJSizeSelect;
   out->OAMPriorityRotation = PPU.OAMPriorityRotation;
   out->OAMFlip             = PPU.OAMFlip;
   out->FirstSprite         = PPU.FirstSprite;
   out->Mosaic              = PPU.Mosaic;
   out->MosaicStart         = PPU.MosaicStart;

   out->Interlace           = IPPU.Interlace;
   out->InterlaceOBJ        = IPPU.InterlaceOBJ;
   out->PseudoHires         = IPPU.PseudoHires;

   out->Mode7HFlip          = PPU.Mode7HFlip;
   out->Mode7VFlip          = PPU.Mode7VFlip;
   out->Mode7Repeat         = PPU.Mode7Repeat;
   out->Brightness          = PPU.Brightness;
   /* IPPU.XB is safe to read here: a brightness change drains first. */
   out->FixedColour         = BUILD_PIXEL(IPPU.XB[PPU.FixedColourRed],
                                          IPPU.XB[PPU.FixedColourGreen],
                                          IPPU.XB[PPU.FixedColourBlue]);

   out->ScreenColors = rs_palette;
   out->OBJ          = rs_obj;
   out->UpdateAt     = retro_atomic_load_relaxed_size(&upd_recorded);
   memcpy(out->FillRAM,      &Memory.FillRAM[0x2100], sizeof(out->FillRAM));

   out->ForcedBlanking       = PPU.ForcedBlanking;
   out->SFXSpeedupHack       = PPU.SFXSpeedupHack;
   out->RenderSub            = PPU.RenderSub;
   out->RecomputeClipWindows = PPU.RecomputeClipWindows;
}

/* Taken after resolution promotion, which is what sets the pitch and
 * may have handed us a different buffer than the one the span was
 * recorded against.
 *
 * The three width fields belong here rather than with the registers:
 * promotion is what decides them, so a span that promotes has to draw
 * at the width its own pitch was sized for. */
void S9xSnapshotRenderGeometry (struct SRenderRegs *out)
{
   out->Screen             = GFX.Screen;
   out->StartY             = GFX.StartY;
   out->EndY               = GFX.EndY;
   out->PPL                = GFX.PPL;
   out->RealPPL            = GFX.RealPPL;
   out->DoInterlace        = GFX.DoInterlace;
   out->InterlaceFrame     = GFX.InterlaceFrame;
   out->DoubleWidthPixels  = IPPU.DoubleWidthPixels;
   out->QuadWidthPixels    = IPPU.QuadWidthPixels;
   out->RenderedScreenWidth = IPPU.RenderedScreenWidth;
}

static INLINE uint8_t CalcWindowMask (int i, uint8_t W1, uint8_t W2)
{
	if (!S9xCurRenderRegs->ClipWindow1Enable[i])
	{
		if (!S9xCurRenderRegs->ClipWindow2Enable[i])
			return (0);
		else if (!S9xCurRenderRegs->ClipWindow2Inside[i])
         return (~W2);
      return (W2);
	}
	else
	{
		if (!S9xCurRenderRegs->ClipWindow2Enable[i])
		{
			if (!S9xCurRenderRegs->ClipWindow1Inside[i])
				return (~W1);
			return (W1);
		}
		else
		{
			if (!S9xCurRenderRegs->ClipWindow1Inside[i])
				W1 = ~W1;
			if (!S9xCurRenderRegs->ClipWindow2Inside[i])
				W2 = ~W2;

			switch (S9xCurRenderRegs->ClipWindowOverlapLogic[i])
			{
				case 0: /* OR */
					return (W1 | W2);

				case 1: /* AND */
					return (W1 & W2);

				case 2: /* XOR */
					return (W1 ^ W2);

				case 3: /* XNOR */
					return (~(W1 ^ W2));
			}
		}
	}

	/* Never gets to here */
	return (0);
}

#define StoreWindowRegions_StoreMode1_Mask0(Clip, Clip2) \
{ \
	int ct, ct2, k; \
	ct = 0; \
	ct2 = 0; \
	k = 0; \
	do{ \
		int DrawMode, DrawMode2; \
		DrawMode = drawing_modes[k]; \
		DrawMode2 = drawing_modes[k]; \
		DrawMode2 |= 1; \
		\
		if (ct > 0 && Clip.Right[ct - 1] == windows[k] && Clip.DrawMode[ct - 1] == DrawMode) \
			Clip.Right[ct - 1] = windows[k + 1]; /* This region borders with and has the same drawing mode as the previous region: merge them. */ \
		else \
		{ \
			/* Add a new region to the BG */ \
			Clip.Left[ct]     = windows[k]; \
			Clip.Right[ct]    = windows[k + 1]; \
			Clip.DrawMode[ct] = DrawMode; \
			ct++; \
		} \
		\
		if (ct2 > 0 && Clip2.Right[ct2 - 1] == windows[k] && Clip2.DrawMode[ct2 - 1] == DrawMode) \
			Clip2.Right[ct2 - 1] = windows[k + 1]; /* This region borders with and has the same drawing mode as the previous region: merge them. */ \
		else \
		{ \
			/* Add a new region to the BG */ \
			Clip2.Left[ct2]     = windows[k]; \
			Clip2.Right[ct2]    = windows[k + 1]; \
			Clip2.DrawMode[ct2] = DrawMode2; \
			ct2++; \
		} \
		k++; \
	}while(k < n_regions); \
	Clip.Count = ct; \
	Clip2.Count = ct2; \
}

#define StoreWindowRegions_Sub0_StoreMode0(Mask, Clip) \
{ \
	int ct, k; \
	ct = 0; \
	k = 0; \
	\
	do{ \
		int	DrawMode = drawing_modes[k]; \
		if (Mask & (1 << k)) \
			DrawMode = 0; \
		if (DrawMode) \
		{ \
			if (ct > 0 && Clip.Right[ct - 1] == windows[k] && Clip.DrawMode[ct - 1] == DrawMode) \
			Clip.Right[ct - 1] = windows[k + 1]; /* This region borders with and has the same drawing mode as the previous region: merge them. */ \
			else \
			{ \
				/* Add a new region to the BG */ \
				Clip.Left[ct]     = windows[k]; \
				Clip.Right[ct]    = windows[k + 1]; \
				Clip.DrawMode[ct] = DrawMode; \
				ct++; \
			} \
		} \
		k++; \
	}while(k < n_regions); \
	\
	Clip.Count = ct; \
}

#define StoreWindowRegions_Sub1_StoreMode0(Mask, Clip) \
{ \
	int ct, k; \
	ct = 0; \
	k = 0; \
	\
	do \
	{ \
		int	DrawMode = drawing_modes[k]; \
		DrawMode |= 1; \
		if (Mask & (1 << k)) \
			DrawMode = 0; \
		\
		if(DrawMode) \
		{ \
			if (ct > 0 && Clip.Right[ct - 1] == windows[k] && Clip.DrawMode[ct - 1] == DrawMode) \
				Clip.Right[ct - 1] = windows[k + 1]; /* This region borders with and has the same drawing mode as the previous region: merge them. */ \
			else \
			{ \
				/* Add a new region to the BG */ \
					Clip.Left[ct]     = windows[k]; \
					Clip.Right[ct]    = windows[k + 1]; \
					Clip.DrawMode[ct] = DrawMode; \
					ct++; \
			} \
		} \
		k++; \
	}while(k < n_regions); \
	Clip.Count = ct; \
}

static uint8_t	region_map[6][6] =
{
	{ 0, 0x01, 0x03, 0x07, 0x0f, 0x1f },
	{ 0,    0, 0x02, 0x06, 0x0e, 0x1e },
	{ 0,    0,    0, 0x04, 0x0c, 0x1c },
	{ 0,    0,    0,    0, 0x08, 0x18 },
	{ 0,    0,    0,    0,    0, 0x10 }
};

static void S9xComputeClipWindows (void)
{
	int16_t	windows[6] = { 0, 256, 256, 256, 256, 256 };
	uint8_t	drawing_modes[5] = { 0, 0, 0, 0, 0 };
	int	i, j, n_regions;
	uint8_t	W1, W2, CW, CW_color, CW_math;

	n_regions = 1;

	/* Calculate window regions. We have at most 5 regions, because we have 6 control points*/
	/* (screen edges, window 1 left & right, and window 2 left & right).*/

	if (S9xCurRenderRegs->Window1Left <= S9xCurRenderRegs->Window1Right)
	{
		if (S9xCurRenderRegs->Window1Left > 0)
		{
			windows[1] = S9xCurRenderRegs->Window1Left;
			n_regions = 2;
		}

		if (S9xCurRenderRegs->Window1Right < 255)
		{
			windows[n_regions] = S9xCurRenderRegs->Window1Right + 1;
			n_regions++;
		}
	}

	if (S9xCurRenderRegs->Window2Left <= S9xCurRenderRegs->Window2Right)
	{
		for (i = 0; i <= n_regions; i++)
		{
			if (S9xCurRenderRegs->Window2Left == windows[i])
				break;

			if (S9xCurRenderRegs->Window2Left <  windows[i])
			{
				for (j = n_regions; j >= i; j--)
					windows[j + 1] = windows[j];

				windows[i] = S9xCurRenderRegs->Window2Left;
				n_regions++;
				break;
			}
		}

		for (; i <= n_regions; i++)
		{
			if (S9xCurRenderRegs->Window2Right + 1 == windows[i])
				break;

			if (S9xCurRenderRegs->Window2Right + 1 <  windows[i])
			{
				for (j = n_regions; j >= i; j--)
					windows[j + 1] = windows[j];

				windows[i] = S9xCurRenderRegs->Window2Right + 1;
				n_regions++;
				break;
			}
		}
	}

	/* Get a bitmap of which regions correspond to each window.*/

	W1 = 0;
	W2 = 0;

	if (S9xCurRenderRegs->Window1Left <= S9xCurRenderRegs->Window1Right)
	{
		for (i = 0; windows[i] != S9xCurRenderRegs->Window1Left; i++) ;
		for (j = i; windows[j] != S9xCurRenderRegs->Window1Right + 1; j++) ;
		W1 = region_map[i][j];
	}

	if (S9xCurRenderRegs->Window2Left <= S9xCurRenderRegs->Window2Right)
	{
		for (i = 0; windows[i] != S9xCurRenderRegs->Window2Left; i++) ;
		for (j = i; windows[j] != S9xCurRenderRegs->Window2Right + 1; j++) ;
		W2 = region_map[i][j];
	}

	/* Color Window affects the drawing mode for each region.*/
	/* Modes are: 3=Draw as normal, 2=clip color (math only), 1=no math (draw only), 0=nothing.*/

	CW_color = 0;
	CW_math = 0;
	CW = CalcWindowMask(5, W1, W2);

	switch (S9xRenderFillRAM(0x2130) & 0xc0)
	{
		case 0x40:	CW_color = ~CW;		break;
		case 0x80:	CW_color = CW;		break;
		case 0xc0:	CW_color = 0xff;	break;
	}

	switch (S9xRenderFillRAM(0x2130) & 0x30)
	{
		case 0x10:	CW_math  = ~CW;		break;
		case 0x20:	CW_math  = CW;		break;
		case 0x30:	CW_math  = 0xff;	break;
	}

	for (i = 0; i < n_regions; i++)
	{
		if (!(CW_color & (1 << i)))
			drawing_modes[i] |= 1;
		if (!(CW_math  & (1 << i)))
			drawing_modes[i] |= 2;
	}

	/* Store backdrop clip window (draw everywhere color window allows)*/

	if(S9xCurRenderRegs->FullClipping)
	{
		StoreWindowRegions_StoreMode1_Mask0(IPPU.Clip[0][5], IPPU.Clip[1][5]);
	}

	/* Store per-BG and OBJ clip windows*/

	for (j = 0; j < 5; j++)
	{
		uint8_t W, mask_a, mask_b;

		W = CalcWindowMask(j, W1, W2);
		mask_a = 0;
		mask_b = 0;

		if (S9xRenderFillRAM(0x212e) & (1 << j))
			mask_a = W;
		if (S9xRenderFillRAM(0x212f) & (1 << j))
			mask_b = W;
		
		StoreWindowRegions_Sub0_StoreMode0(mask_a, IPPU.Clip[0][j]);
		StoreWindowRegions_Sub1_StoreMode0(mask_b, IPPU.Clip[1][j]);
	}
}

/* Each pixel of the first rows of a field factor times */
static void S9xWidenRows (uint16_t *row, uint32_t rows, int factor)
{
	for (; rows; rows--, row += GFX.PPL)
	{
		const uint16_t *p = row + 255;
		uint16_t       *q = row + 256 * factor - 1;
		int             x, i;

		for (x = 255; x >= 0; x--, p--)
			for (i = 0; i < factor; i++, q--)
				*q = *p;
	}
}

/* Mid-frame resolution promotion.
 *
 * Kept apart from the drawing because none of it belongs to a rendered
 * span: it widens or doubles the frame, moves it if the buffer the
 * frontend lent is too small for that, and reads back and rewrites pixels
 * already drawn.  A renderer that does not run in step with the CPU
 * has to do this on the CPU's side, once the drawing it would disturb
 * has finished.
 */
static void S9xPromoteResolution (void)
{
		if(Settings.SupportHiRes)
		{
		if (!IPPU.DoubleWidthPixels && (PPU.BGMode == 5 || PPU.BGMode == 6 || IPPU.PseudoHires
				|| (Settings.Mode7Hires && PPU.BGMode == 7)))
		{
			/* Promote to 4x when this is Mode 7 with the 4x setting,
			   otherwise to 2x as on hardware / 2x Mode 7 hires. */
			int factor = (PPU.BGMode == 7 && Settings.Mode7Hires == 4) ? 4 : 2;

			if (IPPU.RenderThisFrame)
			{
				uint16_t	*field;

				/* May move the frame to a buffer that is wide enough, with
				   what has been drawn.  In the second field of an
				   interlaced frame that is all of the first. */
				S9xRenderDrain();  /* rewrites pixels already drawn */
				S9xLibretroSwFbGrow(SNES_WIDTH * factor, IPPU.RenderedScreenHeight,
						IPPU.DoubleHeightPixels ? IPPU.RenderedScreenHeight : (int) GFX.StartY);

				/* Have to back out of the regular speed hack */
				field = GFX.Screen;
				if (GFX.DoInterlace && GFX.InterlaceFrame)
				{
					S9xWidenRows(field, IPPU.RenderedScreenHeight >> 1, factor);
					field += GFX.RealPPL;
				}
				S9xWidenRows(field, GFX.StartY, factor);
			}

			IPPU.DoubleWidthPixels = TRUE;
			IPPU.QuadWidthPixels = (factor == 4);
			IPPU.RenderedScreenWidth = SNES_WIDTH * factor;

			/* M7 vert-2x post-pass: arm now if entering Mode 7 mid-
			 * frame with hires + vertical-2x option enabled. The
			 * already-rendered top-of-frame rows (HUD/Mode 1) below
			 * GFX.StartY get row-replicated; rows from GFX.StartY
			 * onward (where M7 will be drawn) get bilinear-Y blended
			 * at end-of-frame. */
			if (PPU.BGMode == 7 && Settings.Mode7HiresVertical)
				IPPU.M7VertStartY = (int32_t)GFX.StartY;
		}

		if (!IPPU.DoubleHeightPixels && IPPU.Interlace && (PPU.BGMode == 5 || PPU.BGMode == 6))
		{
			if (IPPU.RenderThisFrame)
			{
				S9xRenderDrain();  /* rewrites pixels already drawn */
				S9xLibretroSwFbGrow(IPPU.RenderedScreenWidth, PPU.ScreenHeight << 1, (int) GFX.StartY);
			}

			IPPU.DoubleHeightPixels = TRUE;
			IPPU.RenderedScreenHeight = PPU.ScreenHeight << 1;
			GFX.PPL = GFX.RealPPL << 1;
			GFX.DoInterlace = 2;
			GFX.InterlaceFrame = FALSE; /* the second field is still to come */

			if (IPPU.RenderThisFrame)
			{
				int32_t y;

				for ( y = (int32_t) GFX.StartY - 1; y >= 0; y--)
					memmove(GFX.Screen + y * GFX.PPL, GFX.Screen + y * GFX.RealPPL, IPPU.RenderedScreenWidth * sizeof(uint16_t));
			}
		}
		}
}

/* Draw one span.
 *
 * Everything here reads the span's own register snapshot and the
 * memories the PPU draws from, and writes only the frame buffer and
 * the renderer's own caches, so it does not have to happen at the
 * moment the span was recorded.  Promotion is the caller's job,
 * because it disturbs pixels this has already drawn.
 */
void S9xRenderDrain (void);

/* Clears the depth of the pixels the span is about to draw, in both buffers:
 * colour math looks in that of the subscreen for what has been drawn there
 * even if nothing has.  No other part of them is read before it is cleared
 * for a span of its own. */
static void S9xClearDepth (void)
{
	const size_t width = S9xCurRenderRegs->RenderedScreenWidth;
	size_t at          = S9xCurRenderRegs->StartY * S9xCurRenderRegs->PPL;
	uint32_t y;

	for (y = S9xCurRenderRegs->StartY; y <= S9xCurRenderRegs->EndY; y++, at += S9xCurRenderRegs->PPL)
	{
		memset(GFX.ZBuffer + at,    0, width);
		memset(GFX.SubZBuffer + at, 0, width);
	}
}

/* The span once more without one of its layers, for the finer tiles of that
 * layer to be drawn over.  What it needs of the subscreen is still there. */
static void S9xFxHiresSpan (int layer)
{
	struct SRenderRegs	*regs = (struct SRenderRegs *) S9xCurRenderRegs;
	uint16_t	*screen = regs->Screen;
	uint8_t	*depth  = GFX.ZBuffer;
	uint8_t	*tm     = (uint8_t *) &S9xRenderFillRAM(0x212c);
	uint8_t	old_tm  = *tm;
	int	clip;
	uint32_t	Offset, y;

	regs->Screen = S9xFxHiresUnder();
	GFX.ZBuffer  = S9xFxHiresUnderDepth();
	*tm         &= ~(1 << layer);

	for (y = regs->StartY; y <= regs->EndY; y++)
		memset(GFX.ZBuffer + y * regs->PPL, 0, regs->RenderedScreenWidth);
	RenderScreen(FALSE);
	DrawBackdrop();

	regs->Screen = screen;
	GFX.ZBuffer  = depth;
	*tm          = old_tm;
	S9xFxHiresCompose();
}

/* The sprite limits that lines first to last went over. */
static void S9xCountSprites (uint32_t first, uint32_t last)
{
	uint8_t	flags = 0;

	for (; first <= last; first++)
		flags |= GFX.OBJLines[first].RTOFlags;
	PPU.RangeTimeOver |= flags;
}

static void S9xRenderSpan (void)
{
	/* clip and Offset are referenced from inside the
	   DRAW_BACKDROP_NO_MATH and DrawBackdrop macros below, which inline
	   into this function's scope.  They look unused at this declaration
	   point but the macros need them. */
	int clip;
	uint32_t Offset;

	/* The renderer's own copy; see SRenderRegs.FixedColour. */
	GFX.FixedColour = S9xCurRenderRegs->FixedColour;

	if (S9xCurRenderRegs->SetupOBJ)
		SetupOBJ();

	/* XXX: Check ForceBlank? Or anything else? */
	S9xCountSprites(S9xCurRenderRegs->StartY, S9xCurRenderRegs->EndY);

	if (!S9xCurRenderRegs->ForcedBlanking)
	{
		/* If force blank, may as well completely skip all this. 
		
		   We only did the OBJ because (AFAWK) the RTO flags are 
		   updated even during force-blank. */

		if (S9xCurRenderRegs->RecomputeClipWindows)
			S9xComputeClipWindows();

		S9xClearDepth();

		if(!S9xCurRenderRegs->SFXSpeedupHack)
		{
			if (S9xCurRenderRegs->BGMode == 5 || S9xCurRenderRegs->BGMode == 6 || S9xCurRenderRegs->PseudoHires ||
					((S9xRenderFillRAM(0x2130) & 0x30) != 0x30 && (S9xRenderFillRAM(0x2130) & 2) && (S9xRenderFillRAM(0x2131) & 0x3f) && (S9xRenderFillRAM(0x212d) & 0x1f)))
			{
				/* If hires (Mode 5/6 or pseudo-hires) or math is to be done
				   involving the subscreen, then we need to render the subscreen... */
				RenderScreen(TRUE);
				if(S9xCurRenderRegs->RenderSub)
				{
					DRAW_BACKDROP_NO_MATH();
				}
			}

			RenderScreen(FALSE);
		}
		else
			RenderScreen_SFXSpeedupHack();
		DrawBackdrop();

		if (S9xFxHiresOn)
		{
			const int	layer = S9xFxHiresSpanLayer();

			if (layer >= 0)
				S9xFxHiresSpan(layer);
		}
	}
	else
	{
		uint32_t l;
		GFX.S = S9xCurRenderRegs->Screen + S9xCurRenderRegs->StartY * S9xCurRenderRegs->PPL;
		if (S9xCurRenderRegs->DoInterlace && S9xCurRenderRegs->InterlaceFrame)
			GFX.S += S9xCurRenderRegs->RealPPL;

		for ( l = S9xCurRenderRegs->StartY; l <= S9xCurRenderRegs->EndY; l++, GFX.S += S9xCurRenderRegs->PPL)
			memset(GFX.S, 0, S9xCurRenderRegs->RenderedScreenWidth * sizeof(uint16_t));
	}
}

void S9xApplyRenderUpdates(size_t upto);

#if defined(HAVE_THREADS)
static void S9xRenderThread(void *unused)
{
   (void)unused;

   for (;;)
   {
      size_t drawn = retro_atomic_load_relaxed_size(&rt_drawn);
      size_t rec   = retro_atomic_load_acquire_size(&rt_recorded);

      if (drawn == rec)
      {
         int key;

         const unsigned limit = rt_spin_limit();
         unsigned spin;

         if (retro_atomic_load_acquire_int(&rt_quit))
            return;

         for (spin = 0; spin < limit && retro_atomic_load_acquire_int(&rt_frame); spin++)
         {
            if (retro_atomic_load_acquire_size(&rt_recorded) != drawn)
               break;
            retro_cpu_relax();
         }
         if (retro_atomic_load_acquire_size(&rt_recorded) != drawn)
            continue;
         if (limit && spin == limit)
            retro_atomic_fetch_add_int(&rt_misses, 1);

         key = retro_eventcount_prepare_wait(&rt_work);

         if (retro_atomic_load_acquire_size(&rt_recorded) != drawn
               || retro_atomic_load_acquire_int(&rt_quit)
               || (spin < limit && retro_atomic_load_acquire_int(&rt_frame)))
         {
            retro_eventcount_cancel_wait(&rt_work);
            continue;
         }

         retro_eventcount_commit_wait(&rt_work, key);
         continue;
      }

      S9xCurRenderRegs = &span_queue[drawn % S9X_SPAN_QUEUE];
      S9xApplyRenderUpdates(S9xCurRenderRegs->UpdateAt);
      S9xRenderSpan();

      retro_atomic_store_release_size(&rt_drawn, drawn + 1);

      /* The barrier waits for the queue to empty rather than for each
         span, so a notify before that wakes nobody and costs a fence
         on every span. The CPU thread is the only recorder and it is
         inside the barrier while it waits, so the count it is waiting
         for cannot move while this is deciding. */
      if (retro_atomic_load_acquire_size(&rt_recorded) == drawn + 1)
         retro_eventcount_notify(&rt_done);
   }
}

void S9xRenderThreadStart(void)
{
   unsigned cores[2];

   if (rt_running)
      return;

   retro_atomic_size_init(&rt_recorded, span_recorded);
   retro_atomic_size_init(&rt_drawn,    span_drawn);
   retro_atomic_int_init(&rt_quit, 0);

   retro_atomic_int_init(&rt_frame, 0);

   /* Of the ones this may run on, which can be fewer than there are. */
   rt_ahead = cpu_features_get_processor_order(cores, 2) > 1;
   rt_busy  = 0;
   retro_atomic_int_init(&rt_misses, 0);

   if (!retro_eventcount_init(&rt_work))
      return;
   if (!retro_eventcount_init(&rt_done))
   {
      retro_eventcount_free(&rt_work);
      return;
   }

   rt_thread = sthread_create(S9xRenderThread, NULL);
   if (!rt_thread)
   {
      retro_eventcount_free(&rt_done);
      retro_eventcount_free(&rt_work);
      return;
   }
   rt_running = 1;
}

void S9xRenderThreadStop(void)
{
   if (!rt_running)
      return;

   S9xRenderDrain();
   retro_atomic_store_release_int(&rt_quit, 1);
   retro_eventcount_notify(&rt_work);
   sthread_join(rt_thread);

   retro_eventcount_free(&rt_done);
   retro_eventcount_free(&rt_work);
   rt_thread  = NULL;
   rt_running = 0;
}

/* A frame has begun: spans follow, so have the renderer awake for the
 * first of them. */
void S9xRenderFrameBegin(void)
{
   if (!rt_running || !rt_ahead)
      return;
   if (retro_atomic_load_acquire_int(&rt_misses) < S9X_RT_MISSES || ++rt_busy > S9X_RT_BUSY)
   {
      rt_busy = 0;
      retro_atomic_store_release_int(&rt_misses, 0);
   }
   retro_atomic_store_release_int(&rt_frame, 1);
   retro_eventcount_notify(&rt_work);
}

/* The frame's last span is drawn. */
void S9xRenderFrameEnd(void)
{
   if (rt_running)
      retro_atomic_store_release_int(&rt_frame, 0);
}
#endif

/* Bring the renderer's tables up to the point a span wants them.  Only
 * ever called from whichever side is drawing. */
void S9xApplyRenderUpdates(size_t upto)
{
   size_t at = retro_atomic_load_relaxed_size(&upd_applied);

   while (at != upto)
   {
      const struct SRenderUpdate *u = &upd_queue[at % S9X_UPDATE_QUEUE];

      if (u->kind == S9X_UPD_PALETTE)
         rs_palette[u->idx] = u->val;
      else
         rs_obj[u->idx] = u->obj;
      at++;
   }
   retro_atomic_store_release_size(&upd_applied, at);
}

void S9xRenderDrain (void)
{
#if defined(HAVE_THREADS)
   if (rt_running)
   {
      /* Wait for the renderer to catch up rather than draw anything
       * here: the two must not both be walking the queue. */
      for (;;)
      {
         size_t rec = retro_atomic_load_relaxed_size(&rt_recorded);
         int    key;

         const unsigned limit = rt_spin_limit();
         unsigned spin;

         if (retro_atomic_load_acquire_size(&rt_drawn) == rec)
            break;

         for (spin = 0; spin < limit; spin++)
         {
            if (retro_atomic_load_acquire_size(&rt_drawn) == rec)
               break;
            retro_cpu_relax();
         }
         if (spin < limit)
            continue;
         if (limit)
            retro_atomic_fetch_add_int(&rt_misses, 1);

         key = retro_eventcount_prepare_wait(&rt_done);

         if (retro_atomic_load_acquire_size(&rt_drawn) == rec)
         {
            retro_eventcount_cancel_wait(&rt_done);
            break;
         }

         retro_eventcount_commit_wait(&rt_done, key);
      }

      span_drawn       = span_recorded;
      S9xCurRenderRegs = &S9xRenderRegs;
      return;
   }
#endif

   while (span_drawn != span_recorded)
   {
      S9xCurRenderRegs = &span_queue[span_drawn % S9X_SPAN_QUEUE];
      S9xApplyRenderUpdates(S9xCurRenderRegs->UpdateAt);
      S9xRenderSpan();
      span_drawn++;
   }
   S9xCurRenderRegs = &S9xRenderRegs;
}

/* The lines since the last span */
static void S9xNextSpan (void)
{
	GFX.StartY = IPPU.PreviousLine;
	if ((GFX.EndY = IPPU.CurrentLine - 1) >= PPU.ScreenHeight)
		GFX.EndY = PPU.ScreenHeight - 1;
}

/* The picture can get taller while it is drawn, but not less tall. */
static void S9xSetScreenHeight (int height)
{
	int	rows;

	/* which may be what makes it one of two fields */
	FLUSH_REDRAW();
	rows = height << (IPPU.DoubleHeightPixels ? 1 : 0);
	if (rows > IPPU.RenderedScreenHeight)
	{
		if (IPPU.RenderThisFrame)
		{
			S9xRenderDrain();
			S9xLibretroSwFbGrow(IPPU.RenderedScreenWidth, rows,
					IPPU.DoubleHeightPixels ? IPPU.RenderedScreenHeight : (int) IPPU.CurrentLine);
		}
		IPPU.RenderedScreenHeight = rows;
	}
	PPU.ScreenHeight = height;
}

/* What is left of a span in a frame that is not drawn: the sprite limits a
 * game can read, and whether the frame has become one of two fields. */
static void S9xPassSpan (void)
{
	S9xNextSpan();
	S9xRenderDrain();

	if (IPPU.OBJChanged || IPPU.InterlaceOBJ)
	{
		S9xSnapshotRenderRegs(&S9xRenderRegs);
		S9xSnapshotRenderGeometry(&S9xRenderRegs);
		S9xApplyRenderUpdates(S9xRenderRegs.UpdateAt);
		SetupOBJ();
		IPPU.OBJChanged = FALSE;
	}
	S9xCountSprites(GFX.StartY, GFX.EndY);

	if (!PPU.ForcedBlanking)
		S9xPromoteResolution();

	IPPU.PreviousLine = IPPU.CurrentLine;
}

/* Record the lines since the last span. */
static void S9xRecordSpan (void)
{
   /* Taken here for now, so the snapshot and the live registers are
    * the same thing and the change is provably inert.  It moves to the
    * point the span is recorded once the whole renderer reads it. */
   S9xSnapshotRenderRegs(&S9xRenderRegs);

	/* The span carries the recompute latch, so clearing it belongs with
	   recording the span rather than with drawing it: the drawing may
	   happen later and must not decide for the next span. */
	if (!PPU.ForcedBlanking)
		PPU.RecomputeClipWindows = FALSE;

	/* This used to happen here and now happens when the span is drawn, so
	   what it depends on is latched instead. */
	S9xRenderRegs.SetupOBJ = (IPPU.OBJChanged || IPPU.InterlaceOBJ);
	IPPU.OBJChanged        = FALSE;

	S9xNextSpan();

	if (!PPU.ForcedBlanking)
		S9xPromoteResolution();

	S9xSnapshotRenderGeometry(&S9xRenderRegs);

	if (span_recorded - span_drawn >= S9X_SPAN_QUEUE)
		S9xRenderDrain();

	span_queue[span_recorded % S9X_SPAN_QUEUE] = S9xRenderRegs;
	span_recorded++;

#if defined(HAVE_THREADS)
	if (rt_running)
	{
		/* The span is written before the counter that publishes it. */
		retro_atomic_store_release_size(&rt_recorded, span_recorded);
		retro_eventcount_notify(&rt_work);
	}
	else
#endif
#if defined(S9X_SPAN_STRESS)
	{
		/* Build with -DS9X_SPAN_STRESS to leave the span in the queue
		   and let a barrier draw it, which is what the render thread
		   makes happen on its own. Everything a span is drawn from has
		   to travel in it or be held still until it is drawn, and a
		   build that draws every span where it is recorded cannot tell
		   whether that is true. Render the same content under both and
		   compare the digests:

		     make -f Makefile.libretro
		     cc -O2 -o framehash tools/framehash.c -ldl \
		        -Ilibretro/libretro-common/include
		     ./framehash snes9x2010_libretro.so game.sfc > a.txt
		     make -f Makefile.libretro clean
		     make -f Makefile.libretro CODE_DEFINES=-DS9X_SPAN_STRESS
		     ./framehash snes9x2010_libretro.so game.sfc > b.txt
		     diff a.txt b.txt

		   They have to agree. Anything the renderer reads that the CPU
		   can still change underneath it shows up here as a difference
		   and nowhere else. */
	}
#else
		/* Deferral exists to hand a span to the renderer thread.  With
		   no thread to hand it to, the same thread draws it either way,
		   and holding it only widens the window in which something it
		   reads can change underneath it. */
		S9xRenderDrain();
#endif



	IPPU.PreviousLine = IPPU.CurrentLine;
}

void S9xUpdateScreen (void)
{
	if (IPPU.RenderThisFrame)
		S9xRecordSpan();
	else
		S9xPassSpan();
}

#if defined(HAVE_THREADS)
/* Called as each visible line begins, with every line before it known. */
void S9xRenderAhead (uint32_t line)
{
	if (rt_running && rt_ahead && (line % S9X_RT_LINES) == 0
			&& IPPU.PreviousLine != IPPU.CurrentLine)
		S9xRecordSpan();
}
#endif

static uint16_t get_crosshair_color (uint8_t color)
{
	switch (color & 15)
	{
		case  0: return (BUILD_PIXEL( 0,  0,  0)); /* transparent, shouldn't be used*/
		case  1: return (BUILD_PIXEL( 0,  0,  0)); /* Black*/
		case  2: return (BUILD_PIXEL( 8,  8,  8)); /* 25Grey*/
		case  3: return (BUILD_PIXEL(16, 16, 16)); /* 50Grey*/
		case  4: return (BUILD_PIXEL(23, 23, 23)); /* 75Grey*/
		case  5: return (BUILD_PIXEL(31, 31, 31)); /* White*/
		case  6: return (BUILD_PIXEL(31,  0,  0)); /* Red*/
		case  7: return (BUILD_PIXEL(31, 16,  0)); /* Orange*/
		case  8: return (BUILD_PIXEL(31, 31,  0)); /* Yellow*/
		case  9: return (BUILD_PIXEL( 0, 31,  0)); /* Green*/
		case 10: return (BUILD_PIXEL( 0, 31, 31)); /* Cyan*/
		case 11: return (BUILD_PIXEL( 0, 23, 31)); /* Sky*/
		case 12: return (BUILD_PIXEL( 0,  0, 31)); /* Blue*/
		case 13: return (BUILD_PIXEL(23,  0, 31)); /* Violet*/
		case 14: return (BUILD_PIXEL(31,  0, 31)); /* Magenta*/
		case 15: return (BUILD_PIXEL(31,  0, 16)); /* Purple*/
	}

	return (0);
}

/* Mode 7 vertical-2x post-pass.
 *
 * Called from S9xEndScreenRefresh after all renderers have finished,
 * before the buffer is handed to the frontend. Expands a 224-row
 * (PPU.ScreenHeight) frame in GFX.Screen to 448 rows in place, with
 * two regions:
 *
 *   - Rows [0, IPPU.M7VertStartY): HUD / Mode 1 area. Each input row
 *     is duplicated to two output rows. Looks like a chunky 2x
 *     upscale of the HUD; this is the documented cosmetic tradeoff
 *     for the M7 plane improvement.
 *   - Rows [IPPU.M7VertStartY, PPU.ScreenHeight): M7 plane area.
 *     Output row 2y copies input row y verbatim; output row 2y+1 is
 *     the per-channel average of input rows y and y+1, producing a
 *     genuinely-new bilinear-Y intermediate row. Final M7 row's odd
 *     output is just a copy (no row to interpolate with).
 *
 * Walks bottom-up so source rows aren't overwritten before they're
 * read. For source row y, output is written at offsets 2y and 2y+1
 * which are >= y for all y >= 0; source row y+1 (needed for the
 * blend) sits at offset y+1 < 2y+2, so it isn't touched by earlier
 * iterations either.
 *
 * Updates IPPU.RenderedScreenHeight to PPU.ScreenHeight * 2 so the
 * frontend gets the doubled dimensions. */
void S9xMode7VertResample (void)
{
	int32_t y, m7_start;
	uint32_t ppl;
	uint32_t width;

	/* Rewrites the whole frame, so nothing may still be owed. */
	S9xRenderDrain();

	if (IPPU.M7VertStartY < 0)
		return;

	m7_start = IPPU.M7VertStartY;
	ppl      = GFX.PPL;
	width    = IPPU.RenderedScreenWidth;

	/* An interlaced frame is already two fields tall: the renderer writes
	 * PPU.ScreenHeight rows at twice the normal stride, so the frame already
	 * occupies 2 * PPU.ScreenHeight physical rows. Doubling again here would
	 * need four times the height - 956 rows at 239-line overscan against the
	 * 512 GFX.Screen holds - and the bottom-up walk writes them before
	 * anything notices, hundreds of KB past the end of the buffer and through
	 * whatever the allocator put after it. Interlace already supplies the
	 * vertical resolution this pass exists to synthesise, so skip it. */
	if (ppl != (uint32_t) GFX.RealPPL)
		return;

	/* Backstop for any future path that arms the pass with a taller frame or
	 * a wider stride: refuse rather than write past the buffer. GFX.Screen is
	 * allocated as GFX.Pitch * 512, i.e. 512 rows at RealPPL. */
	if ((uint32_t) PPU.ScreenHeight * 2 > (((uint32_t) GFX.RealPPL * 512) / ppl))
		return;

	/* Rows 224..447 are past the end of a buffer lent for 224. */
	S9xLibretroSwFbGrow(IPPU.RenderedScreenWidth, PPU.ScreenHeight * 2, PPU.ScreenHeight);
	ppl = GFX.PPL;

	/* Bottom-up walk over the original PPU.ScreenHeight rows. */
	for (y = (int32_t)PPU.ScreenHeight - 1; y >= 0; y--)
	{
		uint16_t *src      = GFX.Screen + (uint32_t)y * ppl;
		uint16_t *dst_even = GFX.Screen + (uint32_t)(2 * y    ) * ppl;
		uint16_t *dst_odd  = GFX.Screen + (uint32_t)(2 * y + 1) * ppl;

		if (y >= m7_start && y + 1 < (int32_t)PPU.ScreenHeight)
		{
			/* M7 plane: bilinear-Y. dst_even = src; dst_odd =
			 * (src + src_below) / 2 per channel. RGB565 is unpacked
			 * with a fast trick: average packed values by taking the
			 * low bits separately to avoid cross-channel carry. */
			uint16_t *src_below = GFX.Screen + (uint32_t)(y + 1) * ppl;
			uint32_t x;
			for (x = 0; x < width; x++)
			{
				uint16_t a = src[x];
				uint16_t b = src_below[x];
				/* Blend each channel of RGB565 independently
				 * with the same overflow-safe, floor-exact
				 * halving-add identity used by the tile
				 * compositor (src/tile.c tile_color_add_half)
				 * and the pseudo-hires post-pass in libretro.c:
				 *   ((a & 0xF7DE) >> 1) + ((b & 0xF7DE) >> 1)
				 *   + (a & b & 0x0821)
				 * The final term restores the per-channel low
				 * bit that both operands share, making the
				 * result bit-exact to per-channel
				 * floor((ca + cb) / 2). Without it the red and
				 * blue LSBs (bits 11 and 0; green's field LSB is
				 * always 0 here) are dropped whenever both source
				 * pixels are odd, biasing interpolated Mode 7
				 * scanlines one level dark. */
				uint16_t blend = ((a & 0xF7DE) >> 1) + ((b & 0xF7DE) >> 1)
				               + (a & b & 0x0821);
				dst_odd[x]  = blend;
			}
			memmove(dst_even, src, width * sizeof(uint16_t));
		}
		else
		{
			/* HUD region or last M7 row: row replication. memcpy is
			 * safe for dst_odd (no overlap with src for y >= 1; for
			 * y = 0 dst_odd row 1 doesn't overlap src row 0). memmove
			 * for dst_even because dst_even == src when y == 0. */
			memcpy (dst_odd,  src, width * sizeof(uint16_t));
			memmove(dst_even, src, width * sizeof(uint16_t));
		}
	}

	IPPU.RenderedScreenHeight = PPU.ScreenHeight * 2;
}

void S9xDrawCrosshair (const char *crosshair, uint8_t fgcolor, uint8_t bgcolor, int16_t x, int16_t y)
{
	int16_t r, rx, c, cx, W, H;
	uint16_t fg, bg, *s;

	if (!crosshair)
		return;

	rx = 1;
	cx = 1;
	W = SNES_WIDTH;
	H = PPU.ScreenHeight;

	x -= 7;
	y -= 7;

	if (IPPU.QuadWidthPixels)        { cx = 4; x *= 4; W *= 4; }
	else if (IPPU.DoubleWidthPixels) { cx = 2; x *= 2; W *= 2; }
	if (IPPU.DoubleHeightPixels)     { rx = 2; y *= 2; H *= 2; }

	fg = get_crosshair_color(fgcolor);
	bg = get_crosshair_color(bgcolor);

	s = GFX.Screen + y * (int32_t)GFX.RealPPL + x;

	for (r = 0; r < 15 * rx; r++, s += GFX.RealPPL - 15 * cx)
	{
		uint8_t p;
		if (y + r < 0)
		{
			s += 15 * cx;
			continue;
		}

		if (y + r >= H)
			break;

		for (c = 0; c < 15 * cx; c++, s++)
		{
			if (x + c < 0 || s < GFX.Screen)
				continue;

			if (x + c >= W)
			{
				s += 15 * cx - c;
				break;
			}

			p = crosshair[(r / rx) * 15 + (c / cx)];

			if (p == '#' && fgcolor)
				*s = (fgcolor & 0x10) ? COLOR_ADD1_2(fg, *s) : fg;
			else
				if (p == '.' && bgcolor)
					*s = (bgcolor & 0x10) ? COLOR_ADD1_2(*s, bg) : bg;
		}
	}
}

static INLINE void S9xLatchCounters (void)
{
	int32_t hc = CPU.Cycles;
	/* Latch h and v counters, like the gun */

	PPU.HVBeamCounterLatched = 1;
	PPU.VBeamPosLatched = (uint16_t) CPU.V_Counter;

	/* From byuu:
	   All dots are 4 cycles long, except dots 322 and 326.
	   dots 322 and 326 are 6 cycles long.

	   This holds true for all scanlines except scanline 240 
	   on non-interlace odd frames.

	   The reason for this is because this scanline is only 
	   1360 cycles long, instead of 1364 like all other scanlines.

	   This makes the effective range of hscan_pos 0-339 at all times. */

	if (Timings.H_Max == Timings.H_Max_Master) /* 1364 */
	{
		if (hc >= 1292)
			hc -= ONE_DOT_CYCLE_DIV_2;
		if (hc >= 1308)
			hc -= ONE_DOT_CYCLE_DIV_2;
	}

	PPU.HBeamPosLatched = (uint16_t) (hc / ONE_DOT_CYCLE);

	Memory.FillRAM[0x213f] |= 0x40;
}

#define S9X_TRY_GUN_LATCH() \
	PPU.HVBeamCounterLatched = 1; \
	PPU.VBeamPosLatched = (uint16_t) PPU.GunVLatch; \
	PPU.HBeamPosLatched = (uint16_t) PPU.GunHLatch; \
	Memory.FillRAM[0x213f] |= 0x40;

/* HDMA has something to do in this line.  Its event is left out after the refresh
 * of the RAM if it has nothing, so that it is put in now if its time has not come:
 * every access before this one has looked for events.  An H timer that comes before
 * it goes on being the next. */
static INLINE void S9xScheduleHDMA (void)
{
	if (CPU.Cycles >= Timings.HDMAStart)
		return;
	if (CPU.WhichEvent == HC_HCOUNTER_MAX_EVENT
			|| (CPU.WhichEvent == HC_IRQ_3_5_EVENT && CPU.NextEvent >= Timings.HDMAStart))
	{
		CPU.WhichEvent = HC_HDMA_START_EVENT;
		CPU.NextEvent  = Timings.HDMAStart;
	}
	else if (CPU.WhichEvent == HC_IRQ_3_5_EVENT)
		CPU.WhichEvent = HC_IRQ_1_3_EVENT;
}

static void S9xUpdateHVTimerPosition (void)
{
	if (PPU.HTimerEnabled && PPU.IRQHBeamPos != 0)
	{
		/* IRQ_read */
		PPU.HTimerPosition = PPU.IRQHBeamPos * ONE_DOT_CYCLE;
		if (Timings.H_Max == Timings.H_Max_Master)	/* 1364 */
		{
			if (PPU.IRQHBeamPos > 322)
				PPU.HTimerPosition += (ONE_DOT_CYCLE_DIV_2);
			if (PPU.IRQHBeamPos > 326)
				PPU.HTimerPosition += (ONE_DOT_CYCLE_DIV_2);
		}

		/* Add 14 to HTimerPosition*/
		/* /IRQ - add 4 to HTimerPosition*/
		/* after CPU executing - add 6 to HTimerPosition*/
		/* Total = add 24*/
		PPU.HTimerPosition += 24;
	}
	else
		PPU.HTimerPosition = 20;

	PPU.VTimerPosition = PPU.IRQVBeamPos;

	if ((PPU.HTimerPosition >= Timings.H_Max) && (PPU.IRQHBeamPos < 340))
	{
		PPU.HTimerPosition -= Timings.H_Max;
		PPU.VTimerPosition++;
		/* FIXME*/
		if (PPU.VTimerPosition >= Timings.V_Max)
			PPU.VTimerPosition = 0;
	}

	/* If the timer was before the next event it is not any longer... */
	switch (CPU.WhichEvent)
	{
		case HC_IRQ_1_3_EVENT:
			CPU.WhichEvent = HC_HDMA_START_EVENT;
			CPU.NextEvent  = Timings.HDMAStart;
			break;

		case HC_IRQ_3_5_EVENT:
			CPU.WhichEvent = HC_HCOUNTER_MAX_EVENT;
			CPU.NextEvent  = Timings.H_Max;
			break;

		case HC_IRQ_5_7_EVENT:
			CPU.WhichEvent = HC_HDMA_INIT_EVENT;
			CPU.NextEvent  = Timings.HDMAInit;
			break;

		case HC_IRQ_7_9_EVENT:
			CPU.WhichEvent = HC_RENDER_EVENT;
			CPU.NextEvent  = Timings.RenderPos;
			break;

		case HC_IRQ_9_A_EVENT:
			CPU.WhichEvent = HC_WRAM_REFRESH_EVENT;
			CPU.NextEvent  = Timings.WRAMRefreshPos;
			break;

		case HC_IRQ_A_1_EVENT:
			CPU.WhichEvent = HC_HBLANK_START_EVENT;
			CPU.NextEvent  = Timings.HBlankStart;
			break;
	}

	/* ...and it is if that is where it is now.  Its events have the number before
	 * that of what they come before, but for the first. */
	if (PPU.HTimerPosition >= CPU.Cycles && PPU.HTimerPosition < CPU.NextEvent)
	{
		CPU.WhichEvent = (CPU.WhichEvent == HC_HBLANK_START_EVENT) ? HC_IRQ_A_1_EVENT : CPU.WhichEvent - 1;
		CPU.NextEvent  = PPU.HTimerPosition;
	}
}

uint8_t brightness_cap[64];

void S9xFixColourBrightness (void)
{
	int i;

	/* Before the table changes, not after.  A span recorded under the
	   old brightness has to be drawn under it, and the resync at the
	   end of this function is too late for that. */
	S9xRenderDrain();

	IPPU.XB = mul_brightness[PPU.Brightness];

	/* Cap table for COLOR_ADD_BRIGHTNESS: the sum of two brightness-scaled
	 * 5-bit channels saturates at the scaled maximum XB[0x1f], not at 31.
	 * From mainline snes9x's S9xFixColourBrightness. */
	for (i = 0; i < 64; i++)
	{
		if (i > IPPU.XB[0x1f])
			brightness_cap[i] = IPPU.XB[0x1f];
		else
			brightness_cap[i] = (uint8_t) i;
	}

	for ( i = 0; i < 256; i++)
	{
		IPPU.ScreenColors[i] = BUILD_PIXEL
			(
			 IPPU.XB[(PPU.CGDATA[i]) & 0x1f],
			 IPPU.XB[(PPU.CGDATA[i] >>  5) & 0x1f],
			 IPPU.XB[(PPU.CGDATA[i] >> 10) & 0x1f]
			);
	}

	S9xResyncRenderTables();
}

static INLINE void REGISTER_2122 (uint8_t Byte)
{
	if (PPU.CGFLIP)
	{
		if ((Byte & 0x7f) != (PPU.CGDATA[PPU.CGADD] >> 8))
		{
			FLUSH_REDRAW();
			PPU.CGDATA[PPU.CGADD] &= 0x00ff;
			PPU.CGDATA[PPU.CGADD] |= (Byte & 0x7f) << 8;

			IPPU.ScreenColors[PPU.CGADD] = (uint16_t) BUILD_PIXEL
				(
				 IPPU.XB[(PPU.CGDATA[PPU.CGADD]) & 0x1f],
				 IPPU.XB[(PPU.CGDATA[PPU.CGADD] >> 5) & 0x1f],
				 IPPU.XB[(Byte >> 2) & 0x1f]
				);
			S9xRecordPaletteWrite(PPU.CGADD);
		}

		PPU.CGADD++;
	}
	else
	{
		if (Byte != (uint8_t) (PPU.CGDATA[PPU.CGADD] & 0xff))
		{
			FLUSH_REDRAW();
			PPU.CGDATA[PPU.CGADD] &= 0x7f00;
			PPU.CGDATA[PPU.CGADD] |= Byte;

			IPPU.ScreenColors[PPU.CGADD] = (uint16_t) BUILD_PIXEL
				(
				 IPPU.XB[Byte & 0x1f],
				 IPPU.XB[(PPU.CGDATA[PPU.CGADD] >> 5) & 0x1f],
				 IPPU.XB[(PPU.CGDATA[PPU.CGADD] >> 10) & 0x1f]
				);
			S9xRecordPaletteWrite(PPU.CGADD);
		}
	}

	PPU.CGFLIP ^= 1;
}

/* This code is correct, however due to Snes9x's inaccurate timings, some games might be broken by this change. */
#define CHECK_INBLANK !(Settings.BlockInvalidVRAMAccess && !PPU.ForcedBlanking && CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE)

static INLINE void REGISTER_2118 (uint8_t Byte)
{
	uint32_t	address, rem;

	/* VRAM is read out of memory by the renderer rather than
	   carried with a span, so it may not change while one is owed. */
	S9xRenderDrain();

	if (PPU.VMA.FullGraphicCount)
	{
		rem = PPU.VMA.Address & PPU.VMA.Mask1;
		address = (((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) & 0xffff;
		Memory.VRAM[address] = Byte;
	}
	else
		Memory.VRAM[address = (PPU.VMA.Address << 1) & 0xffff] = Byte;

	IPPU.TileCached[TILE_2BIT][address >> 4] = FALSE;
	IPPU.TileCached[TILE_4BIT][address >> 5] = FALSE;
	IPPU.TileCached[TILE_8BIT][address >> 6] = FALSE;
	S9xMode7Stale[address >> 10] = TRUE;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4] = FALSE;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_2BIT_ODD] [address >> 4] = FALSE;
	IPPU.TileCached[TILE_2BIT_ODD] [((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5] = FALSE;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_4BIT_ODD] [address >> 5] = FALSE;
	IPPU.TileCached[TILE_4BIT_ODD] [((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = FALSE;

	if (!PPU.VMA.High)
	{
		PPU.VMA.Address += PPU.VMA.Increment;
	}
}

static INLINE void REGISTER_2119 (uint8_t Byte)
{
	uint32_t	address, rem;

	/* VRAM is read out of memory by the renderer rather than
	   carried with a span, so it may not change while one is owed. */
	S9xRenderDrain();

	if (PPU.VMA.FullGraphicCount)
	{
		rem = PPU.VMA.Address & PPU.VMA.Mask1;
		address = ((((PPU.VMA.Address & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3)) << 1) + 1) & 0xffff;
		Memory.VRAM[address] = Byte;
	}
	else
		Memory.VRAM[address = ((PPU.VMA.Address << 1) + 1) & 0xffff] = Byte;

	IPPU.TileCached[TILE_2BIT][address >> 4] = FALSE;
	IPPU.TileCached[TILE_4BIT][address >> 5] = FALSE;
	IPPU.TileCached[TILE_8BIT][address >> 6] = FALSE;
	S9xMode7Stale[address >> 10] = TRUE;
	IPPU.TileCached[TILE_2BIT_EVEN][address >> 4] = FALSE;
	IPPU.TileCached[TILE_2BIT_EVEN][((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_2BIT_ODD] [address >> 4] = FALSE;
	IPPU.TileCached[TILE_2BIT_ODD] [((address >> 4) - 1) & (MAX_2BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_4BIT_EVEN][address >> 5] = FALSE;
	IPPU.TileCached[TILE_4BIT_EVEN][((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = FALSE;
	IPPU.TileCached[TILE_4BIT_ODD] [address >> 5] = FALSE;
	IPPU.TileCached[TILE_4BIT_ODD] [((address >> 5) - 1) & (MAX_4BIT_TILES - 1)] = FALSE;

	if (PPU.VMA.High)
		PPU.VMA.Address += PPU.VMA.Increment;
}

/* As many bytes as a DMA to VRAM has time for before the next event, for the way
 * nearly all of them go: words one after the other.  Tiles are only decoded again
 * if there is something else in them now, or if the higher resolution of the
 * SuperFX is on, which has finer ones for the same bytes. */
static void S9xWriteVRAM (const uint8_t *from, uint32_t bytes)
{
	S9xRenderDrain();

	while (bytes)
	{
		const uint32_t	at = (PPU.VMA.Address << 1) & 0xffff;
		const uint32_t	n  = (bytes > 0x10000 - at) ? 0x10000 - at : bytes;

		if (S9xFxHiresOn || memcmp(Memory.VRAM + at, from, n))
		{
			const uint32_t	last = at + n - 1;
			uint32_t	i;

			memcpy(Memory.VRAM + at, from, n);
			for (i = at >> 4; i <= last >> 4; i++)
				IPPU.TileCached[TILE_2BIT][i] = IPPU.TileCached[TILE_2BIT_EVEN][i] = IPPU.TileCached[TILE_2BIT_ODD][i] = FALSE;
			for (i = at >> 5; i <= last >> 5; i++)
				IPPU.TileCached[TILE_4BIT][i] = IPPU.TileCached[TILE_4BIT_EVEN][i] = IPPU.TileCached[TILE_4BIT_ODD][i] = FALSE;
			for (i = at >> 6; i <= last >> 6; i++)
				IPPU.TileCached[TILE_8BIT][i] = FALSE;
			for (i = at >> 10; i <= last >> 10; i++)
				S9xMode7Stale[i] = TRUE;
			/* a hires tile has the one after it for its other half */
			i = ((at >> 4) - 1) & (MAX_2BIT_TILES - 1);
			IPPU.TileCached[TILE_2BIT_EVEN][i] = IPPU.TileCached[TILE_2BIT_ODD][i] = FALSE;
			i = ((at >> 5) - 1) & (MAX_4BIT_TILES - 1);
			IPPU.TileCached[TILE_4BIT_EVEN][i] = IPPU.TileCached[TILE_4BIT_ODD][i] = FALSE;
		}
		PPU.VMA.Address += n >> 1;
		from  += n;
		bytes -= n;
	}
}

static INLINE void REGISTER_2104 (uint8_t Byte)
{
	uint16_t SignExtend[2] = {0x0000,0xff00};
	int addr;

	/* the sprite in front goes with the address */
	if (PPU.OAMPriorityRotation)
		FLUSH_REDRAW();

	if (PPU.OAMAddr & 0x100)
	{
		addr = ((PPU.OAMAddr & 0x10f) << 1) + (PPU.OAMFlip & 1);
		if (Byte != PPU.OAMData[addr])
		{
			struct SOBJ *pObj = &PPU.OBJ[(addr & 0x1f) * 4];
			FLUSH_REDRAW();
			PPU.OAMData[addr] = Byte;
			IPPU.OBJChanged = TRUE;

			/* X position high bit, and sprite size (x4) */
			pObj->HPos = (pObj->HPos & 0xFF) | SignExtend[Byte & 1];
			pObj++->Size = Byte & 2;
			pObj->HPos = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 2) & 1];
			pObj++->Size = Byte & 8;
			pObj->HPos = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 4) & 1];
			pObj++->Size = Byte & 32;
			pObj->HPos = (pObj->HPos & 0xFF) | SignExtend[(Byte >> 6) & 1];
			pObj->Size = Byte & 128;

			{
				unsigned base = (addr & 0x1f) * 4;
				S9xRecordObjectWrite(base);
				S9xRecordObjectWrite(base + 1);
				S9xRecordObjectWrite(base + 2);
				S9xRecordObjectWrite(base + 3);
			}
		}

		PPU.OAMFlip ^= 1;
		if (!(PPU.OAMFlip & 1))
		{
			++PPU.OAMAddr;
			PPU.OAMAddr &= 0x1ff;
			if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
			{
				PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
				IPPU.OBJChanged = TRUE;
			}
		}
		else
		{
			if (PPU.OAMPriorityRotation && (PPU.OAMAddr & 1))
				IPPU.OBJChanged = TRUE;
		}
	}
	else if (!(PPU.OAMFlip & 1))
	{
		PPU.OAMWriteRegister &= 0xff00;
		PPU.OAMWriteRegister |= Byte;
		PPU.OAMFlip |= 1;
		if (PPU.OAMPriorityRotation && (PPU.OAMAddr & 1))
			IPPU.OBJChanged = TRUE;
	}
	else
	{
		uint8_t lowbyte, highbyte;
		PPU.OAMWriteRegister &= 0x00ff;
		lowbyte = (uint8_t) (PPU.OAMWriteRegister);
		highbyte = Byte;
		PPU.OAMWriteRegister |= Byte << 8;

		addr = (PPU.OAMAddr << 1);
		if (lowbyte != PPU.OAMData[addr] || highbyte != PPU.OAMData[addr + 1])
		{
			FLUSH_REDRAW();
			PPU.OAMData[addr] = lowbyte;
			PPU.OAMData[addr + 1] = highbyte;
			IPPU.OBJChanged = TRUE;
			if (addr & 2)
			{
				/* Tile */
				PPU.OBJ[addr = PPU.OAMAddr >> 1].Name = PPU.OAMWriteRegister & 0x1ff;
				/* priority, h and v flip. */
				PPU.OBJ[addr].Palette  = (highbyte >> 1) & 7;
				PPU.OBJ[addr].Priority = (highbyte >> 4) & 3;
				PPU.OBJ[addr].HFlip    = (highbyte >> 6) & 1;
				PPU.OBJ[addr].VFlip    = (highbyte >> 7) & 1;
			}
			else
			{
				/* X position (low) */
				PPU.OBJ[addr = PPU.OAMAddr >> 1].HPos &= 0xff00;
				PPU.OBJ[addr].HPos |= lowbyte;
				/* Sprite Y position */
				PPU.OBJ[addr].VPos = highbyte;
			}

			/* addr holds the entry index by now, and OAMAddr has not
			   been stepped yet. */
			S9xRecordObjectWrite(addr);
		}

		PPU.OAMFlip &= ~1;
		++PPU.OAMAddr;
		if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
		{
			PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
			IPPU.OBJChanged = TRUE;
		}

	}
}

static void S9xSetSuperFX (uint8_t byte, uint16_t address)
{
   uint8_t old_fill_ram = Memory.FillRAM[address];
   Memory.FillRAM[address] = byte;

	switch (address)
	{
		case 0x3030:
			if ((old_fill_ram ^ byte) & FLG_G)
			{
				if ((byte & FLG_G) && !SuperFX.oneLineDone)
				{
					if(CHECK_EXEC_SUPERFX())
						S9xSuperFXExec();
					SuperFX.oneLineDone = TRUE;
				}
				else
				{
					/* FX Flush cache */
					GSU.vCacheFlags = 0;
					GSU.vCacheBaseReg = 0;
					GSU.bCacheActive = FALSE;
				}
			}

			break;

		case 0x3031:
		case 0x3033:
		case 0x303f:
		case 0x3039:
		case 0x303a:
		case 0x303b:
		case 0x3037:
			break;
		case 0x3034:
		case 0x3036:
			Memory.FillRAM[address] &= 0x7f;
			break;
		case 0x3038:
			/* SCBR write seen. We need to update our cached screen pointers */
			GSU.vSCBRDirty = TRUE;
			break;
		case 0x303c:
			/* Update BankReg and Bank pointer */
			GSU.vRamBankReg = (uint32_t) byte & (FX_RAM_BANKS - 1);
			GSU.pvRamBank = GSU.apvRamBank[byte & 0x3];
			break;


		case 0x301f:
			Memory.FillRAM[0x3000 + GSU_SFR] |= FLG_G;
			if (!SuperFX.oneLineDone)
			{
				if(CHECK_EXEC_SUPERFX())
					S9xSuperFXExec();
				SuperFX.oneLineDone = TRUE;
			}

			break;

		default:
			if (address >= 0x3100)
			{
				/* Write access to the cache*/
				if ((address & 0x00f) == 0x00f)
					GSU.vCacheFlags |= (uint32_t) 1 << ((address & 0x1f0) >> 4);
			}

			break;
	}
}

#define REGISTER_2180(Byte) do { \
	Memory.RAM[PPU.WRAM++] = Byte; \
	IdleLoop.Armed = FALSE; \
	PPU.WRAM &= 0x1ffff; \
} while (0)

uint8_t coldata_update_screen = TRUE;

void S9xSetPPU (uint8_t Byte, uint16_t Address)
{
	/* MAP_PPU: $2000-$3FFF */

	/* MSU1 registers occupy $2000-$2007 on carts that provide it. Handle the
	   non-DMA case up front; when inside DMA/HDMA the address may be wrapped
	   into $21xx below, which never collides with the MSU1 range. */
	if (Settings.MSU1 && !CPU.InDMAorHDMA && Address >= 0x2000 && Address <= 0x2007)
	{
		S9xMSU1WritePort((uint8_t) (Address & 7), Byte);
		return;
	}

	if (CPU.InDMAorHDMA)
	{
		if (CPU.CurrentDMAorHDMAChannel >= 0 && DMA[CPU.CurrentDMAorHDMAChannel].ReverseTransfer)
			return;
		else
		{
			/* S9xSetPPU() is called to read from $21xx
			   Take care of DMA wrapping */
			if (Address > 0x21ff)
				Address = MEM_PPU_INIDISP + (Address & 0xff);
		}
	}

	if ((Address & 0xffc0) == MEM_PPU_APUIO0) /* APUIO0, APUIO1, APUIO2, APUIO3 */
		/* write_port will run the APU until given clock before writing value */
		S9xAPUWritePort(Address & 3, Byte);
	else
	if (Address <= MEM_PPU_WMADDH)
	{
		uint8_t execute = Byte != Memory.FillRAM[Address];
		switch (Address)
		{
			case MEM_PPU_INIDISP: /* INIDISP */
				if (execute)
				{
					FLUSH_REDRAW();

					if (PPU.Brightness != (Byte & 0xf))
					{
						PPU.Brightness = Byte & 0xf;
						S9xFixColourBrightness();
					}

					if ((Memory.FillRAM[MEM_PPU_INIDISP] & 0x80) != (Byte & 0x80))
					{
						PPU.ForcedBlanking = (Byte >> 7) & 1;
					}
				}

				if ((Memory.FillRAM[MEM_PPU_INIDISP] & 0x80) && CPU.V_Counter == PPU.ScreenHeight + FIRST_VISIBLE_LINE)
				{
					uint8_t tmp;
					PPU.OAMAddr = PPU.SavedOAMAddr;

					tmp = 0;
					if (PPU.OAMPriorityRotation)
						tmp = (PPU.OAMAddr & 0xfe) >> 1;
					if ((PPU.OAMFlip & 1) || PPU.FirstSprite != tmp)
					{
						PPU.FirstSprite = tmp;
						IPPU.OBJChanged = TRUE;
					}

					PPU.OAMFlip = 0;
				}

				break;

			case MEM_PPU_OBSEL: /* OBSEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.OBJNameBase = (Byte & 3) << 14;
					PPU.OBJNameSelect = ((Byte >> 3) & 3) << 13;
					PPU.OBJSizeSelect = (Byte >> 5) & 7;
					IPPU.OBJChanged = TRUE;
				}

				break;

			/* With rotation, where the address is decides which sprite is
			   in front, for the lines from here on. */
			case MEM_PPU_OAMADDL: /* OAMADDL */
				if (PPU.OAMPriorityRotation)
					FLUSH_REDRAW();
				PPU.OAMAddr = ((Memory.FillRAM[MEM_PPU_OAMADDH] & 1) << 8) | Byte;
				PPU.OAMFlip = 2;
				PPU.OAMReadFlip = 0;
				PPU.SavedOAMAddr = PPU.OAMAddr;
				if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
				{
					PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
					IPPU.OBJChanged = TRUE;
				}

				break;

			case MEM_PPU_OAMADDH: /* OAMADDH */
				if (PPU.OAMPriorityRotation || (Byte & 0x80))
					FLUSH_REDRAW();
				PPU.OAMAddr = ((Byte & 1) << 8) | Memory.FillRAM[MEM_PPU_OAMADDL];
				PPU.OAMPriorityRotation = (Byte & 0x80) ? 1 : 0;
				if (PPU.OAMPriorityRotation)
				{
					if (PPU.FirstSprite != (PPU.OAMAddr >> 1))
					{
						PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
						IPPU.OBJChanged = TRUE;
					}
				}
				else
				{
					if (PPU.FirstSprite != 0)
					{
						PPU.FirstSprite = 0;
						IPPU.OBJChanged = TRUE;
					}
				}

				PPU.OAMFlip = 0;
				PPU.OAMReadFlip = 0;
				PPU.SavedOAMAddr = PPU.OAMAddr;

				break;

			case MEM_PPU_OAMDATA: /* OAMDATA */
				REGISTER_2104(Byte);
				break;

			case MEM_PPU_BGMODE: /* BGMODE */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.BG[0].BGSize = (Byte >> 4) & 1;
					PPU.BG[1].BGSize = (Byte >> 5) & 1;
					PPU.BG[2].BGSize = (Byte >> 6) & 1;
					PPU.BG[3].BGSize = (Byte >> 7) & 1;
					PPU.BGMode = Byte & 7;
					/* BJ: BG3Priority only takes effect if BGMode == 1 and the bit is set */
					PPU.BG3Priority = ((Byte & 0x0f) == 0x09);
					IPPU.Interlace = Memory.FillRAM[MEM_PPU_SETINI] & 1;
				}

				break;

			case MEM_PPU_MOSAIC: /* MOSAIC */
				if (execute && PPU.DisableMosaicHack)
				{
					FLUSH_REDRAW();

					/* The first block starts with the first line it is for. */
					PPU.MosaicStart = (IPPU.CurrentLine < PPU.ScreenHeight) ? IPPU.CurrentLine : 0;
					PPU.Mosaic = (Byte >> 4) + 1;
					PPU.BGMosaic[0] = (Byte & 1);
					PPU.BGMosaic[1] = (Byte & 2);
					PPU.BGMosaic[2] = (Byte & 4);
					PPU.BGMosaic[3] = (Byte & 8);
				}

				break;

			case MEM_PPU_BG1SC: /* BG1SC */
			case MEM_PPU_BG2SC: /* BG2SC */
			case MEM_PPU_BG3SC: /* BG3SC */
			case MEM_PPU_BG4SC: /* BG4SC */
				if (execute)
				{
					uint32_t bg_mode;
					FLUSH_REDRAW();

					bg_mode = Address - MEM_PPU_BG1SC;

					PPU.BG[bg_mode].SCSize = Byte & 3;
					PPU.BG[bg_mode].SCBase = (Byte & 0x7c) << 8;
				}

				break;
			case MEM_PPU_BG12NBA: /* BG12NBA */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.BG[0].NameBase = (Byte & 7) << 12;
					PPU.BG[1].NameBase = ((Byte >> 4) & 7) << 12;
				}

				break;

			case MEM_PPU_BG34NBA: /* BG34NBA */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.BG[2].NameBase = (Byte & 7) << 12;
					PPU.BG[3].NameBase = ((Byte >> 4) & 7) << 12;
				}

				break;

			case MEM_PPU_BG1HOFS: /* BG1HOFS, M7HOFS */
				PPU.BG[0].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[0].HOffset >> 8) & 7);
				PPU.M7HOFS = (Byte << 8) | PPU.M7byte;
				PPU.BGnxOFSbyte = Byte;
				PPU.M7byte = Byte;
				break;

			case 0x210e: /* BG1VOFS, M7VOFS */
				PPU.BG[0].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
				PPU.M7VOFS = (Byte << 8) | PPU.M7byte;
				PPU.BGnxOFSbyte = Byte;
				PPU.M7byte = Byte;
				break;

			case 0x210f: /* BG2HOFS */
				PPU.BG[1].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[1].HOffset >> 8) & 7);
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2110: /* BG2VOFS */
				PPU.BG[1].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2111: /* BG3HOFS */
				PPU.BG[2].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[2].HOffset >> 8) & 7);
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2112: /* BG3VOFS */
				PPU.BG[2].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2113: /* BG4HOFS */
				PPU.BG[3].HOffset = (Byte << 8) | (PPU.BGnxOFSbyte & ~7) | ((PPU.BG[3].HOffset >> 8) & 7);
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2114: /* BG4VOFS */
				PPU.BG[3].VOffset = (Byte << 8) | PPU.BGnxOFSbyte;
				PPU.BGnxOFSbyte = Byte;
				break;

			case 0x2115: /* VMAIN */
				PPU.VMA.High = (Byte & 0x80) == 0 ? FALSE : TRUE;
				switch (Byte & 3)
				{
					case 0: PPU.VMA.Increment = 1;   break;
					case 1: PPU.VMA.Increment = 32;  break;
					case 2: PPU.VMA.Increment = 128; break;
					case 3: PPU.VMA.Increment = 128; break;
				}

				if (Byte & 0x0c)
				{
					static const uint16_t Shift[4]    = { 0, 5, 6, 7 };
					static const uint16_t IncCount[4] = { 0, 32, 64, 128 };

					uint8_t i = (Byte & 0x0c) >> 2;
					PPU.VMA.FullGraphicCount = IncCount[i];
					PPU.VMA.Mask1 = IncCount[i] * 8 - 1;
					PPU.VMA.Shift = Shift[i];
				}
				else
					PPU.VMA.FullGraphicCount = 0;
				break;

			case 0x2116: /* VMADDL */
				PPU.VMA.Address &= 0xff00;
				PPU.VMA.Address |= Byte;
			#ifdef CORRECT_VRAM_READS
				if (PPU.VMA.FullGraphicCount)
				{
					uint32_t addr = PPU.VMA.Address;
					uint32_t rem = addr & PPU.VMA.Mask1;
					uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			#else
				IPPU.FirstVRAMRead = TRUE;
			#endif
				break;

			case 0x2117: /* VMADDH */
				PPU.VMA.Address &= 0x00ff;
				PPU.VMA.Address |= Byte << 8;
			#ifdef CORRECT_VRAM_READS
				if (PPU.VMA.FullGraphicCount)
				{
					uint32_t addr = PPU.VMA.Address;
					uint32_t rem = addr & PPU.VMA.Mask1;
					uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
				}
				else
					IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));
			#else
				IPPU.FirstVRAMRead = TRUE;
			#endif
				break;

			case 0x2118: /* VMDATAL */
			#ifndef CORRECT_VRAM_READS
				IPPU.FirstVRAMRead = TRUE;
			#endif
				if (CHECK_INBLANK)
					REGISTER_2118(Byte);
				break;

			case 0x2119: /* VMDATAH */
			#ifndef CORRECT_VRAM_READS
				IPPU.FirstVRAMRead = TRUE;
			#endif
				if (CHECK_INBLANK)
					REGISTER_2119(Byte);
				break;

			case 0x211a: /* M7SEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.Mode7Repeat = Byte >> 6;
					if (PPU.Mode7Repeat == 1)
						PPU.Mode7Repeat = 0;
					PPU.Mode7VFlip = (Byte & 2) >> 1;
					PPU.Mode7HFlip = Byte & 1;
				}

				break;

			case 0x211b: /* M7A */
				PPU.MatrixA = PPU.M7byte | (Byte << 8);
				PPU.Need16x8Mulitply = TRUE;
				PPU.M7byte = Byte;
				break;

			case 0x211c: /* M7B */
				PPU.MatrixB = PPU.M7byte | (Byte << 8);
				PPU.Need16x8Mulitply = TRUE;
				PPU.M7byte = Byte;
				break;

			case 0x211d: /* M7C */
				PPU.MatrixC = PPU.M7byte | (Byte << 8);
				PPU.M7byte = Byte;
				break;

			case 0x211e: /* M7D */
				PPU.MatrixD = PPU.M7byte | (Byte << 8);
				PPU.M7byte = Byte;
				break;

			case 0x211f: /* M7X */
				PPU.CentreX = PPU.M7byte | (Byte << 8);
				PPU.M7byte = Byte;
				break;

			case 0x2120: /* M7Y */
				PPU.CentreY = PPU.M7byte | (Byte << 8);
				PPU.M7byte = Byte;
				break;

			case 0x2121: /* CGADD */
				PPU.CGFLIP = 0;
				PPU.CGFLIPRead = 0;
				PPU.CGADD = Byte;
				break;

			case 0x2122: /* CGDATA */
				REGISTER_2122(Byte);
				break;

			case 0x2123: /* W12SEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.ClipWindow1Enable[0] = !!(Byte & 0x02);
					PPU.ClipWindow1Enable[1] = !!(Byte & 0x20);
					PPU.ClipWindow2Enable[0] = !!(Byte & 0x08);
					PPU.ClipWindow2Enable[1] = !!(Byte & 0x80);
					PPU.ClipWindow1Inside[0] = !(Byte & 0x01);
					PPU.ClipWindow1Inside[1] = !(Byte & 0x10);
					PPU.ClipWindow2Inside[0] = !(Byte & 0x04);
					PPU.ClipWindow2Inside[1] = !(Byte & 0x40);
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2124: /* W34SEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.ClipWindow1Enable[2] = !!(Byte & 0x02);
					PPU.ClipWindow1Enable[3] = !!(Byte & 0x20);
					PPU.ClipWindow2Enable[2] = !!(Byte & 0x08);
					PPU.ClipWindow2Enable[3] = !!(Byte & 0x80);
					PPU.ClipWindow1Inside[2] = !(Byte & 0x01);
					PPU.ClipWindow1Inside[3] = !(Byte & 0x10);
					PPU.ClipWindow2Inside[2] = !(Byte & 0x04);
					PPU.ClipWindow2Inside[3] = !(Byte & 0x40);
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2125: /* WOBJSEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.ClipWindow1Enable[4] = !!(Byte & 0x02);
					PPU.ClipWindow1Enable[5] = !!(Byte & 0x20);
					PPU.ClipWindow2Enable[4] = !!(Byte & 0x08);
					PPU.ClipWindow2Enable[5] = !!(Byte & 0x80);
					PPU.ClipWindow1Inside[4] = !(Byte & 0x01);
					PPU.ClipWindow1Inside[5] = !(Byte & 0x10);
					PPU.ClipWindow2Inside[4] = !(Byte & 0x04);
					PPU.ClipWindow2Inside[5] = !(Byte & 0x40);
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2126: /* WH0 */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.Window1Left = Byte;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2127: /* WH1 */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.Window1Right = Byte;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2128: /* WH2 */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.Window2Left = Byte;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x2129: /* WH3 */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.Window2Right = Byte;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x212a: /* WBGLOG */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.ClipWindowOverlapLogic[0] = (Byte & 0x03);
					PPU.ClipWindowOverlapLogic[1] = (Byte & 0x0c) >> 2;
					PPU.ClipWindowOverlapLogic[2] = (Byte & 0x30) >> 4;
					PPU.ClipWindowOverlapLogic[3] = (Byte & 0xc0) >> 6;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case 0x212b: /* WOBJLOG */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.ClipWindowOverlapLogic[4] = (Byte & 0x03);
					PPU.ClipWindowOverlapLogic[5] = (Byte & 0x0c) >> 2;
					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case MEM_PPU_TM: /* TM - Main Screen Designation */
			case MEM_PPU_TS: /* TS - Sub Screen Designation */
			case MEM_PPU_TMW: /* TMW - Window Area Main Screen Disable */
			case MEM_PPU_TSW: /* TSW - Window Area Sub Screen Disable */
			case MEM_PPU_CGWSEL: /* CGWSEL */
				if (execute)
				{
					FLUSH_REDRAW();

					PPU.RecomputeClipWindows = TRUE;
				}

				break;

			case MEM_PPU_CGADSUB: /* CGADSUB */
				if (execute)
				{
					FLUSH_REDRAW();
				}

				break;

			case 0x2132: /* COLDATA */
				if (execute)
				{
					if (coldata_update_screen)
						FLUSH_REDRAW();

					if (Byte & 0x80)
						PPU.FixedColourBlue  = Byte & 0x1f;
					if (Byte & 0x40)
						PPU.FixedColourGreen = Byte & 0x1f;
					if (Byte & 0x20)
						PPU.FixedColourRed   = Byte & 0x1f;

					/* The packed colour is built when a span is recorded
					 * (S9xSnapshotRenderRegs); the renderer owns
					 * GFX.FixedColour and this thread must not write it. */
				}

				break;

			case MEM_PPU_SETINI: /* SETINI */
				if (Byte != Memory.FillRAM[MEM_PPU_SETINI])
				{
					if ((Memory.FillRAM[MEM_PPU_SETINI] ^ Byte) & 8)
					{
						FLUSH_REDRAW();

						IPPU.PseudoHires = Byte & 8;
					}

					if ((Memory.FillRAM[MEM_PPU_SETINI] ^ Byte) & 4)
						S9xSetScreenHeight((Byte & 4) ? SNES_HEIGHT_EXTENDED : SNES_HEIGHT);

					/* the second background of mode 7 */
					if ((Memory.FillRAM[MEM_PPU_SETINI] ^ Byte) & 0x40)
						FLUSH_REDRAW();

					if ((Memory.FillRAM[MEM_PPU_SETINI] ^ Byte) & 3)
					{
						FLUSH_REDRAW();

						if ((Memory.FillRAM[MEM_PPU_SETINI] ^ Byte) & 2)
							IPPU.OBJChanged = TRUE;
						IPPU.Interlace = Byte & 1;
						IPPU.InterlaceOBJ = Byte & 2;
					}
				}

				break;

			case 0x2134: /* MPYL */
			case 0x2135: /* MPYM */
			case 0x2136: /* MPYH */
			case 0x2137: /* SLHV */
			case 0x2138: /* OAMDATAREAD */
			case 0x2139: /* VMDATALREAD */
			case 0x213a: /* VMDATAHREAD */
			case 0x213b: /* CGDATAREAD */
			case 0x213c: /* OPHCT */
			case 0x213d: /* OPVCT */
			case MEM_PPU_STAT77: /* STAT77 */
			case MEM_PPU_STAT78: /* STAT78 */
				return;

			case MEM_PPU_WMDATA: /* WMDATA */
				if (!CPU.InWRAMDMAorHDMA)
					REGISTER_2180(Byte);
				break;

			case 0x2181: /* WMADDL */
				if (!CPU.InWRAMDMAorHDMA)
				{
					PPU.WRAM &= 0x1ff00;
					PPU.WRAM |= Byte;
				}

				break;

			case 0x2182: /* WMADDM */
				if (!CPU.InWRAMDMAorHDMA)
				{
					PPU.WRAM &= 0x100ff;
					PPU.WRAM |= Byte << 8;
				}

				break;

			case MEM_PPU_WMADDH: /* WMADDH */
				if (!CPU.InWRAMDMAorHDMA)
				{
					PPU.WRAM &= 0x0ffff;
					PPU.WRAM |= Byte << 16;
					PPU.WRAM &= 0x1ffff;
				}

				break;
		}
	}
	else
	{
		if (Settings.SuperFX && Address >= 0x3000 && Address <= 0x32ff)
		{
			S9xSetSuperFX(Byte, Address);
			return;
		}
		else
		if (Settings.SA1     && Address >= 0x2200)
		{
			if (Address <= 0x23ff)
				S9xSetSA1(Byte, Address);
			else
				Memory.FillRAM[Address] = Byte;
			return;
		}
		else
		if (Settings.BS      && Address >= 0x2188 && Address <= 0x219f)
			S9xSetBSXPPU(Byte, Address);
		else
		if (Settings.SRTC    && Address == 0x2801)
			S9xSetSRTC(Byte, Address);
	}

	Memory.FillRAM[Address] = Byte;
}

uint8_t S9xGetPPU (uint16_t Address)
{
	/* MAP_PPU: $2000-$3FFF */

	/* MSU1 registers occupy $2000-$2007 (banks $00-$3F/$80-$BF) on carts that
	   provide it, taking precedence over the otherwise-open-bus $2000-$20FF
	   region. Gated on Settings.MSU1 so it is inert for every other cart. */
	if (Settings.MSU1 && Address >= 0x2000 && Address <= 0x2007)
		return (S9xMSU1ReadPort((uint8_t) (Address & 7)));

	if (Address < 0x2100)
		return (OpenBus);

	if (CPU.InDMAorHDMA)
	{
		if (CPU.CurrentDMAorHDMAChannel >= 0 && !DMA[CPU.CurrentDMAorHDMAChannel].ReverseTransfer)
		{
			/* S9xGetPPU() is called to read from DMA[].AAddress */
			return (OpenBus);
		}
		else
		{
			/* S9xGetPPU() is called to write to $21xx
			   Take care of DMA wrapping */
			if (Address > 0x21ff)
				Address = 0x2100 + (Address & 0xff);
		}
	}

	if ((Address & 0xffc0) == 0x2140) /* APUIO0, APUIO1, APUIO2, APUIO3 */
	{
		/* will run the APU until given APU time before reading value */
		return (S9xAPUReadPort(Address & 3));
	}
	else if (Address <= 0x2183)
	{
		uint8_t	byte;

		switch (Address)
		{
			case 0x2104: /* OAMDATA*/
			case 0x2105: /* BGMODE*/
			case 0x2106: /* MOSAIC*/
			case 0x2108: /* BG2SC*/
			case 0x2109: /* BG3SC*/
			case 0x210a: /* BG4SC*/
			case 0x2114: /* BG4VOFS*/
			case 0x2115: /* VMAIN*/
			case 0x2116: /* VMADDL*/
			case 0x2118: /* VMDATAL*/
			case 0x2119: /* VMDATAH*/
			case 0x211a: /* M7SEL*/
			case 0x2124: /* W34SEL*/
			case 0x2125: /* WOBJSEL*/
			case 0x2126: /* WH0*/
			case 0x2128: /* WH2*/
			case 0x2129: /* WH3*/
			case 0x212a: /* WBGLOG*/
				return (PPU.OpenBus1);

			case 0x2134: /* MPYL*/
			case 0x2135: /* MPYM*/
			case 0x2136: /* MPYH*/
				if (PPU.Need16x8Mulitply)
				{
					int32_t r = (int32_t) PPU.MatrixA * (int32_t) (PPU.MatrixB >> 8);
					Memory.FillRAM[0x2134] = (uint8_t) r;
					Memory.FillRAM[0x2135] = (uint8_t) (r >> 8);
					Memory.FillRAM[0x2136] = (uint8_t) (r >> 16);
					PPU.Need16x8Mulitply = FALSE;
				}
				return (PPU.OpenBus1 = Memory.FillRAM[Address]);

			case 0x2137: /* SLHV*/
				if ((Memory.FillRAM[0x4213] & 0x80))
					S9xLatchCounters();
				if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
					PPU.GunVLatch = 1000;
				return (OpenBus);

			case 0x2138: /* OAMDATAREAD*/
				if (PPU.OAMPriorityRotation)
					FLUSH_REDRAW();
				if (PPU.OAMAddr & 0x100)
				{
					if (!(PPU.OAMFlip & 1))
						byte = PPU.OAMData[(PPU.OAMAddr & 0x10f) << 1];
					else
					{
						byte = PPU.OAMData[((PPU.OAMAddr & 0x10f) << 1) + 1];
						PPU.OAMAddr = (PPU.OAMAddr + 1) & 0x1ff;
						if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
						{
							PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
							IPPU.OBJChanged = TRUE;
						}
					}
				}
				else
				{
					if (!(PPU.OAMFlip & 1))
						byte = PPU.OAMData[PPU.OAMAddr << 1];
					else
					{
						byte = PPU.OAMData[(PPU.OAMAddr << 1) + 1];
						++PPU.OAMAddr;
						if (PPU.OAMPriorityRotation && PPU.FirstSprite != (PPU.OAMAddr >> 1))
						{
							PPU.FirstSprite = (PPU.OAMAddr & 0xfe) >> 1;
							IPPU.OBJChanged = TRUE;
						}
					}
				}

				PPU.OAMFlip ^= 1;
				return (PPU.OpenBus1 = byte);

			case 0x2139: /* VMDATALREAD*/
#ifdef CORRECT_VRAM_READS
				byte = IPPU.VRAMReadBuffer & 0xff;
				if (!PPU.VMA.High)
				{
					if (PPU.VMA.FullGraphicCount)
					{
						uint32_t addr = PPU.VMA.Address;
						uint32_t rem = addr & PPU.VMA.Mask1;
						uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
						IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
					}
					else
						IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));

					PPU.VMA.Address += PPU.VMA.Increment;
				}
#else
				if (IPPU.FirstVRAMRead)
					byte = Memory.VRAM[(PPU.VMA.Address << 1) & 0xffff];
				else
					if (PPU.VMA.FullGraphicCount)
					{
						uint32_t addr = PPU.VMA.Address - 1;
						uint32_t rem = addr & PPU.VMA.Mask1;
						uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
						byte = Memory.VRAM[((address << 1) - 2) & 0xffff];
					}
					else
						byte = Memory.VRAM[((PPU.VMA.Address << 1) - 2) & 0xffff];

				if (!PPU.VMA.High)
				{
					PPU.VMA.Address += PPU.VMA.Increment;
					IPPU.FirstVRAMRead = FALSE;
				}
#endif
				return (PPU.OpenBus1 = byte);

			case 0x213a: /* VMDATAHREAD*/
#ifdef CORRECT_VRAM_READS
				byte = (IPPU.VRAMReadBuffer >> 8) & 0xff;
				if (PPU.VMA.High)
				{
					if (PPU.VMA.FullGraphicCount)
					{
						uint32_t addr = PPU.VMA.Address;
						uint32_t rem = addr & PPU.VMA.Mask1;
						uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
						IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((address << 1) & 0xffff));
					}
					else
						IPPU.VRAMReadBuffer = READ_WORD(Memory.VRAM + ((PPU.VMA.Address << 1) & 0xffff));

					PPU.VMA.Address += PPU.VMA.Increment;
				}
#else
				if (IPPU.FirstVRAMRead)
					byte = Memory.VRAM[((PPU.VMA.Address << 1) + 1) & 0xffff];
				else
					if (PPU.VMA.FullGraphicCount)
					{
						uint32_t addr = PPU.VMA.Address - 1;
						uint32_t rem = addr & PPU.VMA.Mask1;
						uint32_t address = (addr & ~PPU.VMA.Mask1) + (rem >> PPU.VMA.Shift) + ((rem & (PPU.VMA.FullGraphicCount - 1)) << 3);
						byte = Memory.VRAM[((address << 1) - 1) & 0xffff];
					}
					else
						byte = Memory.VRAM[((PPU.VMA.Address << 1) - 1) & 0xffff];

				if (PPU.VMA.High)
				{
					PPU.VMA.Address += PPU.VMA.Increment;
					IPPU.FirstVRAMRead = FALSE;
				}
#endif
				return (PPU.OpenBus1 = byte);

			case 0x213b: /* CGDATAREAD*/
				if (PPU.CGFLIPRead)
					byte = (PPU.OpenBus2 & 0x80) | ((PPU.CGDATA[PPU.CGADD++] >> 8) & 0x7f);
				else
					byte = PPU.CGDATA[PPU.CGADD] & 0xff;
				PPU.CGFLIPRead ^= 1;
				return (PPU.OpenBus2 = byte);

			case 0x213c: /* OPHCT*/
				if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
				{
					if ((Memory.FillRAM[0x4213] & 0x80))
					{
						S9X_TRY_GUN_LATCH();
					}
					PPU.GunVLatch = 1000;
				}
				if (PPU.HBeamFlip)
					byte = (PPU.OpenBus2 & 0xfe) | ((PPU.HBeamPosLatched >> 8) & 0x01);
				else
					byte = (uint8_t) PPU.HBeamPosLatched;
				PPU.HBeamFlip ^= 1;
				return (PPU.OpenBus2 = byte);

			case 0x213d: /* OPVCT*/
				if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
				{
					if ((Memory.FillRAM[0x4213] & 0x80))
					{
						S9X_TRY_GUN_LATCH();
					}
					PPU.GunVLatch = 1000;
				}
				if (PPU.VBeamFlip)
					byte = (PPU.OpenBus2 & 0xfe) | ((PPU.VBeamPosLatched >> 8) & 0x01);
				else
					byte = (uint8_t) PPU.VBeamPosLatched;
				PPU.VBeamFlip ^= 1;
				return (PPU.OpenBus2 = byte);

			case 0x213e: /* STAT77*/
				FLUSH_REDRAW();
				S9xRenderDrain();
				byte = (PPU.OpenBus1 & 0x10) | PPU.RangeTimeOver | MAX_5C77_VERSION;
				return (PPU.OpenBus1 = byte);

			case 0x213f: /* STAT78*/
				if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
				{
					if ((Memory.FillRAM[0x4213] & 0x80))
					{
						S9X_TRY_GUN_LATCH();
					}
					PPU.GunVLatch = 1000;
				}
				PPU.VBeamFlip = PPU.HBeamFlip = 0;
				byte = (PPU.OpenBus2 & 0x20) | (Memory.FillRAM[0x213f] & 0xc0) | (Settings.PAL ? 0x10 : 0) | MAX_5C78_VERSION;
				Memory.FillRAM[0x213f] &= ~0x40;
				return (PPU.OpenBus2 = byte);

			case 0x2180: /* WMDATA*/
				if (!CPU.InWRAMDMAorHDMA)
				{
					byte = Memory.RAM[PPU.WRAM++];
					PPU.WRAM &= 0x1ffff;
				}
				else
					byte = OpenBus;
				return (byte);

			default:
				return (OpenBus);
		}
	}
	else
	{
		if (Settings.SuperFX && Address >= 0x3000 && Address <= 0x32ff)
		{
			uint8_t byte = Memory.FillRAM[Address];
			if (Address == 0x3031)
			{
				S9X_CLEAR_IRQ(GSU_IRQ_SOURCE);
				Memory.FillRAM[0x3031] = byte & 0x7f;
			}
			return byte;
		}
		else
			if (Settings.SA1     && Address >= 0x2200)
				return (S9xGetSA1(Address));
			else
				if (Settings.BS      && Address >= 0x2188 && Address <= 0x219f)
					return (S9xGetBSXPPU(Address));
				else	
					if (Settings.SRTC    && Address == 0x2800)
						return (S9xGetSRTC(Address));
					else
						return (OpenBus);
	}
}

/* What a DMA from an S-DD1 or an SPC7110 is decompressed to. */
static uint8_t	dma_decode_buffer[0x10000];

/* addCyclesInDMA: advance the CPU clock by one slow cycle inside
 * the per-byte DMA / HDMA transfer loops in S9xDoDMA, run any
 * H-events that have come due, and report whether HDMA fired on
 * this same channel mid-transfer (which kills the DMA).
 *
 * Plain expression macro at every call site. The earlier
 * statement-expression form used a GCC extension that older MSVC
 * rejects; this portable form inlines the hot path (one add, one
 * compare, the bit test, the unconditional clear) at every site
 * and only calls the event handler when the cycle counter has
 * actually crossed an H-event boundary, which is rare during a
 * single DMA byte.
 *
 * CALLER CONSTRAINT: dma_channel is referenced twice. All current
 * call sites pass a simple variable (Channel), so this is safe.
 *
 * Returns TRUE if the DMA should continue, FALSE if HDMA fired in
 * the middle on the same channel and killed it. */
#define addCyclesInDMA(dma_channel) \
	( (CPU.Cycles += SLOW_ONE_CYCLE), \
	  ((CPU.Cycles >= CPU.NextEvent) \
		? (S9xDoHEventProcessing(), 0) : 0), \
	  ((CPU.HDMARanInDMA & (1u << (dma_channel))) \
		? (CPU.HDMARanInDMA = 0, (uint8_t) FALSE) \
		: (CPU.HDMARanInDMA = 0, (uint8_t) TRUE)) )

static uint8_t dma_channels_to_be_used[8] = {0};
static uint8_t special_chips_active = FALSE;


/* S9xDoDMA's transfer-mode handlers for modes 1/3/4/5/7 use
   switch-into-loop (Duff's device) to resume mid-stride from a saved
   sub-index `b` when a DMA is interrupted. The resulting fallthroughs
   between case labels are intentional. */
#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#endif

/* How many of the bytes of a DMA end before the next event */
static INLINE int32_t S9xBeforeEvent (int32_t bytes)
{
	const int32_t	fit = (CPU.NextEvent - 1 - CPU.Cycles) / SLOW_ONE_CYCLE;

	return ((bytes > fit) ? fit : bytes);
}

/* Most of the sprites and colours that a game writes for each frame are what is
 * there already.  These go past those at the start of a DMA, as many words as end
 * before the next event, and say how many bytes that was. */
static int32_t S9xSameObjects (const uint8_t *from, int32_t bytes)
{
	const uint8_t	*to = PPU.OAMData + (PPU.OAMAddr << 1);
	int32_t	n = 0;

	/* with rotation the address is the sprite in front */
	if ((PPU.OAMFlip & 1) || PPU.OAMPriorityRotation || PPU.OAMAddr >= 0x100)
		return (0);

	bytes = S9xBeforeEvent(bytes);
	if (bytes > (0x100 - PPU.OAMAddr) << 1)
		bytes = (0x100 - PPU.OAMAddr) << 1;
	while (n + 1 < bytes && from[n] == to[n] && from[n + 1] == to[n + 1])
		n += 2;

	if (n)
	{
		PPU.OAMWriteRegister = from[n - 2] | (from[n - 1] << 8);
		PPU.OAMAddr += n >> 1;
	}
	return (n);
}

static int32_t S9xSameColours (const uint8_t *from, int32_t bytes)
{
	uint8_t	at = PPU.CGADD;
	int32_t	n = 0;

	if (PPU.CGFLIP)
		return (0);

	bytes = S9xBeforeEvent(bytes);
	while (n + 1 < bytes && PPU.CGDATA[at] == (from[n] | ((from[n + 1] & 0x7f) << 8)))
	{
		at++;
		n += 2;
	}
	PPU.CGADD = at;
	return (n);
}

static void S9xDoDMA (void)
{
	uint8_t Channel;
	for( Channel = 0; Channel < 8; Channel++)
	{
		struct SDMA	*d = &DMA[Channel];
		int32_t inc, count;
		uint8_t	in_sa1_dma;
		uint8_t	*in_sdd1_dma, *spc7110_dma, Work;

		if(dma_channels_to_be_used[Channel] != 1)
			continue;

		CPU.InDMA = TRUE;
		CPU.InDMAorHDMA = TRUE;
		CPU.CurrentDMAorHDMAChannel = Channel;

		/* Check invalid DMA first */
		if ((d->ABank == 0x7E || d->ABank == 0x7F) && d->BAddress == 0x80 && !d->ReverseTransfer)
		{
			int32_t c = d->TransferBytes;
			/* Attempting a DMA from WRAM to $2180 will not work, WRAM will not be written.*/
			/* Attempting a DMA from $2180 to WRAM will similarly not work,*/
			/* the value written is (initially) the OpenBus value.*/
			/* In either case, the address in $2181-3 is not incremented.*/

			/* Does an invalid DMA actually take time?*/
			/* I'd say yes, since 'invalid' is probably just the WRAM chip*/
			/* not being able to read and write itself at the same time*/
			/* And no, PPU.WRAM should not be updated.*/

			/* Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0. */
			if (c == 0)
				c = 0x10000;

			/* 8 cycles per channel */
			CPU.Cycles += SLOW_ONE_CYCLE;

			/* 8 cycles per byte */
			do
			{
				d->TransferBytes--;
				d->AAddress++;
				c--;
				if (!addCyclesInDMA(Channel))
				{
					CPU.InDMA = FALSE;
					CPU.InDMAorHDMA = FALSE;
					CPU.CurrentDMAorHDMAChannel = -1;
					goto next_channel;
				}
			}while(c);


			CPU.InDMA = FALSE;
			CPU.InDMAorHDMA = FALSE;
			CPU.CurrentDMAorHDMAChannel = -1;
			continue;
		}

		/* Prepare for accessing $2118-2119 */
		if (d->BAddress == 0x18 || d->BAddress == 0x19)
		{
			if (IPPU.RenderThisFrame)
			{
				FLUSH_REDRAW();
			}
		}

		inc = d->AAddressFixed ? 0 : (!d->AAddressDecrement ? 1 : -1);
		count = d->TransferBytes;
		/* Writing $0000 to $43x5 actually results in a transfer of $10000 bytes, not 0. */
		if (count == 0)
			count = 0x10000;

		if (S9xFxHiresOn && (d->ABank & 0xfe) == 0x70 && d->BAddress == 0x18
				&& d->TransferMode == 1 && inc == 1 && !d->ReverseTransfer
				&& PPU.VMA.High && PPU.VMA.Increment == 1 && !PPU.VMA.FullGraphicCount)
		{
			/* it lets go of tiles that lines before this are drawn with */
			S9xRenderDrain();
			S9xFxHiresDMA(d->ABank, d->AAddress, PPU.VMA.Address, count);
		}

		/* Prepare for custom chip DMA */
		in_sdd1_dma = NULL;
		spc7110_dma = NULL;
		in_sa1_dma = FALSE;

		/* S-DD1 */
		if(special_chips_active)
		{
			if (Settings.SDD1)
			{
				/* The chip streams decompressed data only for reads of the
				 * c0-ff banks, and only on a DMA channel whose bit is set in
				 * both $4800 (enable) and $4801 (run); when the transfer
				 * completes, the hardware clears just that channel's run bit
				 * and leaves any other armed channels alone (ares and the
				 * MiSTer core agree on all three points). The old code
				 * ignored $4800, triggered on any nonzero $4801, and wiped
				 * the whole run register after every DMA while the chip was
				 * present, so a stale $4801 could decompress an unrelated
				 * fixed-address ROM transfer. Both retail games arm channel 0
				 * with $4800=$4801=$01 and read from banks >= $c0 on every
				 * decompression (verified by logging). */
				if (d->AAddressFixed && d->ABank >= 0xc0 &&
						(Memory.FillRAM[0x4800] & Memory.FillRAM[0x4801] & (1 << Channel)))
				{
					uint8_t *in_ptr;
					/* And somewhere we should make sure we're not running across a mapping boundary too.*/
					/* Hacky support for pre-decompressed S-DD1 data*/
					inc = !d->AAddressDecrement ? 1 : -1;

					in_ptr = S9xGetBasePointer(((d->ABank << 16) | d->AAddress));
					if (in_ptr)
					{
						in_ptr += d->AAddress;
						SDD1_decompress(dma_decode_buffer, in_ptr, d->TransferBytes);
					}

					in_sdd1_dma = dma_decode_buffer;
					Memory.FillRAM[0x4801] &= ~(1 << Channel);
				}
			}

			/* SPC7110 */

			if (Settings.SPC7110)
			{
				if (d->AAddress == 0x4800 || d->ABank == 0x50)
				{
					int i;
					int32_t icount;

					spc7110_dma = dma_decode_buffer;

					for ( i = 0; i < d->TransferBytes; i++)
						spc7110_dma[i] = spc7110_decomp_read();

					icount = r4809 | (r480a << 8);
					icount -= d->TransferBytes;
					r4809 =  icount & 0x00ff;
					r480a = (icount & 0xff00) >> 8;

					inc = 1;
					d->AAddress -= count;
				}
			}

			/* SA-1 */

			if (Settings.SA1)
			{
				if (SA1.in_char_dma && d->BAddress == 0x18 && (d->ABank & 0xf0) == 0x40)
				{
					int32_t num_chars, depth, bytes_per_char, bytes_per_line, char_line_bytes, i, l, b;
					uint32_t addr, inc_sa1, char_count, j;
					uint8_t *buffer, *p, *base, depth_comb;

					/* Perform packed bitmap to PPU character format conversion on the data
					   before transmitting it to V-RAM via-DMA. */
					num_chars = 1 << ((Memory.FillRAM[0x2231] >> 2) & 7);
					depth = (Memory.FillRAM[0x2231] & 3) == 0 ? 8 : (Memory.FillRAM[0x2231] & 3) == 1 ? 4 : 2;
					bytes_per_char = 8 * depth;
					bytes_per_line = depth * num_chars;
					char_line_bytes = bytes_per_char * num_chars;
					addr = (d->AAddress / char_line_bytes) * char_line_bytes;

					base = S9xGetBasePointer((d->ABank << 16) + addr);

					if (!base)
					{
						/* SA-1: DMA from non-block address $%02X:%04X", d->ABank, addr */
						base = Memory.ROM;
					}

					base += addr;

					buffer = &Memory.ROM[MAX_ROM_SIZE - 0x10000];
					p = buffer;
					inc_sa1 = char_line_bytes - (d->AAddress % char_line_bytes);
					char_count = inc_sa1 / bytes_per_char;

					in_sa1_dma = TRUE;
					depth_comb = depth * depth;

					for ( i = 0; i < count; i += inc_sa1, base += char_line_bytes, inc_sa1 = char_line_bytes, char_count = num_chars)
					{
						uint8_t	*line = base + (num_chars - char_count) * depth;
						for ( j = 0; j < char_count && p - buffer < count; j++, line += depth)
						{
							uint8_t	*q = line;
							for ( l = 0; l < 8; l++, q += bytes_per_line)
							{
								for ( b = 0; b < depth; b++)
								{
									uint8_t	r = *(q + b);
									*(p) =		(*(p + dma_sa1_channels_chars[depth][0]) << 1) | (r & 1);
									*(p + 1) =	(*(p + dma_sa1_channels_chars[depth][1]) << 1) | ((r >> 1) & 1);
									*(p) =		(*(p + dma_sa1_channels_chars[depth][2]) << 1) | ((r >> 2) & 1);
									*(p + 1) =	(*(p + dma_sa1_channels_chars[depth][3]) << 1) | ((r >> 3) & 1);
									*(p) =		(*(p + dma_sa1_channels_chars[depth][4]) << 1) | ((r >> 4) & 1);
									*(p + 1) =	(*(p + dma_sa1_channels_chars[depth][5]) << 1) | ((r >> 5) & 1);
									*(p) =		(*(p + dma_sa1_channels_chars[depth][6]) << 1) | ((r >> 6) & 1);
									*(p + 1) =	(*(p + dma_sa1_channels_chars[depth][7]) << 1) | ((r >> 7) & 1);
								}

								p += 2;
							}

							if(depth != 2)
								p += (depth_comb) - 16;
						}
					}
				}
			}
		}

		/* Do Transfer */


		/* 8 cycles per channel */
		CPU.Cycles += SLOW_ONE_CYCLE;

		if (!d->ReverseTransfer)
		{
			int32_t b, rem;
			uint16_t p;
			uint8_t *base;
			uint8_t inWRAM_DMA;

			/* CPU -> PPU */
			b = 0;
			p = d->AAddress;
			base = S9xGetBasePointer((d->ABank << 16) + d->AAddress);

			rem = count;
			/* Transfer per block if d->AAdressFixed is FALSE */
			count = d->AAddressFixed ? rem : (d->AAddressDecrement ? ((p & MEMMAP_MASK) + 1) : (MEMMAP_BLOCK_SIZE - (p & MEMMAP_MASK)));

			/* Settings for custom chip DMA */
			if(special_chips_active)
			{
				if (in_sa1_dma)
				{
					base = &Memory.ROM[MAX_ROM_SIZE - 0x10000];
					p = 0;
					count = rem;
				}
				else
					if (in_sdd1_dma)
					{
						base = in_sdd1_dma;
						p = 0;
						count = rem;
					}
					else if (spc7110_dma)
					{
						base = spc7110_dma;
						p = 0;
						count = rem;
					}
			}

			inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) && 
			(d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));


			/* 8 cycles per byte */
#define PASS_BYTES(n) \
			d->TransferBytes -= (n); \
			d->AAddress      += (n); \
			p                += (n); \
			CPU.Cycles       += (n) * SLOW_ONE_CYCLE; \
			CPU.HDMARanInDMA  = 0; \
			count            -= (n)

#define	UPDATE_COUNTERS \
			d->TransferBytes--; \
			d->AAddress += inc; \
			p += inc; \
			if (!addCyclesInDMA(Channel)) \
			{ \
				CPU.InDMA = FALSE; \
				CPU.InDMAorHDMA = FALSE; \
				CPU.InWRAMDMAorHDMA = FALSE; \
				CPU.CurrentDMAorHDMAChannel = -1; \
				goto next_channel; \
			}

			do
			{
				if (count > rem)
					count = rem;
				rem -= count;

				CPU.InWRAMDMAorHDMA = inWRAM_DMA;

				if (!base)
				{
					/* DMA SLOW PATH */
					if (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6)
					{
						do
						{
							Work = S9xGetByte((d->ABank << 16) + p);
							S9xSetPPU(Work, 0x2100 + d->BAddress);
							UPDATE_COUNTERS;
						}while(--count > 0);
					}
					else
						if (d->TransferMode == 1 || d->TransferMode == 5)
						{
							/* This is a variation on Duff's Device. It is legal C/C++. */
							switch (b)
							{
								default:
									while (count > 1)
									{
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, 0x2100 + d->BAddress);
										UPDATE_COUNTERS;
										count--;

										case 1:
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, 0x2101 + d->BAddress);
										UPDATE_COUNTERS;
										count--;
									}
							}

							b = (count == 1);

							if (b)
							{
								Work = S9xGetByte((d->ABank << 16) + p);
								S9xSetPPU(Work, 0x2100 + d->BAddress);
								UPDATE_COUNTERS;
							}
						}
						else if (d->TransferMode == 3 || d->TransferMode == 7 || d->TransferMode == 4)
						{
							uint32_t startaddr = 0x2100;
							uint32_t endaddr = 0x2101;
							if(d->TransferMode == 4)
							{
								startaddr++;
								endaddr += 2;
							}	

							switch (b)
							{
								default:
									do
									{
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, 0x2100 + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 1;
											break;
										}

										case 1:
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, (startaddr) + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 2;
											break;
										}

										case 2:
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, (startaddr+1) + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 3;
											break;
										}

										case 3:
										Work = S9xGetByte((d->ABank << 16) + p);
										S9xSetPPU(Work, endaddr + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 0;
											break;
										}
									}while(1);
							}
						}
				}
				else
				{
					/* DMA FAST PATH */
					if (d->TransferMode == 0 || d->TransferMode == 2 || d->TransferMode == 6)
					{
						switch (d->BAddress)
						{
							case 0x04: /* OAMDATA */
								do
								{
									if (inc == 1)
									{
										const int32_t	same = S9xSameObjects(base + p, count);

										if (same)
										{
											PASS_BYTES(same);
											if (count <= 0)
												break;
										}
									}

									Work = *(base + p);
									REGISTER_2104(Work);
									UPDATE_COUNTERS;
								}while(--count > 0);

								break;

							case 0x18: /* VMDATAL */
#ifndef CORRECT_VRAM_READS
								IPPU.FirstVRAMRead = TRUE;
#endif
								do
								{
									Work = *(base + p);
									if(CHECK_INBLANK)
										REGISTER_2118(Work);
									UPDATE_COUNTERS;
								} while (--count > 0);

								break;

							case 0x19: /* VMDATAH */
#ifndef CORRECT_VRAM_READS
								IPPU.FirstVRAMRead = TRUE;
#endif
								do
								{
									Work = *(base + p);
									if(CHECK_INBLANK)
										REGISTER_2119(Work);
									UPDATE_COUNTERS;
								} while (--count > 0);

								break;

							case 0x22: /* CGDATA*/
								do
								{
									if (inc == 1)
									{
										const int32_t	same = S9xSameColours(base + p, count);

										if (same)
										{
											PASS_BYTES(same);
											if (count <= 0)
												break;
										}
									}

									Work = *(base + p);
									REGISTER_2122(Work);
									UPDATE_COUNTERS;
								} while (--count > 0);

								break;

							case 0x80: /* WMDATA*/
								if (!CPU.InWRAMDMAorHDMA)
								{
									do
									{
										Work = *(base + p);
										REGISTER_2180(Work);
										UPDATE_COUNTERS;
									} while (--count > 0);
								}
								else
								{
									do
									{
										UPDATE_COUNTERS;
									} while (--count > 0);
								}

								break;

							default:
								do
								{
									Work = *(base + p);
									S9xSetPPU(Work, 0x2100 + d->BAddress);
									UPDATE_COUNTERS;
								} while (--count > 0);

								break;
						}
					}
					else
						if (d->TransferMode == 1 || d->TransferMode == 5)
						{
							if (d->BAddress == 0x18)
							{
								/* VMDATAL*/
#ifndef CORRECT_VRAM_READS
								IPPU.FirstVRAMRead = TRUE;
#endif
								switch (b)
								{
									default:
										while (count > 1)
										{
											if (inc == 1 && PPU.VMA.High && PPU.VMA.Increment == 1 && !PPU.VMA.FullGraphicCount)
											{
												const int32_t	bytes = S9xBeforeEvent(count) & ~1;

												if (bytes > 0)
												{
													if (CHECK_INBLANK)
														S9xWriteVRAM(base + p, bytes);
													PASS_BYTES(bytes);
													continue;
												}
											}

											Work = *(base + p);
											if (CHECK_INBLANK)
												REGISTER_2118(Work);
											UPDATE_COUNTERS;
											count--;

											case 1:
											Work = *(base + p);
											if(CHECK_INBLANK)
												REGISTER_2119(Work);
											UPDATE_COUNTERS;
											count--;
										}
								}

								b = (count == 1);

								if (b)
								{
									Work = *(base + p);
									if (CHECK_INBLANK)
										REGISTER_2118(Work);
									UPDATE_COUNTERS;
								}
							}
							else
							{
								/* DMA mode 1 general case*/
								switch (b)
								{
									default:
										while (count > 1)
										{
											Work = *(base + p);
											S9xSetPPU(Work, 0x2100 + d->BAddress);
											UPDATE_COUNTERS;
											count--;

											case 1:
											Work = *(base + p);
											S9xSetPPU(Work, 0x2101 + d->BAddress);
											UPDATE_COUNTERS;
											count--;
										}
								}

								b = (count == 1);

								if (b)
								{
									Work = *(base + p);
									S9xSetPPU(Work, 0x2100 + d->BAddress);
									UPDATE_COUNTERS;
								}
							}
						}
						else if (d->TransferMode == 3 || d->TransferMode == 7 || d->TransferMode == 4)
						{
							uint32_t startaddr = 0x2100;
							uint32_t endaddr = 0x2101;
							if(d->TransferMode == 4)
							{
								startaddr++;
								endaddr += 2;
							}	

							switch (b)
							{
								default:
									do
									{
										Work = *(base + p);
										S9xSetPPU(Work, 0x2100 + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 1;
											break;
										}

										case 1:
										Work = *(base + p);
										S9xSetPPU(Work, (startaddr) + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 2;
											break;
										}

										case 2:
										Work = *(base + p);
										S9xSetPPU(Work, (startaddr+1) + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 3;
											break;
										}

										case 3:
										Work = *(base + p);
										S9xSetPPU(Work, endaddr + d->BAddress);
										UPDATE_COUNTERS;
										if (--count <= 0)
										{
											b = 0;
											break;
										}
									}while(1);
							}
						}
				}

				if (rem <= 0)
					break;

				base = S9xGetBasePointer((d->ABank << 16) + d->AAddress);
				count = MEMMAP_BLOCK_SIZE;
				inWRAM_DMA = ((!in_sa1_dma && !in_sdd1_dma && !spc7110_dma) &&
						(d->ABank == 0x7e || d->ABank == 0x7f || (!(d->ABank & 0x40) && d->AAddress < 0x2000)));
			}while(1);

#undef PASS_BYTES
#undef UPDATE_COUNTERS
		}
		else
		{
			int reverse_dma_slow_path = (d->BAddress > 0x80 - 4 && d->BAddress <= 0x83 && !(d->ABank & 0x40));

			/* PPU -> CPU*/

			/* 8 cycles per byte*/
#define	UPDATE_COUNTERS \
			d->TransferBytes--; \
			d->AAddress += inc; \
			if (!addCyclesInDMA(Channel)) \
			{ \
				CPU.InDMA = FALSE; \
				CPU.InDMAorHDMA = FALSE; \
				CPU.InWRAMDMAorHDMA = FALSE; \
				CPU.CurrentDMAorHDMAChannel = -1; \
				goto next_channel; \
			}

			if(!reverse_dma_slow_path)
				CPU.InWRAMDMAorHDMA = (d->ABank == 0x7e || d->ABank == 0x7f);

			do
			{
				if(reverse_dma_slow_path)
					CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
				Work = S9xGetPPU(0x2100 + d->BAddress);
				S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
				UPDATE_COUNTERS;
				switch (d->TransferMode)
				{
					case 0:
					case 2:
					case 6:
						count--;

						break;

					case 1:
					case 5:
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2101 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						count--;

						break;

					case 3:
					case 7:
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2100 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2101 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2101 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						count--;

						break;

					case 4:
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2101 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2102 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						if (!--count)
							break;

						if(reverse_dma_slow_path)
							CPU.InWRAMDMAorHDMA = (d->AAddress < 0x2000);
						Work = S9xGetPPU(0x2103 + d->BAddress);
						S9xSetByte(Work, (d->ABank << 16) + d->AAddress);
						UPDATE_COUNTERS;
						count--;

						break;
				}
			} while (count);
		}

		if ((CPU.Flags & NMI_FLAG) && (Timings.NMITriggerPos != 0xffff))
		{
			Timings.NMITriggerPos = CPU.Cycles + Timings.NMIDMADelay;
			if (Timings.NMITriggerPos >= Timings.H_Max)
				Timings.NMITriggerPos -= Timings.H_Max;
		}

		CPU.InDMA = FALSE;
		CPU.InDMAorHDMA = FALSE;
		CPU.InWRAMDMAorHDMA = FALSE;
		CPU.CurrentDMAorHDMAChannel = -1;

		/* HDMA on the channel of a DMA ends it where it is. */
next_channel:
		;
	}
}

#if defined(__GNUC__) || defined(__clang__)
#pragma GCC diagnostic pop
#endif

void S9xSetCPU (uint8_t Byte, uint16_t Address)
{
	if (Address < MEM_CPU_NMITIMEN)
	{
		switch (Address)
		{
			case MEM_CPU_JOYSER0: /* JOYSER0 */
				S9xSetJoypadLatch(Byte & 1);
				break;
			case MEM_CPU_JOYSER1: /* JOYSER1 */
				return;
			default:
				break;
		}
	}
	else
	if ((Address & 0xff80) == 0x4300)
	{
		int d;

		if (CPU.InDMAorHDMA)
			return;

		d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
		{
			case 0x0: /* 0x43x0: DMAPx*/
				DMA[d].ReverseTransfer        = (Byte & 0x80) ? TRUE : FALSE;
				DMA[d].HDMAIndirectAddressing = (Byte & 0x40) ? TRUE : FALSE;
				DMA[d].UnusedBit43x0          = (Byte & 0x20) ? TRUE : FALSE;
				DMA[d].AAddressDecrement      = (Byte & 0x10) ? TRUE : FALSE;
				DMA[d].AAddressFixed          = (Byte & 0x08) ? TRUE : FALSE;
				DMA[d].TransferMode           = (Byte & 7);
				return;

			case 0x1: /* 0x43x1: BBADx*/
				DMA[d].BAddress = Byte;
				return;

			case 0x2: /* 0x43x2: A1TxL*/
				DMA[d].AAddress &= 0xff00;
				DMA[d].AAddress |= Byte;
				return;

			case 0x3: /* 0x43x3: A1TxH*/
				DMA[d].AAddress &= 0xff;
				DMA[d].AAddress |= Byte << 8;
				return;

			case 0x4: /* 0x43x4: A1Bx*/
				DMA[d].ABank = Byte;
				HDMAMemPointers[d] = NULL;
				return;

			case 0x5: /* 0x43x5: DASxL*/
				DMA[d].DMACount_Or_HDMAIndirectAddress &= 0xff00;
				DMA[d].DMACount_Or_HDMAIndirectAddress |= Byte;
				HDMAMemPointers[d] = NULL;
				return;

			case 0x6: /* 0x43x6: DASxH*/
				DMA[d].DMACount_Or_HDMAIndirectAddress &= 0xff;
				DMA[d].DMACount_Or_HDMAIndirectAddress |= Byte << 8;
				HDMAMemPointers[d] = NULL;
				return;

			case 0x7: /* 0x43x7: DASBx*/
				DMA[d].IndirectBank = Byte;
				HDMAMemPointers[d] = NULL;
				return;

			case 0x8: /* 0x43x8: A2AxL*/
				DMA[d].Address &= 0xff00;
				DMA[d].Address |= Byte;
				HDMAMemPointers[d] = NULL;
				return;

			case 0x9: /* 0x43x9: A2AxH*/
				DMA[d].Address &= 0xff;
				DMA[d].Address |= Byte << 8;
				HDMAMemPointers[d] = NULL;
				return;

			case 0xa: /* 0x43xa: NLTRx*/
				if (Byte & 0x7f)
				{
					DMA[d].LineCount = Byte & 0x7f;
					DMA[d].Repeat = !(Byte & 0x80);
				}
				else
				{
					DMA[d].LineCount = 128;
					DMA[d].Repeat = !!(Byte & 0x80);
				}

				return;

			case 0xb: /* 0x43xb: ????x*/
			case 0xf: /* 0x43xf: mirror of 0x43xb*/
				DMA[d].UnknownByte = Byte;
				return;

			default:
				break;
		}
	}
	else
	{
		uint16_t	pos;

		switch (Address)
		{
			case 0x4200: /* NMITIMEN*/
				PPU.VTimerEnabled = !!(Byte & 0x20);
				PPU.HTimerEnabled = !!(Byte & 0x10);

				S9xUpdateHVTimerPosition();

				/* The case that IRQ will trigger in an instruction such as STA $4200.*/
				/* FIXME: not true but good enough for Snes9x, I think.*/
				if ((PPU.HTimerPosition >= CPU.PrevCycles) && (PPU.HTimerPosition < (CPU.PrevCycles + (CPU.Cycles - CPU.PrevCycles))))
				{
					/*Check Missing H Timer Range*/
					uint8_t v_counter_eq_vtimer_pos = (CPU.V_Counter == PPU.VTimerPosition);
					if ((PPU.HTimerEnabled && (!PPU.VTimerEnabled || v_counter_eq_vtimer_pos)) || (PPU.VTimerEnabled && v_counter_eq_vtimer_pos))
					{
						S9X_SET_IRQ(PPU_IRQ_SOURCE);
					}
				}
				/* Pure vertical IRQ (no H component) enabled while the beam is
				   already on the target scanline must fire immediately,
				   regardless of the current horizontal position. The
				   H-position-window check above only catches this when the
				   write happens to land near the start of the line, so a
				   V-IRQ enabled later in the scanline would otherwise be
				   deferred a whole frame - the game stays in forced blank and
				   the screen strobes. Affects e.g. RoboCop vs. The Terminator,
				   whose lightning/strobe effect flickers constantly instead of
				   at the intended interval.

				   Only fire on an off-to-on transition of the IRQ-enable bits
				   (old $4200 & 0x30 == 0), matching the "initial" immediate-IRQ
				   path in upstream Snes9x's S9xUpdateIRQPositions; this avoids
				   spuriously re-triggering when a game rewrites $4200 with
				   V-IRQ already active. */
				else if (PPU.VTimerEnabled && !PPU.HTimerEnabled &&
				         (CPU.V_Counter == PPU.VTimerPosition) &&
				         ((Memory.FillRAM[0x4200] & 0x30) == 0))
				{
					S9X_SET_IRQ(PPU_IRQ_SOURCE);
				}

				if (!(Byte & 0x30))
				{
					S9X_CLEAR_IRQ(PPU_IRQ_SOURCE);
				}

				/* NMI can trigger immediately during VBlank as long as NMI_read ($4210) wasn't cleard.*/
				if ((Byte & 0x80) && !(Memory.FillRAM[0x4200] & 0x80) &&
					(CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE) && (Memory.FillRAM[0x4210] & 0x80))
				{
					/* FIXME: triggered at HC+=6, checked just before the final CPU cycle,*/
					/* then, when to call S9xOpcode_NMI()?*/
					CPU.Flags |= NMI_FLAG;
					Timings.NMITriggerPos = CPU.Cycles + 6 + 6;
				}

				break;

			case 0x4201: /* WRIO*/
				if ((Byte & 0x80) == 0 && (Memory.FillRAM[0x4213] & 0x80) == 0x80)
				{
					S9xLatchCounters();
					if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
						PPU.GunVLatch = 1000;
				}
				else if (CPU.V_Counter >  PPU.GunVLatch || (CPU.V_Counter == PPU.GunVLatch && CPU.Cycles >= PPU.GunHLatch * ONE_DOT_CYCLE))
				{
					uint8_t force = (Byte & 0x80) ? TRUE : FALSE;
					if (force || (Memory.FillRAM[0x4213] & 0x80))
					{
						S9X_TRY_GUN_LATCH();
					}
					PPU.GunVLatch = 1000;
				}
				Memory.FillRAM[0x4201] = Memory.FillRAM[0x4213] = Byte;
				break;

			case 0x4202: /* WRMPYA*/
				break;

			case 0x4203: /* WRMPYB*/
			{
				uint32_t res;

				res = Memory.FillRAM[0x4202] * Byte;
				/* FIXME: The update occurs 8 machine cycles after $4203 is set.*/
				Memory.FillRAM[0x4216] = (uint8_t) res;
				Memory.FillRAM[0x4217] = (uint8_t) (res >> 8);
				break;
			}

			case 0x4204: /* WRDIVL*/
			case 0x4205: /* WRDIVH*/
				break;

			case 0x4206: /* WRDIVB*/
			{
				uint16_t a, div, rem;

				a = Memory.FillRAM[0x4204] + (Memory.FillRAM[0x4205] << 8);
				div = Byte ? a / Byte : 0xffff;
				rem = Byte ? a % Byte : a;

				/* FIXME: The update occurs 16 machine cycles after $4206 is set.*/
				Memory.FillRAM[0x4214] = (uint8_t) div;
				Memory.FillRAM[0x4215] = div >> 8;
				Memory.FillRAM[0x4216] = (uint8_t) rem;
				Memory.FillRAM[0x4217] = rem >> 8;
				break;
			}

			case 0x4207: /* HTIMEL*/
				pos = PPU.IRQHBeamPos;
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff00) | Byte;
				if (PPU.IRQHBeamPos != pos)
					S9xUpdateHVTimerPosition();
				break;

			case 0x4208: /* HTIMEH*/
				pos = PPU.IRQHBeamPos;
				PPU.IRQHBeamPos = (PPU.IRQHBeamPos & 0xff) | ((Byte & 1) << 8);
				if (PPU.IRQHBeamPos != pos)
					S9xUpdateHVTimerPosition();
				break;

			case 0x4209: /* VTIMEL*/
				pos = PPU.IRQVBeamPos;
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff00) | Byte;
				if (PPU.IRQVBeamPos != pos)
					S9xUpdateHVTimerPosition();
				break;

			case 0x420a: /* VTIMEH*/
				pos = PPU.IRQVBeamPos;
				PPU.IRQVBeamPos = (PPU.IRQVBeamPos & 0xff) | ((Byte & 1) << 8);
				if (PPU.IRQVBeamPos != pos)
					S9xUpdateHVTimerPosition();
				break;

			case 0x420b: /* MDMAEN*/
				if (CPU.InDMAorHDMA)
					return;
				/* XXX: Not quite right...*/
				if (Byte)
					CPU.Cycles += Timings.DMACPUSync;

				memset(dma_channels_to_be_used, 0, 8 * sizeof(uint8_t));

				special_chips_active = (Settings.SPC7110 || Settings.SDD1 || Settings.SA1);

				if (Byte & 0x01)
					dma_channels_to_be_used[0] = 1;
				if (Byte & 0x02)
					dma_channels_to_be_used[1] = 1;
				if (Byte & 0x04)
					dma_channels_to_be_used[2] = 1;
				if (Byte & 0x08)
					dma_channels_to_be_used[3] = 1;
				if (Byte & 0x10)
					dma_channels_to_be_used[4] = 1;
				if (Byte & 0x20)
					dma_channels_to_be_used[5] = 1;
				if (Byte & 0x40)
					dma_channels_to_be_used[6] = 1;
				if (Byte & 0x80)
					dma_channels_to_be_used[7] = 1;
				S9xDoDMA();
				break;

			case 0x420c: /* HDMAEN*/
				if (CPU.InDMAorHDMA)
					return;
				Memory.FillRAM[0x420c] = Byte;
				/* Yoshi's Island, Genjyu Ryodan, Mortal Kombat, Tales of Phantasia*/
				PPU.HDMA = Byte & ~PPU.HDMAEnded;
				if (PPU.HDMA)
					S9xScheduleHDMA();
				break;

			case 0x420d: /* MEMSEL*/
				if ((Byte & 1) != (Memory.FillRAM[0x420d] & 1))
				{
					CPU.FastROMSpeed = SLOW_ONE_CYCLE;
					if (Byte & 1)
						CPU.FastROMSpeed -= 2;
					S9xUpdateMemorySpeeds();
				}

				break;

			case 0x4210: /* RDNMI*/
			case 0x4211: /* TIMEUP*/
			case 0x4212: /* HVBJOY*/
			case 0x4213: /* RDIO*/
			case 0x4214: /* RDDIVL*/
			case 0x4215: /* RDDIVH*/
			case 0x4216: /* RDMPYL*/
			case 0x4217: /* RDMPYH*/
			case 0x4218: /* JOY1L*/
			case 0x4219: /* JOY1H*/
			case 0x421a: /* JOY2L*/
			case 0x421b: /* JOY2H*/
			case 0x421c: /* JOY3L*/
			case 0x421d: /* JOY3H*/
			case 0x421e: /* JOY4L*/
			case 0x421f: /* JOY4H*/
				return;

			default:
				if (Settings.SPC7110 && Address >= 0x4800)
					S9xSetSPC7110(Byte, Address);
				else
				if (Settings.SDD1 && Address >= 0x4804 && Address <= 0x4807)
					S9xSetSDD1MemoryMap(Address - 0x4804, Byte & 0x0f);
				break;
		}
	}

	Memory.FillRAM[Address] = Byte;
}

static INLINE uint8_t REGISTER_4212 (void)
{
	uint8_t byte;

	byte = 0;

	if ((CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE)
         && (CPU.V_Counter < PPU.ScreenHeight + FIRST_VISIBLE_LINE + 3))
		byte = 1;
	if ((CPU.Cycles < Timings.HBlankEnd) || (CPU.Cycles >= Timings.HBlankStart))
		byte |= 0x40;
	if (CPU.V_Counter >= PPU.ScreenHeight + FIRST_VISIBLE_LINE)
		byte |= 0x80;

	return (byte);
}

uint8_t S9xGetCPU (uint16_t Address)
{
	if (Address < MEM_CPU_NMITIMEN)
	{
		switch (Address)
		{
			case MEM_CPU_JOYSER0: /* JOYSER0 */
			case MEM_CPU_JOYSER1: /* JOYSER1 */
				return (S9xReadJOYSERn(Address));
		}
	}
	else if ((Address & 0xff80) == MEM_DMA_DMAP0)
	{
		int d;

		if (CPU.InDMAorHDMA)
			return (OpenBus);

		d = (Address >> 4) & 0x7;

		switch (Address & 0xf)
		{
			case 0x0: /* 0x43x0: DMAPx */
				return ((DMA[d].ReverseTransfer        ? 0x80 : 0) |
						(DMA[d].HDMAIndirectAddressing ? 0x40 : 0) |
						(DMA[d].UnusedBit43x0          ? 0x20 : 0) |
						(DMA[d].AAddressDecrement      ? 0x10 : 0) |
						(DMA[d].AAddressFixed          ? 0x08 : 0) |
						(DMA[d].TransferMode & 7));

			case 0x1: /* 0x43x1: BBADx */
				return (DMA[d].BAddress);

			case 0x2: /* 0x43x2: A1TxL */
				return (DMA[d].AAddress & 0xff);

			case 0x3: /* 0x43x3: A1TxH */
				return (DMA[d].AAddress >> 8);

			case 0x4: /* 0x43x4: A1Bx */
				return (DMA[d].ABank);

			case 0x5: /* 0x43x5: DASxL */
				return (DMA[d].DMACount_Or_HDMAIndirectAddress & 0xff);

			case 0x6: /* 0x43x6: DASxH */
				return (DMA[d].DMACount_Or_HDMAIndirectAddress >> 8);

			case 0x7: /* 0x43x7: DASBx */
				return (DMA[d].IndirectBank);

			case 0x8: /* 0x43x8: A2AxL */
				return (DMA[d].Address & 0xff);

			case 0x9: /* 0x43x9: A2AxH */
				return (DMA[d].Address >> 8);

			case 0xa: /* 0x43xa: NLTRx */
				return (DMA[d].LineCount ^ (DMA[d].Repeat ? 0x00 : 0x80));

			case 0xb: /* 0x43xb: ????x */
			case 0xf: /* 0x43xf: mirror of 0x43xb */
				return (DMA[d].UnknownByte);
		}
	}
	else
	{
		uint8_t	byte;

		switch (Address)
		{
			case 0x4210: /* RDNMI */
			#ifdef CPU_SHUTDOWN
				CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			#endif
				byte = Memory.FillRAM[0x4210];
				Memory.FillRAM[0x4210] = 2;
				return ((byte & 0x80) | (OpenBus & 0x70) | 2);

			case 0x4211: /* TIMEUP */
				byte = (CPU.IRQActive & PPU_IRQ_SOURCE) ? 0x80 : 0;
				S9X_CLEAR_IRQ(PPU_IRQ_SOURCE);
				return (byte | (OpenBus & 0x7f));

			case 0x4212: /* HVBJOY */
			#ifdef CPU_SHUTDOWN
				CPU.WaitAddress = CPU.PBPCAtOpcodeStart;
			#endif
				return (REGISTER_4212() | (OpenBus & 0x3e));

			case 0x4213: /* RDIO */
				return (Memory.FillRAM[0x4213]);

			case 0x4214: /* RDDIVL */
			case 0x4215: /* RDDIVH */
			case 0x4216: /* RDMPYL */
			case 0x4217: /* RDMPYH */
				return (Memory.FillRAM[Address]);

			case MEM_CPU_JOY1L: /* JOY1L */
			case MEM_CPU_JOY1H: /* JOY1H */
			case MEM_CPU_JOY2L: /* JOY2L */
			case MEM_CPU_JOY2H: /* JOY2H */
			case MEM_CPU_JOY3L: /* JOY3L */
			case MEM_CPU_JOY3H: /* JOY3H */
			case MEM_CPU_JOY4L: /* JOY4L */
			case MEM_CPU_JOY4H: /* JOY4H */
				return (Memory.FillRAM[Address]);
			default:
				if (Settings.SPC7110 && Address >= 0x4800)
					return (S9xGetSPC7110(Address));
				if (Settings.SDD1 && Address >= 0x4800 && Address <= 0x4807)
					return (Memory.FillRAM[Address]);
            break;
		}
	}

   return (OpenBus);
}

void S9xResetPPU (void)
{
	S9xSoftResetPPU();
	S9xControlsReset();
	PPU.M7HOFS = 0;
	PPU.M7VOFS = 0;
	PPU.M7byte = 0;
}

void S9xForgetTiles (void)
{
	memset(IPPU.TileCached[TILE_2BIT], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_8BIT], 0, MAX_8BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_EVEN], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_ODD], 0,  MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_EVEN], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_ODD], 0,  MAX_4BIT_TILES);
	memset(S9xMode7Stale, TRUE, sizeof(S9xMode7Stale));
}

/* Replaces VRAM, and forgets only the tiles that this changes.  An even or
 * odd half reaches into the tile after it, so the one before a change goes
 * as well. */
void S9xUpdateVRAM (const uint8_t *vram)
{
	uint32_t	page, at, i;

	for (page = 0; page < 0x10000; page += 0x400)
	{
		if (!memcmp(Memory.VRAM + page, vram + page, 0x400))
			continue;

		for (at = page; at < page + 0x400; at += 64)
		{
			if (!memcmp(Memory.VRAM + at, vram + at, 64))
				continue;

			memcpy(Memory.VRAM + at, vram + at, 64);
			S9xMode7Stale[at >> 10] = TRUE;

			IPPU.TileCached[TILE_8BIT][at >> 6] = FALSE;
			for (i = 0; i < 2; i++)
				IPPU.TileCached[TILE_4BIT][(at >> 5) + i] = FALSE;
			for (i = 0; i < 4; i++)
				IPPU.TileCached[TILE_2BIT][(at >> 4) + i] = FALSE;
			for (i = 0; i < 3; i++)
			{
				uint32_t	tile = ((at >> 5) + i - 1) & (MAX_4BIT_TILES - 1);
				IPPU.TileCached[TILE_4BIT_EVEN][tile] = FALSE;
				IPPU.TileCached[TILE_4BIT_ODD][tile]  = FALSE;
			}
			for (i = 0; i < 5; i++)
			{
				uint32_t	tile = ((at >> 4) + i - 1) & (MAX_2BIT_TILES - 1);
				IPPU.TileCached[TILE_2BIT_EVEN][tile] = FALSE;
				IPPU.TileCached[TILE_2BIT_ODD][tile]  = FALSE;
			}
		}
	}
}

void S9xResetPPUFast (void)
{
	PPU.RecomputeClipWindows = TRUE;
	IPPU.OBJChanged = TRUE;
	IPPU.RenderThisFrame = TRUE;
}

/* Brings what a state has back to what the registers can hold.  Most of it
 * indexes something. */
void S9xPPUPostLoadState (void)
{
	int c;

	PPU.VMA.Shift    &= 15;
	PPU.WRAM         &= 0x1ffff;
	PPU.BGMode       &= 7;
	PPU.OBJSizeSelect &= 7;
	PPU.OBJNameBase  &= 0xc000;
	PPU.OBJNameSelect &= 0x6000;
	PPU.OAMAddr      &= 0x1ff;
	PPU.SavedOAMAddr &= 0x1ff;
	PPU.FirstSprite  &= 0x7f;
	PPU.LastSprite   &= 0x7f;
	PPU.Brightness   &= 0x0f;
	PPU.FixedColourRed   &= 0x1f;
	PPU.FixedColourGreen &= 0x1f;
	PPU.FixedColourBlue  &= 0x1f;

	if (PPU.ScreenHeight != SNES_HEIGHT_EXTENDED)
		PPU.ScreenHeight = SNES_HEIGHT;
	if (PPU.Mosaic > 16 || !PPU.Mosaic)
		if (PPU.Mosaic || PPU.BGMosaic[0] || PPU.BGMosaic[1] || PPU.BGMosaic[2] || PPU.BGMosaic[3])
			PPU.Mosaic = 1;

	for (c = 0; c < 4; c++)
	{
		PPU.BG[c].SCBase   &= 0x7c00;
		PPU.BG[c].NameBase &= 0x7000;
		PPU.BG[c].SCSize   &= 3;
	}
	for (c = 0; c < 6; c++)
		PPU.ClipWindowOverlapLogic[c] &= 3;
	for (c = 0; c < 256; c++)
		PPU.CGDATA[c] &= 0x7fff;
	for (c = 0; c < 128; c++)
	{
		struct SOBJ *obj = &PPU.OBJ[c];

		obj->HPos      = (int16_t) (((obj->HPos & 0x1ff) ^ 0x100) - 0x100);
		obj->VPos     &= 0xff;
		obj->Name     &= 0x1ff;
		obj->Palette  &= 7;
		obj->Priority &= 3;
	}
}

void S9xSoftResetPPU (void)
{
	int c;

	S9xControlsSoftReset();

	PPU.VMA.High = 0;
	PPU.VMA.Increment = 1;
	PPU.VMA.Address = 0;
	PPU.VMA.FullGraphicCount = 0;
	PPU.VMA.Shift = 0;

	PPU.WRAM = 0;

	for ( c = 0; c < 4; c++)
	{
		PPU.BG[c].SCBase = 0;
		PPU.BG[c].HOffset = 0;
		PPU.BG[c].VOffset = 0;
		PPU.BG[c].BGSize = 0;
		PPU.BG[c].NameBase = 0;
		PPU.BG[c].SCSize = 0;
	}

	PPU.BGMode = 0;
	PPU.BG3Priority = 0;

	PPU.CGFLIP = 0;
	PPU.CGFLIPRead = 0;
	PPU.CGADD = 0;

	for ( c = 0; c < 256; c++)
	{
		PPU.CGDATA[c] = (c & 7) << 2 | ((((c >> 3) & 7) << 2) << 5) | ((((c >> 6) & 2) << 3) << 10);
	}

	for ( c = 0; c < 128; c++)
	{
		PPU.OBJ[c].HPos = 0;
		PPU.OBJ[c].VPos = 0;
		PPU.OBJ[c].HFlip = 0;
		PPU.OBJ[c].VFlip = 0;
		PPU.OBJ[c].Name = 0;
		PPU.OBJ[c].Priority = 0;
		PPU.OBJ[c].Palette = 0;
		PPU.OBJ[c].Size = 0;
	}

	PPU.OBJThroughMain = FALSE;
	PPU.OBJThroughSub = FALSE;
	PPU.OBJAddition = FALSE;
	PPU.OBJNameBase = 0;
	PPU.OBJNameSelect = 0;
	PPU.OBJSizeSelect = 0;

	PPU.OAMAddr = 0;
	PPU.SavedOAMAddr = 0;
	PPU.OAMPriorityRotation = 0;
	PPU.OAMFlip = 0;
	PPU.OAMReadFlip = 0;
	PPU.OAMTileAddress = 0;
	PPU.OAMWriteRegister = 0;
	memset(PPU.OAMData, 0, 512 + 32);

	PPU.FirstSprite = 0;
	PPU.LastSprite = 127;
	PPU.RangeTimeOver = 0;

	PPU.HTimerEnabled = FALSE;
	PPU.VTimerEnabled = FALSE;
	PPU.HTimerPosition = Timings.H_Max + 1;
	PPU.VTimerPosition = Timings.V_Max + 1;
	PPU.IRQHBeamPos = 0x1ff;
	PPU.IRQVBeamPos = 0x1ff;

	PPU.HBeamFlip = 0;
	PPU.VBeamFlip = 0;
	PPU.HBeamPosLatched = 0;
	PPU.VBeamPosLatched = 0;
	PPU.GunHLatch = 0;
	PPU.GunVLatch = 1000;
	PPU.HVBeamCounterLatched = 0;

	PPU.Mode7HFlip = FALSE;
	PPU.Mode7VFlip = FALSE;
	PPU.Mode7Repeat = 0;
	PPU.MatrixA = 0;
	PPU.MatrixB = 0;
	PPU.MatrixC = 0;
	PPU.MatrixD = 0;
	PPU.CentreX = 0;
	PPU.CentreY = 0;

	PPU.Mosaic = 0;
	PPU.BGMosaic[0] = FALSE;
	PPU.BGMosaic[1] = FALSE;
	PPU.BGMosaic[2] = FALSE;
	PPU.BGMosaic[3] = FALSE;
	
	PPU.Window1Left = 1;
	PPU.Window1Right = 0;
	PPU.Window2Left = 1;
	PPU.Window2Right = 0;
	PPU.RecomputeClipWindows = TRUE;

	for ( c = 0; c < 6; c++)
	{
		PPU.ClipCounts[c] = 0;
		PPU.ClipWindowOverlapLogic[c] = CLIP_OR;
		PPU.ClipWindow1Enable[c] = FALSE;
		PPU.ClipWindow2Enable[c] = FALSE;
		PPU.ClipWindow1Inside[c] = TRUE;
		PPU.ClipWindow2Inside[c] = TRUE;
	}

	PPU.ForcedBlanking = TRUE;

	PPU.FixedColourRed = 0;
	PPU.FixedColourGreen = 0;
	PPU.FixedColourBlue = 0;
	PPU.Brightness = 0;
	PPU.ScreenHeight = SNES_HEIGHT;

	PPU.Need16x8Mulitply = FALSE;
	PPU.BGnxOFSbyte = 0;

	PPU.HDMA = 0;
	PPU.HDMAEnded = 0;

	PPU.OpenBus1 = 0;
	PPU.OpenBus2 = 0;

	for ( c = 0; c < 2; c++)
		memset(&IPPU.Clip[c], 0, sizeof(struct ClipData));
	IPPU.OBJChanged = TRUE;
	memset(IPPU.TileCached[TILE_2BIT], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_8BIT], 0, MAX_8BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_EVEN], 0, MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_2BIT_ODD], 0,  MAX_2BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_EVEN], 0, MAX_4BIT_TILES);
	memset(IPPU.TileCached[TILE_4BIT_ODD], 0,  MAX_4BIT_TILES);
#ifdef CORRECT_VRAM_READS
	IPPU.VRAMReadBuffer = 0; /* XXX: FIXME: anything better? */
#else
	IPPU.FirstVRAMRead = FALSE;
#endif
	IPPU.Interlace = FALSE;
	IPPU.InterlaceOBJ = FALSE;
	IPPU.DoubleWidthPixels = FALSE;
	IPPU.QuadWidthPixels = FALSE;
	IPPU.DoubleHeightPixels = FALSE;
	IPPU.CurrentLine = 0;
	IPPU.PreviousLine = 0;
	IPPU.XB = NULL;
	IPPU.RenderedScreenWidth = SNES_WIDTH;
	IPPU.RenderedScreenHeight = SNES_HEIGHT;
	IPPU.RenderThisFrame = TRUE;

	S9xFixColourBrightness();

	for ( c = 0; c < 0x8000; c += 0x100)
		memset(&Memory.FillRAM[c], c >> 8, 0x100);
	memset(&Memory.FillRAM[0x2100], 0, 0x100);
	memset(&Memory.FillRAM[0x4200], 0, 0x100);
	memset(&Memory.FillRAM[0x4000], 0, 0x100);

	/* For BS Suttehakkun 2 */
	memset(&Memory.FillRAM[0x1000], 0, 0x1000);

	Memory.FillRAM[0x4201] = Memory.FillRAM[0x4213] = 0xff;
}
