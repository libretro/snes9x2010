/* rhi.c - packs a frame for the GPU, see rhi.h.
 *
 * A frame is one array of words, which rhi/shaders/src/ppu.inc says how is laid
 * out.  It is written where the GPU reads it, so that nothing is copied twice, and
 * nothing here reads it back.  What a span has of its own is small; palettes and
 * VRAM only go along where they have changed since the span before. */

#include <string.h>

#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "tile.h"
#include "fxhires.h"
#include "hdpack.h"
#include "rhi.h"

#define SPAN_WORDS	26

extern struct SLineData	LineData[240];
extern struct SLineMatrixData	LineMatrixData[240];

uint8_t		S9xRhiOn;
unsigned	S9xRhiScale = 1;

static const struct rhi_device	*device;
static uint32_t	*frame;		/* NULL if this one is left out */
static uint32_t	used;		/* words of it */
static uint32_t	vram_at, palette_at;	/* where the last ones are, 0 for none */
static unsigned	vram_count;
static uint16_t	palette_was[256];
static uint8_t	drawn[RHI_LINES];	/* lines that the GPU draws */
static uint8_t	pixels[RHI_LINES];	/* and the software renderer: 1, or 2 in the second field */

/* A build with -DS9X_RHI_STATS says in the end how many lines were the GPU's. */
#if defined(S9X_RHI_STATS)
#include <stdio.h>
static unsigned	lines_gpu, lines_software, frames_lost, modes_gpu[8], modes_software[8];
#endif

int S9xRhiInit (const char *name, retro_environment_t environ_cb)
{
#if defined(HAVE_VULKAN)
	if (!strcmp(name, "vulkan"))
		device = &rhi_vulkan;
#endif
	if (!device || !device->init(environ_cb))
	{
		device = NULL;
		return FALSE;
	}
	frame    = NULL;
	S9xRhiOn = TRUE;
	return TRUE;
}

void S9xRhiDeinit (void)
{
#if defined(S9X_RHI_STATS)
	unsigned	i;

	fprintf(stderr, "lines: %u by the GPU, %u in software; %u frames left out; by mode:", lines_gpu, lines_software, frames_lost);
	for (i = 0; i < 8; i++)
		fprintf(stderr, " %u/%u", modes_gpu[i], modes_software[i]);
	fprintf(stderr, "\n");
#endif
	if (device)
		device->deinit();
	device   = NULL;
	frame    = NULL;
	S9xRhiOn = FALSE;
}

void S9xRhiFrameLost (void)
{
	frame = NULL;
}

void S9xRhiFrameBegin (void)
{
	frame      = device->frame_begin();
	used       = (RHI_LINES + 1) * RHI_LINE_WORDS;
	vram_at    = 0;
	palette_at = 0;
	vram_count = 0;
	memset(drawn, 0, sizeof(drawn));
	memset(pixels, 0, sizeof(pixels));
	if (frame)
		memset(frame, 0, used * sizeof(uint32_t));
}

static INLINE uint32_t rhi_two (uint32_t low, uint32_t high)
{
	return (low & 0xffff) | (high << 16);
}

/* Where VRAM is as it is now.  0 if it has changed too often in this frame. */
static uint32_t rhi_vram (void)
{
	unsigned	i;
	int	changed = !vram_at;

	for (i = 0; i < 64; i++)
		changed |= S9xMode7Stale[i] & S9X_STALE_RHI;
	if (!changed)
		return vram_at;
	if (vram_count == RHI_VRAM_MOST)
		return 0;
	for (i = 0; i < 64; i++)
		S9xMode7Stale[i] &= ~S9X_STALE_RHI;
	vram_count++;
	vram_at = used;
	memcpy(frame + used, Memory.VRAM, 0x10000);
	used += RHI_VRAM_WORDS;
	return vram_at;
}

static uint32_t rhi_palette (const uint16_t *colours)
{
	if (palette_at && !memcmp(palette_was, colours, sizeof(palette_was)))
		return palette_at;
	memcpy(palette_was, colours, sizeof(palette_was));
	palette_at = used;
	memcpy(frame + used, colours, sizeof(palette_was));
	used += 128;
	return palette_at;
}

