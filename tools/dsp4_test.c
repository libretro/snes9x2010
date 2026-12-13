/* Regression test for the DSP-4 maths.
 *
 * Runs a generated DSP-4 LoROM that sends the DSP-4 commands Top Gear
 * 3000 uses - multiply, the track, turnoff and polygon projections with
 * and without lighting, and the small helpers - and stores every byte
 * the DSP-4 returns in WRAM. Their digest must match the known one, so
 * any change to the results is caught. The views move left and up
 * between lines, so the interpolation and sign extension take negative
 * values; built with -fsanitize=undefined the test also catches
 * undefined behaviour there.
 *
 *   cc -std=c89 -O2 -o dsp4_test tools/dsp4_test.c -ldl \
 *      -Ilibretro/libretro-common/include
 *   ./dsp4_test ./snes9x2010_libretro.so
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
#define SCRIPT_MAX    0x7000
#define RESULTS       0x10000     /* WRAM, bank $7F */
#define RESULT_COUNT  0x0000      /* WRAM, 16-bit */
#define FRAMES        16

/* Digest and length of what the DSP-4 returns for the script */
#define EXPECT_COUNT  16384
#define EXPECT_DIGEST 0xe188f34eUL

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

static unsigned char *script_at;

/* Script kinds: 0 writes a byte to the DSP-4 data register, 3 reads
 * 512 bytes back into WRAM (more than any command returns; spare reads
 * return $FF), $FF ends the script. */
static void put_byte(unsigned v)
{
   *script_at++ = 0;
   *script_at++ = (unsigned char)(v & 0xFF);
}

static void put_word(unsigned v)
{
   put_byte(v & 0xFF);
   put_byte((v >> 8) & 0xFF);
}

static void put_dword(unsigned long v)
{
   put_word((unsigned)(v & 0xFFFF));
   put_word((unsigned)((v >> 16) & 0xFFFF));
}

static void put_read(void)
{
   *script_at++ = 3;
   *script_at++ = 0;
}

static void put_words(const unsigned short *w, unsigned n)
{
   unsigned i;
   for (i = 0; i < n; i++)
      put_word(w[i]);
}

/* The common head of the track projections (01, 0D, 0F) */
static void put_track(int xenv_word)
{
   put_dword(0x00400000UL);   /* world_y          */
   put_word(0x00C0);          /* poly_bottom      */
   put_word(0x0010);          /* poly_top         */
   put_word(0x0000);          /* poly_cx[1]       */
   put_word(0x00C0);          /* viewport_bottom  */
   put_dword(0x00200000UL);   /* world_x          */
   put_word(0x0080);          /* poly_cx[0]       */
   put_word(0x1000);          /* poly_ptr         */
   put_word(0x0010);          /* world_yofs       */
   put_dword(0xFFFE0000UL);   /* world_dy         */
   put_dword(0xFFFF0000UL);   /* world_dx         */
   put_word(0x4000);          /* distance         */
   put_word(0x0000);
   if (xenv_word)
      put_word(0xFF80);       /* world_xenv       */
   else
      put_dword(0xFFFF8000UL);
   put_word(0xFFF0);          /* world_ddy        */
   put_word(0xFFE0);          /* world_ddx        */
   put_word(0x0008);          /* view_yofsenv     */
}

/* The common head of the turnoff projections (07, 10) */
static void put_turnoff(void)
{
   put_dword(0x00400000UL);   /* world_y          */
   put_word(0x00C0);          /* poly_bottom      */
   put_word(0x0010);          /* poly_top         */
   put_word(0x0000);          /* poly_cx[1]       */
   put_word(0x00C0);          /* viewport_bottom  */
   put_dword(0x00200000UL);   /* world_x          */
   put_word(0x0080);          /* poly_cx[0]       */
   put_word(0x1000);          /* poly_ptr         */
   put_word(0x0010);          /* world_yofs       */
   put_word(0x4000);          /* distance         */
   put_word(0x0020);          /* view_y2          */
   put_word(0xFFF0);          /* view_dy          */
   put_word(0xFFE0);          /* view_x2          */
   put_word(0xFFF8);          /* view_dx          */
   put_word(0x0004);          /* view_yofsenv     */
}

