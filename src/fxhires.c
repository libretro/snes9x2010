/* fxhires.c: SuperFX polygons at a multiple of the console's resolution.
 * See fxhires.h for how it works. */

#include <stdlib.h>
#include <string.h>

#include <retro_inline.h>


#include "snes9x.h"
#include "memmap.h"
#include "ppu.h"
#include "tile.h"
#include "fxemu.h"
#include "fxinst.h"
#include "fxhires.h"
#if defined(HAVE_RHI)
#include "../rhi/rhi.h"
#define FH_BY_GPU	S9xRhiOn
#else
#define FH_BY_GPU	FALSE
#endif

#define FH_RAM_TILES   4096   /* 128K, in 32-byte tiles */
#define FH_VRAM_TILES  2048
/* Every table entry may hold a tile of its own, and a saved state's too. */
#define FH_POOL        S9X_FX_HIRES_TILES   /* (FH_RAM_TILES + FH_VRAM_TILES) * 2 + 1 */
#define FH_LINES       240
#define FH_RECORDS     2048   /* a screen of tiles, each cut in two by a window */
#define FH_LOOP_AT     10     /* of the LOOP in the pattern below */

/*	from r7; to r1; hib; from r9; hib; to r12; sub r1; bmi +3;
 *	inc r12; loop; plot */
static const uint8_t fh_loop[12] =
{
	0xb7, 0x11, 0xc0, 0xb9, 0xc0, 0x1c, 0x61, 0x0b, 0x03, 0xdc, 0x3c, 0x4c
};

/* The loops for lines, along x and along y.  R1 and R2 are the pixel, R5 and
 * R6 the way it goes, R3 how far in x; how far in y is in R4 or R9, which
 * takes the place of the zero.
 *
 *	move r13,r15; bcs +4; plot; add r3; with r2; add r6;
 *	dec r1; with r1; add r5; loop; sub ry
 *	move r13,r15; bcs +4; plot; add ry; with r1; add r5;
 *	dec r1; with r2; add r6; loop; sub r3 */
#define FH_STROKE_AT 2         /* of the BCS */
static const uint8_t fh_along[2][13] =
{
	{ 0x2f, 0x1d, 0x0d, 0x04, 0x4c, 0x53, 0x22, 0x56, 0xe1, 0x21, 0x55, 0x3c, 0x60 },
	{ 0x2f, 0x1d, 0x0d, 0x04, 0x4c, 0x50, 0x21, 0x55, 0xe1, 0x22, 0x56, 0x3c, 0x63 }
};
static const uint8_t fh_along_reg[2] = { 12, 5 };   /* where ry is in them */

/* Winter Gold's polygons are edges first: each line's word in a buffer gets
 * the colour, by exclusive or, where an edge crosses it.  A second loop then
 * goes along the line with the colour that is up to there.
 *
 *	xor rn; sbk; with r8; add r6; bcs
 * where rn is R9, or R1 for the pixels at even places, with the colour in
 * the upper bits.  R8 is the place in x and R6 the slope, both 8.8, and R10
 * the way in y.  There is one that stops at the left and one that does not. */
static const uint8_t fh_mark[6] = { 0x3d, 0xc0, 0x90, 0x28, 0x56, 0x0d };
#define FH_MARK_SBK    2

/* from r14; color; ldw (r4); or r3; bne; inc r4; inc r4; plot x 3; loop; plot;
 * and further on, where there is an edge: with r0; to r5; mult r6; hib;
 * and r7; to r14; xor r14; plot */
static const uint8_t fh_fill[13] =
{
	0xbe, 0x4e, 0x44, 0xc3, 0x08, 0x16, 0xd4, 0xd4, 0x4c, 0x4c, 0x4c, 0x3c, 0x4c
};
static const uint8_t fh_fill_edge[9] =
{
	0x20, 0x15, 0x86, 0xc0, 0x77, 0x1e, 0x3d, 0xce, 0x4c
};
#define FH_FILL_EDGE   0x1c    /* where that is */
#define FH_ROWS        256     /* 128 bytes each, a nibble for a pixel */
#define FH_ROW_EDGES   96

struct fh_edge
{
	uint16_t	x;
	int16_t	slope;
	uint8_t	color, up;
};

struct fh_edges
{
	uint8_t	n[FH_ROWS];              /* one more than fit: some are missing */
	struct fh_edge	edge[FH_ROWS][FH_ROW_EDGES];
};

/* Dirt Racer's go down each edge first as well, into a table with two bytes
 * for each line: where it begins and where it ends, the last pixel not
 * included.  R7 and R1 are the place in x and R9 and R4 the slope, both 16.16.
 *
 *	from r7; bmi +7; sub r0; from r7; sub r2; bmi +2; add r2; from r2;
 *	stb (r3); inc r3; with r1; add r4; with r7; adc r9; loop; inc r3
 * and the fill:
 *	ldw (r3); inc r3; inc r3; to r1; lob; hib; to r12; sub r1; dec r12;
 *	bmi +3; inc r12; loop; plot */
static const uint8_t fh_side[20] =
{
	0xb7, 0x0b, 0x07, 0x60, 0xb7, 0x62, 0x0b, 0x02, 0x52, 0xb2,
	0x3d, 0x33, 0xd3, 0x21, 0x54, 0x27, 0x3d, 0x59, 0x3c, 0xd3
};
#define FH_SIDE_STB    11
static const uint8_t fh_between[14] =
{
	0x43, 0xd3, 0xd3, 0x11, 0x9e, 0xc0, 0x1c, 0x61, 0xec, 0x0b, 0x03, 0xdc, 0x3c, 0x4c
};
#define FH_SIDES       1024    /* bytes that the table is within */
#define FH_SIDE_TABLE  0x2ee   /* line 0 */
#define FH_SIDE_WIDTH  0x120   /* where R2 comes from */
#define FH_SIDE_BOTTOM 0x188   /* 0xffff until a polygon has its first edge */

/* And if there is a texture on it, x and the place in the texture, 8.8 each,
 * for both sides of a line: 12 bytes.  R0 is the fraction of x here, R1 and R2
 * are the place, and R3 and R5 how that goes on.
 *
 *	move r13,r15; from r7; stw (r11); inc r11; inc r11; add r4; with r7; adc r9;
 *	from r1; stw (r11); inc r11; inc r11; with r1; add r3; from r2; stw (r11);
 *	with r11; add #8; with r2; add r5; loop
 * and the fill, which steps before it plots:
 *	move r13,r15; with r6; add r11; with r7; adc r9; add r4; with r8; adc r5;
 *	getc; to r14; merge; loop; plot */
static const uint8_t fh_corner[24] =
{
	0x2f, 0x1d, 0xb7, 0x3b, 0xdb, 0xdb, 0x54, 0x27, 0x3d, 0x59, 0xb1, 0x3b,
	0xdb, 0xdb, 0x21, 0x53, 0xb2, 0x3b, 0x2b, 0x3e, 0x58, 0x22, 0x55, 0x3c
};
static const uint8_t fh_textured[16] =
{
	0x2f, 0x1d, 0x26, 0x5b, 0x27, 0x3d, 0x59, 0x54, 0x28, 0x3d, 0x55, 0xdf, 0x1e, 0x70, 0x3c, 0x4c
};
/* Its discs have half the width of each line in ROM, for one size after the
 * other from 2 on: size n has 2n - 1 lines, and line d from the middle has
 * sqrt(n * n - d * d) - 1/2.  R10 is the middle, and R14 the next line.
 *
 *	lms r3,(120); dec r3; getb; inc r14; to r12; add r0; to r1; from r10;
 *	sub r0; bpl +8; from r3; with r12; add r1; ibt r1,#0; bmi +12; from r3;
 *	sub r1; sub r12; bpl +4; with r12; add r0; bmi +3; inc r12; loop; plot */
static const uint8_t fh_disc[31] =
{
	0xa3, 0x90, 0xe3, 0xef, 0xde, 0x1c, 0x50, 0x11, 0xba, 0x60, 0x0a, 0x08, 0xb3, 0x2c, 0x51, 0xa1,
	0x00, 0x0b, 0x0c, 0xb3, 0x61, 0x6c, 0x0a, 0x04, 0x2c, 0x50, 0x0b, 0x03, 0xdc, 0x3c, 0x4c
};
#define FH_DISC_SIZES  (0x853c - 1)   /* where size 1 would be */
#define FH_DISC_BANK   6

/* Its wheels are discs with a picture that turns.  R9 and R3 are the place in
 * that in the middle of the line, and R5 and R10 how it goes on.
 *
 *	getb; inc r14; to r6; from r6; to r12; add r6; from r1; sub r6; bpl +7;
 *	with r6; add r0; with r12; add r0; bmi +61; sub r0; lms r4,(120); not;
 *	add r4; sub r12; bpl +4; with r12; add r0; bmi +48; with r1; sub r6;
 *	from r5; lmult; to r7; from r9; sub r4; from r10; lmult; to r8; from r3;
 *	sub r4; ibt r0,#5; romb; move r4,r14; to r14; merge; inc r12; with r6;
 *	sub r12; move r13,r15; with r7; add r5; with r8; add r10; getc; to r14;
 *	merge; loop; plot; ibt r0,#6; romb; move r14,r4; with r1; add r6;
 *	with r3; sub r5; with r9; add r10; inc r2; dec r11; bpl */
static const uint8_t fh_wheel[79] =
{
	0xef, 0xde, 0xb6, 0x1c, 0x56, 0xb1, 0x66, 0x0a, 0x07, 0x26, 0x50, 0x2c, 0x50, 0x0b, 0x3d, 0x60,
	0x3d, 0xa4, 0x90, 0x4f, 0x54, 0x6c, 0x0a, 0x04, 0x2c, 0x50, 0x0b, 0x30, 0x21, 0x66, 0xb5, 0x3d,
	0x9f, 0x17, 0xb9, 0x64, 0xba, 0x3d, 0x9f, 0x18, 0xb3, 0x64, 0xa0, 0x05, 0x3f, 0xdf, 0x2e, 0x14,
	0x1e, 0x70, 0xdc, 0x26, 0x6c, 0x2f, 0x1d, 0x27, 0x55, 0x28, 0x5a, 0xdf, 0x1e, 0x70, 0x3c, 0x4c,
	0xa0, 0x06, 0x3f, 0xdf, 0x24, 0x1e, 0x21, 0x56, 0x23, 0x65, 0x29, 0x5a, 0xd2, 0xeb, 0x0a
};

/* And the things beside the road are pictures that are only made larger or
 * smaller: from R4 on, R9 pixels, at R6 and R7 in it, by R5 and R3.
 *
 *	move r12,r9; to r14; merge; with r8; add r5; getc; loop; plot; with r7;
 *	add r3; move r8,r6; move r1,r4; inc r10; bne */
static const uint8_t fh_scaled[18] =
{
	0x29, 0x1c, 0x1e, 0x70, 0x28, 0x55, 0xdf, 0x3c, 0x4c, 0x27, 0x53, 0x26, 0x18, 0x24, 0x11, 0xda, 0x08, 0xee
};

/* The loops with a PLOT of this game: where in the code R13 is, and how far on
 * R15 is after the last one. */
enum { FH_NO_LOOP, FH_BETWEEN, FH_TEXTURED, FH_DISC, FH_WHEEL, FH_SCALED };
static const struct
{
	const uint8_t	*code;
	uint32_t	size, at, after;
}	fh_loops[] =
{
	{ NULL,        0,                   0,  0  },
	{ fh_between,  sizeof(fh_between),  12, 2  },
	{ fh_textured, sizeof(fh_textured), 2,  14 },
	{ fh_disc,     sizeof(fh_disc),     29, 2  },
	{ fh_wheel,    sizeof(fh_wheel),    55, 9  },
	{ fh_scaled,   sizeof(fh_scaled),   2,  7  }
};

#define FH_ROW_BYTES   12
#define FH_CORNERS     512     /* the same, in halves of a row */

struct fh_side
{
	int32_t	x, slope;
	uint32_t	at;                      /* in GSU RAM, and one more */
	uint32_t	of;                      /* which polygon */
	uint16_t	u, v;
	int16_t	u_slope, v_slope;
};

/* Doom's walls are strips two pixels wide, each with a texture's column and
 * how far to go down it for a pixel.  A third of the screen is worked out at a
 * time, into lists in GSU RAM that begin at a table with a word for each
 * strip, and is then drawn from them, walls first and floors after.
 *
 *	ibt r4,#cc; iwt r0,#tttt; sms (pp),r0; ibt r1,#fe; ibt r3,#25; cache;
 *	lms r11,(pp); inc r11; inc r11; from r11; sbk; inc r1; dec r3
 * cc is the bank of the colour maps and tttt the table, less a word.  Zeroes
 * here are not looked at. */
static const uint8_t fh_wall[21] =
{
	0xa4, 0x00, 0xf0, 0x00, 0x00, 0x3e, 0xa0, 0x00, 0xa1, 0xfe, 0xa3, 0x25, 0x02,
	0x3d, 0xab, 0x00, 0xdb, 0xdb, 0xbb, 0x90, 0xd1
};
/* a PLOT of a wall and one of a floor, and where all of them are */
static const uint8_t fh_wall_plot[4]  = { 0x4c, 0x4c, 0xe1, 0xec };
static const uint8_t fh_floor_plot[6] = { 0x4e, 0x4c, 0xb4, 0x4e, 0x3c, 0x4c };
/* What the floors, ceilings and the sky are drawn from: a list of six bytes for
 * each run of strips on a line, which are how many, how light, the first one,
 * the line, and where the colour is, in GSU RAM too.  The sky is no light at
 * all.  This is the code that says so, zeroes as above. */
static const uint8_t fh_plane_list[5]  = { 0xdf, 0x3d, 0xab, 0x00, 0x02 };
static const uint8_t fh_plane_color[7] = { 0x4b, 0xdb, 0xdb, 0x3d, 0x40, 0x1e, 0x59 };
static const uint8_t fh_plane_run[17]  =
{
	0x09, 0xd4, 0xc0, 0x19, 0x4d, 0xdb, 0xdb, 0x4b, 0x12, 0xc0, 0x9e, 0x11, 0x50,
	0xdb, 0x29, 0xb9, 0x08
};
static const uint8_t fh_plane_sky[22]  =
{
	0x3d, 0xa0, 0x00, 0x4f, 0xd0, 0x50, 0x50, 0xc0, 0x3d, 0xa4, 0x00, 0x24, 0x54,
	0x54, 0x51, 0x9e, 0x03, 0x4d, 0x03, 0x62, 0xae, 0x7f
};
#define FH_PLANE_LIST   0x1c8
#define FH_PLANE_COLOR  0x1db
#define FH_PLANE_RUN    0x1fd
#define FH_SKY_BANK     0x219
#define FH_SKY_SHEET    0x217
#define FH_PLANE_SKY    0x21c
#define FH_SKY          0xffff  /* in place of where the colour is */
#define FH_EDGES        24      /* of planes, in a strip */
/* What the console has worked the walls out from: a record for each of them,
 * with where its pieces are and, for each texture on it, how high and wide
 * that is and the table of its columns.  How far along the wall a strip is
 * takes the wall's angle, how far off it is and where the texture begins.
 *
 *	iwt r11,#ssss; lms r12,(ee); cache; ibt r4,#3e; ibt r6,#28; from r11; ...
 * and then the tables, zeroes as above. */
static const uint8_t fh_segment[18]        =
{
	0xfb, 0x00, 0x00, 0x3d, 0xac, 0x00, 0x02, 0xa4, 0x3e, 0xa6, 0x28, 0xbb, 0x1b,
	0x54, 0xbb, 0x6c, 0x09, 0xe6
};
static const uint8_t fh_segment_angle[12]  =
{
	0xa0, 0x38, 0x5b, 0x12, 0x40, 0xd0, 0xd0, 0x13, 0x40, 0xd0, 0xd0, 0x15
};
static const uint8_t fh_segment_face[4]    = { 0xa0, 0x16, 0x5b, 0x17 };
static const uint8_t fh_segment_column[14] =
{
	0xa0, 0x00, 0x3f, 0xdf, 0xb5, 0x64, 0x57, 0x78, 0x3f, 0x83, 0x1e, 0x5d, 0xb9,
	0x11
};
#define FH_SEGMENT_ANGLE   0x23
#define FH_SEGMENT_FACE    0x30
#define FH_SEGMENT_COLUMN  0x7a
#define FH_SEGMENT_CODE    0x90
#define FH_SEGMENT_BYTES   0x3e /* of a record, and where in it: */
#define FH_SEG_FACE        0x16
#define FH_SEG_PIECES      0x28 /* first, and after the last */
#define FH_SEG_ANGLE       0x38 /* then how far off, and the texture's place */
#define FH_SEGMENTS        192
#define FH_MIDDLE          54   /* of all strips: 45 degrees from the first */
/* The monsters and what lies around are in a list of their own, the nearest
 * first, with a strip's column in ROM, where it begins and how light it is.
 * The first of these is part of what draws them and says how a strip is laid
 * out, the others work out the columns. */
static const uint8_t fh_object_strip[27]  =
{
	0xeb, 0xeb, 0x4b, 0x20, 0xb0, 0x17, 0x09, 0xef, 0xc0, 0x9e, 0x16, 0x4d, 0xd0,
	0x2b, 0x3e, 0x64, 0xeb, 0xeb, 0x4b, 0x1c, 0xc0, 0x18, 0x09, 0xe8, 0x9e, 0x28,
	0x4d
};
static const uint8_t fh_object[23]        =
{
	0xfb, 0x00, 0x00, 0xa0, 0x00, 0x3f, 0xdf, 0x02, 0xdb, 0xdb, 0x4b, 0x2b, 0xb0,
	0x09, 0xd9, 0xa1, 0x18, 0x51, 0x1a, 0x40, 0xe0, 0xe0, 0x19
};
static const uint8_t fh_object_scale[8]   = { 0xf6, 0x00, 0x40, 0xb8, 0x9f, 0x58, 0x50, 0x18 };
static const uint8_t fh_object_column[8]  = { 0x3f, 0x83, 0xb5, 0x1e, 0x50, 0xd9, 0xd9, 0xb9 };
#define FH_OBJECT_STRIP    0x29d
#define FH_OBJECTS_FROM    0x280
#define FH_OBJECTS_TO      0x380
#define FH_OBJECT_SCALE    0x26
#define FH_OBJECT_COLUMN   0x5d
#define FH_OBJECT_CODE     0x79
#define FH_OBJECTS         64
#define FH_OBJ_NEXT        0x02 /* in the record of one, after its distance */
#define FH_OBJ_LEFT        0x0a /* pixels, and the last one */
#define FH_OBJ_PICTURE     0x12
#define FH_OBJ_FLIP        0x15 /* the last column, or 0 */
#define FH_OBJ_STRIPS      0x16 /* first, and after the last */
#define FH_OBJ_STRIP_BYTES 10
#define FH_WALL_PLOT    0x05f
#define FH_WALLS_FROM   0x040
#define FH_WALLS_TO     0x1a0
#define FH_FLOOR_PLOT   0x1f4
#define FH_FLOORS_FROM  0x1c0
#define FH_FLOORS_TO    0x270
#define FH_STRIPS       36
#define FH_STRIP_W      (FH_STRIPS * 2)
#define FH_HORIZON      72      /* always at the eyes' height */
#define FH_STRIP_H      144
#define FH_PIECES       512
#define FH_NO_WALL      0xffff

