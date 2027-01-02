/* tile_tier_test.c - checks the SIMD renderers against what they replace.
 *
 * The hires backdrop and the 256 pixel one, on SSE2 and on NEON, against a
 * pixel at a time; then a hires tile with nothing in one half of its pixels, which
 * must not hide the other; then a wide mosaic block at the end of a line; then a
 * whole tile against its two halves; then tiles in the wider layouts against a pixel
 * at a time; then all of the
 * Mode 7 renderers against a pixel at a time; then the average of two rows; then the
 * run-time selected tile renderers.
 *
 * On x86 the core carries tile renderers for SSSE3, SSE4.1, AVX2 and
 * AVX-512 and picks one set when it starts (S9xInstallTileRenderers in
 * src/tile.c).  Each has to draw exactly what the SSE2 renderer it
 * replaces draws.  This hands both the same random tile, palette, depths
 * and subscreen, for every tier the CPU running it has, and compares all
 * they wrote, including around the tile.
 *
 * It includes src/tile.c to reach the renderers, and links the rest of
 * the core.  From the repository root, after a build of the core:
 *
 *   cc -O2 -o tile_tier_test tools/tile_tier_test.c \
 *      $(find src filter libretro -name '*.o' ! -name tile.o) \
 *      -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DHAVE_THREADS -DINLINE=inline -lpthread
 *   ./tile_tier_test
 *
 * Prints one line for each and exits non-zero on the first difference. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../src/tile.c"

#define T_PPL    1024
#define T_ROWS   12
#define T_CELLS  (T_PPL * T_ROWS)
#define T_TILES  64
#define T_ROUNDS 60000

#if defined(TILE_HAVE_X86_TIERS)
typedef void (*draw_fn)(uint32_t, uint32_t, uint32_t, uint32_t);

struct tier
{
   const char *name;
   uint64_t    need;
   draw_fn     fn[11];
};

#define T_1X1(S) DrawTile16_Normal1x1##S, DrawTile16Add_Normal1x1##S, \
   DrawTile16AddF1_2_Normal1x1##S, DrawTile16AddS1_2_Normal1x1##S, \
   DrawTile16Sub_Normal1x1##S, DrawTile16SubF1_2_Normal1x1##S, \
   DrawTile16SubS1_2_Normal1x1##S, DrawTile16AddBrightness_Normal1x1##S, \
   DrawTile16AddS1_2Brightness_Normal1x1##S
#define T_2X1(S) DrawTile16_Normal2x1##S, DrawTile16_Hires##S

static const draw_fn base_fn[11] = { T_1X1(), T_2X1() };

static const struct tier tiers[] =
{
   { "SSSE3",   RETRO_SIMD_SSSE3,  { T_1X1(_ssse3),  T_2X1(_ssse3)  } },
   { "SSE4.1",  RETRO_SIMD_SSE4,   { T_1X1(_sse41),  T_2X1(_sse41)  } },
   { "AVX2",    RETRO_SIMD_AVX2,   { T_1X1(_sse41),  T_2X1(_avx2)   } },
   { "AVX-512", RETRO_SIMD_AVX512, { T_1X1(_avx512), T_2X1(_avx512) } }
};

static const char *const fn_name[11] =
{
   "1x1", "1x1 add", "1x1 add fixed half", "1x1 add sub half", "1x1 sub",
   "1x1 sub fixed half", "1x1 sub sub half", "1x1 add brightness",
   "1x1 add sub half brightness", "2x1", "hires"
};

#endif

static uint8_t  cache[2][T_TILES * 64], cached[2][T_TILES];

static uint8_t  depth[3][T_CELLS], subz[T_CELLS];
static uint16_t pixels[3][T_CELLS], subs[T_CELLS];
static struct SRenderRegs regs;

static uint32_t rnd_state = 0x2010;

static uint32_t rnd(void)
{
   rnd_state ^= rnd_state << 13;
   rnd_state ^= rnd_state >> 17;
   rnd_state ^= rnd_state << 5;
   return rnd_state;
}

static int differ(void)
{
   return memcmp(depth[1], depth[2], sizeof(depth[1]))
       || memcmp(pixels[1], pixels[2], sizeof(pixels[1]));
}

static void target(int out)
{
   memcpy(depth[out],  depth[0],  sizeof(depth[0]));
   memcpy(pixels[out], pixels[0], sizeof(pixels[0]));
   GFX.DB = depth[out];
   GFX.S  = pixels[out];
}

/* A hires backdrop pixel at a time, as src/tile.c draws the ones at the
 * edges of a line. */
static void backdrop_reference(uint32_t offset, uint32_t left, uint32_t right)
{
   uint16_t main_color = GFX.ClipColors ? 0 : GFX.RealScreenColors[0];
   uint32_t l, x;

   for (l = regs.StartY; l <= regs.EndY; l++, offset += regs.PPL)
   {
      for (x = left; x < right; x++)
      {
         uint32_t at = offset + 2 * x;

         if (GFX.DB[at])
            continue;
         GFX.S[at + 1] = main_color;
         if (x != 255)
            GFX.S[at + 2] = GFX.ClipColors ? 0 : GFX.SubScreen[at + 2];
         if (x == 0)
            GFX.S[at] = GFX.ClipColors ? 0 : GFX.SubScreen[at];
         GFX.DB[at] = GFX.DB[at + 1] = 1;
      }
   }
}

static int test_backdrop(const uint16_t *palette)
{
   unsigned round;

   GFX.RealScreenColors = palette;
   for (round = 0; round < T_ROUNDS / 4; round++)
   {
      uint32_t left = rnd() % 257, right = rnd() % 257, i;

      if (left > right)
      {
         i     = left;
         left  = right;
         right = i;
      }
      /* Whole lines are the common case and the one with both edges. */
      if (!(rnd() & 3))
         left = 0;
      if (!(rnd() & 3))
         right = 256;

      /* From nearly covered to nearly open. */
      for (i = 0; i < T_PPL; i++)
         depth[0][T_PPL * 2 + i] = (uint8_t) ((rnd() & 7) < (round & 7) ? 0 : rnd());

      GFX.ClipColors = (uint8_t) (rnd() & 1);
      regs.StartY    = 0;
      regs.EndY      = rnd() % 4;

      target(1);
      backdrop_reference(T_PPL * 2, left, right);
      target(2);
      DrawBackdrop16_Hires(T_PPL * 2, left, right);

      if (differ())
      {
         printf("backdrop FAIL: round %u left %u right %u clip %u\n", round,
               (unsigned) left, (unsigned) right, (unsigned) GFX.ClipColors);
         return 1;
      }
   }

   printf("backdrop ok, %u spans\n", (unsigned) (T_ROUNDS / 4));
   return 0;
}