/* The sprites of a line that have something in it, with how much of each is left
 * once the line is full, as DrawOBJS has it. */
static uint32_t rhi_sprites (const struct SRenderRegs *r, uint32_t y)
{
	uint32_t	*at = frame + used + 1;
	const uint32_t	from = used;
	uint32_t	count = 0;
	int	tiles = GFX.OBJLines[y].Tiles, i, s;

	for (i = 0; i < 32 && (s = GFX.OBJLines[y].OBJ[i].Sprite) >= 0; i++)
	{
		const struct SOBJ	*o = &r->OBJ[s];
		const int	x = (o->HPos == -256) ? 256 : o->HPos;

		tiles += GFX.OBJVisibleTiles[s];
		if (tiles <= 0 || x >= 256)
			continue;
		*at++ = (uint32_t) (x + 256) | ((uint32_t) ((tiles < 63) ? tiles : 63) << 10) | (o->HFlip ? 0x10000 : 0)
			| ((uint32_t) (o->Priority & 3) << 17) | ((uint32_t) (o->Palette & 7) << 19)
			| ((uint32_t) ((GFX.OBJWidths[s] >> 3) - 1) << 22);
		*at++ = rhi_two(o->Name, GFX.OBJLines[y].OBJ[i].Line);
		count++;
	}
	frame[from] = count;
	used       += 1 + count * 2;
	return from;
}

/* Whether the shader has all that the span needs.  SFXSpeedupHack is a shortcut of
 * the software renderer that there is no need of. */
static int rhi_can (const struct SRenderRegs *r)
{
	return r->BGMode != 5 && r->BGMode != 6 && !r->PseudoHires && !r->DoInterlace
		&& !r->DoubleWidthPixels && r->FullClipping
		&& !S9xFxHiresOn && !S9xHdPackActive();
}

static int rhi_software (const struct SRenderRegs *r)
{
	uint32_t	y;

	for (y = r->StartY; y <= r->EndY && y < RHI_LINES; y++)
		pixels[y] |= (r->DoInterlace && r->InterlaceFrame) ? 2 : 1;
	return FALSE;
}