/* A piece of a strip.  Places in the texture are 8.8 and go upwards. */
struct fh_piece
{
	const uint8_t	*map;            /* colours for how light it is */
	const uint8_t	*rom;            /* bank of the texture */
	int32_t	v, step;                 /* at the lowest pixel, and for each, 8.8 */
	int32_t	middle, fine;            /* at the horizon, and for each, 16.16 */
	int32_t	period;                  /* the texture starts again after this, or 0 */
	int32_t	end[2];                  /* bottom and top on screen, in 1/256 */
	uint8_t	line[2];                 /* the same for ends on one line, or 0 */
	int16_t	next, prev;              /* the same wall in the strips beside */
	int16_t	segment;                 /* the wall it is on, or -1 */
	uint16_t	column;
	uint8_t	y, n;
	uint8_t	part, x;                 /* which texture of that, and the strip */
	uint16_t	height;                  /* of the texture, if that is known, or 256 */
};

/* A wall.  A texture's place is start - far * (x * cos - 54 * sin) /
 * (54 * cos + x * sin), for x strips from the middle. */
struct fh_segment
{
	uint32_t	at, first, end;
	int32_t	cosine, sine;            /* 2.14 */
	int32_t	far, start;
};

/* Where one plane ends and another begins, with no wall in between. */
struct fh_border
{
	uint16_t	above, below;
	int32_t	at;                      /* on the screen, in 1/256 */
	int8_t	next, prev;              /* the same in the strips beside */
	uint8_t	y, line;                 /* that one is the same along a line, or 0 */
};

struct fh_walls
{
	uint16_t	layer[FH_STRIP_H * 4 * FH_STRIP_W * 4];
	uint16_t	plane[FH_STRIP_H][FH_STRIPS];    /* where its colour is, or 0 */
	uint8_t	light[FH_STRIP_H][FH_STRIPS];    /* and of the sky, the colour */
	struct fh_border	border[FH_STRIPS][FH_EDGES];
	uint8_t	borders[FH_STRIPS];
	struct fh_segment	segment[FH_SEGMENTS];
	int	segments;
	struct fh_piece	piece[FH_PIECES];
	int16_t	first[FH_STRIPS + 1];
	uint8_t	texture[256];
	int32_t	length;
	const uint8_t	*texture_at;             /* what is in there */
	const uint8_t	*texture_map;
	uint16_t	picture[256];            /* and the column of an object */
	int32_t	picture_length;
	const uint8_t	*picture_at;
};

struct fh_record
{
	const uint16_t	*colors;
	int32_t	x;
	uint16_t	tile, y;
	uint8_t	z, start, width, line, lines, hflip, vflip, math, clip;
};

/* Tiles are handed around by number, and counted.  Number 0 is the empty one:
 * it belongs to no-one and nothing is drawn into it. */
static struct
{
	int	supported, marks, scale; /* marks: 1 with SBK, 2 in a table */

	/* the tiles */
	uint8_t	*pixels;                 /* tile_bytes each */
	size_t	tile_bytes;
	uint8_t	(*key)[64];              /* the native tile it belongs to */
	uint8_t	*key_bytes;              /* how long that is: 32 or 64 */
	uint8_t	*fine;                   /* has more in it than the native one */
	uint16_t	*refs;
	uint16_t	*unused;
	uint32_t	*born;                   /* which one it is, of all there were */

	/* From here on up to the span is the emulation's.  See S9X_CACHE_PAD. */
	uint8_t	pad_tiles[S9X_CACHE_PAD];
	uint32_t	births;
	uint32_t	n_unused;

	/* who has them */
	uint16_t	ram[FH_RAM_TILES], vram[FH_VRAM_TILES];
	uint16_t	saved_ram[FH_RAM_TILES], saved_vram[FH_VRAM_TILES];
	int	saved;

	/* the line being plotted */
	const uint8_t	*loop;           /* last place looked at */
	int	loop_ok;
	const uint8_t	*stroke;         /* and for a line */
	int	stroke_kind;             /* 0 none, 1 along x, 2 along y */
	uint32_t	stroke_reg;
	const uint8_t	*mark, *fill;    /* and for an edge, and the fill */
	int	mark_ok, fill_ok;
	struct fh_edges	*edges, *saved_edges;
	const uint8_t	*side, *corner, *plots; /* and for another kind */
	int	side_ok, corner_ok, plots_kind;
	struct fh_sides
	{
		struct fh_side	plain[FH_SIDES], textured[FH_CORNERS];
		uint32_t	of;
		int	first;                   /* on its first edge */
		/* of a plain one that has no pixel yet: its lines and its colour */
		uint32_t	low, high, color, option;
	}	*sides, *saved_sides;
	uint8_t	line[4][256 * 4 + 8];    /* where the colour changes, else 0 */

	/* walls in strips */
	const uint8_t	*strips;         /* the code, in ROM */
	uint32_t	strips_code, strips_bank;
	int	planes;                  /* and it has the floors this way */
	const uint8_t	*segments;       /* the code for the walls, or NULL */
	const uint8_t	*objects;        /* and for the objects, or NULL */
	struct fh_walls	*walls;
	int	third, saved_third;      /* 0 not drawing, 1 walls, 2 floors */
	int	third_ok;                /* walls holds it */
	struct fh_rest
	{
		uint32_t	left, x, y;
		uint32_t	row, end;        /* with a texture */
	}	rest, saved_rest;                /* PLOTs of it still to come */
	/* The tile of the last PLOT, or 0, and where.  It is the only one there
	   and no-one else has it: what could change that makes this 0. */
	uint32_t	current;
	const uint8_t	*current_tile;

	uint8_t	pad_plots[S9X_CACHE_PAD];