/* The colour math of a pixel, by the number the tables of renderers have. */
static uint16_t blend(unsigned kind, uint16_t c, uint16_t sub, uint8_t sd)
{
   const uint16_t fixed = GFX.FixedColour, other = (sd & 0x20) ? sub : fixed;

   /* clipped to black nothing is halved, and neither is it with the fixed
    * colour where the subscreen would be */
   if (GFX.ClipColors)
      kind = kind == 2 ? 9 : kind == 5 ? 10 : kind == 3 ? 1 : kind == 6 ? 4 : kind == 8 ? 7 : kind;
   else if (!(sd & 0x20))
      kind = kind == 3 ? 9 : kind == 6 ? 10 : kind == 8 ? 7 : kind;
   switch (kind)
   {
      case 0:  return c;
      case 1:  return COLOR_ADD(c, other);
      case 2:  return COLOR_ADD1_2(c, fixed);
      case 3:
      case 8:  return COLOR_ADD1_2(c, sub);
      case 4:  return COLOR_SUB(c, other);
      case 5:  return COLOR_SUB1_2(c, fixed);
      case 6:  return COLOR_SUB1_2(c, sub);
      case 7:  return COLOR_ADD_BRIGHTNESS(c, other);
      case 9:  return COLOR_ADD(c, fixed);
      default: return COLOR_SUB(c, fixed);
   }
}

/* The backdrop of a 256 pixel line, with each kind of colour math */
static int test_backdrop_1x1(uint16_t *palette)
{
   unsigned round;

   GFX.RealScreenColors = palette;
   for (round = 0; round < T_ROUNDS / 4; round++)
   {
      uint32_t left = (rnd() & 3) ? rnd() % 257 : 0, right = (rnd() & 3) ? rnd() % 257 : 256, i, l, x;
      const unsigned kind = round % 9;
      uint32_t at   = T_PPL * 2;
      uint16_t main_color;

      /* Runs of what is drawn and what is not, as a picture has them */
      for (i = 0; i < T_PPL; )
      {
         uint32_t n = 1 + rnd() % 40;
         uint8_t  z = (uint8_t) ((rnd() & 1) ? 0 : 1 + rnd() % 255);

         for (; n && i < T_PPL; n--, i++)
            depth[0][T_PPL * 2 + i] = z;
      }

      GFX.ClipColors  = (uint8_t) (rnd() & 1);
      palette[0]      = (uint16_t) ((rnd() & 3) ? rnd() : 0);
      if (!(round % 64))
      {
         const unsigned k = rnd() & 0x1f;

         for (i = 0; i < 64; i++)
            brightness_cap[i] = (uint8_t) (i < k ? i : k);
      }
      GFX.FixedColour = (uint16_t) rnd();
      regs.StartY     = 0;
      regs.EndY       = rnd() % 4;

      target(1);
      main_color = GFX.ClipColors ? 0 : palette[0];
      for (l = regs.StartY; l <= regs.EndY; l++, at += regs.PPL)
         for (x = left; x < right; x++)
            if (!GFX.DB[at + x])
            {
               GFX.S[at + x]    = blend(kind, main_color, GFX.SubScreen[at + x], GFX.SubZBuffer[at + x]);
               GFX.DB[at + x]   = 1;
            }
      target(2);
      Renderers_DrawBackdrop16Normal1x1[kind](T_PPL * 2, left, right);

      if (differ())
      {
         printf("backdrop 1x1 FAIL: round %u left %u right %u kind %u clip %u\n", round,
               (unsigned) left, (unsigned) right, kind, (unsigned) GFX.ClipColors);
         return 1;
      }
   }

   printf("backdrop 1x1 ok, %u spans\n", (unsigned) (T_ROUNDS / 4));
   return 0;
}

#if defined(TILE_HAVE_X86_TIERS)
static void run(draw_fn fn, int out, uint32_t tile, uint32_t offset,
      uint32_t start, uint32_t lines)
{
   target(out);
   fn(tile, offset, start, lines);
}

static int test_tiers(uint16_t *palette)
{
   uint64_t cpu = cpu_features_get();
   unsigned t, i, k, round;

   BG.Buffer         = cache[0];
   BG.BufferFlip     = cache[1];
   BG.Buffered       = cached[0];
   BG.BufferedFlip   = cached[1];
   memset(cached, 1, sizeof(cached));

   for (t = 0; t < sizeof(tiers) / sizeof(tiers[0]); t++)
   {
      if (!(cpu & tiers[t].need))
      {
         printf("%-8s not on this CPU, not run\n", tiers[t].name);
         continue;
      }

      for (round = 0; round < T_ROUNDS; round++)
      {
         uint32_t tile, offset, lines, start, colours;

         if ((round % 64) == 0)
         {
            for (i = 0; i < 256; i++)
               palette[i] = (uint16_t) rnd();
            memset(brightness_cap, (int) (rnd() & 0x1f), sizeof(brightness_cap));
         }

         /* 2bpp, 4bpp and 8bpp; a palette can be the last in the table. */
         BG.TileShift    = 4 + round % 3;
         colours         = BG.TileShift == 4 ? 4 : BG.TileShift == 5 ? 16 : 256;
         BG.PaletteShift = 10;
         BG.PaletteMask  = 0;
         BG.StartPalette = (rnd() % (256 / colours)) * colours;
         tile            = (rnd() % T_TILES) | ((rnd() & 1) ? H_FLIP : 0) | ((rnd() & 1) ? V_FLIP : 0);
         for (k = 0; k < 2; k++)
            for (i = 0; i < 64; i++)
               cache[k][(tile & 0x3ff) * 64 + i] = (uint8_t) ((rnd() & 3) ? rnd() % colours : 0);

         GFX.Z1          = (uint8_t) ((rnd() & 3) ? rnd() & 0x2f : rnd());
         GFX.Z2          = (uint8_t) rnd();
         GFX.ClipColors  = (uint8_t) (rnd() & 1);
         GFX.FixedColour = (uint16_t) rnd();
         lines           = 1 + rnd() % 8;
         start           = (rnd() % (9 - lines)) * 8;
         k               = rnd() % 11;
         offset          = T_PPL * 2 + (k < 9 ? 8 + rnd() % 240 : (rnd() % 32) * 16);

         run(base_fn[k],     1, tile, offset, start, lines);
         run(tiers[t].fn[k], 2, tile, offset, start, lines);

         if (differ())
         {
            printf("%-8s FAIL %s: round %u tile %04x shift %u start %u lines %u z1 %u clip %u\n",
                  tiers[t].name, fn_name[k], round, (unsigned) tile, (unsigned) BG.TileShift,
                  (unsigned) start, (unsigned) lines, (unsigned) GFX.Z1, (unsigned) GFX.ClipColors);
            return 1;
         }
      }

      printf("%-8s ok, %u tiles\n", tiers[t].name, (unsigned) T_ROUNDS);
   }

   return 0;
}
#endif

