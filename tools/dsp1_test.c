/* Regression test for the DSP-1 maths.
 *
 * Runs a generated DSP-1 LoROM that sends every DSP-1 maths command,
 * with operands that take the normalize, projection, target and radius
 * paths through negative and full-range values, and stores the results
 * in WRAM. The last command is read once more than it returns, and the
 * data register then reads $80, as on the DSP-1. A generated sweep of
 * projections follows, from full-range and near operands, which covers
 * the projection's normalize and saturate paths. Their digest must match
 * the known one: the results are
 * bit-exact with the DSP-1, so any change to them is a regression. Built
 * with -fsanitize=undefined it also catches shifts of negative values
 * and signed overflow in those paths.
 *
 *   cc -std=c89 -O2 -o dsp1_test tools/dsp1_test.c -ldl \
 *      -Ilibretro/libretro-common/include
 *   ./dsp1_test ./snes9x2010_libretro.so
 *
 * Run it against a core built with UBSan as well:
 *   make CC="gcc -fsanitize=undefined -fno-sanitize-recover=all" \
 *      LD="gcc -fsanitize=undefined" */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include "libretro.h"

#define ROM_SIZE      0x40000
#define SCRIPT        0x1000      /* ROM offset of the script, at $9000 */
#define RESULTS       0x0200      /* WRAM */
#define RESULT_COUNT  0x0100      /* WRAM, 16-bit */
#define FRAMES        8
#define SWEEP_SETS    8           /* parameter sets in the projection sweep */
#define SWEEP_POINTS  24          /* projections per set */

/* Digest and length of the results the DSP-1 returns for the script */
#define EXPECT_COUNT  1497
#define EXPECT_DIGEST 0xdfe29009UL

static struct
{
   void   (*set_environment)(retro_environment_t);
   void   (*set_video_refresh)(retro_video_refresh_t);
   void   (*set_audio_sample)(retro_audio_sample_t);
   void   (*set_audio_sample_batch)(retro_audio_sample_batch_t);
   void   (*set_input_poll)(retro_input_poll_t);
   void   (*set_input_state)(retro_input_state_t);
   void   (*init)(void);
   void   (*deinit)(void);
   bool   (*load_game)(const struct retro_game_info*);
   void   (*unload_game)(void);
   void   (*run)(void);
   void  *(*get_memory_data)(unsigned);
} core;

static bool env_cb(unsigned cmd, void *data)
{
   (void)data;
   return cmd == RETRO_ENVIRONMENT_SET_PIXEL_FORMAT;
}

static void video_cb(const void *data, unsigned width, unsigned height,
      size_t pitch)
{
   (void)data; (void)width; (void)height; (void)pitch;
}

static void audio_cb(int16_t left, int16_t right)
{
   (void)left; (void)right;
}

static size_t audio_batch_cb(const int16_t *data, size_t frames)
{
   (void)data;
   return frames;
}

static void input_poll_cb(void) { }

static int16_t input_state_cb(unsigned port, unsigned device,
      unsigned index, unsigned id)
{
   (void)port; (void)device; (void)index; (void)id;
   return 0;
}

/* dlsym() hands back an object pointer; C89 has no cast from it to a
 * function pointer, so store it through the pointer's own bytes. */
static void core_sym(void *lib, const char *name, void *dst)
{
#ifdef _WIN32
   FARPROC sym = GetProcAddress((HMODULE)lib, name);
#else
   void *sym   = dlsym(lib, name);
#endif
   if (!sym)
   {
      printf("missing symbol %s\n", name);
      exit(1);
   }
   memcpy(dst, &sym, sizeof(sym));
}

#define CORE_SYM(field, name) core_sym(lib, name, &core.field);

static void core_open(const char *path)
{
#ifdef _WIN32
   void *lib = (void*)LoadLibraryA(path);
#else
   void *lib = dlopen(path, RTLD_NOW);
#endif
   if (!lib)
   {
      printf("cannot load %s\n", path);
      exit(1);
   }
   CORE_SYM(set_environment,        "retro_set_environment")
   CORE_SYM(set_video_refresh,      "retro_set_video_refresh")
   CORE_SYM(set_audio_sample,       "retro_set_audio_sample")
   CORE_SYM(set_audio_sample_batch, "retro_set_audio_sample_batch")
   CORE_SYM(set_input_poll,         "retro_set_input_poll")
   CORE_SYM(set_input_state,        "retro_set_input_state")
   CORE_SYM(init,                   "retro_init")
   CORE_SYM(deinit,                 "retro_deinit")
   CORE_SYM(load_game,              "retro_load_game")
   CORE_SYM(unload_game,            "retro_unload_game")
   CORE_SYM(run,                    "retro_run")
   CORE_SYM(get_memory_data,        "retro_get_memory_data")
}

