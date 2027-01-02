/* rslc_gen.c - makes the bytecode under rhi/shaders/generated from the GLSL.
 *
 *   rslc_gen <spirv|dxil> <vert|frag|comp> in.glsl out.h symbol
 *
 * For whoever changes a shader: tools/shaders_regen.sh builds it with rslc, the
 * shader compiler of RetroArch's libretro-common, and runs it.  The core only
 * sees the headers. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <gfx/shaders/rslc.h>

#define SOURCE_MOST (1 << 20)

static char   source[SOURCE_MOST];
static size_t source_len;

/* Adds a file, with those that it includes, which are next to it. */
static int add(const char *path)
{
   char        line[4096], next[1024];
   const char *slash = strrchr(path, '/');
   size_t      dir   = slash ? (size_t) (slash - path) + 1 : 0;
   FILE       *f     = fopen(path, "r");

   if (!f)
   {
      fprintf(stderr, "cannot read %s\n", path);
      return 0;
   }
   while (fgets(line, sizeof(line), f))
   {
      char name[512];

      if (sscanf(line, "#include \"%511[^\"]\"", name) == 1)
      {
         if (dir + strlen(name) >= sizeof(next))
            return 0;
         memcpy(next, path, dir);
         strcpy(next + dir, name);
         if (!add(next))
            return 0;
         continue;
      }
      if (source_len + strlen(line) >= SOURCE_MOST)
         return 0;
      strcpy(source + source_len, line);
      source_len += strlen(line);
   }
   fclose(f);
   return 1;
}

int main(int argc, char **argv)
{
   struct rslc_opts   opts;
   struct rslc_result res;
   enum rslc_stage    stage;
   char               err[512];
   size_t             i;
   FILE              *f;

   if (argc != 6)
      return 2;
   memset(&opts, 0, sizeof(opts));
   memset(&res, 0, sizeof(res));
   err[0]       = '\0';
   opts.err     = err;
   opts.err_cap = sizeof(err);
   opts.dst     = RSLC_DST_SPIRV;
   if (!strcmp(argv[1], "dxil"))
   {
      opts.dst                 = RSLC_DST_DXIL;
      opts.version             = 50;
      opts.dx_link_by_location = true;
   }
   stage = !strcmp(argv[2], "vert") ? RSLC_STAGE_VERTEX
         : !strcmp(argv[2], "comp") ? RSLC_STAGE_COMPUTE : RSLC_STAGE_FRAGMENT;

   if (!add(argv[3]))
      return 1;
   if (!rslc_compile(source, source_len, stage, &opts, &res))
   {
      fprintf(stderr, "%s: %s\n", argv[3], err);
      return 1;
   }
   f = fopen(argv[4], "w");
   if (!f)
      return 1;
   fprintf(f, "/* Made by tools/shaders_regen.sh, do not edit. */\n");
   if (opts.dst == RSLC_DST_SPIRV)
   {
      fprintf(f, "static const uint32_t %s[] =\n{", argv[5]);
      for (i = 0; i < res.spirv_len; i++)
         fprintf(f, "%s0x%08x%s", (i % 8) ? " " : "\n\t", (unsigned) res.spirv[i], (i + 1 < res.spirv_len) ? "," : "");
   }
   else
   {
      const unsigned char *b = (const unsigned char *) res.spirv;
      const size_t         n = res.spirv[6];

      fprintf(f, "static const uint8_t %s[] =\n{", argv[5]);
      for (i = 0; i < n; i++)
         fprintf(f, "%s0x%02x%s", (i % 16) ? " " : "\n\t", b[i], (i + 1 < n) ? "," : "");
   }
   fprintf(f, "\n};\n");
   fclose(f);
   rslc_result_free(&res, &opts);
   return 0;
}