/* In hires a tile's even and odd pixels are decoded apart, and a flipped
 * tile is drawn from the other half.  Whether that half is empty is all that
 * says whether there is something to draw. */
static int test_blank_half(void)
{
   unsigned flip, half, i;

   BG.Buffer       = cache[0];
   BG.BufferFlip   = cache[1];
   BG.Buffered     = cached[0];
   BG.BufferedFlip = cached[1];
   BG.TileShift    = 5;
   BG.PaletteShift = 10;
   GFX.Z1          = GFX.Z2 = 0xff;

   for (half = 0; half < 2; half++)
   {
      cached[half][1]     = TRUE;
      cached[half ^ 1][1] = BLANK_TILE;
      memset(cache[half] + 64, 1, 64);
      memset(cache[half ^ 1] + 64, 0, 64);

      for (flip = 0; flip < 2; flip++)
      {
         int drawn = 0;

         target(1);
         memset(depth[1], 0, sizeof(depth[1]));
         DrawTile16_Hires(1 | (flip ? H_FLIP : 0), T_PPL * 2 + 16, 0, 8);
         for (i = 0; i < T_CELLS; i++)
            drawn |= depth[1][i];

         if ((drawn != 0) != (flip == half))
         {
            printf("half tile FAIL: half %u, flip %u\n", half, flip);
            return 1;
         }
      }
   }

   printf("half tile ok\n");
   return 0;
}

/* A mosaic block can be sixteen pixels wide.  At the right end of a line it
 * must not write the first pixel of the next one, which after the last line
 * is past the end of the frontend's buffer. */
static int test_mosaic_edge(void)
{
   unsigned y;

   BG.Buffer      = BG.BufferFlip   = cache[0];
   BG.Buffered    = BG.BufferedFlip = cached[0];
   cached[0][1]   = TRUE;
   memset(cache[0] + 64, 1, 64);
   GFX.Z1         = GFX.Z2 = 0xff;

   target(1);
   memset(depth[1], 0, sizeof(depth[1]));
   for (y = 0; y < T_ROWS; y++)
      GFX.S[y * T_PPL + 512] = 0x1234;
   DrawMosaicPixel16_Hires(1, T_PPL + 480, 0, 0, 16, 4);

   for (y = 0; y < T_ROWS; y++)
      if (GFX.S[y * T_PPL + 512] != 0x1234)
      {
         printf("mosaic edge FAIL: line %u goes on past its end\n", y);
         return 1;
      }
   if (!GFX.DB[T_PPL + 510])
   {
      printf("mosaic edge FAIL: nothing drawn\n");
      return 1;
   }

   printf("mosaic edge ok\n");
   return 0;
}

/* A tile in two parts, a pixel at a time, is the one that is drawn whole. */
static int test_clipped(uint16_t *palette)
{
   unsigned round, i, k;

   /* What subtracting half looks up, as S9xGraphicsInit makes it. */
   S9xInstallTileRenderers();
   BG.Buffer         = cache[0];
   BG.BufferFlip     = cache[1];
   BG.Buffered       = cached[0];
   BG.BufferedFlip   = cached[1];
   memset(cached, 1, sizeof(cached));

   for (round = 0; round < T_ROUNDS; round++)
   {
      const uint32_t colours = (round % 3) == 0 ? 4 : (round % 3) == 1 ? 16 : 256;
      const uint32_t tile    = (rnd() % T_TILES) | ((rnd() & 1) ? H_FLIP : 0) | ((rnd() & 1) ? V_FLIP : 0);
      const uint32_t offset  = T_PPL * 2 + 8 + rnd() % 240;
      const uint32_t lines   = 1 + rnd() % 8;
      const uint32_t start   = (rnd() % (9 - lines)) * 8;
      const uint32_t cut     = 1 + rnd() % 7;

      if ((round % 64) == 0)
      {
         for (i = 0; i < 256; i++)
            palette[i] = (uint16_t) rnd();
         k = rnd() & 0x1f;
         for (i = 0; i < 64; i++)
            brightness_cap[i] = (uint8_t) (i < k ? i : k);
      }
      BG.TileShift    = 4 + round % 3;
      BG.PaletteShift = 10;
      BG.PaletteMask  = 0;
      BG.StartPalette = (rnd() % (256 / colours)) * colours;
      for (i = 0; i < 64; i++)
         cache[0][(tile & 0x3ff) * 64 + i] = (uint8_t) ((rnd() & 3) ? rnd() % colours : 0);
      GFX.Z1          = (uint8_t) ((rnd() & 3) ? rnd() & 0x2f : rnd());
      GFX.Z2          = (uint8_t) rnd();
      GFX.ClipColors  = (uint8_t) (rnd() & 1);
      GFX.FixedColour = (uint16_t) (rnd() & ~0x0020);
      k               = rnd() % 9;

      target(1);
      Renderers_DrawClippedTile16Normal1x1[k](tile, offset, 0, cut, start, lines);
      Renderers_DrawClippedTile16Normal1x1[k](tile, offset, cut, 8 - cut, start, lines);
      target(2);
      Renderers_DrawClippedTile16Normal1x1[k](tile, offset, 0, 8, start, lines);

      if (differ())
      {
         printf("clipped FAIL: kind %u, round %u, tile %04x, shift %u, clip %u\n",
               k, round, (unsigned) tile, (unsigned) BG.TileShift, (unsigned) GFX.ClipColors);
         return 1;
      }
   }

   printf("clipped ok, %u tiles\n", (unsigned) T_ROUNDS);
   return 0;
}