/* Each command: its byte, its parameter words, how many result bytes to
 * read back. */
typedef struct
{
   unsigned char cmd;
   unsigned char nparams;
   unsigned char nread;
   unsigned short params[7];
} dsp1_cmd;

static const dsp1_cmd script[] = {
   { 0x00, 2, 2, { 0x4000, 0x1234 } },                     /* multiply    */
   { 0x00, 2, 2, { 0x8000, 0x7fff } },
   { 0x10, 2, 4, { 0x2000, 0x0003 } },                     /* inverse     */
   { 0x10, 2, 4, { 0xc123, 0xfffd } },
   { 0x04, 2, 4, { 0x1000, 0x0800 } },                     /* sin/cos     */
   { 0x08, 3, 4, { 0x0100, 0x0200, 0x0300 } },             /* radius      */
   { 0x08, 3, 4, { 0x7fff, 0x7fff, 0x7fff } },
   { 0x08, 3, 4, { 0x8000, 0x8000, 0x8000 } },
   { 0x18, 4, 2, { 0x0100, 0x0200, 0x0300, 0x0400 } },     /* range       */
   { 0x28, 3, 2, { 0x0123, 0x0456, 0x0789 } },             /* distance    */
   { 0x28, 3, 2, { 0xc000, 0x9000, 0x8800 } },
   { 0x0C, 3, 4, { 0x2000, 0x0100, 0x0200 } },             /* 2D rotate   */
   { 0x1C, 6, 6, { 0x1000, 0x2000, 0x3000, 0x0100, 0x0200, 0x0300 } },
   { 0x01, 4, 0, { 0x4000, 0x1000, 0x2000, 0x3000 } },     /* attitude A  */
   { 0x11, 4, 0, { 0x3000, 0x0800, 0x1800, 0x2800 } },     /* attitude B  */
   { 0x21, 4, 0, { 0x2000, 0x0400, 0x1400, 0x2400 } },     /* attitude C  */
   { 0x0D, 3, 6, { 0x0100, 0x0200, 0x0300 } },             /* objective   */
   { 0x1D, 3, 6, { 0x0300, 0x0200, 0x0100 } },
   { 0x2D, 3, 6, { 0x0200, 0x0100, 0x0300 } },
   { 0x03, 3, 6, { 0x0100, 0x0200, 0x0300 } },             /* subjective  */
   { 0x13, 3, 6, { 0x0300, 0x0200, 0x0100 } },
   { 0x23, 3, 6, { 0x0200, 0x0100, 0x0300 } },
   { 0x0B, 3, 2, { 0x0100, 0x0200, 0x0300 } },             /* scalar      */
   { 0x1B, 3, 2, { 0x0300, 0x0200, 0x0100 } },
   { 0x2B, 3, 2, { 0x0200, 0x0100, 0x0300 } },
   { 0x14, 6, 6, { 0x1000, 0x0800, 0x0400, 0x0100, 0x0200, 0x0300 } },
   /* projection parameters, then the commands that use them */
   { 0x02, 7, 8, { 0x0400, 0x0300, 0x0080, 0x0040, 0x0100, 0x2000, 0x1000 } },
   { 0x06, 3, 6, { 0x0100, 0x0200, 0x0040 } },             /* project     */
   { 0x06, 3, 6, { 0xff00, 0xfe00, 0xffc0 } },
   { 0x06, 3, 6, { 0x8000, 0x7fff, 0x8000 } },
   { 0x0E, 2, 4, { 0x0010, 0x0020 } },                     /* target      */
   { 0x0E, 2, 4, { 0xff80, 0xff90 } },
   { 0x0A, 1, 16, { 0x0040 } },                            /* raster x2   */
   { 0x02, 7, 8, { 0xfc00, 0x0300, 0xff80, 0x0040, 0x0100, 0xe000, 0x3800 } },
   { 0x06, 3, 6, { 0x0100, 0xfe00, 0x0040 } },
   { 0x0E, 2, 4, { 0xffe0, 0x0050 } },
   { 0x0A, 1, 16, { 0xffc0 } },
   /* zenith beyond the clip limit, objects behind the viewer */
   { 0x02, 7, 8, { 0x0000, 0x0000, 0x0100, 0x0100, 0x0400, 0x0000, 0xc000 } },
   { 0x06, 3, 6, { 0x0000, 0x0000, 0x7f00 } },
   { 0x06, 3, 6, { 0x0000, 0x0000, 0x8100 } },
   { 0x06, 3, 6, { 0x7000, 0x9000, 0x0000 } },
   { 0x02, 7, 8, { 0x0100, 0x0100, 0x0100, 0x0080, 0x0080, 0x8000, 0x4000 } },
   { 0x06, 3, 6, { 0xf000, 0x1000, 0x8000 } },
   /* a projected coordinate that truncates to zero, one that saturates
    * with the exponent past 16, and a dot product of -1 */
   { 0x02, 7, 8, { 0x6b40, 0x4e27, 0xf5d8, 0x00e8, 0x0281, 0x5536, 0xadb1 } },
   { 0x06, 3, 6, { 0xa292, 0x8167, 0x7acb } },
   { 0x06, 3, 6, { 0xb08f, 0xe30a, 0xd06c } },
   { 0x02, 7, 8, { 0x62e4, 0xe270, 0xe38a, 0x020e, 0x0198, 0x720d, 0xcda7 } },
   { 0x06, 3, 6, { 0xfeac, 0xfe6e, 0xfebf } },
   { 0x02, 7, 8, { 0x078c, 0x1efc, 0x1cf3, 0x02c7, 0x002a, 0xbb3b, 0xc40a } },
   { 0x06, 3, 6, { 0xfe90, 0x00d6, 0x0111 } },
   { 0x02, 7, 8, { 0x1e50, 0x0750, 0xc4ee, 0x1c16, 0x5962, 0xb079, 0x665c } },
   { 0x06, 3, 6, { 0x00f6, 0x0074, 0xfec4 } },
   /* one read past the result: the data register then reads $80 */
   { 0x00, 2, 3, { 0x4000, 0x1234 } },
};