/* Four lighting inputs (distance, colour) of 0F and 10 */
static void put_lighting(void)
{
   static const unsigned short light[4][2] = {
      { 0x7000, 0x7fff }, { 0x4000, 0x1234 },
      { 0x2000, 0x5a5a }, { 0x0800, 0x03e0 }
   };
   unsigned i;
   for (i = 0; i < 4; i++)
   {
      put_words(light[i], 2);
      put_read();
   }
}

static void script_build(unsigned char *s)
{
   static const unsigned short mul[][2] = {
      { 0x8000, 0x8000 }, { 0x7fff, 0x8000 }, { 0x1234, 0xfedc },
      { 0x4000, 0x4000 }
   };
   static const unsigned short op08[] = {
      0x0010, 0x00f0, 0x0010, 0x00f0,          /* right clip        */
      0x0010, 0x00f0, 0x0010, 0x00f0,          /* left clip         */
      0, 0, 0, 0, 0, 0, 0, 0,
      0x0080, 0x0080, 0x0040, 0x0040,          /* poly_cx           */
      0x1000, 0x1100, 0x1200, 0x1300,          /* poly_ptr          */
      0x00c0, 0x00c0, 0x00c0, 0x00c0,          /* poly_bottom       */
      0x0010, 0x0010, 0x0010, 0x0010,          /* poly_top          */
      0, 0, 0, 0,
      0x4000,                                  /* distance          */
      0x0060, 0x0040, 0xffa0, 0x0040,          /* view x/y, 2 lines */
      0x0010, 0xfff0, 0x0020, 0xffe0           /* envelope          */
   };
   static const unsigned short op08_next[] = {
      0x0040, 0x0020, 0xff80, 0x0020,
      0x0008, 0xfff8, 0x0010, 0xfff0
   };
   static const unsigned short op11[4] = { 0x0100, 0xff00, 0x0080, 0xff80 };
   static const unsigned short op0a[3] = { 0x0000, 0x0050, 0x0000 };
   static const unsigned short op0b[3] = { 0x0040, 0x0080, 0x3000 };
   unsigned i;

   script_at = s;

   for (i = 0; i < sizeof(mul) / sizeof(mul[0]); i++)
   {
      put_word(0x0000);
      put_words(mul[i], 2);
      put_read();
   }

   put_word(0x0011);
   put_words(op11, 4);
   put_read();

   put_word(0x000A);
   put_words(op0a, 3);
   put_read();

   put_word(0x000B);
   put_words(op0b, 3);
   put_read();

   /* 01: track, a second line, then a road turnoff line */
   put_word(0x0001);
   put_track(0);
   put_read();
   put_word(0x2000);
   put_word(0xFFF8); put_word(0xFFF0); put_word(0x0004);
   put_read();
   put_word(0x8001);
   put_word(0x1800); put_word(0xFFE0); put_word(0xFFFC);
   put_word(0x1800);
   put_word(0xFFF8); put_word(0xFFF0); put_word(0x0004);
   put_read();
   put_word(0x8000);
   put_read();

   /* 07: turnoff, a second line */
   put_word(0x0007);
   put_turnoff();
   put_read();
   put_word(0x2000);
   put_word(0x0010); put_word(0xFFF8); put_word(0xFFC0);
   put_word(0xFFF0); put_word(0x0002);
   put_read();
   put_word(0x8000);
   put_read();

   /* 08: polygon, a second line */
   put_word(0x0008);
   put_words(op08, sizeof(op08) / sizeof(op08[0]));
   put_read();
   put_word(0x2000);
   put_words(op08_next, sizeof(op08_next) / sizeof(op08_next[0]));
   put_read();
   put_word(0x8000);
   put_read();

   /* 0D: multi-player track, a second line */
   put_word(0x000D);
   put_track(1);
   put_read();
   put_word(0x2000);
   put_word(0xFFF8); put_word(0xFFF0); put_word(0x0004);
   put_read();
   put_word(0x8000);
   put_read();

   /* 0F: track with lighting */
   put_word(0x000F);
   put_word(0x0000);
   put_track(0);
   put_read();
   put_lighting();
   put_word(0x8000);
   put_read();

   /* 10: turnoff with lighting */
   put_word(0x0010);
   put_word(0x0000);
   put_turnoff();
   put_read();
   put_lighting();
   put_word(0x8000);
   put_read();

   *script_at++ = 0xFF;
   *script_at++ = 0;
   if (script_at - s > SCRIPT_MAX)
   {
      printf("script too long\n");
      exit(1);
   }
}