/* The layouts of a frame that is wider than the screen, whole tiles and cut ones,
 * against a pixel at a time.  A tile that is cut can begin or end outside of the
 * line. */
static int test_wide(uint16_t *palette)
{
   static const struct
   {
      void (**whole)(uint32_t, uint32_t, uint32_t, uint32_t);
      void (**cut)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
      const char *name;
      uint32_t cells;
      int hires;
      int interlace;
   } layouts[] =
   {
      { Renderers_DrawTile16Normal2x1, Renderers_DrawClippedTile16Normal2x1, "2x1", 2, 0, 0 },
      { Renderers_DrawTile16Normal4x1, Renderers_DrawClippedTile16Normal4x1, "4x1", 4, 0, 0 },
      { Renderers_DrawTile16Hires, Renderers_DrawClippedTile16Hires, "hires", 2, 1, 0 },
      { Renderers_DrawTile16Interlace, Renderers_DrawClippedTile16Interlace, "interlace", 2, 0, 1 },
      { Renderers_DrawTile16HiresInterlace, Renderers_DrawClippedTile16HiresInterlace, "hires interlace", 2, 1, 1 }
   };
   unsigned round, i, k;

   for (round = 0; round < 2 * T_ROUNDS; round++)
   {
      const unsigned f       = rnd() % 5, whole = rnd() & 1;
      const uint32_t cells   = layouts[f].cells, high = layouts[f].interlace ? 4 : 8;
      const uint32_t tile    = (rnd() % T_TILES) | ((rnd() & 1) ? H_FLIP : 0) | ((rnd() & 1) ? V_FLIP : 0);
      const uint32_t lines   = 1 + rnd() % high, start = rnd() % (high + 1 - lines);
      const int      at      = whole ? (int) (rnd() % 249) : (int) (rnd() % 263) - 7;
      uint32_t from = 0, width = 8, offset, l, n, c;

      if (!whole)
      {
         from  = rnd() % 8;
         width = 1 + rnd() % (8 - from);
         if (at + (int) from < 0)
         {
            from  = (uint32_t) -at;
            width = 8 - from;
         }
         if (at + (int) (from + width) > 256)
            width = (at + (int) from < 256) ? (uint32_t) (256 - at) - from : 0;
         if (!width)
            continue;
      }
      if ((round % 64) == 0)
         for (i = 0; i < 256; i++)
            palette[i] = (uint16_t) rnd();
      for (i = 0; i < 64; i++)
         cache[(tile & H_FLIP) ? 1 : 0][(tile & 0x3ff) * 64 + i] = (uint8_t) ((rnd() & 3) ? rnd() : 0);
      BG.TileShift     = 6;
      BG.PaletteMask   = 0;
      BG.StartPalette  = 0;
      BG.InterlaceLine = (uint8_t) ((rnd() & 1) * 8);
      GFX.Z1           = (uint8_t) ((rnd() & 3) ? rnd() & 0x2f : rnd());
      GFX.Z2           = (uint8_t) rnd();
      GFX.ClipColors   = (uint8_t) (rnd() & 1);
      GFX.FixedColour  = (uint16_t) (rnd() & ~0x0020);
      k                = rnd() % 9;
      /* from the first line, where there is nothing in front of it */
      offset           = (rnd() % 3) * T_PPL + (uint32_t) (at * (int) cells);

      target(1);
      GFX.RealScreenColors = palette;
      GFX.ScreenColors     = GFX.ClipColors ? BlackColourMap : palette;
      for (l = 0; l < lines; l++)
         for (n = from; n < from + width; n++)
         {
            const uint32_t row = layouts[f].interlace ? 2 * (start + l) + BG.InterlaceLine / 8 : start + l;
            const uint32_t cell = offset + l * T_PPL + n * cells;
            const uint8_t  Pix = cache[(tile & H_FLIP) ? 1 : 0][(tile & 0x3ff) * 64
                  + ((tile & V_FLIP) ? 7 - row : row) * 8 + ((tile & H_FLIP) ? 7 - n : n)];
            const int x = at + (int) n;
            const uint8_t sd = subz[cell];

            if (!Pix || GFX.Z1 <= GFX.DB[cell])
               continue;
            if (layouts[f].hires)
            {
               GFX.S[cell + 1] = blend(k, GFX.ScreenColors[Pix], subs[cell], sd);
               if (x != 255)
                  GFX.S[cell + 2] = blend(k, GFX.ClipColors ? 0 : subs[cell + 2], palette[Pix], sd);
               if (x == 0)
                  GFX.S[cell] = blend(k, GFX.ClipColors ? 0 : subs[cell], palette[Pix], sd);
            }
            else
               for (c = 0; c < cells; c++)
                  GFX.S[cell + c] = blend(k, GFX.ScreenColors[Pix], subs[cell], sd);
            for (c = 0; c < cells; c++)
               GFX.DB[cell + c] = GFX.Z2;
         }
      target(2);
      if (whole)
         layouts[f].whole[k](tile, offset, start * 8, lines);
      else
         layouts[f].cut[k](tile, offset, from, width, start * 8, lines);

      if (differ())
      {
         printf("wide FAIL: %s, kind %u, round %u, %s at %d, %u wide from %u, flip %04x, clip %u\n",
               layouts[f].name, k, round, whole ? "whole" : "cut", at, (unsigned) width,
               (unsigned) from, (unsigned) (tile & (H_FLIP | V_FLIP)), (unsigned) GFX.ClipColors);
         return 1;
      }
   }

   printf("wide ok, %u tiles\n", (unsigned) 2 * T_ROUNDS);

   for (round = 0; round < T_ROUNDS; round++)
   {
      const uint32_t left = (rnd() & 1) ? 0 : rnd() % 256;
      const uint32_t right = (rnd() & 1) ? 256 : left + rnd() % (257 - left);
      /* 4 or 2 of the frame for a pixel, or 1 for hires */
      const uint32_t shape = 1U << (round % 3), wide = shape == 4 ? 4 : 2;
      uint32_t l, x, c;

      for (i = 0; i < T_PPL * 6; i++)
         depth[0][i] = (uint8_t) ((rnd() & 7) < (round & 7) ? 0 : rnd());
      GFX.RealScreenColors = palette;
      GFX.ClipColors       = (uint8_t) (rnd() & 1);
      GFX.FixedColour      = (uint16_t) (rnd() & ~0x0020);
      regs.StartY          = rnd() % 3;
      regs.EndY            = regs.StartY + rnd() % 3;
      k                    = rnd() % 9;

      target(1);
      for (l = regs.StartY; l <= regs.EndY; l++)
         for (x = left; x < right; x++)
         {
            const uint32_t cell = l * T_PPL + wide * x;
            const uint16_t colour = blend(k, GFX.ClipColors ? 0 : palette[0], subs[cell], subz[cell]);

            if (GFX.DB[cell])
               continue;
            memset(&GFX.DB[cell], 1, wide);
            if (shape == 1)
            {
               GFX.S[cell + 1] = colour;
               if (x != 255)
                  GFX.S[cell + 2] = blend(k, GFX.ClipColors ? 0 : subs[cell + 2], palette[0], subz[cell]);
               if (x == 0)
                  GFX.S[cell] = blend(k, GFX.ClipColors ? 0 : subs[cell], palette[0], subz[cell]);
            }
            else
               for (c = 0; c < wide; c++)
                  GFX.S[cell + c] = colour;
         }
      target(2);
      (shape == 4 ? Renderers_DrawBackdrop16Normal4x1 : shape == 2 ? Renderers_DrawBackdrop16Normal2x1
            : Renderers_DrawBackdrop16Hires)[k](regs.StartY * T_PPL, left, right);
      if (differ())
      {
         printf("wide backdrop FAIL: shape %u, kind %u, round %u, %u to %u\n", (unsigned) shape, k, round, (unsigned) left, (unsigned) right);
         return 1;
      }
   }
   regs.StartY = regs.EndY = 0;
   printf("wide backdrop ok, %u spans\n", (unsigned) T_ROUNDS);
   return 0;
}