	/* the span being rendered: this and all after it is the renderer's */
	int	paused, math, layer;
	uint32_t	n_records;
	struct fh_record	records[FH_RECORDS];
	void	(*tile_nomath) (uint32_t, uint32_t, uint32_t, uint32_t);
	void	(*tile_math)   (uint32_t, uint32_t, uint32_t, uint32_t);
	void	(*clip_nomath) (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
	void	(*clip_math)   (uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

	/* the frame */
	uint16_t	*under;
	uint8_t	*under_depth;
	uint16_t	*frame;
	uint8_t	done[FH_LINES];
	uint64_t	made_of[FH_LINES];       /* what is in it, or 0 */
	uint32_t	shade[256];              /* colours that are worked out, see fh_shade */
	uint32_t	unblended[256];          /* and those that half of is taken */
} fh;

int	S9xFxHiresOn = 0;
int	S9xFxHiresMarks = 0;

/* ---------------------------------------------------------------- */
/* tiles                                                            */
/* ---------------------------------------------------------------- */

static uint8_t *fh_pixels (uint32_t id)
{
	return fh.pixels + id * fh.tile_bytes;
}

static void fh_drop (uint32_t id)
{
	if (id && !--fh.refs[id])
		fh.unused[fh.n_unused++] = (uint16_t) id;
}

static uint32_t fh_new (uint32_t bytes)
{
	uint32_t	id = fh.unused[--fh.n_unused];

	fh.refs[id]      = 1;
	fh.key_bytes[id] = (uint8_t) bytes;
	fh.fine[id]      = 0;
	fh.born[id]      = ++fh.births;
	return id;
}

/* Eight pixels of one colour. */
static INLINE uint64_t fh_eight (uint32_t c)
{
	return (((uint64_t) 0x01010101 << 32) | 0x01010101) * c;
}

/* Two tiles of the console, 32 bytes or 64. */
static INLINE int fh_same (const uint8_t *a, const uint8_t *b, uint32_t bytes)
{
	uint64_t	x[4], y[4];

	memcpy(x, a, 32);
	memcpy(y, b, 32);
	if ((x[0] ^ y[0]) | (x[1] ^ y[1]) | (x[2] ^ y[2]) | (x[3] ^ y[3]))
		return FALSE;
	if (bytes == 32)
		return TRUE;
	memcpy(x, a + 32, 32);
	memcpy(y, b + 32, 32);
	return !((x[0] ^ y[0]) | (x[1] ^ y[1]) | (x[2] ^ y[2]) | (x[3] ^ y[3]));
}

static INLINE int fh_is (uint32_t id, const uint8_t *tile, uint32_t bytes)
{
	return (!id || fh.key_bytes[id] == bytes) && fh_same(fh.key[id], tile, bytes);
}

/* The tile as it is on the console: every pixel a square. */
static void fh_from_native (uint32_t id, const uint8_t *tile, uint32_t bytes)
{
	const uint32_t	sc  = (uint32_t) fh.scale;
	uint8_t	*out = fh_pixels(id);
	uint32_t	x, y, j;

	for (y = 0; y < 8; y++, out += 8 * sc * sc)
	{
		const uint8_t	*row = tile + y * 2;

		for (x = 0; x < 8; x++)
		{
			const uint32_t	b = 7 - x;
			uint32_t	c = ((row[0x00] >> b) & 1) | (((row[0x01] >> b) & 1) << 1)
				| (((row[0x10] >> b) & 1) << 2) | (((row[0x11] >> b) & 1) << 3);

			if (bytes == 64)
				c |= (((row[0x20] >> b) & 1) << 4) | (((row[0x21] >> b) & 1) << 5)
					| (((row[0x30] >> b) & 1) << 6) | (((row[0x31] >> b) & 1) << 7);
			else
				c *= 0x11;
			memset(out + x * sc, (int) c, sc);
		}
		for (j = 1; j < sc; j++)
			memcpy(out + j * 8 * sc, out, 8 * sc);
	}
	memcpy(fh.key[id], tile, bytes);
}

/* The finer tile for this one of GSU RAM, to be drawn into. */
static uint32_t fh_own (uint32_t at, const uint8_t *tile, uint32_t bytes)
{
	uint32_t	id = fh.ram[at], other;

	if (!fh_is(id, tile, bytes))
	{
		fh_drop(id);
		id = 0;
		if (!fh_same(fh.key[0], tile, bytes))
		{
			id = fh_new(bytes);
			fh_from_native(id, tile, bytes);
		}
	}

	if (!id)
	{
		id = fh_new(bytes);
		memset(fh_pixels(id), 0, fh.tile_bytes);
		memset(fh.key[id], 0, 64);
	}
	else if (fh.refs[id] > 1)
	{
		other = fh_new(bytes);
		memcpy(fh_pixels(other), fh_pixels(id), fh.tile_bytes);
		memcpy(fh.key[other], fh.key[id], bytes);
		fh.fine[other] = fh.fine[id];
		fh_drop(id);
		id = other;
	}
	fh.ram[at] = (uint16_t) id;
	return id;
}

/* ---------------------------------------------------------------- */
/* PLOT                                                             */
/* ---------------------------------------------------------------- */

static uint32_t fh_ram_size (void)
{
	return (GSU.nRamBanks > 1) ? 0x20000 : 0x10000;
}

static uint32_t fh_word (uint32_t at)
{
	return GSU.pvRam[at & 0xffff] | ((uint32_t) GSU.pvRam[(at + 1) & 0xffff] << 8);
}

/* Is this the first PLOT of a line of a polygon? */
static int fh_line_starts (void)
{
	const uint32_t	at   = GSU.avReg[13] & 0xffff;
	const uint32_t	pc   = GSU.avReg[15] & 0xffff;
	const uint32_t	from = (GSU.avReg[7] >> 8) & 0xff;
	const uint32_t	to   = (GSU.avReg[9] >> 8) & 0xff;
	const uint8_t	*loop;

	if ((GSU.avReg[1] & 0xffff) != from || (GSU.avReg[12] & 0xffff) != ((to - from) & 0xffff))
		return FALSE;
	/* The PLOT is behind the LOOP, which has been taken or, for a line of
	   one pixel, has not. */
	if (pc != at && pc != ((at + 2) & 0xffff))
		return FALSE;
	if (at < FH_LOOP_AT || at > 0xffff - 2)
		return FALSE;

	loop = GSU.pvPrgBank + at - FH_LOOP_AT;
	if (loop != fh.loop)
	{
		fh.loop    = loop;
		fh.loop_ok = !memcmp(loop, fh_loop, sizeof(fh_loop));
	}
	return fh.loop_ok;
}

/* Fill the lines from y up to the next one, each from one finer pixel up to
 * and including another.  All of it is between first and end. */
static void fh_spans (uint32_t y, uint32_t bytes, uint32_t c, const int32_t *from, const int32_t *to, int32_t first, int32_t end)
{
	const int32_t	sc = fh.scale;
	int32_t	col, j;

	for (col = first / (8 * sc); col * 8 * sc <= end; col++)
	{
		const uint8_t	*tile = GSU.apvScreen[y >> 3] + GSU.x[col];
		const size_t	at    = (size_t) (tile - GSU.pvRam);
		const int32_t	x0    = col * 8 * sc;
		uint32_t	id;
		uint8_t	*out;

		if (at + bytes > fh_ram_size())
			continue;
		id  = fh_own((uint32_t) (at >> 5), tile, bytes);
		out = fh_pixels(id) + (y & 7) * sc * 8 * sc;
		fh.fine[id] = 1;

		for (j = 0; j < sc; j++, out += 8 * sc)
		{
			int32_t	a = from[j] - x0;
			int32_t	b = to[j] - x0;

			if (a < 0)
				a = 0;
			if (b > 8 * sc - 1)
				b = 8 * sc - 1;
			if (a <= b)
				memset(out + a, (int) c, (size_t) (b - a + 1));
		}
	}
}

/* What the loop would do for this line and the ones between it and the next
 * if every coordinate had been multiplied. */
static void fh_line (uint32_t y, uint32_t bytes, uint32_t c)
{
	const int32_t	sc      = fh.scale;
	const int32_t	l       = (int32_t) (GSU.avReg[7] & 0xffff) * sc;
	const int32_t	r       = (int32_t) (GSU.avReg[9] & 0xffff) * sc;
	const int32_t	l_slope = (int16_t) GSU.avReg[8];
	const int32_t	r_slope = (int16_t) GSU.avReg[10];
	const int32_t	last    = 256 * sc - 1;
	int32_t	from[4], to[4], first = last, end = 0, j;

	for (j = 0; j < sc; j++)
	{
		from[j] = (l + l_slope * j) >> 8;
		to[j]   = (r + r_slope * j) >> 8;
	}
	/* A polygon cut off at the window's right edge goes up to it, not only
	   to where the window's last pixel begins.  The window ends with a
	   tile. */
	if (!r_slope && (r / sc >> 8 & 7) == 7)
		for (j = 0; j < sc; j++)
			to[j] |= sc - 1;
	for (j = 0; j < sc; j++)
	{
		/* Edges a fraction of a pixel past each other: the console draws the
		   pixel they share, so what lies between them is drawn here. */
		if (from[j] > to[j] && from[j] - to[j] < sc)
		{
			const int32_t	swap = from[j];

			from[j] = to[j];
			to[j]   = swap;
		}
		if (from[j] < 0)
			from[j] = 0;
		if (to[j] > last)
			to[j] = last;
		if (from[j] > to[j])
			continue;
		if (first > from[j])
			first = from[j];
		if (end < to[j])
			end = to[j];
	}

	fh_spans(y, bytes, c, from, to, first, end);
}

/* Is this a pixel of a line? */
static int fh_stroke_kind (void)
{
	const uint32_t	at = GSU.avReg[13] & 0xffff;
	const uint32_t	pc = GSU.avReg[15] & 0xffff;
	const uint8_t	*loop;
	int	i;

	/* The PLOT is behind the BCS, taken or not. */
	if (pc != ((at + 2) & 0xffff) && pc != ((at + 6) & 0xffff))
		return 0;
	if (at < FH_STROKE_AT || at > 0xffff - 11)
		return 0;

	loop = GSU.pvPrgBank + at - FH_STROKE_AT;
	if (loop != fh.stroke)
	{
		fh.stroke      = loop;
		fh.stroke_kind = 0;
		for (i = 0; i < 2; i++)
		{
			const uint32_t	k = fh_along_reg[i];

			if (!memcmp(loop, fh_along[i], k) && !memcmp(loop + k + 1, fh_along[i] + k + 1, 12 - k)
					&& (loop[k] & 0xf0) == (fh_along[i][k] & 0xf0)
					&& ((loop[k] & 15) == 4 || (loop[k] & 15) == 9))
			{
				fh.stroke_kind = i + 1;
				fh.stroke_reg  = loop[k] & 15;
			}
		}
	}
	return fh.stroke_kind;
}

/* This pixel's part of a line that is as wide as a pixel, with its middle
 * where it would be between the two ends.  How far that is from the pixel is
 * what the loop keeps in R0 to tell when to step. */
static int fh_stroke (uint32_t x, uint32_t y, uint32_t bytes, uint32_t c)
{
	const int	kind  = fh_stroke_kind();
	const int32_t	sc    = fh.scale;
	const int32_t	dx    = GSU.avReg[3] & 0xffff;
	const int32_t	dy    = GSU.avReg[fh.stroke_reg & 15] & 0xffff;
	const int32_t	go_x  = (int16_t) GSU.avReg[5];
	const int32_t	go_y  = (int16_t) GSU.avReg[6];
	const int32_t	major = (kind == 1) ? dx : dy;
	const int32_t	minor = (kind == 1) ? dy : dx;
	const int32_t	go    = (kind == 1) ? go_x : go_y;
	const int32_t	side  = (kind == 1) ? go_y : go_x;
	const int32_t	limit = (int32_t) GSU.vScreenHeight * sc;
	uint8_t	*cell[5];
	int32_t	off, i, j, n;

	if (!kind || !major || major > 255 || minor > major)
		return FALSE;
	if ((go != 1 && go != -1) || (side != 1 && side != -1))
		return FALSE;

	/* in halves of a finer pixel, times major */
	off = (((major - minor) >> 1) - minor - (int16_t) GSU.avReg[0]) * 2 * sc;
	if (off > 2 * sc * major || off < -2 * sc * major)
		return FALSE;

	for (i = 0; i < 5; i++)
		cell[i] = NULL;
	for (i = 0; i < sc; i++)
	{
		const int32_t	m = off + minor * (2 * i + 1 - sc) + major + 2 * major * 2 * sc;
		const int32_t	d = (m / (2 * major) - 2 * sc) * side;
		const int32_t	a = (go > 0) ? i : sc - 1 - i;

		for (j = 0; j < sc; j++)
		{
			const int32_t	fx = (int32_t) x * sc + ((kind == 1) ? a : d + j);
			const int32_t	fy = (int32_t) y * sc + ((kind == 1) ? d + j : a);
			const int32_t	px = fx / sc, py = fy / sc;

			if (fx < 0 || fy < 0 || px > 255 || fy >= limit)
				continue;

			/* The pixel itself, or one beside it: the loop is a pixel late
			   to step where the line is steepest, and the line half a one
			   further on at the far side of this pixel. */
			n = (kind == 1) ? py - (int32_t) y + 2 : px - (int32_t) x + 2;
			if (n < 0 || n > 4)
				continue;
			if (!cell[n])
			{
				const uint8_t	*tile = GSU.apvScreen[py >> 3] + GSU.x[px >> 3];
				const size_t	at    = (size_t) (tile - GSU.pvRam);
				uint32_t	id;

				if (at + bytes > fh_ram_size())
					continue;
				id = fh_own((uint32_t) (at >> 5), tile, bytes);
				fh.fine[id] = 1;
				cell[n] = fh_pixels(id) + ((py & 7) * 8 * sc + (px & 7)) * sc;
			}
			cell[n][(fy % sc) * 8 * sc + fx % sc] = (uint8_t) c;
		}
	}
	return TRUE;
}

void S9xFxHiresMark (void)
{
	const uint32_t	pc = (GSU.avReg[15] - 1) & 0xffff;     /* of the SBK */
	const uint32_t	at = GSU.vLastRamAdr;
	const uint32_t	x  = GSU.avReg[8] & 0xffff;
	const uint8_t	*code = GSU.pvPrgBank + pc;
	struct fh_edge	*edge;
	uint32_t	row;

	if (pc < FH_MARK_SBK || pc > 0xffff - sizeof(fh_mark))
		return;
	if (code != fh.mark)
	{
		fh.mark    = code;
		code      -= FH_MARK_SBK;
		fh.mark_ok = code[0] == fh_mark[0] && (code[1] == (fh_mark[1] | 9) || code[1] == (fh_mark[1] | 1))
			&& !memcmp(code + 2, fh_mark + 2, sizeof(fh_mark) - 2);
	}
	if (!fh.mark_ok || at >= FH_ROWS * 128 || (at & 127) != x >> 9)
		return;

	row = at >> 7;
	if (fh.edges->n[row] >= FH_ROW_EDGES)
	{
		fh.edges->n[row] = FH_ROW_EDGES + 1;
		return;
	}
	edge        = &fh.edges->edge[row][fh.edges->n[row]++];
	edge->x     = (uint16_t) x;
	edge->slope = (int16_t) GSU.avReg[6];
	edge->color = (uint8_t) (GSU.avReg[9] & 15);
	edge->up    = (GSU.avReg[10] & 0x8000) != 0;
}

/* The edge of a line, if what is in the table comes from it. */
static const struct fh_side *fh_side_at (uint32_t at, int32_t width)
{
	const struct fh_side	*side = &fh.sides->plain[at & (FH_SIDES - 1)];
	int32_t	x = side->x >> 16;

	if (side->at != at + 1)
		return NULL;
	x = (x < 0) ? 0 : (x > width) ? width : x;
	return (GSU.pvRam[at] == (uint8_t) x) ? side : NULL;
}

/* From where to where a line goes, in finer pixels. */
static int fh_side_ends (const struct fh_side *l, const struct fh_side *r, int32_t width, int32_t j, int32_t *from, int32_t *to)
{
	const int32_t	sc = fh.scale;
	const int64_t	a  = ((int64_t) l->x * sc + (int64_t) l->slope * j) >> 16;
	const int64_t	b  = ((int64_t) r->x * sc + (int64_t) r->slope * j) >> 16;

	*from = (a < 0) ? 0 : (a > width * sc) ? width * sc : (int32_t) a;
	*to   = ((b < 0) ? 0 : (b > width * sc) ? width * sc : (int32_t) b) - 1;
	return *from <= *to;
}

static void fh_side_line (uint32_t y, uint32_t bytes, uint32_t c, const struct fh_side *l, const struct fh_side *r, int32_t width)
{
	const int32_t	sc = fh.scale;
	int32_t	from[4], to[4], first = 256 * 4, end = -1, j;

	for (j = 0; j < sc; j++)
	{
		if (!fh_side_ends(l, r, width, j, &from[j], &to[j]))
			continue;
		if (first > from[j])
			first = from[j];
		if (end < to[j])
			end = to[j];
	}
	if (end >= 0)
		fh_spans(y, bytes, c, from, to, first, end);
}

/* A polygon that is so thin that no line of it has a whole pixel has no PLOT
 * at all.  Do it when the next one starts, or at the PLOT of something else. */
static void fh_thin_polygon (void)
{
	const uint32_t	bytes = (GSU.vMode == 3) ? 64 : 32;
	const uint32_t	low = fh.sides->low, high = fh.sides->high, option = fh.sides->option;
	const int32_t	width = (int32_t) fh_word(FH_SIDE_WIDTH);
	uint32_t	c = fh.sides->color, at;

	fh.current     = 0;
	fh.sides->high = 0;
	if (width > 256 || (!(option & 0x01) && !((bytes == 32) ? c & 0x0f : c)))
		return;
	if (bytes == 32 && !(option & 0x02))
		c = (c & 0x0f) * 0x11;
	/* If it has whole pixels it was left out for something else. */
	for (at = low; at < high; at += 2)
		if (GSU.pvRam[at] < GSU.pvRam[at + 1])
			return;
	for (at = low; at < high; at += 2)
	{
		const uint32_t	y = (at - FH_SIDE_TABLE) / 2;
		const struct fh_side	*l = fh_side_at(at, width), *r = fh_side_at(at + 1, width);

		if (l && r && l->of == fh.sides->of && r->of == fh.sides->of && y < GSU.vScreenHeight)
			fh_side_line(y, bytes, c, l, r, width);
	}
}

/* Before what is known of this line of it is put in `side`. */
static void fh_new_edge (struct fh_side *side)
{
	const int	first = fh_word(FH_SIDE_BOTTOM) == 0xffff;

	if (first && !fh.sides->first)
	{
		if (fh.sides->high)
			fh_thin_polygon();
		fh.sides->of++;
	}
	fh.sides->first = first;
	side->of        = fh.sides->of;
}

/* The STB of a line of an edge. */
void S9xFxHiresSide (void)
{
	const uint32_t	pc   = (GSU.avReg[15] - 1) & 0xffff;
	const uint32_t	at   = GSU.avReg[3] & 0xffff;
	const uint8_t	*code = GSU.pvPrgBank + pc;
	struct fh_side	*side;

	if (code != fh.side)
	{
		fh.side    = code;
		fh.side_ok = pc >= FH_SIDE_STB && pc <= 0xffff - sizeof(fh_side)
			&& !memcmp(code - FH_SIDE_STB, fh_side, sizeof(fh_side));
	}
	if (!fh.side_ok)
		return;
	side        = &fh.sides->plain[at & (FH_SIDES - 1)];
	fh_new_edge(side);
	side->x     = (int32_t) ((GSU.avReg[7] << 16) | (GSU.avReg[1] & 0xffff));
	side->slope = (int32_t) ((GSU.avReg[9] << 16) | (GSU.avReg[4] & 0xffff));
	side->at    = (uint32_t) (GSU.pvRamBank - GSU.pvRam) + at + 1;
	if (at >= FH_SIDE_TABLE && GSU.pvRamBank == GSU.pvRam)
	{
		const uint32_t	line = at & ~1u;

		if (!fh.sides->high || line < fh.sides->low)
			fh.sides->low = line;
		if (line >= fh.sides->high)
			fh.sides->high = line + 2;
		fh.sides->color  = GSU.vColorReg & 0xff;
		fh.sides->option = GSU.vPlotOptionReg;
	}
}

/* The first PLOT of a line between two of them.  Lines that have no whole
 * pixel are passed over by the loop, and done here with the one next to it. */
static int fh_between_line (uint32_t x, uint32_t y, uint32_t bytes, uint32_t c)
{
	const uint32_t	at    = (uint32_t) (GSU.pvRamBank - GSU.pvRam) + ((GSU.avReg[3] - 2) & 0xffff);
	const int32_t	left  = -(int32_t) (int16_t) GSU.avReg[8];     /* lines, with this one */
	const struct fh_side	*l, *r, *a, *b;
	const uint8_t	*table = GSU.pvRam + at;
	int32_t	width, k;

	if (left < 1 || at < 512 || at + 512 > fh_ram_size())
		return FALSE;
	if (table[0] != x || (GSU.avReg[12] & 0xffff) + 1 != (uint32_t) table[1] - table[0])
		return FALSE;

	width = (int32_t) fh_word(FH_SIDE_WIDTH);
	if (width > 256 || !(l = fh_side_at(at, width)) || !(r = fh_side_at(at + 1, width)))
		return FALSE;
	fh.sides->high = 0;      /* that is this one, and it has a pixel */
	fh_side_line(y, bytes, c, l, r, width);

	for (k = 1; k <= (int32_t) y && table[-2 * k] >= table[1 - 2 * k]; k++)
	{
		a = fh_side_at(at - 2 * k, width);
		b = fh_side_at(at + 1 - 2 * k, width);
		if (!a || !b || (a->of != l->of && b->of != r->of))
			break;
		fh_side_line(y - k, bytes, c, a, b, width);
	}
	for (k = 1; k < left && y + k < GSU.vScreenHeight && table[2 * k] >= table[1 + 2 * k]; k++)
	{
		a = fh_side_at(at + 2 * k, width);
		b = fh_side_at(at + 1 + 2 * k, width);
		if (!a || !b)
			break;
		fh_side_line(y + k, bytes, c, a, b, width);
	}
	return TRUE;
}

/* The first STW of a line of an edge with a texture. */
void S9xFxHiresCorner (void)
{
	const uint32_t	r13   = GSU.avReg[13] & 0xffff;
	const uint32_t	at    = GSU.avReg[11] & 0xffff;
	const uint8_t	*code = GSU.pvPrgBank + r13;
	struct fh_side	*side;

	if ((GSU.avReg[15] & 0xffff) != r13 + 2)
		return;
	if (code != fh.corner)
	{
		fh.corner    = code;
		fh.corner_ok = r13 >= 2 && r13 <= 0xffff - sizeof(fh_corner)
			&& !memcmp(code - 2, fh_corner, sizeof(fh_corner));
	}
	if (!fh.corner_ok)
		return;
	side          = &fh.sides->textured[at / (FH_ROW_BYTES / 2) & (FH_CORNERS - 1)];
	fh_new_edge(side);
	side->x       = (int32_t) ((GSU.avReg[7] << 16) | (GSU.avReg[0] & 0xffff));
	side->slope   = (int32_t) ((GSU.avReg[9] << 16) | (GSU.avReg[4] & 0xffff));
	side->u       = (uint16_t) GSU.avReg[1];
	side->v       = (uint16_t) GSU.avReg[2];
	side->u_slope = (int16_t) GSU.avReg[3];
	side->v_slope = (int16_t) GSU.avReg[5];
	side->at      = (uint32_t) (GSU.pvRamBank - GSU.pvRam) + at + 1;
}

static const struct fh_side *fh_corner_at (uint32_t at)
{
	const struct fh_side	*side = &fh.sides->textured[(at & 0xffff) / (FH_ROW_BYTES / 2) & (FH_CORNERS - 1)];

	return (side->at == at + 1 && fh_word(at) == (uint32_t) (side->x >> 16 & 0xffff)) ? side : NULL;
}

/* What a GETC there gives, or -1 if a PLOT does not show it. */
static int32_t fh_texel (uint32_t at, uint32_t bytes)
{
	const uint32_t	option = GSU.vPlotOptionReg;
	uint32_t	c = GSU.pvRomBank[at];

	if (option & 0x04)
		c = (c & 0xf0) | (c >> 4);
	if (option & 0x08)
		c = (GSU.vColorReg & 0xf0) | (c & 0x0f);
	if (!(option & 0x01) && !((GSU.vMode == 1 || (option & 0x08)) ? c & 0x0f : c))
		return -1;
	if (bytes == 32 && !(option & 0x02))
		c = (c & 0x0f) * 0x11;
	return (int32_t) c;
}

/* One line of finer pixels of a picture in ROM, up to and including the last.
 * `at` is where in it, 8.16, and goes by `step`, within `low` and `high`; the
 * first of each pair is the low byte of the address.  `row` is where to put it
 * in each tile, once known. */
static int fh_picture (uint8_t **row, uint32_t y, uint32_t bytes, int32_t j, int32_t from, int32_t to,
	const uint32_t *start, const int32_t *first, const int32_t *step, const int32_t *low, const int32_t *high)
{
	const int32_t	sc   = fh.scale;
	const int32_t	size = 8 * sc;
	int32_t	at[2], x, c = -1;
	uint32_t	place = 0x10000;

	at[0] = first[0];
	at[1] = first[1];
	for (x = from; x <= to; )
	{
		const int32_t	col  = x / size;
		const int32_t	last = ((col + 1) * size <= to) ? (col + 1) * size : to + 1;
		uint8_t	*out;

		if (!row[col])
		{
			const uint8_t	*tile = GSU.apvScreen[y >> 3] + GSU.x[col];
			const size_t	in    = (size_t) (tile - GSU.pvRam);
			uint32_t	id;

			if (in + bytes > fh_ram_size())
				return FALSE;
			id       = fh_own((uint32_t) (in >> 5), tile, bytes);
			row[col] = fh_pixels(id) + (y & 7) * sc * size;
			fh.fine[id] = 1;
		}
		out = row[col] + j * size + (x - col * size);
		for (; x < last; x++, out++)
		{
			const int32_t	u = (at[0] < low[0]) ? low[0] : (at[0] > high[0]) ? high[0] : at[0];
			const int32_t	v = (at[1] < low[1]) ? low[1] : (at[1] > high[1]) ? high[1] : at[1];
			const uint32_t	next = ((start[1] + (uint32_t) v) >> 8 & 0xff00) | ((start[0] + (uint32_t) u) >> 16 & 0xff);

			at[0] += step[0];
			at[1] += step[1];
			if (next != place)
			{
				place = next;
				c     = fh_texel(place, bytes);
			}
			if (c >= 0)
				*out = (uint8_t) c;
		}
	}
	return TRUE;
}

/* Pixels that are not there have no PLOT, so the first one of a line can be
 * any of them.  Is this one of the same line as the last? */
static int fh_same_line (uint32_t x, uint32_t y, uint32_t row, uint32_t end)
{
	if (fh.rest.row != row || fh.rest.end != end || fh.rest.y != y || x <= fh.rest.x)
		return FALSE;
	fh.rest.x = x;
	return TRUE;
}

static void fh_new_line (uint32_t x, uint32_t y, uint32_t row, uint32_t end)
{
	fh.rest.row = row;
	fh.rest.end = end;
	fh.rest.x   = x;
	fh.rest.y   = y;
}

/* A line and the ones between it and the next, with the texture taken at each
 * finer pixel.  The console has the right side's place in it at the last pixel,
 * not after it, and so has this from that pixel on. */
static void fh_textured_line (uint32_t y, uint32_t bytes, const struct fh_side *l, const struct fh_side *r, int32_t width)
{
	const int32_t	sc = fh.scale;
	uint8_t	*row[32];
	int32_t	j, k, from, to;

	memset(row, 0, sizeof(row));
	for (j = 0; j < sc; j++)
	{
		const int64_t	a = (int64_t) l->x * sc + (int64_t) l->slope * j;
		int64_t	wide = (int64_t) (r->x - (int64_t) l->x) * sc + (int64_t) (r->slope - (int64_t) l->slope) * j - ((int64_t) sc << 16);
		int32_t	step[2], at[2], low[2], high[2];         /* 8.16, from the left side on */
		uint32_t	start[2];

		if (!fh_side_ends(l, r, width, j, &from, &to))
			continue;
		if (wide < (int64_t) sc << 16)
			wide = (int64_t) sc << 16;
		for (k = 0; k < 2; k++)
		{
			const int32_t	left  = k ? l->v + l->v_slope * j / sc : l->u + l->u_slope * j / sc;
			const int32_t	right = k ? r->v + r->v_slope * j / sc : r->u + r->u_slope * j / sc;
			const int32_t	total = (int32_t) (int16_t) (right - left) * 256;

			start[k] = (uint32_t) left << 8;
			low[k]   = (total < 0) ? total : 0;
			high[k]  = (total < 0) ? 0 : total;
			step[k]  = (int32_t) ((int64_t) total * 65536 / wide);
			at[k]    = (int32_t) (step[k] * ((int64_t) from * 65536 - a) / 65536);
		}
		if (!fh_picture(row, y, bytes, j, from, to, start, at, step, low, high))
			return;
	}
}

/* Does the console draw nothing of it? */
static int fh_row_is_empty (uint32_t at, int32_t width)
{
	const int32_t	from = (int16_t) fh_word(at);

	return from >= width || (int16_t) fh_word(at + FH_ROW_BYTES / 2) <= ((from < 0) ? 0 : from);
}

static int fh_textured_start (uint32_t x, uint32_t y, uint32_t bytes)
{
	const uint32_t	at    = (uint32_t) (GSU.pvRamBank - GSU.pvRam) + ((GSU.avReg[3] - FH_ROW_BYTES) & 0xffff);
	const int32_t	left  = (int32_t) (GSU.avReg[10] & 0xffff);     /* lines, with this one */
	const uint32_t	end   = x + (GSU.avReg[12] & 0xffff);
	const struct fh_side	*l, *r, *a, *b;
	int32_t	width, k;

	if (left > 256 || (at & 0xffff) < 256 * FH_ROW_BYTES / 8 || at + 256 * FH_ROW_BYTES > fh_ram_size())
		return FALSE;
	if (fh_same_line(x, y, at, end + 1))
		return TRUE;

	width = (int32_t) fh_word(FH_SIDE_WIDTH);
	l     = fh_corner_at(at);
	r     = fh_corner_at(at + FH_ROW_BYTES / 2);
	if (width > 256 || !l || !r)
		return FALSE;
	fh_new_line(x, y, at, end + 1);
	fh_textured_line(y, bytes, l, r, width);

	for (k = 1; k <= (int32_t) y && (uint32_t) (k * FH_ROW_BYTES) <= (at & 0xffff) && fh_row_is_empty(at - k * FH_ROW_BYTES, width); k++)
	{
		a = fh_corner_at(at - k * FH_ROW_BYTES);
		b = fh_corner_at(at - k * FH_ROW_BYTES + FH_ROW_BYTES / 2);
		if (!a || !b || (a->of != l->of && b->of != r->of))
			break;
		fh_textured_line(y - k, bytes, a, b, width);
	}
	for (k = 1; k < left && y + k < GSU.vScreenHeight && fh_row_is_empty(at + k * FH_ROW_BYTES, width); k++)
	{
		a = fh_corner_at(at + k * FH_ROW_BYTES);
		b = fh_corner_at(at + k * FH_ROW_BYTES + FH_ROW_BYTES / 2);
		if (!a || !b)
			break;
		fh_textured_line(y + k, bytes, a, b, width);
	}
	return TRUE;
}

static int32_t fh_root (int32_t of)
{
	int32_t	root = 0, bit;

	for (bit = 1 << 9; bit; bit >>= 1)
		if ((root + bit) * (root + bit) <= of)
			root += bit;
	return root;
}

/* Which line of which size of disc is it that has its width there? */
static int fh_disc_line (uint32_t at, int32_t *size, int32_t *line)
{
	const int32_t	n = (int32_t) at - FH_DISC_SIZES;
	int32_t	root;

	if (n < 1 || n >= 80 * 80)
		return FALSE;
	root  = fh_root(n);
	*size = root + 1;
	*line = n - root * root - root;
	return TRUE;
}

/* From where to where the disc goes in a line of finer pixels, by where the
 * middle of each of those is.  It is as wide as on the console. */
static int fh_disc_ends (int32_t middle, int32_t size, int32_t line, int32_t j, int32_t width, int32_t *from, int32_t *to)
{
	/* in halves of a finer pixel */
	const int32_t	sc     = fh.scale;
	const int32_t	radius = (2 * size - 1) * sc;
	const int32_t	down   = 2 * sc * line + 2 * j + 1 - sc;
	const int32_t	x      = (2 * middle + 1) * sc;
	const int32_t	left   = radius * radius - down * down;
	int32_t	half;

	if (left < 0)
		return FALSE;
	half  = fh_root(left);
	*from = (x - half <= 0) ? 0 : (x - half) / 2;
	*to   = (x + half < 1) ? -1 : (x + half - 1) / 2;
	if (*to >= width * sc)
		*to = width * sc - 1;
	return *from <= *to;
}

static int fh_disc_start (uint32_t x, uint32_t y, uint32_t bytes, uint32_t c)
{
	const uint32_t	at     = (GSU.avReg[14] - 1) & 0xffff;
	const int32_t	middle = (int16_t) GSU.avReg[10];
	const int32_t	half   = GSU.pvRomBank[at];
	const int32_t	width  = (int32_t) fh_word(FH_SIDE_WIDTH);
	/* also the tiles that only the console's pixels are in */
	int32_t	first = (int32_t) x * fh.scale, end = (int32_t) (x + (GSU.avReg[12] & 0xffff) + 1) * fh.scale - 1;
	int32_t	from[4], to[4], size, line, j;

	if (GSU.vRomBankReg != FH_DISC_BANK || width > 256 || end >= 256 * fh.scale || !fh_disc_line(at, &size, &line)
			|| (int32_t) x != ((middle < half) ? 0 : middle - half))
		return FALSE;
	for (j = 0; j < fh.scale; j++)
	{
		if (!fh_disc_ends(middle, size, line, j, width, &from[j], &to[j]))
		{
			from[j] = 0;
			to[j]   = -1;
			continue;
		}
		if (first > from[j])
			first = from[j];
		if (end < to[j])
			end = to[j];
	}
	fh_spans(y, bytes, c, from, to, first, end);
	return TRUE;
}

/* A picture that goes too fast is not one, and would not fit in `at`. */
static int fh_step_is_sane (uint32_t step)
{
	return ((step + 0x2000) & 0xffff) < 0x4000;
}

static const int32_t	fh_no_low[2]  = { -0x7fffffff, -0x7fffffff };
static const int32_t	fh_no_high[2] = { 0x7fffffff, 0x7fffffff };

static int fh_wheel_start (uint32_t x, uint32_t y, uint32_t bytes)
{
	const uint32_t	r3     = GSU.avReg[3] & 0xffff, r9 = GSU.avReg[9] & 0xffff;
	const uint32_t	ptr    = GSU.avReg[4] & 0xffff;
	const int32_t	middle = (int16_t) (x + GSU.avReg[12] + 1 + GSU.avReg[6]);
	const int32_t	sc     = fh.scale;
	const int32_t	width  = (int32_t) fh_word(FH_SIDE_WIDTH);
	uint8_t	*row[32];
	uint32_t	start[2];
	int32_t	size, line, from, to, j, x_step, y_step, at[2], step[2];

	if (fh_same_line(x, y, ptr | (r9 << 16), ((uint32_t) middle & 0xffff) | (r3 << 16)))
		return TRUE;
	if (width > 256 || !fh_disc_line((ptr - 1) & 0xffff, &size, &line) || !fh_step_is_sane(GSU.avReg[5]) || !fh_step_is_sane(GSU.avReg[10]))
		return FALSE;
	fh_new_line(x, y, ptr | (r9 << 16), ((uint32_t) middle & 0xffff) | (r3 << 16));

	memset(row, 0, sizeof(row));
	x_step   = (int16_t) GSU.avReg[5];
	y_step   = (int16_t) GSU.avReg[10];
	start[0] = r3 << 8;
	start[1] = r9 << 8;
	step[0]  = y_step * 256 / sc * (2 * size - 2) / (2 * size - 1);
	step[1]  = x_step * 256 / sc * (2 * size - 2) / (2 * size - 1);
	for (j = 0; j < sc; j++)
	{
		int64_t	right, down;

		if (!fh_disc_ends(middle, size, line, j, width, &from, &to))
			continue;
		/* From the middle, in halves of a finer pixel and 2 * size - 1 parts of
		   that.  The rim is half a pixel further out than the middle of the
		   last one, but has the same of the picture. */
		right = (int64_t) (2 * from + 1 - (2 * middle + 1) * sc) * (2 * size - 2);
		down  = (int64_t) (2 * j + 1 - sc) * (2 * size - 2) - 2 * sc * line;
		at[0] = (int32_t) ((y_step * right - x_step * down) * (128 / sc) / (2 * size - 1));
		at[1] = (int32_t) ((x_step * right + y_step * down) * (128 / sc) / (2 * size - 1));
		if (!fh_picture(row, y, bytes, j, from, to, start, at, step, fh_no_low, fh_no_high))
			break;
	}
	return TRUE;
}

static int fh_scaled_start (uint32_t x, uint32_t y, uint32_t bytes)
{
	const uint32_t	r4 = GSU.avReg[4] & 0xffff, r7 = GSU.avReg[7] & 0xffff;
	const uint32_t	r9 = GSU.avReg[9] & 0xffff, r10 = GSU.avReg[10] & 0xffff;
	const int32_t	sc = fh.scale;
	uint8_t	*row[32];
	uint32_t	start[2];
	int32_t	at[2], step[2], low[2], high[2], last, j;

	if (fh_same_line(x, y, r4 | (r7 << 16), r9 | (r10 << 16)))
		return TRUE;
	if (!r9 || r4 + r9 > 256 || x - r4 + (GSU.avReg[12] & 0xffff) + 1 != r9 || !fh_step_is_sane(GSU.avReg[3]) || !fh_step_is_sane(GSU.avReg[5]))
		return FALSE;
	fh_new_line(x, y, r4 | (r7 << 16), r9 | (r10 << 16));

	memset(row, 0, sizeof(row));
	start[0] = (GSU.avReg[6] & 0xffff) << 8;
	start[1] = r7 << 8;
	at[0]    = 0;
	step[0]  = (int16_t) GSU.avReg[5] * 256 / sc;
	step[1]  = 0;
	/* Not past what the console has in the last pixel and the last line: there
	   is another picture there. */
	last     = (int16_t) GSU.avReg[5] * 256 * (int32_t) (r9 - 1);
	low[0]   = (last < 0) ? last : 0;
	high[0]  = (last < 0) ? 0 : last;
	low[1]   = fh_no_low[1];
	high[1]  = fh_no_high[1];
	for (j = 0; j < sc; j++)
	{
		at[1] = (r10 == 0xffff) ? 0 : (int16_t) GSU.avReg[3] * 256 / sc * j;
		if (!fh_picture(row, y, bytes, j, (int32_t) r4 * sc, (int32_t) (r4 + r9) * sc - 1, start, at, step, low, high))
			break;
	}
	return TRUE;
}

/* Which of the loops of Dirt Racer is this in? */
static int fh_loop_kind (void)
{
	const uint32_t	r13   = GSU.avReg[13] & 0xffff;
	const uint32_t	pc    = GSU.avReg[15] & 0xffff;
	const uint8_t	*code = GSU.pvPrgBank + r13;

	if (code != fh.plots)
	{
		int	k = (int) (sizeof(fh_loops) / sizeof(fh_loops[0]));

		while (--k && (r13 < fh_loops[k].at || r13 - fh_loops[k].at + fh_loops[k].size > 0xffff
				|| memcmp(code - fh_loops[k].at, fh_loops[k].code, fh_loops[k].size)))
			;
		fh.plots      = code;
		fh.plots_kind = k;
	}
	return (pc == r13 || pc == r13 + fh_loops[fh.plots_kind].after) ? fh.plots_kind : FH_NO_LOOP;
}

/* The first PLOT of a line in one of them.  If it is a plain one the others
 * come one after the other. */
static int fh_loop_line (uint32_t x, uint32_t y, uint32_t bytes, uint32_t c)
{
	const int	kind = fh_loop_kind();

	fh.rest.left = 0;
	if (fh.sides->high && kind != FH_BETWEEN)
		fh_thin_polygon();
	switch (kind)
	{
		case FH_BETWEEN:
			if (!fh_between_line(x, y, bytes, c))
				return FALSE;
			break;
		case FH_DISC:
			if (!fh_disc_start(x, y, bytes, c))
				return FALSE;
			break;
		case FH_TEXTURED:
			return fh_textured_start(x, y, bytes);
		case FH_WHEEL:
			return fh_wheel_start(x, y, bytes);
		case FH_SCALED:
			return fh_scaled_start(x, y, bytes);
		default:
			return FALSE;
	}
	fh.rest.left = GSU.avReg[12] & 0xffff;
	fh.rest.x    = x + 1;
	fh.rest.y    = y;
	return TRUE;
}

/* The first PLOT of a line of the fill: do the line, and the ones between it
 * and the next, with the edges as they are there.  Not if what the game has
 * in its buffer does not come from the edges that were seen. */
static int fh_fill_line (uint32_t y, uint32_t bytes)
{
	const uint32_t	r13   = GSU.avReg[13] & 0xffff;
	const uint32_t	pc    = GSU.avReg[15] & 0xffff;
	const int32_t	sc    = fh.scale;
	const int32_t	width = (int32_t) (GSU.avReg[12] & 0xffff) * 4;
	const uint32_t	row   = (GSU.avReg[4] & 0x7fff) >> 7;
	const uint8_t	*code = GSU.pvPrgBank + r13;
	uint8_t	native[128], c[4];
	uint32_t	edges = 0;               /* a bit for each tile with one */
	int32_t	i, j, k, n, col;

	if (pc != ((r13 + 9) & 0xffff) && pc != ((r13 + FH_FILL_EDGE + 9) & 0xffff))
		return FALSE;
	if (r13 > 0xffff - FH_FILL_EDGE - 9 || !width || width > 256 || bytes != 32)
		return FALSE;
	if (code != fh.fill)
	{
		fh.fill    = code;
		fh.fill_ok = !memcmp(code, fh_fill, sizeof(fh_fill))
			&& !memcmp(code + FH_FILL_EDGE, fh_fill_edge, sizeof(fh_fill_edge));
	}
	if (!fh.fill_ok)
		return FALSE;

	n = fh.edges->n[row];
	fh.edges->n[row] = 0;     /* the loop clears it as it goes */
	if (!n || n > FH_ROW_EDGES)
		return FALSE;

	memset(native, 0, sizeof(native));
	for (i = 0; i < n; i++)
	{
		const struct fh_edge	*edge = &fh.edges->edge[row][i];
		const uint32_t	x = edge->x >> 8;

		native[x >> 1] ^= (x & 1) ? edge->color : edge->color << 4;
	}
	if (memcmp(native, GSU.pvRam + row * 128, width >> 1))
		return FALSE;

	for (i = 0; i < n; i++)
	{
		const struct fh_edge	*edge = &fh.edges->edge[row][i];

		for (j = 0; j < sc; j++)
		{
			/* from the next on */
			k = (((int32_t) edge->x * sc + (int32_t) edge->slope * (edge->up ? sc - 1 - j : j)) >> 8) + 1;
			if (k < 0)
				k = 0;
			if (k < width * sc)
			{
				fh.line[j][k] ^= edge->color;
				edges         |= (uint32_t) 1 << (k / (8 * sc));
			}
		}
	}
	for (j = 0; j < sc; j++)
		c[j] = GSU.vColorReg & 15;

	for (col = 0; col * 8 < width; col++)
	{
		const uint8_t	*tile = GSU.apvScreen[y >> 3] + GSU.x[col];
		const size_t	at    = (size_t) (tile - GSU.pvRam);
		const int	there = at + bytes <= fh_ram_size();
		const int32_t	size  = ((width - col * 8 < 8) ? width - col * 8 : 8) * sc;
		const uint8_t	one   = c[0] ^ fh.line[0][col * 8 * sc];
		uint8_t	other = 0, nowhere[8 * 4 * 4];
		uint8_t	*out  = nowhere;
		uint32_t	id = 0;

		if (there)
		{
			id  = fh_own((uint32_t) (at >> 5), tile, bytes);
			out = fh_pixels(id) + (y & 7) * sc * 8 * sc;
		}
		for (j = 0; j < sc; j++, out += 8 * sc)
		{
			uint8_t	*line = fh.line[j] + col * 8 * sc;
			uint64_t	eight = fh_eight(c[j] * 0x11u), turn = 0;

			for (i = 0; i < size; i += 8)
			{
				if ((edges >> col) & 1)
					memcpy(&turn, line + i, 8);
				if (turn)
				{
					for (k = i; k < i + 8; k++)
					{
						c[j]   ^= line[k];
						other  |= c[j] ^ one;
						out[k]  = (uint8_t) (c[j] * 0x11);
					}
					memset(line + i, 0, 8);
					eight = fh_eight(c[j] * 0x11u);
				}
				else
				{
					other |= c[j] ^ one;
					memcpy(out + i, &eight, 8);
				}
			}
		}
		if (other && there)
			fh.fine[id] = 1;
	}
	return TRUE;
}

/* ---------------------------------------------------------------- */
/* walls in strips                                                  */
/* ---------------------------------------------------------------- */

/* The sine of an angle that has 0x10000 for all around, 2.14. */
static int32_t fh_sine (uint32_t angle)
{
	const int	back = (angle & 0x8000) != 0;
	int32_t	z, zz, y;

	angle &= 0x7fff;
	if (angle > 0x4000)
		angle = 0x8000 - angle;
	/* z - z^3 / 6 + z^5 / 120 - z^7 / 5040 of a quarter */
	z  = (int32_t) ((angle * 51472) >> 14);          /* 1.15 of pi / 2 */
	zz = (z * (z >> 1)) >> 14;
	y  = 32768 - zz / 42;
	y  = 32768 - (int32_t) (((int64_t) zz * y) >> 15) / 20;
	y  = 32768 - (int32_t) (((int64_t) zz * y) >> 15) / 6;
	y  = (int32_t) (((int64_t) z * y) >> 16);
	return back ? -y : y;
}

static int32_t fh_signed (uint32_t v)
{
	return (v & 0x8000) ? (int32_t) v - 0x10000 : (int32_t) v;
}

/* The records of the walls that are on the screen. */
static void fh_read_segments (struct fh_walls *w)
{
	const uint8_t	*code = fh.segments;
	uint32_t	at, end;
	int	i;

	w->segments = 0;
	if (!code)
		return;
	at  = (code[1] | ((uint32_t) code[2] << 8)) + FH_SEGMENT_BYTES;
	end = fh_word(code[5] * 2);
	for (i = 0; i < FH_SEGMENTS && at < end && end < 0x10000; i++, at += FH_SEGMENT_BYTES)
	{
		struct fh_segment	*g    = &w->segment[w->segments];
		const uint32_t	angle = fh_word(at + FH_SEG_ANGLE);

		g->at     = at;
		g->first  = fh_word(at + FH_SEG_PIECES);
		g->end    = fh_word(at + FH_SEG_PIECES + 2);
		if (fh_word(at) == 0xffff || g->first >= g->end)
			continue;
		g->sine   = fh_sine(angle);
		g->cosine = fh_sine(angle + 0x4000);
		g->far    = fh_signed(fh_word(at + FH_SEG_ANGLE + 2));
		g->start  = (int32_t) (fh_word(at + FH_SEG_ANGLE + 4) + GSU.pvRam[(at + FH_SEG_FACE) & 0xffff]);
		w->segments++;
	}
}

static int16_t fh_segment_of (const struct fh_walls *w, uint32_t piece, int16_t last)
{
	int	i;

	if (last >= 0 && piece >= w->segment[last].first && piece < w->segment[last].end)
		return last;
	for (i = 0; i < w->segments; i++)
		if (piece >= w->segment[i].first && piece < w->segment[i].end)
			return (int16_t) i;
	return -1;
}

/* The console has a piece for each time that a texture starts again, from the
 * top down, and leaves out a few texels in between.  Here that is one piece. */
static int fh_goes_on (struct fh_piece *above, const struct fh_piece *p)
{
	int32_t	height, period;

	if (above->y != p->y - p->n || above->step != p->step || above->column != p->column
			|| above->rom != p->rom || above->map != p->map || above->segment != p->segment)
		return FALSE;
	height = p->v + p->n * p->step - above->v;
	period = (p->height < 256) ? p->height * 256 : (height + 0x1000) & ~0x1fff;
	if (!period || (above->period && above->period != period)
			|| height - period > 4 * p->step + 0x400 || period - height > 4 * p->step + 0x400)
		return FALSE;
	above->period = period;
	above->v      = p->v;
	above->y      = p->y;
	above->n     += p->n;
	return TRUE;
}

/* The lists, as they are in GSU RAM.  Only a piece that can be one is taken. */
static void fh_read_strips (struct fh_walls *w)
{
	const uint8_t	*code = fh.strips;
	const uint32_t	table = (code[3] | ((uint32_t) code[4] << 8)) + 2;
	const uint8_t	*maps = GSU.apvRomBank[code[1] & 0x7f];
	int16_t	last = -1;
	int	n = 0, i, links;

	fh_read_segments(w);
	for (i = 0; i < FH_STRIPS; i++)
	{
		uint32_t	at = fh_word(table + i * 2);

		w->first[i] = (int16_t) n;
		for (links = 0; at && links < 32 && n < FH_PIECES; at = fh_word(at + 12), links++)
		{
			struct fh_piece	*p = &w->piece[n];
			const uint32_t	size = fh_word(at), where = fh_word(at + 4), v = fh_word(at + 8);

			p->n      = (uint8_t) size;
			p->y      = (uint8_t) where;
			p->step   = (int32_t) fh_word(at + 2);
			p->v      = (int32_t) (((v >> 8) << 8) | (v & 0xff));
			p->column = (uint16_t) fh_word(at + 6);
			p->part   = (uint8_t) fh_word(at + 10);
			p->x      = (uint8_t) (fh_word(at + 10) >> 8);
			p->segment = last = fh_segment_of(w, at, last);
			p->height  = 256;
			if (last >= 0 && (GSU.pvRam[(w->segment[last].at + p->part) & 0xffff] & 0xfe))
				p->height = GSU.pvRam[(w->segment[last].at + p->part) & 0xffff] & 0xfe;
			p->map    = maps + (size & 0xff00);
			p->rom    = GSU.apvRomBank[(where >> 8) & 0x7f];
			p->next   = p->prev = -1;
			if (!p->n || !p->step || p->step > 0x1fff || p->y >= FH_STRIP_H || p->n > p->y + 1)
				continue;
			p->period = 0;
			if (n == w->first[i] || !fh_goes_on(p - 1, p))
				n++;
		}
	}
	w->first[FH_STRIPS] = (int16_t) n;

	for (i = 0; i < n; i++)
	{
		struct fh_piece	*p = &w->piece[i];

		p->fine   = p->step * 256;
		p->middle = p->v * 256 + (2 * p->y + 1 - 2 * FH_HORIZON) * p->step * 128;
	}
}

/* Where in the texture a line of the screen is, 16.16 for 1/256. */
static int32_t fh_texture_at (const struct fh_piece *p, int32_t y)
{
	return p->middle + (int32_t) (((int64_t) (FH_HORIZON * 256 - y) * p->fine) >> 8);
}

/* An end as the console draws it: between two pixels. */
static int32_t fh_native_end (const struct fh_piece *p, int top)
{
	return ((int32_t) p->y + 1 - (top ? p->n : 0)) << 8;
}

/* The line of the screen, in 1/256, that shows this much of the texture. */
static int32_t fh_line_of (const struct fh_piece *p, int32_t v)
{
	return FH_HORIZON * 256 + (int32_t) (((int64_t) (p->middle - v) * 256) / p->fine);
}

/* The console has the step in 1/256.  Close to a wall that is too coarse: many
 * strips have the same one, and then the next.  Along a wall it goes from the
 * one to the other evenly, or where it is never the same twice, close to what
 * is halfway from the one before to the one after. */
static void fh_smooth (struct fh_walls *w, int first)
{
	int	i, k, n, last, next, before = -1;

	for (i = first; i >= 0; before = last, i = next)
	{
		const int32_t	step = w->piece[i].step;
		int32_t	from = step * 256, to = from, d;

		for (n = 1, last = i; (next = w->piece[last].next) >= 0 && w->piece[next].step == step; n++)
			last = next;
		if (n < 2)
		{
			if (before >= 0 && next >= 0 && (d = w->piece[before].step + w->piece[next].step - 2 * step) >= -2 && d <= 2)
				w->piece[i].fine = from + d * 64;
			continue;
		}
		if (before >= 0 && (d = w->piece[before].step - step) >= -2 && d <= 2)
			from += d * 128;
		if (next >= 0 && (d = w->piece[next].step - step) >= -2 && d <= 2)
			to += d * 128;
		for (k = 0; k < n; k++, i = w->piece[i].next)
			w->piece[i].fine = from + (to - from) * (2 * k + 1) / (2 * n);
	}
}

/* The straight line that is closest to these ends, and how far off it is at
 * most. */
static int32_t fh_straight (const int32_t *end, int n, int32_t *at, int32_t *slope)
{
	int32_t	sum = 0, tilt = 0, off = 0, d;
	int	i;

	/* in halves of a strip from the middle one */
	for (i = 0; i < n; i++)
	{
		sum  += end[i];
		tilt += end[i] / 4 * (2 * i - n + 1);
	}
	*at    = sum / n;
	*slope = tilt * 24 / (((int32_t) n * n - 1) * n);
	for (i = 0; i < n; i++)
	{
		d = *at + *slope * (2 * i - n + 1) / 2 - end[i];
		if (d < 0)
			d = -d;
		if (off < d)
			off = d;
	}
	return off;
}

/* How many of these ends, from the first, are on one straight line. */
static int fh_line_along (const int32_t *end, int n, int32_t *at, int32_t *slope)
{
	int32_t	a, b;
	int	k;

	*at    = *slope = 0;
	for (k = 2; k <= n && fh_straight(end, k, &a, &b) <= 160; k++)
	{
		*at    = a;
		*slope = b;
	}
	return k - 1;
}

/* Where one end of a wall is, for all the strips it has.  It is at the same
 * place in the texture along the wall, which says exactly where that is on the
 * screen.  Where it is not, as with something else in front of it, it is on a
 * line as straight as the console's pixels are. */
static void fh_find_end (struct fh_walls *w, int first, int top)
{
	struct fh_piece	*p[FH_STRIPS];
	int32_t	end[FH_STRIPS];
	int	n = 0, i, j, k;

	for (; first >= 0 && n < FH_STRIPS; first = w->piece[first].next, n++)
	{
		p[n]   = &w->piece[first];
		end[n] = p[n]->end[top] = fh_native_end(p[n], top);
		p[n]->line[top] = 0;
	}

	for (i = 0; i < n; i = j)
	{
		int32_t	from = -0x7fffffff, to = 0x7fffffff, at, slope;
		int	same, line;

		j = i + 1;
		for (k = i; k < n && end[k] > 0 && end[k] < FH_STRIP_H * 256; k++)
		{
			/* half a pixel to either side, and a quarter for how it is rounded */
			const int32_t	a = fh_texture_at(p[k], end[k] + 192);
			const int32_t	b = fh_texture_at(p[k], end[k] - 192);

			if ((from > a ? from : a) >= (to < b ? to : b))
				break;
			if (from < a)
				from = a;
			if (to > b)
				to = b;
		}
		same = k;
		/* the ones that the screen cuts off are not on it */
		for (k = i; k < n && end[k] > 0 && end[k] < FH_STRIP_H * 256; k++)
			;
		line = i + fh_line_along(end + i, k - i, &at, &slope);

		if (same - i >= 2 && same >= line)
		{
			const int32_t	eight = to & ~0x7ffff;
			const int32_t	v     = (eight > from) ? eight : from + (to - from) / 2;

			for (j = same, k = i; k < j; k++)
			{
				p[k]->end[top]  = fh_line_of(p[k], v);
				p[k]->line[top] = (uint8_t) (i + 1);
			}
		}
		else if (line - i >= 3)
			for (j = line, k = i; k < j; k++)
			{
				p[k]->end[top]  = at + slope * (2 * (k - i) - (j - i) + 1) / 2;
				p[k]->line[top] = (uint8_t) (i + 1);
			}
	}
}

/* The first finer line with its middle below this. */
static int fh_line_from (int32_t end)
{
	const int32_t	half = 128 / fh.scale;
	const int32_t	y    = (end + half - 1 + 512) / (2 * half) - 2 * fh.scale;

	return (y < 0) ? 0 : (y > FH_STRIP_H * fh.scale) ? FH_STRIP_H * fh.scale : (int) y;
}

/* An end somewhere else in the strip: towards the strip beside it or on from
 * the other, if it is on a line with that or all but at the same place. */
static int32_t fh_slant (int32_t end, int line, const int32_t *prev, int prev_line, const int32_t *next, int next_line, int32_t x)
{
	int	i;

	for (i = 0; i < 2; i++)
	{
		const int	back = (x < 0) != i;
		const int32_t	*to  = back ? prev : next;
		int32_t	d;

		if (!to)
			continue;
		d = *to - end;
		if ((line && line == (back ? prev_line : next_line)) || (d >= -384 && d <= 384))
			return end + (back ? -d : d) * x / 256;
	}
	return end;
}

static int32_t fh_end_at (const struct fh_walls *w, const struct fh_piece *p, int top, int32_t x)
{
	const struct fh_piece	*prev = (p->prev >= 0) ? &w->piece[p->prev] : NULL;
	const struct fh_piece	*next = (p->next >= 0) ? &w->piece[p->next] : NULL;

	return fh_slant(p->end[top], p->line[top], prev ? &prev->end[top] : NULL, prev ? prev->line[top] : 0,
			next ? &next->end[top] : NULL, next ? next->line[top] : 0, x);
}

/* A column of a texture: so many of one, or so many that follow. */
static void fh_read_column (struct fh_walls *w, const uint8_t *rom, uint32_t at, const uint8_t *map, uint32_t height)
{
	uint32_t	n = 0, k, count;

	if (w->texture_at == rom + at && w->texture_map == map)
		return;
	w->texture_at  = rom + at;
	w->texture_map = map;
	while (n < height)
	{
		count = rom[at++ & 0xffff];
		if (!count)
			break;
		if (count & 0x80)
		{
			const uint8_t	c = map[rom[at++ & 0xffff]];

			for (k = 256 - count; k && n < height; k--)
				w->texture[n++] = c;
		}
		else
			for (k = count; k && n < height; k--)
				w->texture[n++] = map[rom[at++ & 0xffff]];
	}
	w->length = (int32_t) n;
}

/* The column that is this far from the middle of the strip, in 1/256 of one.
 * The console has it for the middle, and from a tangent that is not exact. */
static void fh_find_column (struct fh_walls *w, const struct fh_piece *p, int32_t x)
{
	const struct fh_segment	*g;
	const int32_t	one = FH_MIDDLE * 256;
	const uint8_t	*table;
	uint32_t	at, texture, column;
	int64_t	along, away, far;
	int32_t	place;

	if (p->segment < 0)
	{
		fh_read_column(w, p->rom, p->column, p->map, p->height);
		return;
	}
	g       = &w->segment[p->segment];
	at      = g->at + p->part;

	x       = one - p->x * 256 - x;
	away    = (int64_t) one * g->cosine + (int64_t) x * g->sine;
	/* all but along the line of sight */
	if (away < one * 64 && away > -one * 64)
	{
		fh_read_column(w, p->rom, p->column, p->map, p->height);
		return;
	}
	along   = (int64_t) x * g->cosine - (int64_t) one * g->sine;
	far     = along * g->far;
	away   *= 2;
	if (away < 0)
	{
		far  = -far;
		away = -away;
	}
	/* rounded down */
	far     = (far >= 0) ? far / away : -((away - 1 - far) / away);
	place   = (int32_t) (g->start - far) & GSU.pvRam[(at + 1) & 0xffff];
	texture = fh_word(at + 2) + 2 + (uint32_t) place * 3;
	table   = GSU.apvRomBank[fh.segments[FH_SEGMENT_COLUMN + 1] & 0x7f];
	column  = table[texture & 0xffff] | ((uint32_t) table[(texture + 1) & 0xffff] << 8);
	fh_read_column(w, GSU.apvRomBank[table[(texture + 2) & 0xffff] & 0x7f], column, p->map, p->height);
}

static void fh_draw_piece (struct fh_walls *w, const struct fh_piece *p, int strip)
{
	const int32_t	sc = fh.scale, half = 128 / sc;
	int32_t	i;

	for (i = 0; i < 2 * sc; i++)
	{
		/* from the middle of the strip, in strips, 8.8 */
		const int32_t	x = ((2 * i + 1) * 128) / (2 * sc) - 128;
		const struct fh_piece	*q = NULL;
		int32_t	step = p->fine, f = x, y0, y1, v;
		int64_t	end;
		uint16_t	*out;

		/* Straight to the strip on that side, or on from the other. */
		if (p->prev >= 0 && (x < 0 || p->next < 0))
		{
			q = &w->piece[p->prev];
			f = -x;
		}
		else if (p->next >= 0)
			q = &w->piece[p->next];
		if (q)
			step += ((q->fine - p->fine) * f) / 256;

		/* the lines whose middle is in between */
		y0 = fh_line_from(fh_end_at(w, p, 1, x));
		y1 = fh_line_from(fh_end_at(w, p, 0, x)) - 1;
		if (y1 < y0)
			continue;
		fh_find_column(w, p, x);
		if (!w->length)
			continue;

		v = fh_texture_at(p, (2 * y1 + 1) * half);
		if (q)
			v += (int32_t) (((int64_t) (fh_texture_at(q, (2 * y1 + 1) * half) - v) * f) / 256);
		step  /= sc;
		out    = w->layer + (size_t) y1 * FH_STRIP_W * sc + strip * 2 * sc + i;
		/* mostly it is all within the texture, from the first line to the last */
		if (!p->period && y1 - y0 < FH_STRIP_H * 4 && v >= 0 && v >> 16 < w->length
				&& (end = v + (int64_t) step * (y1 - y0)) >= 0 && end >> 16 < w->length)
		{
			for (; y1 >= y0; y1--, v += step, out -= FH_STRIP_W * sc)
				*out = w->texture[v >> 16];
			continue;
		}
		for (; y1 >= y0; y1--, v += step, out -= FH_STRIP_W * sc)
		{
			int32_t	t = (v < 0) ? 0 : v >> 16;

			if (p->period)
				t %= p->period >> 8;

			*out = w->texture[(t < w->length) ? t : w->length - 1];
		}
	}
}

/* The list of what is not wall, for each strip and line. */
static void fh_read_planes (struct fh_walls *w)
{
	const uint8_t	*code = fh.strips;
	const uint8_t	*rom  = GSU.apvRomBank[code[FH_SKY_BANK] & 0x7f];
	const uint32_t	turn  = ((((0 - fh_word(code[FH_PLANE_SKY + 2] * 2)) * 4) >> 8) & 0xff)
			+ fh_word(code[FH_PLANE_SKY + 10] * 2) * 2;
	const uint32_t	sheet = (fh_word(code[FH_SKY_SHEET] * 2) & 2) ? 0xc000 : 0x8000;
	const uint32_t	size  = (sheet == 0xc000) ? 0xffff : 0xbfff;
	uint32_t	at = fh_word(code[FH_PLANE_LIST + 3] * 2);
	int	runs, k;

	for (runs = 0; runs < FH_STRIP_H * FH_STRIPS; runs++, at += 6)
	{
		const uint32_t	what = fh_word(at), where = fh_word(at + 2);
		const int	x = where & 0xff, y = (int) (where >> 8);
		int	n = what & 0xff;
		uint32_t	from;

		if (!n)
			break;
		if (y >= FH_STRIP_H || x + n > FH_STRIPS)
			continue;
		if (what >> 8)
			for (k = x; k < x + n; k++)
			{
				w->plane[y][k] = (uint16_t) fh_word(at + 4);
				w->light[y][k] = (uint8_t) (what >> 8);
			}
		else
		{
			from = ((((turn + x * 2) & 0xff) >> 1) << 7) - y + 0x7f;
			for (k = x; k < x + n; k++, from += 0x80)
			{
				w->plane[y][k] = FH_SKY;
				w->light[y][k] = rom[((from & size) | sheet) & 0xffff];
			}
		}
	}
}

/* Where planes meet is a straight line. */
static void fh_find_borders (struct fh_walls *w)
{
	struct fh_border	*b, *c;
	int	i, j, k, n, y;

	for (k = 0; k < FH_STRIPS; k++)
	{
		n = 0;
		for (y = 1; y < FH_STRIP_H && n < FH_EDGES; y++)
			if (w->plane[y][k] != w->plane[y - 1][k] && w->plane[y][k] && w->plane[y - 1][k])
			{
				b        = &w->border[k][n++];
				b->above = w->plane[y - 1][k];
				b->below = w->plane[y][k];
				b->y     = (uint8_t) y;
				b->at    = (int32_t) y << 8;
				b->next  = b->prev = -1;
				b->line  = 0;
			}
		w->borders[k] = (uint8_t) n;
	}

	for (k = 0; k + 1 < FH_STRIPS; k++)
		for (i = 0; i < w->borders[k]; i++)
		{
			int	least = 12;

			b = &w->border[k][i];
			for (j = 0; j < w->borders[k + 1]; j++)
			{
				c = &w->border[k + 1][j];
				n = (c->y > b->y) ? c->y - b->y : b->y - c->y;
				if (c->prev < 0 && c->above == b->above && c->below == b->below && n < least)
				{
					least   = n;
					b->next = (int8_t) j;
				}
			}
			if (b->next >= 0)
				w->border[k + 1][b->next].prev = (int8_t) i;
		}

	for (k = 0; k < FH_STRIPS; k++)
		for (i = 0; i < w->borders[k]; i++)
		{
			struct fh_border	*all[FH_STRIPS];
			int32_t	end[FH_STRIPS], at, slope;

			b = &w->border[k][i];
			if (b->prev >= 0)
				continue;
			for (n = 0; ; b = &w->border[k + n][b->next])
			{
				all[n]   = b;
				end[n++] = b->at;
				if (b->next < 0)
					break;
			}
			for (j = 0; j < n; j += y)
			{
				int	m;

				y = fh_line_along(end + j, n - j, &at, &slope);
				if (y >= 4)
					for (m = 0; m < y; m++)
					{
						all[j + m]->at   = at + slope * (2 * m - y + 1) / 2;
						all[j + m]->line = (uint8_t) (j + 1);
					}
			}
		}
}

static int32_t fh_border_at (const struct fh_walls *w, int strip, const struct fh_border *edge, int32_t x)
{
	const struct fh_border	*prev = (edge->prev >= 0) ? &w->border[strip - 1][edge->prev] : NULL;
	const struct fh_border	*next = (edge->next >= 0) ? &w->border[strip + 1][edge->next] : NULL;

	return fh_slant(edge->at, edge->line, prev ? &prev->at : NULL, prev ? prev->line : 0,
			next ? &next->at : NULL, next ? next->line : 0, x);
}

/* A strip of the planes.  Where there is a wall they go on to the middle of
 * it, and the wall is drawn over that. */
static void fh_draw_planes (struct fh_walls *w, int strip)
{
	const uint8_t	*maps = GSU.apvRomBank[fh.strips[1] & 0x7f];
	const int	sc = fh.scale;
	int	from[8], to[8], borders = 0, last, a, b, i, y, y0, y1, all0, all1;

	for (y = 0; y < FH_STRIP_H && !w->plane[y][strip]; y++)
		;
	for (i = 0; i < 2 * sc; i++)
		to[i] = y * sc / 2;
	for (a = 0; a < FH_STRIP_H; a = b)
	{
		const uint16_t	plane = w->plane[a][strip];
		const struct fh_border	*edge = NULL;

		for (b = a + 1; b < FH_STRIP_H && w->plane[b][strip] == plane; b++)
			;
		if (!plane)
			continue;

		for (y = b; y < FH_STRIP_H && !w->plane[y][strip]; y++)
			;
		if (y == b && b < FH_STRIP_H && borders < w->borders[strip])
			edge = &w->border[strip][borders++];
		y0 = FH_STRIP_H * sc;
		y1 = 0;
		all0 = 0;               /* the lines that are all of it */
		all1 = FH_STRIP_H * sc;
		for (i = 0; i < 2 * sc; i++)
		{
			from[i] = to[i];
			if (edge)
			{
				/* from the middle of the strip, in strips, 8.8 */
				const int32_t	x = ((2 * i + 1) * 128) / (2 * sc) - 128;

				to[i] = fh_line_from(fh_border_at(w, strip, edge, x));
			}
			else
				to[i] = (b + y) * sc / 2;
			if (y0 > from[i])
				y0 = from[i];
			if (y1 < to[i])
				y1 = to[i];
			if (all0 < from[i])
				all0 = from[i];
			if (all1 > to[i])
				all1 = to[i];
		}
		last = b - 1;

		for (y = y0; y < y1; y++)
		{
			const int	row   = (y / sc < a) ? a : (y / sc > last) ? last : y / sc;
			const uint32_t	light = w->light[row][strip];
			uint16_t	*out  = w->layer + (size_t) y * FH_STRIP_W * sc + strip * 2 * sc;
			uint16_t	c[2];

			/* every other pixel is a little darker */
			if (plane == FH_SKY)
				c[0] = c[1] = (uint16_t) light;
			else
			{
				const uint32_t	color = GSU.pvRam[plane];

				c[~y & 1] = maps[(light << 8) + color];
				c[y & 1]  = maps[(((light + 1) << 8) & 0xffff) + color];
			}
			if (y >= all0 && y < all1)
			{
				for (i = 0; i < 2 * sc; i += 2)
					memcpy(out + i, c, sizeof(c));
				continue;
			}
			for (i = 0; i < 2 * sc; i++)
				if (y >= from[i] && y < to[i])
					out[i] = c[i & 1];
		}
	}
}

/* A column of an object, from its feet up: colours, or a zero and how many are
 * left out, or how often the next one is there.  Two zeroes are the end. */
static void fh_read_picture (struct fh_walls *w, const uint8_t *rom, uint32_t at)
{
	uint32_t	n = 0, k, c;

	if (w->picture_at == rom + at)
		return;
	w->picture_at = rom + at;
	while (n < 256)
	{
		c = rom[at++ & 0xffff];
		if (c)
		{
			w->picture[n++] = (uint16_t) c;
			continue;
		}
		k = rom[at++ & 0xffff];
		if (!k)
			break;
		c = FH_NO_WALL;
		if (k & 0x80)
		{
			k = 256 - k;
			c = rom[at++ & 0xffff];
		}
		for (; k && n < 256; k--)
			w->picture[n++] = (uint16_t) c;
	}
	w->picture_length = (int32_t) n;
}

/* Where something that ends on this line of the console is cut off: by a wall
 * or a floor that has its own end there, or there. */
static int32_t fh_cut_at (const struct fh_walls *w, int strip, int32_t line, int32_t x)
{
	int	i, top;

	for (i = w->first[strip]; i < w->first[strip + 1]; i++)
		for (top = 0; top < 2; top++)
			if (fh_native_end(&w->piece[i], top) == line)
				return fh_end_at(w, &w->piece[i], top, x);
	if (fh.planes)
		for (i = 0; i < w->borders[strip]; i++)
			if ((int32_t) w->border[strip][i].y << 8 == line)
				return fh_border_at(w, strip, &w->border[strip][i], x);
	return line;
}

static void fh_draw_object (struct fh_walls *w, uint32_t object)
{
	const uint8_t	*table = GSU.apvRomBank[fh.objects[4] & 0x7f];
	const uint8_t	*maps  = GSU.apvRomBank[fh.strips[1] & 0x7f];
	const uint32_t	picture = fh_word(object + FH_OBJ_PICTURE);
	const uint32_t	end    = fh_word(object + FH_OBJ_STRIPS + 2);
	const int32_t	away   = (int32_t) fh_word(object);
	const int32_t	step   = away * 2;               /* 8.8, for a line */
	const int32_t	height = table[picture], width = table[(picture + 1) & 0xffff];
	const int32_t	flip   = GSU.pvRam[(object + FH_OBJ_FLIP) & 0xffff];
	const int32_t	left   = fh_signed(fh_word(object + FH_OBJ_LEFT))
			- 2 * fh_signed(fh_word(fh.strips[FH_PLANE_SKY + 10] * 2));
	const int32_t	right  = left + fh_signed(fh_word(object + FH_OBJ_LEFT + 2))
			- fh_signed(fh_word(object + FH_OBJ_LEFT));
	const int32_t	sc     = fh.scale, half = 128 / sc;
	uint32_t	at     = fh_word(object + FH_OBJ_STRIPS);
	int	n, i, wide;

	if (!away || away > 0x1fff)
		return;
	for (n = 0; at < end && n < FH_STRIPS; at += FH_OBJ_STRIP_BYTES, n++)
	{
		const uint32_t	where = fh_word(at + 2), how = fh_word(at + 6), many = fh_word(at + 8);
		const int	strip = where & 0xff, y = (int) (where >> 8), lines = (int) (many >> 8);
		const int32_t	begin = (int32_t) ((fh_word(at) & 0xff) << 8 | (many & 0xff));
		const uint8_t	*map  = maps + (how & 0xff00);
		int32_t	above;

		if (strip >= FH_STRIPS || y >= FH_STRIP_H || !lines || lines > y + 1)
			continue;
		/* whether there is more of it than the console draws */
		above = begin + (lines - 1) * step + step + step / 2;

		/* The console leaves out what is not half a strip on the right. */
		wide  = (at + FH_OBJ_STRIP_BYTES >= end && 2 * strip + 2 > right && strip + 1 < FH_STRIPS) ? 4 * sc : 2 * sc;

		for (i = 0; i < wide; i++)
		{
			const int	in  = strip + i / (2 * sc);
			const int32_t	x   = ((2 * (i % (2 * sc)) + 1) * 128) / (2 * sc) - 128;
			const int32_t	off = (2 * in - left) * 256 + 2 * x;     /* pixels, 24.8 */
			int32_t	column, top, bottom, v;
			int	y0, y1;
			uint32_t	entry;
			uint16_t	*out;

			if (off < 0)
				continue;
			column = (int32_t) (((int64_t) off * away * 5) >> 17);
			if (column >= width)
				continue;
			if (flip)
				column = flip - column;
			if (column < 0)
				continue;
			entry  = picture + 2 + (uint32_t) column * 3;
			fh_read_picture(w, GSU.apvRomBank[table[(entry + 2) & 0xffff] & 0x7f],
					table[entry & 0xffff] | ((uint32_t) table[(entry + 1) & 0xffff] << 8));

			/* Its feet are where they are, unless something hides them. */
			bottom = (int32_t) (y + 1) << 8;
			bottom = (begin >> 8) ? fh_cut_at(w, in, bottom, x) : bottom + 256;
			top    = (int32_t) (y + 1 - lines) << 8;
			top    = (above < height * 256) ? fh_cut_at(w, in, top, x) : top - 512;
			y0     = fh_line_from(top);
			y1     = fh_line_from(bottom);
			out    = w->layer + (size_t) y0 * FH_STRIP_W * sc + strip * 2 * sc + i;
			for (; y0 < y1; y0++, out += FH_STRIP_W * sc)
			{
				v = begin + ((((int32_t) y << 8) + 128 - (2 * y0 + 1) * half) * step >> 8);
				if (v < 0)
					break;
				v >>= 8;
				if (v < w->picture_length && w->picture[v] != FH_NO_WALL)
					*out = map[w->picture[v]];
			}
		}
	}
}

/* The nearest is drawn last. */
static void fh_draw_objects (struct fh_walls *w)
{
	uint32_t	object[FH_OBJECTS], at;
	int	n;

	at = (fh.objects[1] | ((uint32_t) fh.objects[2] << 8)) + 2;
	for (n = 0; n < FH_OBJECTS && (at = fh_word(at)) != 0; at += FH_OBJ_NEXT)
		object[n++] = at;
	w->picture_at = NULL;
	while (n)
		fh_draw_object(w, object[--n]);
}

/* The walls of a third of the screen, before the first of them is drawn or
 * when a state was loaded since. */
static void fh_make_walls (void)
{
	struct fh_walls	*w = fh.walls;
	const int32_t	sc = fh.scale;
	int	i, j, k;

	memset(w->layer, 0xff, (size_t) FH_STRIP_H * sc * FH_STRIP_W * sc * sizeof(w->layer[0]));
	fh_read_strips(w);
	w->texture_at = NULL;
	if (fh.planes)
	{
		memset(w->plane, 0, sizeof(w->plane));
		fh_read_planes(w);
		fh_find_borders(w);
		for (k = 0; k < FH_STRIPS; k++)
			fh_draw_planes(w, k);
	}

	/* The strips of a wall, side by side.  It is the same line of the texture
	 * at the horizon in all of them, or else the texture begins again there. */
	for (k = 0; k + 1 < FH_STRIPS; k++)
		for (i = w->first[k]; i < w->first[k + 1]; i++)
			for (j = w->first[k + 1]; j < w->first[k + 2] && w->piece[i].next < 0; j++)
				if (w->piece[i].segment >= 0 && w->piece[j].segment == w->piece[i].segment
						&& w->piece[j].part == w->piece[i].part && w->piece[j].prev < 0
						&& w->piece[j].middle - w->piece[i].middle < 0x180000
						&& w->piece[i].middle - w->piece[j].middle < 0x180000)
				{
					w->piece[i].next = (int16_t) j;
					w->piece[j].prev = (int16_t) i;
				}
	for (i = 0; i < w->first[FH_STRIPS]; i++)
		if (w->piece[i].prev < 0)
		{
			fh_smooth(w, i);
			fh_find_end(w, i, 0);
			fh_find_end(w, i, 1);
		}

	for (k = 0; k < FH_STRIPS; k++)
		for (i = w->first[k]; i < w->first[k + 1]; i++)
			fh_draw_piece(w, &w->piece[i], k);
	if (fh.objects)
		fh_draw_objects(w);
	fh.third_ok = TRUE;
}

/* One pixel of the console from the walls, a line of it at a time.  FH_NO_WALL
 * has the bits above a colour set, and is where the console's stays.  Returns
 * whether it is anything else than that one. */
static INLINE int fh_block (uint8_t *out, const uint16_t *wall, uint32_t c, const int sc)
{
	const uint64_t	all = ((uint64_t) 0x00010001 << 32) | 0x00010001, four = all * c;
	uint64_t	other = 0;
	int	j;

	for (j = 0; j < sc; j++, out += 8 * sc, wall += FH_STRIP_W * sc)
	{
		uint64_t	v, none;
		uint32_t	half;
		uint16_t	quarter;

		if (sc == 4)
			memcpy(&v, wall, 8);
		else
		{
			memcpy(&half, wall, 4);
			v = half;
		}
		none   = (v >> 8) & all;
		none   = (none << 8) - none;
		v      = (v & (all * 0xff) & ~none) | (four & none);
		other |= v ^ four;
		v      = (v | (v >> 8)) & (((uint64_t) 0xffff << 32) | 0xffff);
		if (sc == 4)
		{
			half = (uint32_t) (v | (v >> 16));
			memcpy(out, &half, 4);
		}
		else
		{
			quarter = (uint16_t) v;
			memcpy(out, &quarter, 2);
		}
	}
	return (sc == 4) ? other != 0 : (uint32_t) other != 0;
}

/* A PLOT of the walls or of the floors.  Returns the tile, or 0 if it was
 * neither. */
static uint32_t fh_strip_plot (uint32_t x, uint32_t y, uint32_t c, uint32_t at, const uint8_t *tile, uint32_t last)
{
	const uint32_t	pc = (GSU.avReg[15] - fh.strips_code) & 0xffff;
	const int	sc = fh.scale;
	const int	again = fh.third && fh.third_ok;
	const uint16_t	*wall;
	uint32_t	id;
	uint8_t	*out;

	if ((GSU.vPrgBankReg & 0x7f) != fh.strips_bank || GSU.vMode != 3 || x >= FH_STRIP_W || y >= FH_STRIP_H)
		return 0;
	if (pc >= FH_WALLS_FROM && pc < FH_WALLS_TO)
	{
		if (fh.third != 1)
			fh.third_ok = FALSE;
		fh.third = 1;
	}
	else if (pc >= FH_FLOORS_FROM && pc < FH_FLOORS_TO)
	{
		if (!fh.third)
			fh.third_ok = FALSE;
		fh.third = 2;
	}
	else if (!fh.objects || !fh.third || pc < FH_OBJECTS_FROM || pc >= FH_OBJECTS_TO)
		return 0;
	if (!fh.third_ok)
		fh_make_walls();

	/* It is the tile of the last PLOT more often than not, and that has done
	   nothing to it since: a new picture comes after a transfer. */
	id = last;
	if (!again || !last || fh.current_tile != tile || fh.key_bytes[last] != 64)
		id = fh_own(at, tile, 64);

	out  = fh_pixels(id) + ((y & 7) * 8 * sc + (x & 7)) * sc;
	wall = fh.walls->layer + ((size_t) y * FH_STRIP_W * sc + x) * sc;
	if ((sc == 4) ? fh_block(out, wall, c, 4) : fh_block(out, wall, c, 2))
		fh.fine[id] = 1;
	return id;
}

/* Returns the finer tile, or 0 if there can be none. */
static uint32_t fh_plot (uint32_t x, uint32_t y, const uint8_t *tile)
{
	const uint32_t	sc    = (uint32_t) fh.scale;
	const uint32_t	bytes = (GSU.vMode == 3) ? 64 : 32;
	const size_t	at    = (size_t) (tile - GSU.pvRam);
	uint32_t	c     = GSU.vColorReg & 0xff;
	uint32_t	id, j, last;
	uint8_t	*out;
	int	drawn = FALSE;
	/* two colours in turns are only right as they are on the console if
	   there is nothing finer in the tile */
	const int	turns = bytes == 32 && (GSU.vPlotOptionReg & 0x02);

	last       = fh.current;
	fh.current = 0;
	if (at + bytes > fh_ram_size())
		return 0;

	if (fh.walls)
	{
		fh.current      = fh_strip_plot(x, y, c, (uint32_t) (at >> 5), tile, last);
		fh.current_tile = tile;
		if (fh.current)
			return fh.current;
	}

	if (bytes == 32 && !turns)
		c = (c & 0x0f) * 0x11;

	if (fh.rest.left && x == fh.rest.x && y == fh.rest.y)
	{
		fh.rest.left--;
		fh.rest.x++;
		drawn = TRUE;
	}
	else if (fh_line_starts())
	{
		fh.rest.left = GSU.avReg[12] & 0xffff;
		fh.rest.x    = x + 1;
		fh.rest.y    = y;
		fh_line(y, bytes, c);
		drawn = TRUE;
	}
	else if (S9xFxHiresMarks == 2 && fh_loop_line(x, y, bytes, c))
		drawn = TRUE;
	else if (!x && S9xFxHiresMarks == 1 && fh_fill_line(y, bytes))
	{
		fh.rest.left = (GSU.avReg[12] & 0xffff) * 4 - 1;
		fh.rest.x    = 1;
		fh.rest.y    = y;
		drawn = TRUE;
	}
	else
	{
		fh.rest.left = 0;
		drawn        = fh_stroke(x, y, bytes, c);
	}

	id = fh_own((uint32_t) (at >> 5), tile, bytes);
	fh.current      = id;
	fh.current_tile = tile;
	if (drawn && (fh.fine[id] || !turns))
		return id;
	if (bytes == 32)
		c = ((((x ^ y) & 1) ? (c >> 4) : c) & 0x0f) * 0x11;
	out = fh_pixels(id) + ((y & 7) * 8 * sc + (x & 7)) * sc;
	c  *= 0x01010101;
	if (sc == 4)
		for (j = 0; j < 4; j++, out += 32)
			memcpy(out, &c, 4);
	else
		for (j = 0; j < 2; j++, out += 16)
			memcpy(out, &c, 2);
	return id;
}

/* The console's own pixel, and what PLOT does to the registers. */
static S9X_ALWAYS_INLINE void fh_plot_native (uint32_t x, uint32_t y, uint8_t *tile, uint32_t id, const int deep)
{
	const uint32_t	v = 0x8080u >> (x & 7);
	const uint32_t	row = (y & 7) * 2;
	uint32_t	c = GSU.vColorReg & 0xff;
	uint8_t	*key;

	if (!deep && (GSU.vPlotOptionReg & 0x02) && ((x ^ y) & 1))
		c >>= 4;
	tile += row;
	fx_putPlanes(tile,        c,      v);
	fx_putPlanes(tile + 0x10, c >> 2, v);
	if (deep)
	{
		fx_putPlanes(tile + 0x20, c >> 4, v);
		fx_putPlanes(tile + 0x30, c >> 6, v);
	}

	R15++;
	CLRFLAGS;
	R1++;

	/* The rest of the tile is as it was. */
	if (!id)
		return;
	key = fh.key[id] + row;
	memcpy(key,        tile,        2);
	memcpy(key + 0x10, tile + 0x10, 2);
	if (deep)
	{
		memcpy(key + 0x20, tile + 0x20, 2);
		memcpy(key + 0x30, tile + 0x30, 2);
	}
}

static S9X_NOINLINE_HOT void fh_plot_4 (uint32_t x, uint32_t y, uint8_t *tile)
{
	fh_plot_native(x, y, tile, fh_plot(x, y, tile), FALSE);
}

static S9X_NOINLINE_HOT void fh_plot_8 (uint32_t x, uint32_t y, uint8_t *tile)
{
	fh_plot_native(x, y, tile, fh_plot(x, y, tile), TRUE);
}

/* Most are of a line that is there already, in the tile of the last one.  The
 * loop has done nothing since but this.  Nothing is called for those, so that
 * no registers have to be kept. */
static S9X_ALWAYS_INLINE int fh_plot_rest (uint32_t x, uint32_t y, const uint8_t *tile, const int deep)
{
	const uint32_t	id = fh.current;

	if (!id || tile != fh.current_tile || !fh.rest.left || x != fh.rest.x || y != fh.rest.y || fh.walls
			|| fh.key_bytes[id] != (deep ? 64 : 32)
			|| (!deep && (GSU.vPlotOptionReg & 0x02) && !fh.fine[id]))
		return FALSE;
	fh.rest.left--;
	fh.rest.x++;
	return TRUE;
}

void S9xFxHiresPlot4 (uint32_t x, uint32_t y, uint8_t *tile)
{
	if (fh_plot_rest(x, y, tile, FALSE))
		fh_plot_native(x, y, tile, fh.current, FALSE);
	else
		fh_plot_4(x, y, tile);
}

void S9xFxHiresPlot8 (uint32_t x, uint32_t y, uint8_t *tile)
{
	if (fh_plot_rest(x, y, tile, TRUE))
		fh_plot_native(x, y, tile, fh.current, TRUE);
	else
		fh_plot_8(x, y, tile);
}

/* ---------------------------------------------------------------- */
/* DMA and states                                                   */
/* ---------------------------------------------------------------- */

static int fh_plain (const uint8_t *key, uint32_t bytes)
{
	uint32_t	i;

	for (i = 0; i < bytes; i++)
		if ((key[i] && key[i] != 0xff) || key[i] != key[i & 0x31])
			return FALSE;
	return TRUE;
}

/* A transfer can begin or end in the middle of a tile.  The finer one goes
 * along with either part, and is not used before both are there. */
void S9xFxHiresDMA (uint8_t bank, uint16_t addr, uint16_t vma, uint32_t count)
{
	const uint32_t	first = ((((uint32_t) bank & 1) << 16) | addr) & (fh_ram_size() - 1);
	const uint32_t	to    = ((uint32_t) vma << 1) & 0xffff;
	uint32_t	end   = first + count;
	uint32_t	from, at;

	/* what has been drawn is on its way */
	fh.third   = 0;
	fh.current = 0;

	if ((first ^ to) & 31)
		return;
	if (end > fh_ram_size())
		end = fh_ram_size();

	for (from = first >> 5, at = to >> 5; from << 5 < end; from++, at++)
	{
		uint32_t	id = fh.ram[from];

		at &= FH_VRAM_TILES - 1;
		if (id && ((fh.key_bytes[id] == 64 && (from & 1))
				|| !fh_is(id, GSU.pvRam + (from << 5), fh.key_bytes[id])))
		{
			fh_drop(id);
			fh.ram[from] = 0;
			id = 0;
		}

		if (id)
			fh.refs[id]++;
		fh_drop(fh.vram[at]);
		fh.vram[at] = (uint16_t) id;
	}

	/* All one colour, with no more than the ends of what is next to it:
	   cleared to that colour it would still seem to be the same.  Sent to
	   its end, which may be the second half of a 64-byte one, it is let go. */
	for (from = (first >> 5) & ~1u; from << 5 < end; from++)
	{
		const uint32_t	id = fh.ram[from];

		if (id && (from << 5) + fh.key_bytes[id] > first && (from << 5) + fh.key_bytes[id] <= end
				&& fh_plain(fh.key[id], fh.key_bytes[id]))
		{
			fh_drop(id);
			fh.ram[from] = 0;
		}
	}
}

static void fh_hand_over (uint16_t *to, const uint16_t *from, uint32_t n)
{
	uint32_t	i;

	for (i = 0; i < n; i++)
	{
		if (to[i] == from[i])
			continue;
		if (from[i])
			fh.refs[from[i]]++;
		fh_drop(to[i]);
		to[i] = from[i];
	}
}

static void fh_copy_edges (struct fh_edges *to, const struct fh_edges *from)
{
	int	i;

	memcpy(to->n, from->n, sizeof(to->n));
	for (i = 0; i < FH_ROWS; i++)
		if (from->n[i])
			memcpy(to->edge[i], from->edge[i], ((from->n[i] > FH_ROW_EDGES) ? 0 : from->n[i]) * sizeof(to->edge[i][0]));
}

void S9xFxHiresStateSaved (void)
{
	if (!S9xFxHiresOn)
		return;
	fh_hand_over(fh.saved_ram,  fh.ram,  FH_RAM_TILES);
	fh_hand_over(fh.saved_vram, fh.vram, FH_VRAM_TILES);
	fh.saved_rest  = fh.rest;
	fh.saved_third = fh.third;
	if (S9xFxHiresMarks == 1)
		fh_copy_edges(fh.saved_edges, fh.edges);
	else if (S9xFxHiresMarks == 2)
		memcpy(fh.saved_sides, fh.sides, sizeof(*fh.sides));
	fh.saved      = TRUE;
	fh.current    = 0;
}

/* It need not be the state that was saved last: tiles that do not belong to
 * it are not the same as the native ones, and go unused. */
void S9xFxHiresStateLoaded (void)
{
	uint32_t	i;

	if (!S9xFxHiresOn || !fh.saved)
		return;
	fh_hand_over(fh.ram,  fh.saved_ram,  FH_RAM_TILES);
	fh_hand_over(fh.vram, fh.saved_vram, FH_VRAM_TILES);
	fh.current  = 0;
	fh.rest     = fh.saved_rest;
	fh.third    = fh.saved_third;
	fh.third_ok = FALSE;
	if (S9xFxHiresMarks == 1)
		fh_copy_edges(fh.edges, fh.saved_edges);
	else if (S9xFxHiresMarks == 2)
		memcpy(fh.sides, fh.saved_sides, sizeof(*fh.sides));

	/* A tile that was found empty while there was nothing finer for it is
	   left out by the renderer, and stays decoded over a load. */
	for (i = 0; i < FH_VRAM_TILES; i++)
	{
		if (!fh.vram[i])
			continue;
		if (IPPU.TileCached[TILE_4BIT][i] == BLANK_TILE)
			IPPU.TileCached[TILE_4BIT][i] = TRUE;
		if (IPPU.TileCached[TILE_8BIT][i >> 1] == BLANK_TILE)
			IPPU.TileCached[TILE_8BIT][i >> 1] = TRUE;
	}
}

/* ---------------------------------------------------------------- */
/* renderer                                                         */
/* ---------------------------------------------------------------- */

/* Which layer is being drawn, from the depths RenderScreen gives them. */
static int fh_layer (void)
{
	const int	z = GFX.Z1 - 32;

	if (BG.StartPalette)
		return -1;
	switch (S9xCurRenderRegs->BGMode)
	{
		case 1:
			return (z == 15 || z == 11) ? 0 : (z == 14 || z == 10) ? 1 : -1;
		case 2:
		case 3:
		case 4:
			return (z == 15 || z == 7) ? 0 : (z == 11 || z == 3) ? 1 : -1;
	}
	return -1;
}

static void fh_note (uint32_t Tile, uint32_t Offset, uint32_t start, uint32_t width,
		uint32_t line, uint32_t lines, int math)
{
	const uint32_t	bytes = (uint32_t) 1 << BG.TileShift;
	const uint32_t	addr  = (BG.TileAddress + ((Tile & 0x3ff) << BG.TileShift)) & 0xffff;
	const uint32_t	id    = fh.vram[addr >> 5];
	const uint32_t	from  = Offset + 8;     /* a clipped tile can begin left of its line */
	struct fh_record	*rec;
	int	layer;

	if (!id || !fh.fine[id] || !fh_is(id, Memory.VRAM + addr, bytes))
		return;

	/* A native tile with nothing in it is not drawn a second time, and this
	   one has something.  The subscreen may well be the first to draw it, and
	   that is all it needs doing for. */
	if (BG.Buffered[addr >> BG.TileShift] == BLANK_TILE)
		BG.Buffered[addr >> BG.TileShift] = TRUE;
	if (BG.BufferedFlip[addr >> BG.TileShift] == BLANK_TILE)
		BG.BufferedFlip[addr >> BG.TileShift] = TRUE;
	if (GFX.DB != GFX.ZBuffer)
		return;

	layer = fh_layer();
	if (layer < 0 || (fh.n_records && layer != fh.layer) || fh.n_records == FH_RECORDS)
		return;

	fh.layer    = layer;
	rec         = &fh.records[fh.n_records++];
	rec->tile   = (uint16_t) id;
	rec->y      = (uint16_t) (from / GFX.PPL);
	rec->x      = (int32_t) (from % GFX.PPL) - 8;
	rec->z      = GFX.Z1;
	rec->start  = (uint8_t) start;
	rec->width  = (uint8_t) width;
	rec->line   = (uint8_t) (line >> 3);
	rec->lines  = (uint8_t) lines;
	rec->hflip  = (Tile & H_FLIP) != 0;
	rec->vflip  = (Tile & V_FLIP) != 0;
	rec->math   = (uint8_t) (math ? fh.math : 0);
	rec->clip   = GFX.ClipColors;
	rec->colors = &S9xCurRenderRegs->ScreenColors[((Tile >> BG.PaletteShift) & BG.PaletteMask) + BG.StartPalette];
}

static void fh_tile_nomath (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	fh.tile_nomath(Tile, Offset, StartLine, LineCount);
	fh_note(Tile, Offset, 0, 8, StartLine, LineCount, FALSE);
}

static void fh_tile_math (uint32_t Tile, uint32_t Offset, uint32_t StartLine, uint32_t LineCount)
{
	fh.tile_math(Tile, Offset, StartLine, LineCount);
	fh_note(Tile, Offset, 0, 8, StartLine, LineCount, TRUE);
}

static void fh_clip_nomath (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width,
		uint32_t StartLine, uint32_t LineCount)
{
	fh.clip_nomath(Tile, Offset, StartPixel, Width, StartLine, LineCount);
	fh_note(Tile, Offset, StartPixel, Width, StartLine, LineCount, FALSE);
}

static void fh_clip_math (uint32_t Tile, uint32_t Offset, uint32_t StartPixel, uint32_t Width,
		uint32_t StartLine, uint32_t LineCount)
{
	fh.clip_math(Tile, Offset, StartPixel, Width, StartLine, LineCount);
	fh_note(Tile, Offset, StartPixel, Width, StartLine, LineCount, TRUE);
}

const uint8_t *S9xFxHiresTile (uint32_t addr, uint32_t bytes, uint32_t *which, uint32_t *born)
{
	const uint32_t	id = fh.vram[addr >> 5];

	if (!id || !fh.fine[id] || addr + bytes > 0x10000 || !fh_is(id, Memory.VRAM + addr, bytes))
		return NULL;
	*which = id;
	*born  = fh.born[id];
	return fh_pixels(id);
}

void S9xFxHiresWrapRenderers (int normal1x1, int math)
{
	/* a span that the GPU could not take */
	if (FH_BY_GPU)
		return;
	if (fh.paused || !normal1x1 || S9xCurRenderRegs->DoInterlace)
		return;
	fh.math        = math;
	fh.tile_nomath = GFX.DrawTileNomath;
	fh.tile_math   = GFX.DrawTileMath;
	fh.clip_nomath = GFX.DrawClippedTileNomath;
	fh.clip_math   = GFX.DrawClippedTileMath;
	GFX.DrawTileNomath        = fh_tile_nomath;
	GFX.DrawTileMath          = fh_tile_math;
	GFX.DrawClippedTileNomath = fh_clip_nomath;
	GFX.DrawClippedTileMath   = fh_clip_math;
}

int S9xFxHiresSpanLayer (void)
{
	if (!fh.n_records)
		return -1;
	fh.paused = TRUE;
	return fh.layer;
}

uint16_t *S9xFxHiresUnder (void)
{
	return fh.under;
}

uint8_t *S9xFxHiresUnderDepth (void)
{
	return fh.under_depth;
}

static uint16_t fh_average (uint32_t a, uint32_t b)
{
	return (uint16_t) (((a & 0xF7DE) >> 1) + ((b & 0xF7DE) >> 1) + (a & b & 0x0821));
}

/* The colour math of tile.c, by the number S9xSelectTileRenderers gives it. */
#define FH_REG(Op) \
	((uint16_t) (COLOR_##Op((c), (sd & 0x20) ? (s) : GFX.FixedColour)))
#define FH_F1_2(Op) \
	((uint16_t) (clip ? COLOR_##Op((c), GFX.FixedColour) : COLOR_##Op##1_2((c), GFX.FixedColour)))
#define FH_S1_2(Op) \
	((uint16_t) (clip ? FH_REG(Op) : ((sd & 0x20) ? COLOR_##Op##1_2((c), (s)) : COLOR_##Op((c), GFX.FixedColour))))

static uint16_t fh_math (int op, uint16_t c, uint16_t s, uint8_t sd, int clip)
{
	switch (op)
	{
		case 1: return FH_REG(ADD);
		case 2: return FH_F1_2(ADD);
		case 3: return FH_S1_2(ADD);
		case 4: return FH_REG(SUB);
		case 5: return FH_F1_2(SUB);
		case 6: return FH_S1_2(SUB);
		case 7: return FH_REG(ADD_BRIGHTNESS);
		case 8: return FH_S1_2(ADD_BRIGHTNESS);
	}
	return c;
}

/* Colours are worked out once for all the tiles that have them alike.  In
 * fh.shade is the colour, FH_THROUGH if half of what is behind goes in too, or
 * FH_NO_SHADE.  s and sd are what is on the subscreen. */
#define FH_THROUGH	0x10000
#define FH_NO_SHADE	0xffffffff

static uint32_t fh_unblended (const struct fh_record *rec, uint32_t v)
{
	uint16_t	c;
	int	through = FALSE;

	/* Two colours in a chequered pattern are the one between them, and a
	   colour in turns with none is half of it. */
	if (fh.key_bytes[rec->tile] == 32)
	{
		const uint32_t	a = v & 0x0f, b = v >> 4;

		if (rec->clip)
			c = 0;
		else if (!a || !b)
			c = rec->colors[a | b];
		else
			c = (a == b) ? rec->colors[a] : fh_average(rec->colors[a], rec->colors[b]);
		through = !a || !b;
	}
	else
		c = rec->clip ? 0 : rec->colors[v];

	return c | (through ? FH_THROUGH : 0);
}

static uint32_t fh_shade (const struct fh_record *rec, uint32_t v, uint16_t s, uint8_t sd)
{
	const uint32_t	c = fh_unblended(rec, v);

	return rec->math ? (c & FH_THROUGH) | fh_math(rec->math, (uint16_t) c, s, sd, rec->clip) : c;
}

static void fh_widen (uint16_t *out, const uint16_t *in, int width, int sc)
{
	const size_t	row = (size_t) width * sc;
	int	x, j;

	if (sc == 4)
		for (x = 0; x < width; x++)
		{
			const uint64_t	v = in[x] * (((uint64_t) 0x00010001 << 32) | 0x00010001);

			memcpy(out + x * 4, &v, 8);
		}
	else
		for (x = 0; x < width; x++)
		{
			const uint32_t	v = in[x] * (uint32_t) 0x00010001;

			memcpy(out + x * 2, &v, 4);
		}
	for (j = 1; j < sc; j++)
		memcpy(out + j * row, out, row * sizeof(uint16_t));
}

/* The bits of a byte in eight, the leftmost pixel on top. */
static uint64_t fh_spread (uint32_t plane)
{
	const uint64_t	ones = ((uint64_t) 0x01010101 << 32) | 0x01010101;
	const uint64_t	bits = (plane * ones) & (((uint64_t) 0x80402010 << 32) | 0x08040201);

	return ((bits + ones * 0x7f) >> 7) & ones;
}

/* Which pixels of a line of the native tile have something else in the finer
 * one, by its own numbers from the left.  in is its first line there. */
static uint32_t fh_finer (const uint8_t *in, uint32_t id, uint32_t line, int sc)
{
	const uint8_t	*key = fh.key[id] + line * 2;
	uint64_t	v = fh_spread(key[0x00]) | (fh_spread(key[0x01]) << 1)
		| (fh_spread(key[0x10]) << 2) | (fh_spread(key[0x11]) << 3);
	uint32_t	x, finer = 0;

	if (fh.key_bytes[id] == 64)
		v |= (fh_spread(key[0x20]) << 4) | (fh_spread(key[0x21]) << 5)
			| (fh_spread(key[0x30]) << 6) | (fh_spread(key[0x31]) << 7);
	else
		v |= v << 4;

	if (sc == 4)
		for (x = 0; x < 8; x++, in += 4)
		{
			const uint32_t	c = (uint32_t) ((v >> (56 - 8 * x)) & 0xff) * 0x01010101;
			uint32_t	a[4];

			memcpy(&a[0], in,      4);
			memcpy(&a[1], in + 32, 4);
			memcpy(&a[2], in + 64, 4);
			memcpy(&a[3], in + 96, 4);
			finer |= (uint32_t) (((a[0] ^ c) | (a[1] ^ c) | (a[2] ^ c) | (a[3] ^ c)) != 0) << x;
		}
	else
		for (x = 0; x < 8; x++, in += 2)
		{
			const uint32_t	c = (uint32_t) ((v >> (56 - 8 * x)) & 0xff);

			finer |= (uint32_t) (((in[0] ^ c) | (in[1] ^ c) | (in[16] ^ c) | (in[17] ^ c)) != 0) << x;
		}
	return finer;
}

/* One number for all that a line is made of.  A game draws a third or less of
 * the pictures that are shown, and a line that is made of the same is still
 * there from the last one. */
#define FH_MIX(sum, v) \
	do \
	{ \
		(sum)  = ((sum) ^ (uint64_t) (v)) * (((uint64_t) 0x9e3779b9 << 32) | 0x7f4a7c15); \
		(sum) ^= (sum) >> 32; \
	} while (0)

/* bytes is a multiple of 32: four numbers that don't wait for each other. */
static uint64_t fh_sum (uint64_t sum, const void *data, size_t bytes)
{
	const uint8_t	*at = (const uint8_t *) data;
	uint64_t	b = sum + 1, c = sum + 2, d = sum + 3;
	uint64_t	v[4];

	for (; bytes; bytes -= 32, at += 32)
	{
		memcpy(v, at, 32);
		FH_MIX(sum, v[0]);
		FH_MIX(b,   v[1]);
		FH_MIX(c,   v[2]);
		FH_MIX(d,   v[3]);
	}
	FH_MIX(sum, b);
	FH_MIX(sum, c);
	FH_MIX(sum, d);
	return sum;
}

/* Whether it has to be made again. */
static int fh_line_is_new (uint32_t y, uint64_t sum)
{
	sum |= 1;
	if (fh.made_of[y] == sum)
		return FALSE;
	fh.made_of[y] = sum;
	return TRUE;
}

static void fh_sum_lines (uint64_t *sum, uint32_t from, uint32_t to)
{
	const struct SRenderRegs	*regs = S9xCurRenderRegs;
	const uint64_t	all = fh_sum(GFX.FixedColour | ((uint32_t) regs->Brightness << 16),
			regs->ScreenColors, 256 * sizeof(regs->ScreenColors[0]));
	uint32_t	y, i, r;
	int	math = FALSE;

	for (y = from; y < to; y++)
		sum[y] = all;
	for (i = 0; i < fh.n_records; i++)
	{
		const struct fh_record	*rec = &fh.records[i];
		uint64_t	one = fh.born[rec->tile];

		FH_MIX(one, (uint32_t) rec->x | ((uint64_t) rec->z << 32) | ((uint64_t) rec->math << 40)
				| ((uint64_t) rec->start << 48) | ((uint64_t) rec->width << 56));
		FH_MIX(one, (size_t) rec->colors);
		FH_MIX(one, rec->hflip | ((uint32_t) rec->vflip << 8) | ((uint32_t) (rec->clip != 0) << 16));
		math |= rec->math;
		for (r = 0; r < rec->lines && rec->y + r < to; r++)
			FH_MIX(sum[rec->y + r], one + rec->line + r);
	}
	for (y = from; y < to; y++)
	{
		const size_t	at = (size_t) y * regs->PPL;
		const int	bare = sum[y] == all;    /* with no finer tile on it */

		sum[y] = fh_sum(sum[y], regs->Screen + at,   256 * sizeof(uint16_t));
		if (bare)
			continue;
		sum[y] = fh_sum(sum[y], fh.under + at,       256 * sizeof(uint16_t));
		sum[y] = fh_sum(sum[y], fh.under_depth + at, 256);
		if (math)
		{
			sum[y] = fh_sum(sum[y], GFX.SubScreen + at,  256 * sizeof(uint16_t));
			sum[y] = fh_sum(sum[y], GFX.SubZBuffer + at, 256);
		}
	}
}

static void fh_widen_line (uint32_t y)
{
	fh_widen(fh.frame + (size_t) y * fh.scale * 256 * fh.scale,
			S9xCurRenderRegs->Screen + y * S9xCurRenderRegs->PPL, 256, fh.scale);
}

void S9xFxHiresCompose (void)
{
	const int	sc  = fh.scale;
	const int	row = 256 * sc;
	uint64_t	sum[FH_LINES];
	uint8_t	again[FH_LINES];                 /* 1 to be made, 2 while tiles are drawn on it */
	const struct fh_record	*alike = NULL;   /* that fh.shade is for */
	uint32_t	y, i;
	const uint32_t	end = (S9xCurRenderRegs->EndY < FH_LINES) ? S9xCurRenderRegs->EndY + 1 : FH_LINES;

	fh_sum_lines(sum, S9xCurRenderRegs->StartY, end);
	for (y = S9xCurRenderRegs->StartY; y < end; y++)
	{
		again[y]   = (uint8_t) fh_line_is_new(y, sum[y]);
		fh.done[y] = TRUE;
	}

	for (i = 0; i < fh.n_records; i++)
	{
		const struct fh_record	*rec = &fh.records[i];
		const uint8_t	*pixels = fh_pixels(rec->tile);
		const int	deep  = fh.key_bytes[rec->tile] == 64;
		const int	plain = deep && !rec->math && !rec->clip;
		/* The operations that take the subscreen where there is one, and those
		   that are half of each then. */
		const int	sub   = rec->math && rec->math != 2 && rec->math != 5;
		const int	half  = (rec->math == 3 || rec->math == 8) && !rec->clip;
		const uint32_t	from  = rec->start, to = (uint32_t) rec->start + rec->width;
		uint32_t	r;

		if (!plain && (!alike || rec->colors != alike->colors || rec->math != alike->math
				|| rec->clip != alike->clip || fh.key_bytes[rec->tile] != fh.key_bytes[alike->tile]))
		{
			memset(fh.shade, 0xff, sizeof(fh.shade));
			if (half)
				memset(fh.unblended, 0xff, sizeof(fh.unblended));
			alike = rec;
		}

		for (r = 0; r < rec->lines && rec->y + r < end; r++)
		{
			const uint32_t	line = rec->vflip ? 7 - (rec->line + r) : rec->line + r;
			const uint8_t	*tile = pixels + line * 8 * sc * sc;
			uint32_t	n, finer;

			/* A pixel that is the same all over is there already. */
			if (!again[rec->y + r] || !(finer = fh_finer(tile, rec->tile, line, sc)))
				continue;
			if (again[rec->y + r] == 1)
			{
				fh_widen_line(rec->y + r);
				again[rec->y + r] = 2;
			}

			for (n = from; n < to; n++)
			{
				const int32_t	x  = rec->x + (int32_t) n;
				const uint32_t	at = (rec->y + r) * S9xCurRenderRegs->PPL + x;
				const uint32_t	m  = rec->hflip ? 7 - n : n;
				const uint8_t	*src = tile + m * sc;
				const int	turn = rec->hflip ? sc - 1 : 0;
				int	next = 8 * sc;
				uint16_t	*out;
				uint16_t	behind;
				int	a, b;

				/* In front of this layer nothing changes. */
				if (!((finer >> m) & 1) || rec->z <= fh.under_depth[at])
					continue;

				behind = fh.under[at];
				out    = fh.frame + ((size_t) (rec->y + r) * row + x) * sc;
				if (rec->vflip)
				{
					src += (sc - 1) * next;
					next = -next;
				}

				if (plain)
				{
					for (b = 0; b < sc; b++, out += row, src += next)
						for (a = 0; a < sc; a++)
						{
							const uint32_t	v = src[a ^ turn];

							out[a] = v ? rec->colors[v] : behind;
						}
				}
				else if (sub && (GFX.SubZBuffer[at] & 0x20))
				{
					const uint16_t	s = GFX.SubScreen[at];

					for (b = 0; b < sc; b++, out += row, src += next)
						for (a = 0; a < sc; a++)
						{
							const uint32_t	v = src[a ^ turn];
							uint32_t	c;

							if (!v)
							{
								out[a] = behind;
								continue;
							}
							if (half)
							{
								c = fh.unblended[v];
								if (c == FH_NO_SHADE)
									c = fh.unblended[v] = fh_unblended(rec, v);
								c = (c & FH_THROUGH) | COLOR_ADD1_2(c & 0xffff, s);
							}
							else
								c = fh_shade(rec, v, s, 0x20);
							out[a] = (c & FH_THROUGH) ? fh_average(c & 0xffff, behind) : (uint16_t) c;
						}
				}
				else
				{
					fh.shade[0] = behind;
					for (b = 0; b < sc; b++, out += row, src += next)
						for (a = 0; a < sc; a++)
						{
							const uint32_t	v = src[a ^ turn];
							uint32_t	c = fh.shade[v];

							if (c == FH_NO_SHADE)
								c = fh.shade[v] = fh_shade(rec, v, 0, 0);
							out[a] = (c & FH_THROUGH) ? fh_average(c & 0xffff, behind) : (uint16_t) c;
						}
				}
			}
		}
	}

	for (y = S9xCurRenderRegs->StartY; y < end; y++)
		if (again[y] == 1)
			fh_widen_line(y);

	fh.n_records = 0;
	fh.paused    = FALSE;
}

const uint16_t *S9xFxHiresPresent (int width, int height,
		int *out_width, int *out_height, int *out_pitch)
{
	const int	sc = fh.scale;
	int	y;

	if (width == 256 && height <= FH_LINES)
	{
		for (y = 0; y < height; y++)
		{
			const uint16_t	*in = GFX.Screen + (size_t) y * (GFX.Pitch >> 1);

			if (!fh.done[y] && fh_line_is_new(y, fh_sum(0, in, 256 * sizeof(uint16_t))))
				fh_widen(fh.frame + (size_t) y * sc * 256 * sc, in, 256, sc);
		}
		*out_width  = width * sc;
		*out_height = height * sc;
		*out_pitch  = 256 * sc * (int) sizeof(uint16_t);
	}
	memset(fh.done, 0, sizeof(fh.done));
	return (width == 256 && height <= FH_LINES) ? fh.frame : NULL;
}

/* ---------------------------------------------------------------- */
/* set up                                                           */
/* ---------------------------------------------------------------- */

static void fh_free (void)
{
	free(fh.pixels);
	free(fh.key);
	free(fh.key_bytes);
	free(fh.fine);
	free(fh.refs);
	free(fh.unused);
	free(fh.born);
	free(fh.under);
	free(fh.under_depth);
	free(fh.frame);
	free(fh.edges);
	free(fh.saved_edges);
	free(fh.sides);
	free(fh.saved_sides);
	free(fh.walls);
	fh.pixels      = NULL;
	fh.key         = NULL;
	fh.key_bytes   = NULL;
	fh.fine        = NULL;
	fh.refs        = NULL;
	fh.unused      = NULL;
	fh.born        = NULL;
	fh.under       = NULL;
	fh.under_depth = NULL;
	fh.frame       = NULL;
	fh.edges       = NULL;
	fh.saved_edges = NULL;
	fh.sides       = NULL;
	fh.saved_sides = NULL;
	fh.walls       = NULL;
}

static int fh_find (const uint8_t *code, size_t n)
{
	const uint8_t	*at, *end;

	if (Memory.CalculatedSize < n)
		return FALSE;
	at  = Memory.ROM;
	end = at + Memory.CalculatedSize - n + 1;
	while (at < end && (at = (const uint8_t *) memchr(at, code[0], (size_t) (end - at))) != NULL)
	{
		if (!memcmp(at, code, n))
			return TRUE;
		at++;
	}
	return FALSE;
}

/* Zeroes in it can be anything. */
static int fh_is_code (const uint8_t *at, const uint8_t *code, size_t n)
{
	size_t	i;

	for (i = 0; i < n; i++)
		if (code[i] && at[i] != code[i])
			return FALSE;
	return TRUE;
}

/* What works out the walls, and below the strips, by the parts of the code
 * that are the same whatever is where. */
static const uint8_t *fh_find_segments (void)
{
	const uint8_t	*at  = Memory.ROM;
	const uint8_t	*end = at + Memory.CalculatedSize;

	if (Memory.CalculatedSize < FH_SEGMENT_CODE)
		return NULL;
	end -= FH_SEGMENT_CODE;
	for (; at <= end && (at = (const uint8_t *) memchr(at, fh_segment[0], (size_t) (end - at) + 1)) != NULL; at++)
		if (fh_is_code(at, fh_segment, sizeof(fh_segment))
				&& fh_is_code(at + FH_SEGMENT_ANGLE, fh_segment_angle, sizeof(fh_segment_angle))
				&& fh_is_code(at + FH_SEGMENT_FACE, fh_segment_face, sizeof(fh_segment_face))
				&& fh_is_code(at + FH_SEGMENT_COLUMN, fh_segment_column, sizeof(fh_segment_column)))
			return at;
	return NULL;
}

/* And the objects. */
static const uint8_t *fh_find_objects (void)
{
	const uint8_t	*at  = Memory.ROM;
	const uint8_t	*end = at + Memory.CalculatedSize;

	if (Memory.CalculatedSize < FH_OBJECT_CODE)
		return NULL;
	end -= FH_OBJECT_CODE;
	for (; at <= end && (at = (const uint8_t *) memchr(at, fh_object[0], (size_t) (end - at) + 1)) != NULL; at++)
		if (fh_is_code(at, fh_object, sizeof(fh_object))
				&& fh_is_code(at + FH_OBJECT_SCALE, fh_object_scale, sizeof(fh_object_scale))
				&& fh_is_code(at + FH_OBJECT_COLUMN, fh_object_column, sizeof(fh_object_column)))
			return at;
	return NULL;
}

static const uint8_t *fh_find_strips (void)
{
	const uint8_t	*at  = Memory.ROM;
	const uint8_t	*end = at + Memory.CalculatedSize;

	if (Memory.CalculatedSize < FH_OBJECTS_TO)
		return NULL;
	end -= FH_OBJECTS_TO;
	for (; at <= end && (at = (const uint8_t *) memchr(at, fh_wall[0], (size_t) (end - at) + 1)) != NULL; at++)
	{
		if (fh_is_code(at, fh_wall, sizeof(fh_wall)) && at[7] == at[15]
				&& fh_is_code(at + FH_WALL_PLOT, fh_wall_plot, sizeof(fh_wall_plot))
				&& fh_is_code(at + FH_FLOOR_PLOT, fh_floor_plot, sizeof(fh_floor_plot)))
			return at;
	}
	return NULL;
}

void S9xFxHiresDetect (void)
{
	fh.supported = fh.marks = FALSE;
	fh.strips    = NULL;
	if (!Settings.SuperFX)
		return;
	if (fh_find(fh_loop, sizeof(fh_loop)))
		fh.supported = TRUE;
	else if (fh_find(fh_fill, sizeof(fh_fill)))
		fh.supported = fh.marks = TRUE;
	else if (fh_find(fh_between, sizeof(fh_between)) && fh_find(fh_side, sizeof(fh_side)))
	{
		fh.supported = TRUE;
		fh.marks     = 2;
	}
	else if ((fh.strips = fh_find_strips()) != NULL)
	{
		fh.supported = TRUE;
		fh.strips_code = 0x8000 | (uint32_t) ((fh.strips - Memory.ROM) & 0x7fff);
		fh.strips_bank = (uint32_t) ((fh.strips - Memory.ROM) >> 15);
		fh.segments  = fh_find_segments();
		fh.planes    = fh_is_code(fh.strips + FH_PLANE_LIST, fh_plane_list, sizeof(fh_plane_list))
				&& fh_is_code(fh.strips + FH_PLANE_COLOR, fh_plane_color, sizeof(fh_plane_color))
				&& fh_is_code(fh.strips + FH_PLANE_RUN, fh_plane_run, sizeof(fh_plane_run))
				&& fh_is_code(fh.strips + FH_PLANE_SKY, fh_plane_sky, sizeof(fh_plane_sky));
		/* which side of the screen this third is comes with the sky */
		fh.objects   = (fh.planes && fh_is_code(fh.strips + FH_OBJECT_STRIP, fh_object_strip, sizeof(fh_object_strip)))
				? fh_find_objects() : NULL;
	}
}

int S9xFxHiresSupported (void)
{
	return fh.supported;
}

int S9xFxHiresScale (void)
{
	return S9xFxHiresOn ? fh.scale : 1;
}

int S9xFxHiresSetScale (int scale)
{
	const size_t	screen = (size_t) (GFX.Pitch >> 1) * FH_LINES;
	uint32_t	i;

	if (!fh.supported || (scale != 2 && scale != 4))
		scale = 1;
	if (scale == S9xFxHiresScale())
		return scale;

	S9xFxHiresOn = S9xFxHiresMarks = 0;
	fh_free();
	if (scale == 1)
		return 1;

	fh.scale       = scale;
	fh.tile_bytes  = (size_t) 64 * scale * scale;
	fh.pixels      = (uint8_t *) malloc(fh.tile_bytes * FH_POOL);
	fh.key         = (uint8_t (*)[64]) malloc((size_t) 64 * FH_POOL);
	fh.key_bytes   = (uint8_t *) malloc(FH_POOL);
	fh.fine        = (uint8_t *) malloc(FH_POOL);
	fh.refs        = (uint16_t *) malloc(FH_POOL * sizeof(uint16_t));
	fh.unused      = (uint16_t *) malloc(FH_POOL * sizeof(uint16_t));
	fh.born        = (uint32_t *) malloc(FH_POOL * sizeof(uint32_t));
	if (!FH_BY_GPU)
	{
		fh.under       = (uint16_t *) malloc(screen * sizeof(uint16_t));
		fh.under_depth = (uint8_t *) malloc(screen);
		fh.frame       = (uint16_t *) malloc((size_t) 256 * FH_LINES * scale * scale * sizeof(uint16_t));
	}
	if (fh.marks == 1)
	{
		fh.edges       = (struct fh_edges *) calloc(1, sizeof(*fh.edges));
		fh.saved_edges = (struct fh_edges *) calloc(1, sizeof(*fh.saved_edges));
	}
	if (fh.marks == 2)
	{
		fh.sides       = (struct fh_sides *) calloc(1, sizeof(*fh.sides));
		fh.saved_sides = (struct fh_sides *) calloc(1, sizeof(*fh.saved_sides));
	}
	if (fh.strips)
		fh.walls = (struct fh_walls *) malloc(sizeof(*fh.walls));
	if (!fh.pixels || !fh.key || !fh.key_bytes || !fh.fine || !fh.refs || !fh.unused || !fh.born
			|| (!FH_BY_GPU && (!fh.under || !fh.under_depth || !fh.frame))
			|| (fh.marks == 1 && (!fh.edges || !fh.saved_edges))
			|| (fh.marks == 2 && (!fh.sides || !fh.saved_sides)) || (fh.strips && !fh.walls))
	{
		fh_free();
		return 1;
	}

	memset(fh.ram,        0, sizeof(fh.ram));
	memset(fh.vram,       0, sizeof(fh.vram));
	memset(fh.saved_ram,  0, sizeof(fh.saved_ram));
	memset(fh.saved_vram, 0, sizeof(fh.saved_vram));
	memset(fh.done,       0, sizeof(fh.done));
	memset(fh.made_of,    0, sizeof(fh.made_of));
	memset(fh.key[0],     0, sizeof(fh.key[0]));
	memset(fh.pixels,     0, fh.tile_bytes);
	memset(fh.refs,       0, FH_POOL * sizeof(uint16_t));
	fh.key_bytes[0] = 32;
	fh.fine[0]      = 0;
	fh.n_unused     = 0;
	for (i = FH_POOL - 1; i; i--)
		fh.unused[fh.n_unused++] = (uint16_t) i;
	fh.saved      = FALSE;
	fh.loop       = NULL;
	fh.stroke     = NULL;
	fh.mark       = NULL;
	fh.fill       = NULL;
	fh.side       = NULL;
	fh.corner     = NULL;
	fh.plots      = NULL;
	fh.rest.end   = 0;
	fh.third      = 0;
	fh.third_ok   = FALSE;
	fh.rest.left  = 0;
	fh.current    = 0;
	fh.n_records  = 0;
	fh.paused     = FALSE;
	S9xFxHiresOn    = 1;
	S9xFxHiresMarks = fh.marks;
	return scale;
}

void S9xFxHiresDeinit (void)
{
	S9xFxHiresOn = S9xFxHiresMarks = 0;
	fh.supported = FALSE;
	fh_free();
}