/* LoROM image with a DSP-4 (map $30, type $03). The program runs the
 * script with the data bank at $7F, storing what it reads from $7F:0000
 * on and the byte count at $7E:0000. */
static void rom_build(unsigned char *rom)
{
   static const unsigned char prog[0x52] = {
      0x78,                         /* SEI                    */
      0x18, 0xFB,                   /* CLC : XCE              */
      0xC2, 0x10,                   /* REP #$10               */
      0xE2, 0x20,                   /* SEP #$20               */
      0xA9, 0x7F,                   /* LDA #$7F               */
      0x48, 0xAB,                   /* PHA : PLB              */
      0xA2, 0x00, 0x00,             /* LDX #$0000             */
      0xA0, 0x00, 0x00,             /* LDY #$0000             */
      0xBF, 0x00, 0x90, 0x00,       /* loop: LDA $009000,X    */
      0xC9, 0xFF,                   /* CMP #$FF               */
      0xF0, 0x30,                   /* BEQ done               */
      0xC9, 0x02,                   /* CMP #$02               */
      0xF0, 0x0E,                   /* BEQ read               */
      0xC9, 0x03,                   /* CMP #$03               */
      0xF0, 0x14,                   /* BEQ bulk               */
      0xBF, 0x01, 0x90, 0x00,       /* LDA $009001,X          */
      0x8F, 0x00, 0x80, 0x30,       /* STA $308000            */
      0x80, 0x1A,                   /* BRA next               */
      0xAF, 0x00, 0x80, 0x30,       /* read: LDA $308000      */
      0x99, 0x00, 0x00,             /* STA $0000,Y            */
      0xC8,                         /* INY                    */
      0x80, 0x10,                   /* BRA next               */
      0xDA,                         /* bulk: PHX              */
      0xA2, 0x00, 0x02,             /* LDX #$0200             */
      0xAF, 0x00, 0x80, 0x30,       /* more: LDA $308000      */
      0x99, 0x00, 0x00,             /* STA $0000,Y            */
      0xC8,                         /* INY                    */
      0xCA,                         /* DEX                    */
      0xD0, 0xF5,                   /* BNE more               */
      0xFA,                         /* PLX                    */
      0xE8, 0xE8,                   /* next: INX : INX        */
      0x80, 0xC8,                   /* BRA loop               */
      0xC2, 0x20,                   /* done: REP #$20         */
      0x98,                         /* TYA                    */
      0x8F, 0x00, 0x00, 0x7E,       /* STA $7E0000            */
      0x80, 0xFE                    /* BRA *                  */
   };
   unsigned char *hdr = rom + 0x7FC0;
   unsigned sum       = 0;
   unsigned i;

   memset(rom, 0xFF, ROM_SIZE);
   memcpy(rom, prog, sizeof(prog));
   script_build(rom + SCRIPT);

   memcpy(hdr, "DSP4 TEST            ", 21);
   hdr[0x15] = 0x30;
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
}

int main(int argc, char **argv)
{
   static unsigned char rom[ROM_SIZE];
   struct retro_game_info info;
   const unsigned char *wram;
   unsigned long digest = 2166136261UL;
   unsigned count, i, spare = 0;
   int ok;

   if (argc != 2)
   {
      printf("usage: %s <core library>\n", argv[0]);
      return 2;
   }
   core_open(argv[1]);
   rom_build(rom);

   core.set_environment(env_cb);
   core.init();
   core.set_video_refresh(video_cb);
   core.set_audio_sample(audio_cb);
   core.set_audio_sample_batch(audio_batch_cb);
   core.set_input_poll(input_poll_cb);
   core.set_input_state(input_state_cb);

   memset(&info, 0, sizeof(info));
   info.path = "dsp4_test.sfc";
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
   for (i = 0; i < count; i++)
   {
      digest = ((digest ^ wram[RESULTS + i]) * 16777619UL) & 0xFFFFFFFFUL;
      spare += wram[RESULTS + i] == 0xFF;
   }

   ok = count == EXPECT_COUNT && digest == EXPECT_DIGEST;
   printf("%s: %u bytes read, %u of them not $FF, digest %08lx (expected "
         "%u bytes, %08lx)\n", ok ? "PASS" : "FAIL", count, count - spare,
         digest, (unsigned)EXPECT_COUNT, (unsigned long)EXPECT_DIGEST);

   core.unload_game();
   core.deinit();
   return ok ? 0 : 1;
}
