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
uint8_t		S9xRhiBlend;

static const struct rhi_device	*device;
static uint32_t	*frame;		/* NULL if this one is left out */
static uint32_t	used;		/* words of it */
static uint32_t	vram_at, palette_at;	/* where the last ones are, 0 for none */
static uint32_t	vram_page[RHI_VRAM_PAGES];
static unsigned	vram_pages;		/* that go along */
static uint16_t	palette_was[256];
static uint8_t	drawn[RHI_LINES * 2];	/* whether the GPU draws a line, of each field */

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
#if defined(HAVE_D3D12)
	if (!strcmp(name, "d3d12"))
		device = &rhi_d3d12;
#endif
#if defined(HAVE_D3D11)
	if (!strcmp(name, "d3d11"))
		device = &rhi_d3d11;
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
	used       = RHI_LINES * 2 * RHI_LINE_WORDS;
	vram_at    = 0;
	palette_at = 0;
	vram_pages = 0;
	memset(drawn, 0, sizeof(drawn));
	if (frame)
		memset(frame, 0, used * sizeof(uint32_t));
}

static INLINE uint32_t rhi_two (uint32_t low, uint32_t high)
{
	return (low & 0xffff) | (high << 16);
}

/* Where the table is of where each KB of VRAM is as it is now: only those go along
 * that have changed since the span before.  0 if there is no room for them. */
static uint32_t rhi_vram (void)
{
	uint8_t	stale[RHI_VRAM_PAGES];
	unsigned	i, n = 0;

	for (i = 0; i < RHI_VRAM_PAGES; i++)
		n += stale[i] = !vram_at || (S9xMode7Stale[i] & S9X_STALE_RHI);
	if (!n)
		return vram_at;
	if (vram_pages + n > RHI_VRAM_MOST)
		return 0;
	vram_pages += n;
	for (i = 0; i < RHI_VRAM_PAGES; i++)
	{
		if (!stale[i])
			continue;
		S9xMode7Stale[i] &= ~S9X_STALE_RHI;
		memcpy(frame + used, Memory.VRAM + i * 0x400, 0x400);
		vram_page[i] = used;
		used += 0x400 / 4;
	}
	vram_at = used;
	memcpy(frame + used, vram_page, sizeof(vram_page));
	used += RHI_VRAM_PAGES;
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

/* TRUE if the GPU draws it: the software renderer only has to if VRAM has changed
 * more often in the frame than there is room for.  The shortcuts for some games
 * that this has, as SFXSpeedupHack, are not needed. */
int S9xRhiSpan (void)
{
	const struct SRenderRegs	*r = S9xCurRenderRegs;
	const uint8_t	*levels = mul_brightness[r->Brightness];
	const uint32_t	second = (r->DoInterlace && r->InterlaceFrame) ? RHI_LINES : 0;
	const int	hires = r->DoubleWidthPixels && (r->BGMode == 5 || r->BGMode == 6 || r->PseudoHires);
	uint32_t	*s, span = 0, vram, colours, y, i;

	if (!frame)
		return TRUE;	/* and nobody sees it */
	/* A mosaic can begin in the lines before, whoever draws those. */
	for (y = r->StartY; y <= r->EndY && y < RHI_LINES - 1; y++)
	{
		const struct SLineMatrixData	*m = &LineMatrixData[y];
		uint32_t	*l = frame + (second + y) * RHI_LINE_WORDS;

		for (i = 0; i < 4; i++)
			l[2 + i] = rhi_two(LineData[y].BG[i].HOffset, LineData[y].BG[i].VOffset);
		l[6] = rhi_two((uint16_t) m->MatrixA, (uint16_t) m->MatrixB);
		l[7] = rhi_two((uint16_t) m->MatrixC, (uint16_t) m->MatrixD);
		l[8] = rhi_two((uint16_t) m->CentreX, (uint16_t) m->CentreY);
		l[9] = rhi_two((uint16_t) m->M7HOFS, (uint16_t) m->M7VOFS);
	}
	if (!r->ForcedBlanking)
	{
		vram = rhi_vram();
#if defined(S9X_RHI_STATS)
		(vram ? modes_gpu : modes_software)[r->BGMode & 7] += r->EndY + 1 - r->StartY;
#endif
		if (!vram)
			return FALSE;
		colours = rhi_palette(r->ScreenColors);
		span    = used;
		used   += SPAN_WORDS;
		s       = frame + span;
		*s++ = r->BGMode | (r->BG3Priority ? 8 : 0) | (r->Mode7HFlip ? 16 : 0) | (r->Mode7VFlip ? 32 : 0)
			| ((uint32_t) (r->Mode7Repeat & 3) << 6) | ((S9xRenderFillRAM(0x2133) & 0x40) ? 256 : 0)
			| (hires ? 512 : 0) | (S9xTwoFields() ? 1024 : 0) | (second ? 2048 : 0);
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
	for (y = r->StartY; y <= r->EndY && y < RHI_LINES - 1; y++)
	{
		uint32_t	*l = frame + (second + y) * RHI_LINE_WORDS;

		drawn[second + y] = TRUE;
		l[0]     = span;
		if (span)
			l[1] = rhi_sprites(r, y);
	}
	return TRUE;
}

int S9xRhiFrameEnd (unsigned *width, unsigned *height)
{
	const uint32_t	fields = IPPU.DoubleHeightPixels ? 2 : 1, lines = *height / fields, wide = *width;
	struct rhi_picture	p;
	uint32_t	scale = S9xRhiScale, y, k;

#if defined(S9X_RHI_STATS)
	frames_lost += !frame;
#endif
	if (!frame)
		return FALSE;
	for (k = 0; k < fields; k++)
		for (y = 0; y < lines && y < RHI_LINES - 1; y++)
		{
			uint32_t	*l = frame + (k * RHI_LINES + y) * RHI_LINE_WORDS;

#if defined(S9X_RHI_STATS)
			(*(drawn[k * RHI_LINES + y] ? &lines_gpu : &lines_software))++;
#endif
			if (drawn[k * RHI_LINES + y])
				continue;
			/* as the software renderer has left it */
			l[10] = used;
			l[11] = wide;
			memcpy(frame + used, GFX.Screen + (y * fields + k) * GFX.RealPPL, wide * sizeof(uint16_t));
			used += wide / 2;
		}
	/* as fine as the picture is, if it is hires or has two fields */
	while (scale * SNES_WIDTH < wide || scale < fields)
		scale *= 2;
	p.words        = used;
	p.width        = *width  = SNES_WIDTH * scale;
	p.height       = *height = lines * scale;
	p.constants[0] = p.width;
	p.constants[1] = p.height;
	p.constants[2] = scale | (fields << 8) | ((S9xRhiBlend && IPPU.PseudoHires && wide > SNES_WIDTH) ? 0x10000 : 0);
	p.constants[3] = S9xRhiScale;
	return device->frame_end(&p);
}
