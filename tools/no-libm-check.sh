#!/bin/sh
# No-libm check.
#
# The core is linked without the maths library on every platform (LIBM
# is empty in Makefile.libretro).  A call to a libm function still links
# wherever the compiler expands it inline, x86-64 among them, and leaves
# an undefined symbol where it does not: ARMv7 has no instruction for
# ceil(), so the library fails to load in any host that has not loaded
# libm itself.
#
# Compile every source of the core with the compiler's built-in
# expansion off, so the call is there to be seen on any host, and reject
# an undefined reference to a libm function.
#
# Run from the repository root:
#
#   sh tools/no-libm-check.sh

set -e

CC=${CC:-gcc}
NM=${NM:-nm}

if [ ! -f tools/no-libm-check.sh ]; then
   echo "run this from the repository root" >&2
   exit 1
fi

INC="-Ilibretro -Isrc -Ilibretro/libretro-common/include"
DEF="-D__LIBRETRO__ -DHAVE_RPNG -DHAVE_RWEBP -DHAVE_RDDS -DINLINE=inline -DHAVE_THREADS"

SOURCES="src/apu.c src/hdpack.c src/bsx.c src/bsflash.c src/c4emu.c
src/cheats.c src/controls.c src/cpu.c src/cpuexec.c src/dsp.c src/fxemu.c src/fxhires.c
src/globals.c src/memmap.c src/obc1.c src/msu1.c src/msu1_pack.c src/ppu.c
src/sa1.c src/sdd1.c src/seta.c src/snapshot.c src/spc7110.c src/srtc.c
src/tile.c src/hwregisters.c filter/snes_ntsc.c libretro/libretro.c"

# Every function <math.h> declares in C89 and C99, with the f and l
# forms of each.
LIBM="acos asin atan atan2 ceil cos cosh exp fabs floor fmod frexp ldexp
log log10 modf pow sin sinh sqrt tan tanh acosh asinh atanh cbrt copysign
erf erfc exp2 expm1 fdim fma fmax fmin hypot ilogb lgamma llrint llround
log1p log2 logb lrint lround nan nearbyint nextafter nexttoward remainder
remquo rint round scalbln scalbn tgamma trunc"

pattern=
for f in $LIBM; do
   pattern="$pattern|$f|${f}f|${f}l"
done
pattern="^(${pattern#|})\$"

obj=$(mktemp)
trap 'rm -f "$obj"' EXIT INT TERM
failed=0

for src in $SOURCES; do
   # shellcheck disable=SC2086
   $CC -c -o "$obj" "$src" $INC $DEF -O2 -fno-builtin
   found=$($NM -u "$obj" | awk '{print $NF}' | sed 's/@.*//' | grep -E "$pattern" || true)
   if [ -n "$found" ]; then
      echo "$src: $(echo $found)"
      failed=1
   fi
done

if [ "$failed" != 0 ]; then
   echo
   echo "The core is linked without libm.  Do the arithmetic in integers,"
   echo "or with a table, as the rest of the core does."
   exit 1
fi

echo "no libm references"
