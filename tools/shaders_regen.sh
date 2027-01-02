#!/bin/sh
# Makes the bytecode under rhi/shaders/generated from the GLSL next to it, with
# rslc, the shader compiler of RetroArch's libretro-common.  Nothing of this runs
# when the core is built: whoever changes a shader runs it, and commits both.
#
#   RSLC_DIR=/path/to/RetroArch/libretro-common sh tools/shaders_regen.sh
set -eu
cd "$(dirname "$0")/.."
gen=$(mktemp)
trap 'rm -f "$gen"' EXIT
${CC:-cc} -O1 -w -o "$gen" tools/rslc_gen.c \
	"$RSLC_DIR/gfx/shaders/rslc_front.c" "$RSLC_DIR/gfx/shaders/rslc_ir.c" \
	"$RSLC_DIR/gfx/shaders/rslc_emit.c" "$RSLC_DIR/gfx/shaders/rslc_dxbc.c" \
	"$RSLC_DIR/gfx/shaders/rslc_dxil.c" \
	-DRSLC_EXTENDED -I"$RSLC_DIR/include" -I"$RSLC_DIR/gfx/shaders" -lm
mkdir -p rhi/shaders/generated/spv rhi/shaders/generated/dxil rhi/shaders/generated/dxbc
"$gen" spirv comp rhi/shaders/src/ppu.comp rhi/shaders/generated/spv/ppu_comp.h spv_ppu_comp
"$gen" dxil comp rhi/shaders/src/ppu.comp rhi/shaders/generated/dxil/ppu_comp.h dxil_ppu_comp
"$gen" dxbc vert rhi/shaders/src/ppu.vert rhi/shaders/generated/dxbc/ppu_vert.h dxbc_ppu_vert
"$gen" dxbc frag rhi/shaders/src/ppu.frag rhi/shaders/generated/dxbc/ppu_frag.h dxbc_ppu_frag
echo "done"