/* Every table of Mode 7 renderers, and what it does. */
struct m7_family
{
   void (**fn)(uint32_t, uint32_t, int);
   const char *name;
   int by;       /* places in the map for each pixel */
   int bg2;
   int mosaic;
   int shape;    /* 1, 2 and 4: pixels of the frame for each; 3: hires */
   int blended;
};

#define M7F(NAME, BY, BG2, MOSAIC, SHAPE, BLENDED) { Renderers_DrawMode7##NAME, #NAME, BY, BG2, MOSAIC, SHAPE, BLENDED }
static const struct m7_family m7_families[] =
{
   M7F(BG1Normal1x1, 1, 0, 0, 1, 0),       M7F(BG2Normal1x1, 1, 1, 0, 1, 0),
   M7F(BG1Normal2x1, 1, 0, 0, 2, 0),       M7F(BG2Normal2x1, 1, 1, 0, 2, 0),
   M7F(BG1Hires, 1, 0, 0, 3, 0),           M7F(BG2Hires, 1, 1, 0, 3, 0),
   M7F(MosaicBG1Normal1x1, 1, 0, 1, 1, 0), M7F(MosaicBG2Normal1x1, 1, 1, 1, 1, 0),
   M7F(MosaicBG1Normal2x1, 1, 0, 1, 2, 0), M7F(MosaicBG2Normal2x1, 1, 1, 1, 2, 0),
   M7F(MosaicBG1Hires, 1, 0, 1, 3, 0),     M7F(MosaicBG2Hires, 1, 1, 1, 3, 0),
   M7F(BG1Normal4x1, 1, 0, 0, 4, 0),       M7F(BG2Normal4x1, 1, 1, 0, 4, 0),
   M7F(MosaicBG1Normal4x1, 1, 0, 1, 4, 0), M7F(MosaicBG2Normal4x1, 1, 1, 1, 4, 0),
   M7F(BG1HRNormal1x1, 2, 0, 0, 1, 0),     M7F(BG2HRNormal1x1, 2, 1, 0, 1, 0),
   M7F(BG1HR4XNormal1x1, 4, 0, 0, 1, 0),   M7F(BG2HR4XNormal1x1, 4, 1, 0, 1, 0),
   M7F(BG1BL1XNormal1x1, 1, 0, 0, 1, 1),   M7F(BG2BL1XNormal1x1, 1, 1, 0, 1, 1),
   M7F(BG1BLNormal1x1, 2, 0, 0, 1, 1),     M7F(BG2BLNormal1x1, 2, 1, 0, 1, 1),
   M7F(BG1BL4XNormal1x1, 4, 0, 0, 1, 1),   M7F(BG2BL4XNormal1x1, 4, 1, 0, 1, 1)
};

/* The pixel at a place in the map, or in its first tile if that is all there is. */
static uint8_t mode7_pixel(int x, int y, int fill)
{
   const unsigned tile = fill ? 0 : Memory.VRAM[(((y & 0x3ff) >> 3) * 128 + ((x & 0x3ff) >> 3)) * 2];

   return Memory.VRAM[(tile * 64 + (y & 7) * 8 + (x & 7)) * 2 + 1];
}