static unsigned char *emit_cmd(unsigned char *s, unsigned char cmd,
      unsigned nparams, const unsigned short *params, unsigned nread,
      unsigned *reads)
{
   unsigned j;

   *s++ = 0;
   *s++ = cmd;
   for (j = 0; j < nparams; j++)
   {
      *s++ = 0;
      *s++ = (unsigned char)(params[j] & 0xFF);
      *s++ = 0;
      *s++ = (unsigned char)(params[j] >> 8);
   }
   for (j = 0; j < nread; j++)
   {
      *s++ = 2;
      *s++ = 0;
   }
   *reads += nread;
   /* The raster keeps returning lines until a write ends it */
   if (cmd == 0x0A)
      for (j = 0; j < 8; j++)
      {
         *s++ = 0;
         *s++ = 0;
      }
   return s;
}

static unsigned long sweep_seed = 12345UL;

static unsigned short sweep_rand(void)
{
   sweep_seed = (sweep_seed * 1103515245UL + 12345UL) & 0xFFFFFFFFUL;
   return (unsigned short)(sweep_seed >> 8);
}

/* LoROM image with a DSP-1 (map $20, type $03). The program runs the
 * script: kind 0 writes a byte to the DSP-1 data register at $30:8000,
 * kind 2 reads one into WRAM, $FF ends it. */