int S9xRhiSpan (void)
{
	const struct SRenderRegs	*r = S9xCurRenderRegs;
	const uint8_t	*levels = mul_brightness[r->Brightness];
	uint32_t	*s, span = 0, vram, colours, y, i;

	if (!frame)
		return TRUE;	/* and nobody sees it */
	/* A frame that has two fields keeps them apart in the other's pixels.  What
	   the lines of the first were drawn from stays as it is. */
	if (r->DoInterlace)
		return rhi_software(r);
	/* A mosaic can begin in the lines before, whoever draws those. */
	for (y = r->StartY; y <= r->EndY && y < RHI_LINES; y++)
	{
		const struct SLineMatrixData	*m = &LineMatrixData[y];
		uint32_t	*l = frame + y * RHI_LINE_WORDS;

		for (i = 0; i < 4; i++)
			l[2 + i] = rhi_two(LineData[y].BG[i].HOffset, LineData[y].BG[i].VOffset);
		l[6] = rhi_two((uint16_t) m->MatrixA, (uint16_t) m->MatrixB);
		l[7] = rhi_two((uint16_t) m->MatrixC, (uint16_t) m->MatrixD);
		l[8] = rhi_two((uint16_t) m->CentreX, (uint16_t) m->CentreY);
		l[9] = rhi_two((uint16_t) m->M7HOFS, (uint16_t) m->M7VOFS);
	}
	if (!r->ForcedBlanking)
	{
#if defined(S9X_RHI_STATS)
		(rhi_can(r) ? modes_gpu : modes_software)[r->BGMode & 7] += r->EndY + 1 - r->StartY;
#endif
		if (!rhi_can(r))
			return rhi_software(r);
		vram = rhi_vram();
		if (!vram)
			return rhi_software(r);
		colours = rhi_palette(r->ScreenColors);
		span    = used;
		used   += SPAN_WORDS;
		s       = frame + span;
		*s++ = r->BGMode | (r->BG3Priority ? 8 : 0) | (r->Mode7HFlip ? 16 : 0) | (r->Mode7VFlip ? 32 : 0)
			| ((uint32_t) (r->Mode7Repeat & 3) << 6) | ((S9xRenderFillRAM(0x2133) & 0x40) ? 256 : 0);
		*s++ = S9xRenderFillRAM(0x212c) | ((uint32_t) S9xRenderFillRAM(0x212d) << 8)
			| ((uint32_t) S9xRenderFillRAM(0x212e) << 16) | ((uint32_t) S9xRenderFillRAM(0x212f) << 24);
		*s++ = S9xRenderFillRAM(0x2130) | ((uint32_t) S9xRenderFillRAM(0x2131) << 8)
			| ((uint32_t) levels[31] << 16) | ((uint32_t) r->Mosaic << 24);
		*s++ = r->Window1Left | ((uint32_t) r->Window1Right << 8)
			| ((uint32_t) r->Window2Left << 16) | ((uint32_t) r->Window2Right << 24);
		for (i = 0; i < 6; i += 3, s++)
		{
			uint32_t	k, all = 0;

			for (k = 0; k < 3; k++)
				all |= (uint32_t) ((r->ClipWindow1Enable[i + k] ? 1 : 0) | (r->ClipWindow2Enable[i + k] ? 2 : 0)
					| (r->ClipWindow1Inside[i + k] ? 4 : 0) | (r->ClipWindow2Inside[i + k] ? 8 : 0)
					| ((r->ClipWindowOverlapLogic[i + k] & 3) << 4)) << (k * 6);
			*s = all;
		}
		*s++ = rhi_two(r->FixedColour, r->MosaicStart);
		for (i = 0; i < 4; i++)
		{
			*s++ = rhi_two(r->BG[i].SCBase, r->BG[i].NameBase);
			*s++ = (r->BG[i].SCSize & 3) | (r->BG[i].BGSize ? 4 : 0) | (r->BGMosaic[i] ? 8 : 0);
		}
		*s++ = rhi_two(r->OBJNameBase, r->OBJNameSelect);
		*s++ = colours;
		*s++ = vram;
		for (i = 0; i < 32; i += 4)
			*s++ = levels[i] | ((uint32_t) levels[i + 1] << 8) | ((uint32_t) levels[i + 2] << 16) | ((uint32_t) levels[i + 3] << 24);
	}
	for (y = r->StartY; y <= r->EndY && y < RHI_LINES; y++)
	{
		uint32_t	*l = frame + y * RHI_LINE_WORDS;

		drawn[y] = TRUE;
		l[0]     = span;
		if (span)
			l[1] = rhi_sprites(r, y);
	}
	return TRUE;
}

int S9xRhiFrameEnd (unsigned *width, unsigned *height)
{
	const uint32_t	tall = IPPU.DoubleHeightPixels ? 2 : 1, lines = *height / tall;
	uint32_t	wide = 0, y, k;
	unsigned	scale = S9xRhiScale;

#if defined(S9X_RHI_STATS)
	frames_lost += !frame;
	for (y = 0; frame && y < lines && y < RHI_LINES; y++)
		(*((drawn[y] && !pixels[y]) ? &lines_gpu : &lines_software))++;
#endif
	if (!frame)
		return FALSE;
	for (y = 0; y < lines && y < RHI_LINES; y++)
	{
		uint32_t	*l = frame + y * RHI_LINE_WORDS;

		if (drawn[y] && !pixels[y] && tall == 1)
			continue;
		/* As the software renderer has left it.  The first field can have been
		   the GPU's still. */
		wide  = *width;
		l[10] = used;
		l[11] = rhi_two(wide, tall | ((drawn[y] && !(pixels[y] & 1)) ? 16 : 0));
		for (k = 0; k < tall; k++, used += wide / 2)
			memcpy(frame + used, GFX.Screen + (y * tall + k) * GFX.RealPPL, wide * sizeof(uint16_t));
	}
	/* as fine as what is there already */
	while (wide && (scale * SNES_WIDTH < wide || scale < tall))
		scale *= 2;
	*width  = SNES_WIDTH * scale;
	*height = lines * scale;
	y       = used;
	used    = 0;
	return device->frame_end(y, *width, *height, scale, S9xRhiScale);
}