/* What the bilinear filter makes of a place.  -1 is nothing at all. */
static int mode7_filter(const uint8_t p[4], unsigned xf, unsigned yf, int smooth)
{
   const unsigned w[4] = { (256 - xf) * (256 - yf), xf * (256 - yf), (256 - xf) * yf, xf * yf };
   const unsigned all  = p[0] && p[1] && p[2] && p[3];
   unsigned c[4][3], i, k, sum[3] = { 0, 0, 0 }, over = 0, far = 0, rows = 2;
   const uint16_t *pal = GFX.ScreenColors;

   for (i = 0; i < 4; i++)
   {
      c[i][0] = pal[p[i]] >> 11;
      c[i][1] = (pal[p[i]] >> 6) & 31;
      c[i][2] = pal[p[i]] & 31;
   }
   for (k = 0; k < 3; k++)
      far += abs((int) c[0][k] - (int) c[2][k]) + abs((int) c[1][k] - (int) c[3][k]);
   /* rows that have nothing to do with each other are not blended, unless some of
    * it is transparent */
   if (!smooth || (all && far > 24))
      rows = 1;
   if (all && p[0] == p[1] && (rows == 1 || (p[0] == p[2] && p[0] == p[3])))
      return pal[p[0]];
   if (p[0] && p[0] == p[1] && p[0] == p[2] && p[0] == p[3])
      return pal[p[0]];
   for (i = 0; i < rows * 2; i++)
   {
      const unsigned v = !p[i] ? 0 : rows == 2 ? w[i] : (i ? xf : 256 - xf);

      over += v;
      for (k = 0; k < 3; k++)
         sum[k] += v * c[i][k];
   }
   if (!over)
      return -1;
   return (int) (((sum[0] / over) << 11) | ((sum[1] / over) << 6) | (sum[2] / over));
}

static void mode7_put(uint32_t at, unsigned kind, uint16_t c)
{
   GFX.S[at] = blend(kind, c, subs[at], subz[at]);
}

/* Mode 7 by the register's formula, for each pixel on its own. */
static void mode7_reference(const struct m7_family *f, uint32_t left, uint32_t right, int depths, unsigned kind)
{
   const int wide = (f->mosaic && regs.BGMosaic[f->bg2]) ? regs.Mosaic : 1;
   const int high = (f->mosaic && regs.BGMosaic[0]) ? regs.Mosaic : 1;
   const int by   = f->by;
   uint32_t line, n;

   for (line = regs.StartY; line <= regs.EndY; line++)
   {
      /* the first line and column of the block */
      const int top = (int) line - (int) (line - regs.MosaicStart) % high;
      const uint32_t Offset = line * regs.PPL;
      const struct SLineMatrixData *l = &LineMatrixData[top];
      const int cx = M7_SEXT_13(l->CentreX), cy = M7_SEXT_13(l->CentreY);
      const int y  = (regs.Mode7VFlip ? 255 - (top + 1) : top + 1) & 0xff;
      int xx = M7_SEXT_13(l->M7HOFS) - cx, yy = M7_SEXT_13(l->M7VOFS) - cy;

      xx = CLIP_10_BIT_SIGNED(xx);
      yy = CLIP_10_BIT_SIGNED(yy);
      for (n = left * by; n < right * by; n++)
      {
         const int x = (int) n / by, sub = (int) n % by;
         const int from = (int) left - (int) left % wide;
         const int to   = ((int) right + wide - 1) / wide * wide;
         const int step = x - x % wide - from;
         /* flipped, the window is gone through from its other end */
         const int at = regs.Mode7HFlip ? to - 1 - step : from + step;
         const int way = regs.Mode7HFlip ? -1 : 1;
         const int a = l->MatrixA * at + ((l->MatrixA * xx) & ~63) + ((l->MatrixB * y) & ~63)
               + ((l->MatrixB * yy) & ~63) + cx * 256 + sub * (way * l->MatrixA / by);
         const int c = l->MatrixC * at + ((l->MatrixC * xx) & ~63) + ((l->MatrixD * y) & ~63)
               + ((l->MatrixD * yy) & ~63) + cy * 256 + sub * (way * l->MatrixC / by);
         const int px = a >> 8, py = c >> 8;
         const int outside = regs.Mode7Repeat && ((px | py) & ~0x3ff) != 0;
         const uint8_t raw = mode7_pixel(px, py, outside);
         const uint8_t mask = f->bg2 ? 0x7f : 0xff;
         const uint8_t z = (uint8_t) (depths + (!f->bg2 ? 7 : (raw & 0x80) ? 11 : 3));
         const uint32_t cell = Offset + n * (f->shape == 1 ? 1 : 2);
         const uint8_t Pix = raw & mask;

         if (outside && regs.Mode7Repeat != 3)
            continue;
         if (f->shape == 4)
         {
            /* each of the four by what is there */
            uint32_t i;

            for (i = Offset + n * 4; Pix && i < Offset + n * 4 + 4; i++)
               if (z > GFX.DB[i])
               {
                  mode7_put(i, kind, GFX.ScreenColors[Pix]);
                  GFX.DB[i] = z;
               }
            continue;
         }
         if (z <= GFX.DB[cell])
            continue;
         if (f->blended)
         {
            uint8_t p[4];
            int colour;

            p[0] = Pix;
            p[1] = mode7_pixel(px + 1, py, outside) & mask;
            p[2] = mode7_pixel(px, py + 1, outside) & mask;
            p[3] = mode7_pixel(px + 1, py + 1, outside) & mask;
            colour = mode7_filter(p, a & 255, c & 255, Settings.Mode7HiresBilinear == 2);
            if (colour < 0)
               continue;
            mode7_put(cell, kind, (uint16_t) colour);
         }
         else if (!Pix)
            continue;
         else if (f->shape == 3)
         {
            const uint16_t real = GFX.RealScreenColors[Pix];

            GFX.S[cell + 1] = blend(kind, GFX.ScreenColors[Pix], subs[cell], subz[cell]);
            if (n != 255)
               GFX.S[cell + 2] = blend(kind, GFX.ClipColors ? 0 : subs[cell + 2], real, subz[cell]);
            if (n == 0)
               GFX.S[cell] = blend(kind, GFX.ClipColors ? 0 : subs[cell], real, subz[cell]);
         }
         else
         {
            mode7_put(cell, kind, GFX.ScreenColors[Pix]);
            if (f->shape == 2)
               GFX.S[cell + 1] = GFX.S[cell];
         }
         GFX.DB[cell] = z;
         if (f->shape != 1)
            GFX.DB[cell + 1] = z;
      }
   }
}

/* What the smooth filter divides by the weight that is there, for every weight and
 * the values on either side of where the quotient changes. */
