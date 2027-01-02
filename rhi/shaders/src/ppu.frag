/* The PPU by a pixel shader, for what has no compute shaders: a triangle over all of
 * the picture, and the frame as a buffer of texels. */
#version 450

layout(set = 0, binding = 0) uniform usamplerBuffer frame;
layout(push_constant) uniform PC { uvec4 size; } pc;

layout(location = 0) out vec4 colour;

uint word(uint i)
{
    return texelFetch(frame, int(i)).r;
}

#include "ppu.inc"

void main()
{
    colour = ppu_colour(uvec2(gl_FragCoord.xy), pc.size);
}
