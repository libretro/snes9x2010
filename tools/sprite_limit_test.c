/* sprite_limit_test.c - a scanline draws at most 32 sprites.
 *
 * The object list of a line has 32 entries, and a line that fills it has
 * no end marker: the drawing loop has to stop on the count.  A loop that
 * reads the next entry before it looks at the count reads one past the
 * list, and an optimising compiler may take that read as proof that the
 * count is never reached and drop the test.  The line then goes on with
 * what the next line's data looks like as sprites.  So this has to be
 * built the way the core is, -O2.
 *
 * It includes src/ppu.c to reach the loop, and links the rest of the
 * core.  From the repository root, after a build of the core:
 *
 *   cc -O2 -o sprite_limit_test tools/sprite_limit_test.c \
 *      $(find src filter libretro -name '*.o' ! -name ppu.o) \
 *      -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DHAVE_THREADS -DINLINE=inline -lpthread
 *   ./sprite_limit_test
 *
 * Exits non-zero when a line draws any other number than it holds. */

#include <stdio.h>
#include <string.h>

#include "../src/ppu.c"

static struct SRenderRegs t_regs;
static struct SOBJ        t_obj[128];
static unsigned           t_drawn;

static void count_tile(uint32_t tile, uint32_t offset, uint32_t start, uint32_t lines)
{
   (void)tile; (void)offset; (void)start; (void)lines;
   t_drawn++;
}

static void count_clipped(uint32_t tile, uint32_t offset, uint32_t left,
      uint32_t width, uint32_t start, uint32_t lines)
{
   (void)tile; (void)offset; (void)left; (void)width; (void)start; (void)lines;
   t_drawn++;
}

int main(void)
{
   static const unsigned counts[] = { 0, 1, 31, 32 };
   unsigned i, k, y;
   int failed = 0;

   memset(&t_regs, 0, sizeof(t_regs));
   t_regs.OBJ       = t_obj;
   t_regs.PPL       = 256;
   t_regs.RealPPL   = 256;
   S9xCurRenderRegs = &t_regs;

   GFX.DrawTileNomath        = count_tile;
   GFX.DrawTileMath          = count_tile;
   GFX.DrawClippedTileNomath = count_clipped;
   GFX.DrawClippedTileMath   = count_clipped;

   /* One window over the whole line, drawing on. */
   GFX.Clip                = IPPU.Clip[0];
   GFX.Clip[4].Count       = 1;
   GFX.Clip[4].Left[0]     = 0;
   GFX.Clip[4].Right[0]    = 256;
   GFX.Clip[4].DrawMode[0] = 1;

   /* Small sprites, each inside the window. */
   for (i = 0; i < 128; i++)
   {
      t_obj[i].HPos          = (int16_t)(8 + (i * 7) % 232);
      GFX.OBJWidths[i]       = 8;
      GFX.OBJVisibleTiles[i] = 1;
   }

   for (k = 0; k < sizeof(counts) / sizeof(counts[0]); k++)
   {
      unsigned n = counts[k];

      /* The line under test, and full lines after it for a loop that
       * does not stop to run into. */
      for (y = 0; y < 8; y++)
      {
         unsigned used = y ? 32 : n;

         GFX.OBJLines[y].Tiles = (int16_t)(34 - used);
         for (i = 0; i < 32; i++)
         {
            GFX.OBJLines[y].OBJ[i].Sprite = (int8_t)(i < used ? i : -1);
            GFX.OBJLines[y].OBJ[i].Line   = (uint8_t)(y & 7);
         }
      }

      t_drawn = 0;
      DrawOBJS(0);

      printf("%2u sprites on the line, %u drawn%s\n", n, t_drawn,
            t_drawn == n ? "" : "   FAIL");
      if (t_drawn != n)
         failed = 1;
   }

   return failed;
}