static int test_mode7_quotient(void)
{
#if defined(TILE_HAVE_SIMD)
   uint32_t w, k, i;

   for (w = 1; w <= 65536; w++)
      for (k = 0; k < 32; k += 4)
      {
         uint16_t top[8], bot[8], out[8];
         uint32_t v[8];

         for (i = 0; i < 8; i++)
         {
            v[i]   = (k + i / 2) * w;
            v[i]  -= (v[i] && (i & 1)) ? 1 : 0;
            top[i] = (uint16_t) (v[i] >> 8);
            bot[i] = (uint16_t) (v[i] & 0xff);
         }
         {
#if defined(TILE_HAVE_SSE2)
            const __m128 over = _mm_div_ps(_mm_set1_ps(1.0f), _mm_set1_ps((float) w));

            _mm_storeu_si128((__m128i *) out, tile_mode7_part_sse2(_mm_loadu_si128((const __m128i *) top),
                  _mm_loadu_si128((const __m128i *) bot), _mm_set1_epi16(256), _mm_set1_epi16(1), over, over));
#else
            const uint32x4_t by = vdupq_n_u32(w);
            const float32x4_t over = vrecpeq_f32(vcvtq_f32_u32(by));

            vst1q_u16(out, tile_mode7_part_neon(vld1q_u16(top), vld1q_u16(bot), vdupq_n_u16(256), vdupq_n_u16(1), by, by, over, over));
#endif
         }
         for (i = 0; i < 8; i++)
            if (out[i] != v[i] / w)
            {
               printf("mode 7 quotient FAIL: %u by %u is %u\n", (unsigned) v[i], (unsigned) w, (unsigned) out[i]);
               return 1;
            }
      }
   printf("mode 7 quotient ok\n");
#endif
   return 0;
}

/* The rows that a picture with twice the lines has between the others, against a
 * channel at a time; also to where the lower of the two is. */
static int test_average(void)
{
   static uint16_t row[2][1100], out[1100 + 8];
   uint32_t round, k;

   for (round = 0; round < 20000; round++)
   {
      const uint32_t n = rnd() % 1025, at = rnd() & 7;
      const int over = rnd() & 1;
      uint16_t *to = over ? &row[1][at] : &out[at];
      uint16_t want[1100];

      for (k = 0; k < 1100; k++)
      {
         row[0][k] = (uint16_t) rnd();
         row[1][k] = (uint16_t) rnd();
      }
      for (k = 0; k < n; k++)
      {
         const unsigned a = row[0][at + k], b = row[1][at + k];

         want[k] = (uint16_t) (((((a >> 11) + (b >> 11)) >> 1) << 11)
            | (((((a >> 5) & 63) + ((b >> 5) & 63)) >> 1) << 5)
            | (((a & 31) + (b & 31)) >> 1));
      }
      want[n] = to[n];
      S9xAverageRows(to, &row[0][at], &row[1][at], n);
      if (memcmp(to, want, (n + 1) * sizeof(uint16_t)))
      {
         printf("average: differs, %u pixels\n", (unsigned) n);
         return 1;
      }
   }
   printf("average ok, %u rows\n", (unsigned) round);
   return 0;
}

/* The matrix is anything, or like a floor's or a turned picture's, so that lines
 * are in the map, pass through a corner of it, or miss it on either side.  VRAM
 * is written to in between, as the game would. */
