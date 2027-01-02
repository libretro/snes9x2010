/* rhi.h - the PPU drawn by the GPU.
 *
 * rhi.c packs what each span of lines is drawn from, and a device (rhi_vulkan.c)
 * has a shader make the picture of it.  A span that the shader cannot draw yet is
 * drawn by the software renderer, as all of them are without a device, and its
 * lines go along as pixels. */

#ifndef S9X_RHI_H
#define S9X_RHI_H

#include <libretro.h>

#include "port.h"

/* A line's record, and how many there are: one more than the most lines there are,
 * which stays empty, as a line looks at the one after it. */
#define RHI_LINE_WORDS	16
#define RHI_LINES	240

/* What a frame can take at most: 16 states of VRAM, and a whole picture of pixels */
#define RHI_VRAM_WORDS	(0x10000 / 4)
#define RHI_VRAM_MOST	16
#define RHI_PICTURE_WORDS	(1024 * 480 / 2)
#define RHI_FRAME_WORDS	(RHI_VRAM_MOST * RHI_VRAM_WORDS + RHI_PICTURE_WORDS + 0x10000)

#define RHI_SCALE_MOST	8

struct rhi_device
{
	const char	*name;
	/* Asks the frontend for a context.  FALSE if it has none of this kind. */
	int	(*init) (retro_environment_t environ_cb);
	void	(*deinit) (void);
	/* Memory for RHI_FRAME_WORDS, to write to only.  NULL if there is no
	   context, or if the GPU has not done with any of the frames before. */
	uint32_t	*(*frame_begin) (void);
	/* Draws so many words of it, with so many pixels for one of the screen each
	   way, and for one of Mode 7.  TRUE if there is a picture to show. */
	int	(*frame_end) (uint32_t words, unsigned width, unsigned height, unsigned scale, unsigned fine);
};

extern const struct rhi_device	rhi_vulkan;

/* Whether there is a device.  Everything here is called only if there is. */
extern uint8_t	S9xRhiOn;
/* Pixels of the picture for one of the screen, each way */
extern unsigned	S9xRhiScale;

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