static unsigned rom_build(unsigned char *rom)
{
   static const unsigned char prog[0x32] = {
      0x78,                         /* SEI                */
      0x18, 0xFB,                   /* CLC : XCE          */
      0xC2, 0x10,                   /* REP #$10           */
      0xE2, 0x20,                   /* SEP #$20           */
      0xA2, 0x00, 0x00,             /* LDX #$0000         */
      0xA0, 0x00, 0x00,             /* LDY #$0000         */
      0xBD, 0x00, 0x90,             /* loop: LDA $9000,X  */
      0xC9, 0xFF,                   /* CMP #$FF           */
      0xF0, 0x19,                   /* BEQ done           */
      0xC9, 0x02,                   /* CMP #$02           */
      0xF0, 0x09,                   /* BEQ read           */
      0xBD, 0x01, 0x90,             /* LDA $9001,X        */
      0x8F, 0x00, 0x80, 0x30,       /* STA $308000        */
      0x80, 0x08,                   /* BRA next           */
      0xAF, 0x00, 0x80, 0x30,       /* read: LDA $308000  */
      0x99, 0x00, 0x02,             /* STA $0200,Y        */
      0xC8,                         /* INY                */
      0xE8, 0xE8,                   /* next: INX : INX    */
      0x80, 0xE0,                   /* BRA loop           */
      0x8C, 0x00, 0x01,             /* done: STY $0100    */
      0x80, 0xFE                    /* BRA done+3         */
   };
   unsigned char *hdr = rom + 0x7FC0;
   unsigned char *s   = rom + SCRIPT;
   unsigned reads     = 0;
   unsigned sum       = 0;
   unsigned last      = sizeof(script) / sizeof(script[0]) - 1;
   unsigned i, j;

   memset(rom, 0xFF, ROM_SIZE);
   memcpy(rom, prog, sizeof(prog));
   /* The script's last command, the read past the result, goes last */
   for (i = 0; i < last; i++)
      s = emit_cmd(s, script[i].cmd, script[i].nparams, script[i].params,
            script[i].nread, &reads);
   for (i = 0; i < SWEEP_SETS; i++)
   {
      unsigned short p[7];

      for (j = 0; j < 7; j++)
         p[j] = sweep_rand();
      /* Every other set: the eye near the origin, with a near clip plane
       * and screen, so near points give small differences */
      if (i & 1)
         for (j = 0; j < 5; j++)
            p[j] &= 0x3FF;
      s = emit_cmd(s, 0x02, 7, p, 8, &reads);
      for (j = 0; j < SWEEP_POINTS; j++)
      {
         unsigned k;

         for (k = 0; k < 3; k++)
         {
            p[k] = sweep_rand();
            /* Every other point: near the origin */
            if (j & 1)
               p[k] = (unsigned short)(p[k] & 0x8000 ? p[k] | 0xFE00 : p[k] & 0x01FF);
         }
         s = emit_cmd(s, 0x06, 3, p, 6, &reads);
      }
   }
   s = emit_cmd(s, script[last].cmd, script[last].nparams,
         script[last].params, script[last].nread, &reads);
   *s++ = 0xFF;
   *s++ = 0;

   memcpy(hdr, "DSP1 TEST            ", 21);
   hdr[0x15] = 0x20;
   hdr[0x16] = 0x03;
   hdr[0x17] = 0x08;
   hdr[0x18] = 0x00;
   hdr[0x19] = 0x01;
   hdr[0x1A] = 0x33;
   hdr[0x1B] = 0x00;
   /* Every vector points at $8000 */
   for (i = 0x7FE0; i < 0x8000; i += 2)
   {
      rom[i]     = 0x00;
      rom[i + 1] = 0x80;
   }
   hdr[0x1C] = 0xFF;
   hdr[0x1D] = 0xFF;
   hdr[0x1E] = 0x00;
   hdr[0x1F] = 0x00;
   for (i = 0; i < ROM_SIZE; i++)
      sum += rom[i];
   sum      &= 0xFFFF;
   hdr[0x1E] = (unsigned char)(sum & 0xFF);
   hdr[0x1F] = (unsigned char)(sum >> 8);
   hdr[0x1C] = (unsigned char)((sum ^ 0xFFFF) & 0xFF);
   hdr[0x1D] = (unsigned char)((sum ^ 0xFFFF) >> 8);
   return reads;
}

int main(int argc, char **argv)
{
   static unsigned char rom[ROM_SIZE];
   struct retro_game_info info;
   const unsigned char *wram;
   unsigned long digest = 2166136261UL;
   unsigned reads, count, i;
   int ok;

   if (argc != 2)
   {
      printf("usage: %s <core library>\n", argv[0]);
      return 2;
   }
   core_open(argv[1]);
   reads = rom_build(rom);

   core.set_environment(env_cb);
   core.init();
   core.set_video_refresh(video_cb);
   core.set_audio_sample(audio_cb);
   core.set_audio_sample_batch(audio_batch_cb);
   core.set_input_poll(input_poll_cb);
   core.set_input_state(input_state_cb);

   memset(&info, 0, sizeof(info));
   info.path = "dsp1_test.sfc";
   info.data = rom;
   info.size = ROM_SIZE;
   if (!core.load_game(&info))
   {
      printf("FAIL: the core rejected the ROM\n");
      return 1;
   }
   for (i = 0; i < FRAMES; i++)
      core.run();

   wram  = (const unsigned char*)core.get_memory_data(RETRO_MEMORY_SYSTEM_RAM);
   count = wram[RESULT_COUNT] | (wram[RESULT_COUNT + 1] << 8);
   for (i = 0; i < count && i < 0x1E00; i++)
      digest = ((digest ^ wram[RESULTS + i]) * 16777619UL) & 0xFFFFFFFFUL;

   ok = count == reads && count == EXPECT_COUNT && digest == EXPECT_DIGEST;
   if (count && wram[RESULTS + count - 1] != 0x80)
   {
      printf("FAIL: a read past the result returned %02x, not 80\n",
            wram[RESULTS + count - 1]);
      ok = 0;
   }
   printf("%s: %u result bytes (expected %u), digest %08lx (expected %08lx)\n",
         ok ? "PASS" : "FAIL", count, (unsigned)EXPECT_COUNT, digest,
         (unsigned long)EXPECT_DIGEST);

   core.unload_game();
   core.deinit();
   return ok ? 0 : 1;
}