static int test_mode7(uint16_t *palette)
{
   static uint8_t vram[0x10000];
   const struct m7_family *family;
   unsigned round, i, k;

   Memory.VRAM = vram;
   memset(S9xMode7Stale, TRUE, sizeof(S9xMode7Stale));
   for (round = 0; round < 2 * T_ROUNDS; round++)
   {
      const uint32_t left = (rnd() & 1) ? 0 : rnd() % 256;
      const uint32_t right = (rnd() & 1) ? 256 : left + rnd() % (257 - left);
      const int depths = (rnd() & 1) ? 32 : 0;
      const int range = 1 << (4 + rnd() % 12);

      if ((round % 64) == 0)
      {
         for (i = 0; i < 256; i++)
            palette[i] = (uint16_t) rnd();
         k = rnd() & 0x1f;
         for (i = 0; i < 64; i++)
            brightness_cap[i] = (uint8_t) (i < k ? i : k);
         k = rnd() & 3;
         for (i = 0; i < 0x10000; i++)
            vram[i] = (uint8_t) ((rnd() & 3) < k ? 0 : rnd());
         memset(S9xMode7Stale, TRUE, sizeof(S9xMode7Stale));
      }
      for (i = (rnd() & 3) ? 0 : rnd() % 20; i; i--)
      {
         k       = rnd() & 0xffff;
         vram[k] = (uint8_t) rnd();
         S9xMode7Stale[k >> 10] = TRUE;
      }

      regs.StartY      = rnd() % 4;
      regs.EndY        = regs.StartY + rnd() % 4;
      regs.Mode7HFlip  = rnd() & 1;
      regs.Mode7VFlip  = rnd() & 1;
      regs.Mode7Repeat = rnd() & 3;
      for (i = 0; i < 8; i++)
      {
         struct SLineMatrixData *l = &LineMatrixData[i];

         l->MatrixA = (short) (rnd() % (2 * range) - range);
         l->MatrixB = (short) (rnd() % (2 * range) - range);
         l->MatrixC = (short) ((rnd() & 1) ? 0 : rnd() % (2 * range) - range);
         /* a line that is as it is in the map, or not far from it */
         if (!l->MatrixC && (rnd() & 1))
         {
            static const short plain[] = { 256, 256, 256, -256, 128, 255, 257, 511, 512, 513, -512, -513, 0 };

            l->MatrixA = plain[rnd() % (sizeof(plain) / sizeof(plain[0]))];
         }
         l->MatrixD = (short) (rnd() % (2 * range) - range);
         if (!(rnd() & 7))
            l->MatrixA = 0;
         /* by whole pixels, so that one is at the very edge of the map */
         if (!(rnd() & 3))
         {
            l->MatrixA &= ~255;
            l->MatrixB &= ~255;
            l->MatrixC &= ~255;
            l->MatrixD &= ~255;
         }
         l->CentreX = (short) rnd();
         l->CentreY = (short) rnd();
         /* and all of a line in one column, by the edges */
         if (!(rnd() & 15))
         {
            l->MatrixA = l->MatrixB = 0;
            l->CentreX = (short) ((rnd() & 1) * 1024 - (rnd() & 1));
         }
         l->M7HOFS  = (short) ((rnd() & 1) ? rnd() : l->CentreX + rnd() % 1024);
         l->M7VOFS  = (short) ((rnd() & 1) ? rnd() : l->CentreY + rnd() % 1024);
      }
      /* a picture that is stretched: a line is the one before it, or in the same row
         of the map, or only one thing about it is not the same */
      if (rnd() & 1)
      {
         /* turned about where the line begins, so that this stays where it is */
         if (rnd() & 1)
         {
            LineMatrixData[0].M7HOFS = LineMatrixData[0].CentreX = (short) (rnd() % 1024);
            LineMatrixData[0].M7VOFS = LineMatrixData[0].CentreY = (short) (rnd() % 1024);
            if (!(rnd() & 7))
            {
               /* one pixel, the first of the map */
               memset(&LineMatrixData[0], 0, sizeof(LineMatrixData[0]));
               regs.StartY = 0;
            }
         }
         for (i = 1; i < 8; i++)
         {
            struct SLineMatrixData *l = &LineMatrixData[i];

            if (!(rnd() & 7))
               continue;
            *l = l[-1];
            if (rnd() & 3)
            {
               l->MatrixB = 0;
               l->MatrixD = (short) (rnd() % 160);
            }
            switch (rnd() & 15)
            {
               case 0: l->MatrixA++; break;
               case 1: l->MatrixC = (short) (rnd() % 64); break;
               case 2: l->M7HOFS++; break;
               case 3: l->M7VOFS++; break;
               case 4: l->MatrixB += 64; break;
               default: break;
            }
         }
      }
      regs.MosaicStart = (uint8_t) (rnd() % (regs.StartY + 1));
      regs.Mosaic      = (uint8_t) (1 + rnd() % 16);
      regs.BGMosaic[0] = rnd() & 1;
      regs.BGMosaic[1] = rnd() & 1;
      Settings.Mode7HiresBilinear = 1 + (rnd() & 1);
      family           = &m7_families[round % (sizeof(m7_families) / sizeof(m7_families[0]))];

      GFX.ClipColors       = 0;
      GFX.ScreenColors     = palette;
      GFX.RealScreenColors = palette;
      GFX.FixedColour      = (uint16_t) (rnd() & ~0x0020);
      k                    = rnd() % 9;
      if (!(rnd() & 3))
      {
         GFX.ClipColors   = 1;
         GFX.ScreenColors = BlackColourMap;
      }

      target(1);
      mode7_reference(family, left, right, depths, k);
      target(2);
      S9xMode7DeinterleaveVRAM();
      /* so that lines are taken from the picture of the map, also where that is
         made right then, or there is only a part of it and no more is made */
      Mode7ImageCredit = (rnd() & 3) ? M7_SAVED : (int32_t) (rnd() % (4 * M7_SQUARE));
      family->fn[k](left, right, depths);

      if (differ())
      {
         printf("mode 7 FAIL: %s, kind %u, round %u, %u to %u, repeat %u, flips %u %u\n", family->name, k, round,
               (unsigned) left, (unsigned) right, (unsigned) regs.Mode7Repeat,
               (unsigned) regs.Mode7HFlip, (unsigned) regs.Mode7VFlip);
         return 1;
      }
   }

   regs.StartY = regs.EndY = 0;
   printf("mode 7 ok, %u pictures\n", (unsigned) 2 * T_ROUNDS);
   return 0;
}

int main(void)
{
   static uint16_t halves[0x10000];
   uint16_t *palette;
   unsigned i;
   int failed;

   /* On the heap, so a sanitizer build sees a read past its end. */
   if (!(palette = (uint16_t*)malloc(256 * sizeof(*palette))))
      return 1;

   S9xCurRenderRegs  = &regs;
   regs.ScreenColors = palette;
   regs.PPL          = T_PPL;
   regs.RealPPL      = T_PPL;
   GFX.SubScreen     = subs;
   GFX.SubZBuffer    = subz;

   for (i = 0; i < T_CELLS; i++)
   {
      /* Mostly the depths a frame holds, and every byte value too. */
      depth[0][i]  = (uint8_t) ((rnd() & 3) ? rnd() & 0x2f : rnd());
      subz[i]      = (uint8_t) rnd();
      pixels[0][i] = (uint16_t) rnd();
      subs[i]      = (uint16_t) rnd();
   }

   /* Rows with the subscreen everywhere or nowhere, and some with both. */
   for (i = 0; i < T_CELLS; i++)
      if ((i >> 6) % 3)
         subz[i] = (uint8_t) ((subz[i] & ~0x20) | ((i >> 6) % 3 == 1 ? 0x20 : 0));

   for (i = 0; i < 256; i++)
      palette[i] = (uint16_t) rnd();

   for (i = 0; i < 0x10000; i++)
   {
      const uint32_t r = i >> 11, g = (i >> 5) & MAX_GREEN, b = i & 0x1f;

      halves[i] = (uint16_t) BUILD_PIXEL2((r & 0x10) ? r & 0x0f : 0,
            (g & GREEN_HI_BIT) ? g & ~GREEN_HI_BIT : 0, (b & 0x10) ? b & 0x0f : 0);
   }
   GFX.ZERO = halves;

   failed = test_backdrop(palette);
   if (!failed)
      failed = test_backdrop_1x1(palette);
   if (!failed)
      failed = test_blank_half();
   if (!failed)
      failed = test_mosaic_edge();
   if (!failed)
      failed = test_clipped(palette);
   if (!failed)
      failed = test_wide(palette);
   if (!failed)
      failed = test_mode7(palette);
   if (!failed)
      failed = test_mode7_quotient();
   if (!failed)
      failed = test_average();
#if defined(TILE_HAVE_X86_TIERS)
   if (!failed)
      failed = test_tiers(palette);
#else
   printf("no run-time selected renderers in this build\n");
#endif

   free(palette);
   return failed;
}
