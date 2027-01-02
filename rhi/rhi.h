/* rhi.h - the PPU drawn by the GPU.
 *
 * rhi.c packs what each span of lines is drawn from, and a device (rhi_vulkan.c)
 * has a shader make the picture of it.  Should VRAM have changed too often in the
 * frame for all of it to go along, the software renderer draws the span, and its
 * lines do as pixels. */

#ifndef S9X_RHI_H
#define S9X_RHI_H

#include <libretro.h>

#include "port.h"

/* A line's record, and how many of them a field has: one more than the most lines
 * there are, which stays empty, as a line looks at the one after it. */
#define RHI_LINE_WORDS	16
#define RHI_LINES	241

/* What a frame can take at most: VRAM 16 times over, a whole picture of pixels, and
 * all there can be for the two fields' lines, each of them a span of its own */
#define RHI_VRAM_PAGES	64	/* of 1 KB */
#define RHI_VRAM_MOST	(RHI_VRAM_PAGES * 16)
#define RHI_PICTURE_WORDS	(1024 * 480 / 2)
#define RHI_FRAME_WORDS	(RHI_VRAM_MOST * 0x100 + RHI_PICTURE_WORDS + 0x24000)

#define RHI_SCALE_MOST	8

/* A frame that is complete */
struct rhi_picture
{
	uint32_t	words;		/* of it */
	unsigned	width, height;
	unsigned	scale;		/* pixels for one of the screen, each way */
	unsigned	fine;		/* and for one of Mode 7 */
	unsigned	fields;		/* 1, or 2 with a row of each in turn */
	int	blend;		/* each half pixel with the one before, as on a television */
};

struct rhi_device
{
	const char	*name;
	/* Asks the frontend for a context.  FALSE if it has none of this kind. */
	int	(*init) (retro_environment_t environ_cb);
	void	(*deinit) (void);
	/* Memory for RHI_FRAME_WORDS, to write to only.  NULL if there is no
	   context, or if the GPU has not done with any of the frames before. */
	uint32_t	*(*frame_begin) (void);
	/* Draws it.  TRUE if there is a picture to show. */
	int	(*frame_end) (const struct rhi_picture *picture);
};

extern const struct rhi_device	rhi_vulkan;

/* Whether there is a device.  Everything here is called only if there is. */
extern uint8_t	S9xRhiOn;
/* Pixels of the picture for one of the screen, each way */
extern unsigned	S9xRhiScale;
/* The option for blending pseudo-hires */
extern uint8_t	S9xRhiBlend;

int S9xRhiInit (const char *name, retro_environment_t environ_cb);
void S9xRhiDeinit (void);

void S9xRhiFrameBegin (void);
/* The span that S9xCurRenderRegs is.  FALSE if the software renderer has to. */
int S9xRhiSpan (void);
/* The frame is as big as this for the software renderer.  Its size as it is shown,
 * or FALSE if the one before has to stay. */
int S9xRhiFrameEnd (unsigned *width, unsigned *height);
/* For a device that is losing its context: what it has lent is gone. */
void S9xRhiFrameLost (void);

#endif
