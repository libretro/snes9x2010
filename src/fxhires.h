/* fxhires.h: SuperFX polygons at a multiple of the console's resolution.
 *
 * The span loop that fills polygons is the same code in several games: the
 * two edges in R7 and R9 as 8.8 fixed point, their slopes per line in R8 and
 * R10, and a PLOT for every pixel between them.  The vertices are whole
 * pixels, so running that loop with every coordinate multiplied by N gives
 * the same polygon with N times the lines and N times the columns, and all
 * it takes is in the registers when a line's first PLOT is reached.
 *
 * Nothing the games can see changes.  The GSU draws into its RAM what it
 * always did, in the time it always took; next to each tile of it is kept a
 * finer drawing, together with the native tile that belongs to it.  Where the
 * two are no longer the same tile the finer one is thrown away, so whatever
 * else writes to that memory - a clear, a sprite routine, a loaded state -
 * can cost detail and never show something the game did not draw.
 *
 * DMA hands the finer tiles on to the ones in VRAM without copying them, and
 * when the renderer draws one of those the pixels it won are drawn again from
 * the finer tile over what is behind it. */
#ifndef _FXHIRES_H_
#define _FXHIRES_H_

#include "port.h"

/* Nonzero while the drawing is followed.  All a game without it, or with the
 * option off, costs is testing this where a frame's work is set up. */
extern int S9xFxHiresOn;
/* And that the game marks its edges first: 1 in a buffer, with SBK, 2 in a
 * table, with STB (R3) or STW (R11). */
extern int S9xFxHiresMarks;

/* Whether the game that is loaded has the loop. */
int  S9xFxHiresSupported (void);
/* Look for it; once per ROM. */
void S9xFxHiresDetect (void);
/* 1 (off), 2 or 4.  Allocates everything it will need.  Returns the scale in
 * effect: 1 if the game has no use for it or there is no memory. */
int  S9xFxHiresSetScale (int scale);
int  S9xFxHiresScale (void);
void S9xFxHiresDeinit (void);

/* GSU: a PLOT that writes to the tile at `tile`, of 4 bits or of 8, there and
 * in the finer one, and does to the registers what it does to them. */
void S9xFxHiresPlot4 (uint32_t x, uint32_t y, uint8_t *tile);
void S9xFxHiresPlot8 (uint32_t x, uint32_t y, uint8_t *tile);
/* Before an SBK, before an STB (R3) and before an STW (R11). */
void S9xFxHiresMark (void);
void S9xFxHiresSide (void);
void S9xFxHiresCorner (void);

/* DMA of count bytes of GSU RAM to VRAM, in order. */
void S9xFxHiresDMA (uint8_t bank, uint16_t addr, uint16_t vma, uint32_t count);

/* A state was taken, or one was loaded.  Run-ahead does one after the other
 * every frame. */
void S9xFxHiresStateSaved (void);
void S9xFxHiresStateLoaded (void);

/* Renderer: take note of the main screen's tiles, with the colour math that
 * was selected for them.  Either screen can be the first to draw one. */
void S9xFxHiresWrapRenderers (int normal1x1, int math);
/* The layer to leave out of what is behind, or -1 if this span has no finer
 * tiles.  Notes no more tiles until the span is composed. */
int  S9xFxHiresSpanLayer (void);
/* What is behind: the span drawn without that layer goes here. */
uint16_t *S9xFxHiresUnder (void);
uint8_t  *S9xFxHiresUnderDepth (void);
void S9xFxHiresCompose (void);

/* For a renderer on the GPU, which has none of that: the finer tile, eight times the
 * scale each way with a byte for each pixel, of the one of so many bytes at that place
 * in VRAM, or NULL.  which is a number for it, less than S9X_FX_HIRES_TILES, and born
 * is another one if that number has gone to another tile. */
#define S9X_FX_HIRES_TILES	12289
const uint8_t *S9xFxHiresTile (uint32_t addr, uint32_t bytes, uint32_t *which, uint32_t *born);

/* The finished frame, or NULL if it was not one that can be scaled. */
const uint16_t *S9xFxHiresPresent (int width, int height,
		int *out_width, int *out_height, int *out_pitch);

#endif
