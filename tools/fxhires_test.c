/* Test for the SuperFX polygons at a multiple of the resolution.
 *
 * Runs src/fxhires.c on its own, with a GSU of a few registers.  Random
 * polygons, lines and single pixels are plotted the way the games' loops do
 * it, sent to VRAM, and drawn as tiles, in 4 and 8 bits per pixel and at both
 * scales.  Next to it the same scene is filled into one large bitmap by that
 * loop with every coordinate multiplied, which is what each picture has to
 * match, pixel for pixel, through flips, clipping and what is in front.
 *
 * Triangles are also done by way of a table with the sides of each line, plain
 * and with a texture, over the screen's sides and down to less than a pixel,
 * and so are discs, with and without a picture that turns, and pictures that
 * are made larger or smaller.
 *
 * Walls that are drawn in strips are made up as the console has them, a list
 * in GSU RAM with everything rounded, from walls that are known exactly.  What
 * is drawn has to be those within a pixel and a half of the finer ones, but for
 * a few in ten thousand.  Behind them are floors, a ceiling and a sky, and
 * in front two things with holes in them.
 *
 * Every way of blending is done over what is behind, and compared with the same
 * one pixel at a time.
 *
 * And what must not show does not: a buffer that was cleared, one something
 * else has written to, and tiles of a state that is not the loaded one.
 *
 *   cc -std=gnu89 -O2 -w -o fxhires_test tools/fxhires_test.c \
 *      -Isrc -Ilibretro -Ilibretro/libretro-common/include -lm
 *   ./fxhires_test [rounds]
 *
 * Build it with -fsanitize=address,undefined as well.  It needs no ROM. */

#include <stdio.h>
#include <math.h>

#include "../src/fxhires.c"

struct FxRegs_s	GSU;
struct SGFX	GFX;
struct InternalPPU	IPPU;
struct SPPU	PPU;
struct SBG	BG;
CMemory	Memory;
struct SSettings	Settings;
static struct SRenderRegs	regs;
const struct SRenderRegs	*S9xCurRenderRegs = &regs;
uint8_t	brightness_cap[64];

#define COLS   28
#define ROWS   24
#define WIDE    300
#define BASE   0x12c00          /* of the bitmap in GSU RAM */

static uint8_t	ram[0x20000], vram[0x10000], rom[0x10000];
static uint8_t	truth[ROWS * 8 * 4][COLS * 8 * 4], kept[ROWS * 8 * 4][COLS * 8 * 4];
static uint8_t	unsure[ROWS * 8 * 4][COLS * 8 * 4];
static uint8_t	ram_kept[0x20000];
static uint16_t	screen[WIDE * 240], colors[256 + 128];
static uint8_t	zbuffer[WIDE * 240];
static uint8_t	buffered[2048], unused[2048], vram_kept[0x10000];
static uint32_t	seed = 1;
static int	sc, depth, failed;
static uint32_t	seen;            /* finer tiles, over a run */

static uint32_t rnd (uint32_t n)
{
	seed = seed * 1664525u + 1013904223u;
	return (seed >> 12) % n;
}

static uint32_t tile_at (uint32_t col, uint32_t row)
{
	return BASE + (col * ROWS + row) * depth * 8;
}

static void plot (uint32_t x, uint32_t y)
{
	uint8_t	*t = ram + tile_at(x >> 3, y >> 3), want[64];
	uint32_t	c = GSU.vColorReg, b, r1, r15;

	if (depth == 4 && (GSU.vPlotOptionReg & 2) && ((x ^ y) & 1))
		c >>= 4;
	memcpy(want, t, depth * 8);
	for (b = 0; b < (uint32_t) depth; b++)
	{
		uint8_t	*p = want + (b >> 1) * 16 + (b & 1) + (y & 7) * 2;

		*p &= ~(0x80 >> (x & 7));
		if (c & (1u << b))
			*p |= 0x80 >> (x & 7);
	}
	r1  = GSU.avReg[1];
	r15 = GSU.avReg[15];
	if (depth == 8)
		S9xFxHiresPlot8(x, y, t);
	else
		S9xFxHiresPlot4(x, y, t);
	/* the loops here are written without what it does to these */
	r1 -= --GSU.avReg[1];
	r15 -= --GSU.avReg[15];
	if (r1 || r15 || memcmp(want, t, depth * 8))
	{
		printf("FAIL the console's own pixel, %d bits\n", depth);
		failed = 1;
	}
}

static void color (void)
{
	GSU.vPlotOptionReg = (depth == 4 && rnd(2)) ? 2 : 0;
	GSU.vColorReg      = 1 + rnd(depth == 4 ? 15 : 255);
	if (GSU.vPlotOptionReg)
		GSU.vColorReg |= rnd(16) << 4;
}

/* What the truth holds for a colour: a pair, if there are two. */
static uint8_t value (void)
{
	if (depth == 8 || GSU.vPlotOptionReg)
		return (uint8_t) GSU.vColorReg;
	return (uint8_t) ((GSU.vColorReg & 15) * 0x11);
}

static void one_pixel (uint32_t x, uint32_t y)
{
	uint32_t	c = GSU.vColorReg;
	int	i, j;

	GSU.avReg[1]  = x;
	GSU.avReg[2]  = y;
	GSU.avReg[12] = 0x1234;
	GSU.avReg[13] = 0;
	if (depth == 4)
		c = (((GSU.vPlotOptionReg & 2) && ((x ^ y) & 1)) ? c >> 4 : c & 15) * 0x11;
	plot(x, y);
	for (j = 0; j < sc; j++)
		for (i = 0; i < sc; i++)
			truth[y * sc + j][x * sc + i] = (uint8_t) c;
}

/* One line of a polygon, stopping before PLOT number `stop`. */
static uint32_t	line_x, line_n;
static void line_begin (int32_t l, int32_t r, int32_t ls, int32_t rs, uint32_t y)
{
	int32_t	x, j;

	GSU.avReg[2]  = y;
	GSU.avReg[7]  = l;
	GSU.avReg[8]  = ls & 0xffff;
	GSU.avReg[9]  = r;
	GSU.avReg[10] = rs & 0xffff;
	GSU.avReg[13] = 0x8000 + FH_LOOP_AT;
	line_x        = l >> 8;
	line_n        = (r >> 8) - (l >> 8) + 1;

	for (j = 0; j < sc; j++)
	{
		int32_t	a = (l * sc + ls * j) >> 8;
		int32_t	b = (r * sc + rs * j) >> 8;

		if (a > b && a - b < sc)
		{
			x = a;
			a = b;
			b = x;
		}
		if (a < 0)
			a = 0;
		for (x = a; x <= b && x < COLS * 8 * sc; x++)
			truth[y * sc + j][x] = value();
	}
}

static void line_run (uint32_t n)
{
	while (n-- && line_n)
	{
		line_n--;
		GSU.avReg[1]  = line_x;
		GSU.avReg[12] = line_n;
		GSU.avReg[15] = GSU.avReg[13] + (line_n ? 0 : 2);
		plot(line_x++, GSU.avReg[2]);
	}
}

static void polygon (void)
{
	/* Straight sides are left out of the right edge: the window's own is
	   treated in a way that this loop knows nothing of. */
	uint32_t	y  = rnd(ROWS * 8 - 40);
	uint32_t	h  = 1 + rnd(39);
	int32_t	l  = (8 + rnd(150)) << 8;
	int32_t	r  = l + (int32_t) (rnd(50) << 8);
	int32_t	ls = (int32_t) rnd(900) - 450;
	int32_t	rs = ls + (int32_t) rnd(400) - 60;
	uint32_t	i;

	if (!rs)
		rs = 1;
	color();
	for (i = 0; i < h; i++, l += ls, r += rs)
	{
		if (l < 0 || r >> 8 < l >> 8 || r >= (COLS * 8 - 8) << 8 || r + rs < 0 || l + ls < 0)
			break;
		line_begin(l, r, ls, rs, y + i);
		line_run(256);
	}
}

/* The way the games' two line loops do it.  The truth goes from one end to
 * the other in steps of the finer size, as wide as a pixel. */
static void line (void)
{
	const int32_t	x0 = rnd(COLS * 8), y0 = rnd(ROWS * 8);
	const int32_t	x1 = rnd(3) ? (int32_t) rnd(COLS * 8) : x0;
	const int32_t	y1 = rnd(3) ? (int32_t) rnd(ROWS * 8) : y0;
	const int32_t	dx = abs(x1 - x0), dy = abs(y1 - y0);
	const int32_t	go_x = x1 < x0 ? -1 : 1, go_y = y1 < y0 ? -1 : 1;
	const int	flat = dx >= dy, reg = rnd(2) ? 4 : 9;
	const int32_t	major = flat ? dx : dy, minor = flat ? dy : dx;
	int32_t	x = x0, y = y0, e = ((major - minor) >> 1) - minor, k, i, j;

	if (!major)
		return;
	color();
	for (i = 0; i < 13; i++)
		rom[0x9000 + i] = fh_along[!flat][i];
	rom[0x9000 + fh_along_reg[!flat]] |= reg;
	fh.stroke = NULL;   /* the ROM of a game does not change */

	GSU.avReg[3]   = dx;
	GSU.avReg[reg] = dy;
	GSU.avReg[5]   = go_x & 0xffff;
	GSU.avReg[6]   = go_y & 0xffff;
	GSU.avReg[13]  = 0x9000 + FH_STROKE_AT;
	for (k = 0; k <= major; k++)
	{
		GSU.avReg[0]  = e & 0xffff;
		GSU.avReg[1]  = x;
		GSU.avReg[2]  = y;
		GSU.avReg[12] = major + 1 - k;
		GSU.avReg[15] = GSU.avReg[13] + (e < 0 ? 2 : 6);
		plot(x, y);
		if (e < 0)
		{
			e += major;
			if (flat)
				y += go_y;
			else
				x += go_x;
		}
		e -= minor;
		if (flat)
			x += go_x;
		else
			y += go_y;
	}

	for (k = 0; k < (major + 1) * sc; k++)
	{
		/* half a pixel before the first one's middle, and on */
		const int32_t	d = (minor * (2 * k + 1 - sc) + major + 2000 * major) / (2 * major) - 1000;

		for (j = 0; j < sc; j++)
		{
			const int32_t	a = k % sc, b = k / sc;
			int32_t	along = (flat ? x0 : y0) * sc + ((flat ? go_x : go_y) > 0 ? k : -b * sc + sc - 1 - a);
			int32_t	aside = (flat ? y0 : x0) * sc + (flat ? go_y : go_x) * d + j;
			int32_t	tx = flat ? along : aside, ty = flat ? aside : along;

			if (tx >= 0 && ty >= 0 && tx < COLS * 8 * sc && ty < ROWS * 8 * sc)
				truth[ty][tx] = value();
		}
	}
}

/* The other engine's way: edges into a buffer that has a nibble for
 * each pixel, down or up, and then every line from left to right.  The truth
 * is each finer line's own edges, looked at for every pixel. */
static struct { int32_t x, slope, from, n, up, color; } made[24];
static void filled (int broken)
{
	const int	n = 1 + rnd(24);
	int32_t	i, j, k, x, y;

	for (i = 0; i < n; i++)
	{
		made[i].from  = rnd(ROWS * 8 - 1);
		made[i].n     = 1 + rnd(ROWS * 8 - made[i].from);
		made[i].x     = rnd(COLS * 8 * 256);
		made[i].slope = (int32_t) rnd(2000) - 1000;
		made[i].color = 1 + rnd(15);
		made[i].up    = rnd(2);
		/* what is left of it once it goes over the side */
		for (k = 0, x = made[i].x; k < made[i].n && x >= 0 && x < COLS * 8 * 256; k++)
			x += made[i].slope;
		made[i].n = k;
		for (k = 0, x = made[i].x; k < made[i].n; k++, x += made[i].slope)
		{
			const uint32_t	at = (made[i].up ? made[i].from + made[i].n - 1 - k : made[i].from + k) * 128 + (x >> 9);
			const int	odd = (x >> 8) & 1;

			memcpy(rom + 0xa000, fh_mark, sizeof(fh_mark));
			rom[0xa001]    |= odd ? 9 : 1;
			fh.mark         = NULL;
			GSU.avReg[15]   = 0xa000 + FH_MARK_SBK + 1;
			GSU.avReg[6]    = made[i].slope & 0xffff;
			GSU.avReg[8]    = x;
			GSU.avReg[9]    = made[i].color;
			GSU.avReg[10]   = made[i].up ? 0xff00 : 0x0100;
			GSU.vLastRamAdr = at;
			S9xFxHiresMark();
			ram[at]        ^= made[i].color << (odd ? 0 : 4);
		}
	}
	if (broken)
		for (y = 0; y < ROWS * 8; y++)
			ram[y * 128 + rnd(COLS * 4)] ^= 0x5a;

	memcpy(rom + 0xb000, fh_fill, sizeof(fh_fill));
	memcpy(rom + 0xb000 + FH_FILL_EDGE, fh_fill_edge, sizeof(fh_fill_edge));
	GSU.vPlotOptionReg = 1;
	GSU.avReg[13]      = 0xb000;
	for (y = 0; y < ROWS * 8; y++)
	{
		const uint32_t	begin = rnd(2) ? 0 : rnd(16);
		uint32_t	c = begin;

		for (x = 0; x < COLS * 8; x++)
		{
			GSU.avReg[1]   = x;
			GSU.avReg[2]   = y;
			GSU.avReg[4]   = y * 128 + (x >> 1) + 1;
			GSU.avReg[12]  = COLS * 2 - (x >> 2);
			GSU.avReg[15]  = 0xb000 + ((x & 3) ? 20 : (ram[y * 128] | ram[y * 128 + 1]) ? FH_FILL_EDGE + 9 : 9);
			GSU.vColorReg  = 0x10 | c;
			plot(x, y);
			c ^= (ram[y * 128 + (x >> 1)] >> ((x & 1) ? 0 : 4)) & 15;
		}
		memset(ram + y * 128, 0, 128);

		for (j = 0; j < sc; j++)
			for (x = 0; x < COLS * 8 * sc; x++)
			{
				for (i = 0, c = begin; i < n; i++)
				{
					k = y - made[i].from;
					if (k < 0 || k >= made[i].n)
						continue;
					k = made[i].up ? (made[i].n - k) * sc - 1 - j : k * sc + j;
					if (x * 256 > ((made[i].x * sc + made[i].slope * k) | 255))
						c ^= made[i].color;
				}
				truth[y * sc + j][x] = c * 0x11;
			}
	}
}

/* The way of a table with both sides of each line, plain or with a texture.
 * The truth is each finer pixel's place in the triangle, straight from the
 * corners; `unsure` are those where the texture is just about to change. */
#define TABLE  0x2ee
static uint8_t	sheet[0x10000], discs[0x10000];
struct corner { int32_t x, y, u, v; };
struct chain { int32_t x, u, v, slope, us, vs, y; };

static void put16 (uint32_t at, int32_t v)
{
	ram[at]     = (uint8_t) v;
	ram[at + 1] = (uint8_t) (v >> 8);
}

static void walk (const struct corner *a, const struct corner *b, int side, int textured, struct chain *by_line)
{
	const int32_t	dy = b->y - a->y;
	const int32_t	slope = dy ? (b->x - a->x) * (16384 / dy) * 4 : 0;
	int32_t	k, x = a->x * 65536, u = a->u, v = a->v;
	const int32_t	us = dy ? (b->u - a->u) / dy : 0, vs = dy ? (b->v - a->v) / dy : 0;

	for (k = 0; k < dy; k++, x += slope, u += us, v += vs)
	{
		struct chain	*c = &by_line[(a->y + k) * 2 + side];

		c->x = a->x; c->slope = slope; c->y = a->y;
		c->u = a->u; c->v = a->v; c->us = us; c->vs = vs;
		GSU.avReg[7] = (x >> 16) & 0xffff;
		GSU.avReg[9] = (slope >> 16) & 0xffff;
		GSU.avReg[4] = slope & 0xffff;
		if (textured)
		{
			const uint32_t	at = TABLE + (a->y + k) * 12 + side * 6;

			GSU.avReg[0]  = x & 0xffff;
			GSU.avReg[1]  = u & 0xffff;
			GSU.avReg[2]  = v & 0xffff;
			GSU.avReg[3]  = us & 0xffff;
			GSU.avReg[5]  = vs & 0xffff;
			GSU.avReg[11] = at;
			GSU.avReg[13] = 0xc002;
			GSU.avReg[15] = 0xc004;
			S9xFxHiresCorner();
			put16(at,     x >> 16);
			put16(at + 2, u);
			put16(at + 4, v);
		}
		else
		{
			const uint32_t	at = TABLE + (a->y + k) * 2 + side;
			int32_t	w = x >> 16;

			GSU.avReg[1]  = x & 0xffff;
			GSU.avReg[3]  = at;
			GSU.avReg[15] = 0xc100 + FH_SIDE_STB + 1;
			S9xFxHiresSide();
			ram[at] = (uint8_t) ((w < 0) ? 0 : (w > COLS * 8) ? COLS * 8 : w);
		}
	}
	if (dy)
		put16(FH_SIDE_BOTTOM, b->y);
}

static int opaque (void)
{
	return GSU.vMode == 1 ? (GSU.vColorReg & 15) != 0 : GSU.vColorReg != 0;
}

static void triangle (int textured)
{
	static struct chain	by_line[(ROWS * 8 + 1) * 2];
	uint8_t	drawn[ROWS * 8 + 1];
	static struct corner	last[3];
	static int	last_side, last_textured = -1;
	struct corner	c[3], t;
	int	again;
	int32_t	i, j, y, x, left, first = -1, bottom, side;

	if (textured < 0)
	{
		/* the table is not as it was left */
		last_textured = -1;
		return;
	}
	color();
	if (textured && GSU.vPlotOptionReg && rnd(2))
		GSU.vPlotOptionReg = 0;
	for (i = 0; i < 3; i++)
	{
		c[i].x = (int32_t) rnd(320) - 48;
		c[i].y = rnd(ROWS * 8 + 1);
		c[i].u = rnd(64 * 256);
		c[i].v = rnd(64 * 256);
	}
	if (!rnd(3))              /* a sliver */
	{
		c[1].x = c[0].x + (int32_t) rnd(5) - 2;
		c[1].y = c[0].y;
	}
	if (!rnd(5))              /* not a pixel in it, but wide */
	{
		c[0].y = rnd(ROWS * 8);
		c[1].y = c[2].y = c[0].y + 1;
		c[1].x = c[0].x - (int32_t) rnd(30);
		c[2].x = c[0].x + (int32_t) rnd(30);
	}
	for (i = 0; i < 2; i++)
		for (j = 0; j < 2; j++)
			if (c[j].y > c[j + 1].y)
			{
				t        = c[j];
				c[j]     = c[j + 1];
				c[j + 1] = t;
			}
	/* or one with the long edge of the last, which is not walked again */
	again = textured == last_textured && last[2].y > last[0].y && !rnd(4);
	if (again)
	{
		c[0]   = last[0];
		c[2]   = last[2];
		c[1].y = c[0].y + rnd(c[2].y - c[0].y + 1);
	}
	bottom = c[2].y;
	side   = (c[1].x - c[0].x) * (c[2].y - c[0].y) > (c[2].x - c[0].x) * (c[1].y - c[0].y);
	if (again && side != last_side)
		again = FALSE;
	last_side     = side;
	last_textured = textured;
	memcpy(last, c, sizeof(last));
	memset(drawn, 0, sizeof(drawn));
	put16(FH_SIDE_BOTTOM, 0xffff);
	if (!again)
		walk(&c[0], &c[2], !side, textured, by_line);
	walk(&c[0], &c[1], side,  textured, by_line);
	walk(&c[1], &c[2], side,  textured, by_line);

	if (!rnd(4))
	{
		S9xFxHiresStateSaved();
		memset(fh.sides, 0x55, sizeof(*fh.sides));
		S9xFxHiresStateLoaded();
	}

	for (y = c[0].y; y < bottom; y++)
	{
		GSU.avReg[2] = y;
		if (textured)
		{
			const uint32_t	at = TABLE + y * 12;
			const int32_t	from = (int16_t) fh_word(at), to = (int16_t) fh_word(at + 6), n = to - from - 1;
			const int32_t	u = fh_word(at + 2), v = fh_word(at + 4);

			if (n < 0 || to <= 0 || from >= COLS * 8)
			{
				drawn[y] = 2;
				continue;
			}
			GSU.avReg[3]  = at + 12;
			GSU.avReg[10] = bottom - y;
			GSU.avReg[13] = 0xc202;
			for (x = from; x < to && x < COLS * 8; x++)
			{
				if (x < 0)
					continue;
				GSU.vColorReg = sheet[((v + (n ? ((int32_t) fh_word(at + 10) - v) * (x - from) / n : 0)) & 0xff00)
					| ((u + (n ? ((int32_t) fh_word(at + 8) - u) * (x - from) / n : 0)) >> 8 & 0xff)];
				GSU.avReg[1]  = x;
				GSU.avReg[12] = ((to < COLS * 8) ? to : COLS * 8) - x - 1;
				GSU.avReg[15] = 0xc202 + (GSU.avReg[12] ? 0 : 14);
				if (!opaque())
					continue;
				drawn[y] = 1;
				plot(x, y);
			}
		}
		else
		{
			const uint32_t	at = TABLE + y * 2;

			if (ram[at] >= ram[at + 1])
			{
				drawn[y] = 2;
				continue;
			}
			drawn[y]      = 1;
			GSU.avReg[3]  = at + 2;
			GSU.avReg[8]  = (y - bottom) & 0xffff;
			GSU.avReg[13] = 0xc300 + 12;
			for (x = ram[at]; x < ram[at + 1]; x++)
			{
				GSU.avReg[1]  = x;
				GSU.avReg[12] = ram[at + 1] - x - 1;
				GSU.avReg[15] = GSU.avReg[13] + (GSU.avReg[12] ? 0 : 2);
				plot(x, y);
			}
		}
	}

	/* a line without a pixel comes with one that has some, or all do if none has */
	if (!textured && !again)
	{
		for (y = c[0].y; y < bottom && drawn[y] == 2; y++)
			;
		if (y == bottom)
			memset(drawn + c[0].y, 1, (size_t) (bottom - c[0].y));
	}
	for (y = c[0].y + 1; y < bottom; y++)
		if (drawn[y] == 2 && drawn[y - 1] == 1)
			drawn[y] = 1;
	for (y = bottom - 2; y >= c[0].y; y--)
		if (drawn[y] == 2 && drawn[y + 1] == 1)
			drawn[y] = 1;

	for (y = c[0].y; y < bottom; y++)
		for (j = 0; j < sc && drawn[y] == 1; j++)
		{
			const struct chain	*l = &by_line[y * 2], *r = &by_line[y * 2 + 1];
			const double	lx = l->x * (double) sc + l->slope / 65536.0 * ((y - l->y) * sc + j);
			const double	rx = r->x * (double) sc + r->slope / 65536.0 * ((y - r->y) * sc + j);
			const double	lu = l->u + l->us * (y - l->y + j / (double) sc), lv = l->v + l->vs * (y - l->y + j / (double) sc);
			const double	ru = r->u + r->us * (y - r->y + j / (double) sc), rv = r->v + r->vs * (y - r->y + j / (double) sc);

			for (x = (int32_t) floor(lx); x < (int32_t) floor(rx); x++)
			{
				double	at = (x - lx) / ((rx - lx - sc < sc) ? sc : rx - lx - sc), u, v, off = 6;
				uint8_t	was = GSU.vColorReg;
				int	near;

				if (x < 0 || x >= COLS * 8 * sc)
					continue;
				at = (at < 0) ? 0 : (at > 1) ? 1 : at;
				u  = lu + (ru - lu) * at;
				v  = lv + (rv - lv) * at;
				near = textured && (fmod(u, 256) < off || fmod(u, 256) > 256 - off || fmod(v, 256) < off || fmod(v, 256) > 256 - off);
				if (textured)
					GSU.vColorReg = sheet[((int) (v / 256) & 255) * 256 + ((int) (u / 256) & 255)];
				if (!textured || opaque())
				{
					truth[y * sc + j][x]  = value();
					unsure[y * sc + j][x] = near;
				}
				else
					unsure[y * sc + j][x] |= near;
				GSU.vColorReg = was;
			}
		}
}

static void scene (int n)
{
	while (n--)
	{
		const int	what = rnd(4);

		if (what < 2)
			polygon();
		else if (what == 2)
			line();
		else
		{
			color();
			one_pixel(rnd(COLS * 8), rnd(ROWS * 8));
		}
	}
}

static void clear (uint32_t c)
{
	uint32_t	i;

	for (i = 0; i < (uint32_t) COLS * ROWS * depth * 8; i++)
		ram[BASE + i] = (c & (1u << (((i >> 4) & (depth / 2 - 1)) * 2 + (i & 1)))) ? 0xff : 0;
	memset(truth, depth == 4 ? c * 0x11 : c, sizeof(truth));
}

/* In pieces that do not mind where a tile ends. */
static void send (void)
{
	uint32_t	total = COLS * ROWS * depth * 8, at = 0;

	while (at < total)
	{
		uint32_t	n = 2 + rnd(9000) * 2;

		if (n > total - at)
			n = total - at;
		S9xFxHiresDMA(0x71, (uint16_t) (BASE + at), (uint16_t) (at >> 1), n);
		memcpy(vram + at, ram + BASE + at, n);
		at += n;
	}
	memset(buffered, 0, sizeof(buffered));
}

static uint32_t native (uint32_t x, uint32_t y)
{
	const uint8_t	*t = vram + tile_at(x >> 3, y >> 3) - BASE;
	uint32_t	b, c = 0;

	for (b = 0; b < (uint32_t) depth; b++)
		c |= (uint32_t) ((t[(b >> 1) * 16 + (b & 1) + (y & 7) * 2] >> (7 - (x & 7))) & 1) << b;
	return c;
}

static void no_tile (uint32_t t, uint32_t o, uint32_t l, uint32_t n) { }
static void no_clip (uint32_t t, uint32_t o, uint32_t s, uint32_t w, uint32_t l, uint32_t n) { }

static uint16_t shown (uint32_t v, uint16_t behind)
{
	uint32_t	a, b;

	if (!v)
		return behind;
	if (depth == 8)
		return colors[v];
	a = v & 15;
	b = v >> 4;
	return fh_average(a ? colors[a] : behind, b ? colors[b] : behind);
}

/* Draws every tile of the bitmap somewhere, and looks at what comes out.
 * With `plain`, nothing but the native pixels may. */
static void check (const char *what, int plain)
{
	uint32_t	col, row, x, y, i, j, bad = 0, finer = 0;
	int	w, h, pitch;
	uint8_t	fx[COLS][ROWS], fy[COLS][ROWS];
	const uint16_t	*out;

	GFX.Z1              = 32 + 15;
	GFX.DrawTileNomath  = GFX.DrawTileMath = no_tile;
	GFX.DrawClippedTileNomath = GFX.DrawClippedTileMath = no_clip;
	S9xFxHiresWrapRenderers(1, 0);
	memset(fh.under_depth, 0, WIDE * 240);

	for (y = 0; y < ROWS * 8; y++)
		for (x = 0; x < 256; x++)
		{
			fh.under[y * WIDE + x]       = (uint16_t) rnd(0x10000);
			fh.under_depth[y * WIDE + x] = rnd(9) ? 1 : 60;
			screen[y * WIDE + x]         = fh.under[y * WIDE + x];
		}

	for (col = 0; col < COLS; col++)
		for (row = 0; row < ROWS; row++)
		{
			const uint32_t	tile = col * ROWS + row;

			fx[col][row] = (uint8_t) rnd(2);
			fy[col][row] = (uint8_t) rnd(2);
			for (y = 0; y < 8; y++)
				for (x = 0; x < 8; x++)
				{
					const uint32_t	at = (row * 8 + y) * WIDE + col * 8 + x;
					const uint32_t	c  = native(col * 8 + (fx[col][row] ? 7 - x : x), row * 8 + (fy[col][row] ? 7 - y : y));

					if (c && fh.under_depth[at] < GFX.Z1)
						screen[at] = colors[c];
				}
			/* A tile is decoded when it is first drawn, and left out from
			   then on if there is nothing in it. */
			if (buffered[tile] == BLANK_TILE)
				continue;
			if (!buffered[tile])
			{
				for (i = 0; i < (uint32_t) depth * 8 && !vram[tile * depth * 8 + i]; i++)
					;
				buffered[tile] = (i < (uint32_t) depth * 8) ? TRUE : BLANK_TILE;
			}
			i = tile | (fx[col][row] ? H_FLIP : 0) | (fy[col][row] ? V_FLIP : 0);
			j = row * 8 * WIDE + col * 8;
			if (rnd(2))
				GFX.DrawTileNomath(i, j, 0, 8);
			else
			{
				/* cut in four */
				GFX.DrawClippedTileNomath(i, j, 0, 3, 0, 5);
				GFX.DrawClippedTileNomath(i, j, 3, 5, 0, 5);
				GFX.DrawClippedTileNomath(i, j + 5 * WIDE, 0, 3, 5 << 3, 3);
				GFX.DrawClippedTileNomath(i, j + 5 * WIDE, 3, 5, 5 << 3, 3);
			}
		}

	finer = fh.n_records;
	if (S9xFxHiresSpanLayer() >= 0)
		S9xFxHiresCompose();
	out = S9xFxHiresPresent(256, ROWS * 8, &w, &h, &pitch);
	if (!out || w != 256 * sc || h != ROWS * 8 * sc)
	{
		printf("FAIL %s: no picture\n", what);
		failed = 1;
		return;
	}

	for (y = 0; y < (uint32_t) ROWS * 8 * sc; y++)
		for (x = 0; x < (uint32_t) COLS * 8 * sc; x++)
		{
			const uint32_t	px = x / sc, py = y / sc, at = py * WIDE + px;
			const uint32_t	size = 8 * sc;
			uint32_t	tx = x % size, ty = y % size;
			uint16_t	want;

			col = px >> 3;
			row = py >> 3;
			if (fx[col][row])
				tx = size - 1 - tx;
			if (fy[col][row])
				ty = size - 1 - ty;
			if (unsure[row * size + ty][col * size + tx])
				continue;
			if (plain || fh.under_depth[at] >= GFX.Z1)
				want = screen[at];
			else
				want = shown(truth[row * size + ty][col * size + tx], fh.under[at]);
			/* A tile with nothing finer in it keeps its chequers. */
			if (out[(size_t) y * w + x] != want)
			{
				const uint32_t	id = fh.vram[(tile_at(col, row) - BASE) >> 5];

				if (id && fh.fine[id])
					bad++;
				else if (out[(size_t) y * w + x] != screen[at])
					bad++;
			}
		}
	seen += finer;
	if (bad)
	{
		printf("FAIL %s, %dx, %d bits: %u pixels differ, %u finer tiles\n", what, sc, depth, bad, finer);
		failed = 1;
	}
}

/* A finer pixel of a picture at u and v, 8.8. */
static void texel (int32_t x, int32_t y, double u, double v)
{
	const double	off = 6, a = fmod(u + 65536, 256), b = fmod(v + 65536, 256);
	const int	near = a < off || a > 256 - off || b < off || b > 256 - off;

	GSU.vColorReg = sheet[((int) floor(v / 256) & 255) * 256 + ((int) floor(u / 256) & 255)];
	if (opaque())
	{
		truth[y][x]  = value();
		unsure[y][x] = near;
	}
	else
		unsure[y][x] |= near;
}

/* A disc, plain or with a picture that turns. */
static void disc (int wheel)
{
	const int32_t	size = 2 + rnd(rnd(2) ? 20 : 76), cx = (int32_t) rnd(COLS * 8 + 80) - 40, cy = rnd(ROWS * 8);
	const int32_t	x_step = (int32_t) rnd(600) - 300, y_step = (int32_t) rnd(600) - 300;
	const double	rim = (2 * size - 2) / (2 * size - 1.0);
	int32_t	line, half, start, count, i, j, x, seen;

	color();
	if (wheel)
		GSU.vPlotOptionReg = 0;
	for (line = 1 - size; line < size; line++)
	{
		const uint32_t	at = 0x853c + (size - 1) * (size - 1) - 1 + line + size - 1;
		const int32_t	v = 0x8000 + y_step * line, u = 0x8000 - x_step * line;

		if (cy + line < 0 || cy + line >= ROWS * 8)
			continue;
		half  = (int32_t) floor(sqrt((double) size * size - line * line));
		if (half > size - 1)
			half = size - 1;
		start = cx - half;
		count = 2 * half + 1;
		if (start < 0)
		{
			count += start;
			start  = 0;
		}
		if (start + count > COLS * 8)
			count = COLS * 8 - start;
		if (count <= 0)
			continue;
		discs[at]     = (uint8_t) half;
		GSU.avReg[2]  = cy + line;
		GSU.pvRomBank = wheel ? sheet : discs;
		GSU.vRomBankReg = wheel ? 5 : 6;
		for (seen = i = 0; i < count; i++)
		{
			x = start + i;
			GSU.avReg[1]  = x;
			GSU.avReg[12] = count - 1 - i;
			if (wheel)
			{
				GSU.vColorReg = sheet[((v + x_step * (x - cx)) & 0xff00) | ((u + y_step * (x - cx)) >> 8 & 0xff)];
				GSU.avReg[3]  = u;
				GSU.avReg[4]  = at + 1;
				GSU.avReg[5]  = x_step & 0xffff;
				GSU.avReg[6]  = (cx - start - count) & 0xffff;
				GSU.avReg[9]  = v;
				GSU.avReg[10] = y_step & 0xffff;
				GSU.avReg[13] = 0xc500 + 55;
				GSU.avReg[15] = GSU.avReg[13] + (GSU.avReg[12] ? 0 : 9);
				if (!opaque())
					continue;
			}
			else
			{
				GSU.avReg[10] = cx & 0xffff;
				GSU.avReg[14] = at + 1;
				GSU.avReg[13] = 0xc400 + 29;
				GSU.avReg[15] = GSU.avReg[13] + (GSU.avReg[12] ? 0 : 2);
			}
			seen = 1;
			plot(x, cy + line);
		}
		for (j = 0; j < sc && seen; j++)
			for (x = 0; x < COLS * 8 * sc; x++)
			{
				const double	right = (x + 0.5) / sc - 0.5 - cx, down = line + (j + 0.5) / sc - 0.5;
				const int32_t	y = (cy + line) * sc + j;

				if (right * right + down * down > (size - 0.5) * (size - 0.5) + 1e-9)
					continue;
				if (wheel)
					texel(x, y, u + y_step * right * rim - x_step * (down * rim - line), v + x_step * right * rim + y_step * (down * rim - line));
				else
				{
					truth[y][x]  = value();
					unsure[y][x] = 0;
				}
			}
	}
	GSU.pvRomBank = sheet;
}

/* A picture that is only made larger or smaller. */
static void scaled (void)
{
	const int32_t	x0 = rnd(COLS * 8), y0 = rnd(ROWS * 8), wide = 1 + rnd(COLS * 8 - x0), high = 1 + rnd(ROWS * 8 - y0);
	const int32_t	x_step = (int32_t) rnd(1000) - 300, y_step = rnd(1000), u = rnd(0x10000);
	int32_t	v = rnd(0x10000), i, j, k, x, seen;

	color();
	GSU.vPlotOptionReg = 0;
	for (k = 0; k < high; k++, v += y_step)
	{
		for (seen = i = 0; i < wide; i++)
		{
			GSU.vColorReg = sheet[(v & 0xff00) | ((u + x_step * i) >> 8 & 0xff)];
			GSU.avReg[1]  = x0 + i;
			GSU.avReg[2]  = y0 + k;
			GSU.avReg[3]  = y_step;
			GSU.avReg[4]  = x0;
			GSU.avReg[5]  = x_step & 0xffff;
			GSU.avReg[6]  = u;
			GSU.avReg[7]  = v & 0xffff;
			GSU.avReg[9]  = wide;
			GSU.avReg[10] = (k - high) & 0xffff;
			GSU.avReg[12] = wide - 1 - i;
			GSU.avReg[13] = 0xc600 + 2;
			GSU.avReg[15] = GSU.avReg[13] + (GSU.avReg[12] ? 0 : 7);
			if (!opaque())
				continue;
			seen = 1;
			plot(x0 + i, y0 + k);
		}
		for (j = 0; j < sc && seen; j++)
			for (x = 0; x < wide * sc; x++)
				texel(x0 * sc + x, (y0 + k) * sc + j, u + x_step * ((x < (wide - 1) * sc) ? x / (double) sc : wide - 1),
					v + ((k < high - 1) ? y_step * j / (double) sc : 0));
	}
}

static void tables (int rounds)
{
	uint32_t	i;
	int	round, n;

	for (i = 0; i < sizeof(sheet); i++)
		sheet[i] = rnd(6) ? (uint8_t) rnd(256) : 0;
	memcpy(rom + 0xc000, fh_corner,   sizeof(fh_corner));
	memcpy(rom + 0xc100, fh_side,     sizeof(fh_side));
	memcpy(rom + 0xc200, fh_textured, sizeof(fh_textured));
	memcpy(rom + 0xc300, fh_between,  sizeof(fh_between));
	memcpy(rom + 0xc400, fh_disc,     sizeof(fh_disc));
	memcpy(rom + 0xc500, fh_wheel,    sizeof(fh_wheel));
	memcpy(rom + 0xc600, fh_scaled,   sizeof(fh_scaled));
	GSU.pvRamBank = ram;
	GSU.pvRomBank = sheet;
	fh.marks      = 2;
	S9xFxHiresSetScale(1);
	S9xFxHiresSetScale(sc);
	for (round = 0; round < rounds; round++)
	{
		clear(rnd(3) ? 0 : 1 + rnd(15));
		put16(FH_SIDE_WIDTH, COLS * 8);
		memset(unsure, 0, sizeof(unsure));
		triangle(-1);
		for (n = 1 + rnd(8); n; n--)
		{
			const int	what = rnd(8);

			if (what < 5)
				triangle(what & 1);
			else if (what < 7)
				disc(what & 1);
			else
				scaled();
		}
		/* that is once there is another */
		for (n = 0; n < 2; n++)
		{
			put16(FH_SIDE_BOTTOM, n ? 0 : 0xffff);
			GSU.avReg[3]  = TABLE + 250 * 2;
			GSU.avReg[15] = 0xc100 + FH_SIDE_STB + 1;
			S9xFxHiresSide();
		}
		fh.sides->high = 0;
		send();
		check("sides in a table", 0);
	}
	memset(unsure, 0, sizeof(unsure));
	memset(ram, 0, BASE);
	fh.marks = 1;
}

static void run (int rounds)
{
	uint32_t	i, stop;

	GSU.vMode           = depth == 8 ? 3 : 1;
	GSU.vScreenHeight   = ROWS * 8;
	for (i = 0; i < 32; i++)
	{
		GSU.apvScreen[i] = ram + BASE + i * depth * 8;
		GSU.x[i]         = i * ROWS * depth * 8;
	}
	regs.BGMode     = depth == 8 ? 3 : 1;
	BG.TileShift    = depth == 8 ? 6 : 5;
	BG.PaletteShift = 6;
	IPPU.TileCached[TILE_4BIT] = depth == 4 ? buffered : unused;
	IPPU.TileCached[TILE_8BIT] = depth == 8 ? buffered : unused;
	BG.PaletteMask  = 0;

	S9xFxHiresSetScale(1);
	if (S9xFxHiresSetScale(sc) != sc)
	{
		printf("FAIL scale %d not set\n", sc);
		failed = 1;
		return;
	}
	if (!rounds)
		return;

	seen = 0;
	while (rounds--)
	{
		clear(rnd(3) ? 0 : 1 + rnd(15));
		if (depth == 4 && rnd(2))
			filled(FALSE);
		scene(1 + rnd(30));
		send();
		check("a scene", 0);

		if (depth == 4)
		{
			clear(0);
			filled(TRUE);
			send();
			check("edges changed behind its back", 1);
		}

		/* cleared to what most of it was, and nothing drawn */
		clear(rnd(2) ? 0 : 1 + rnd(15));
		polygon();
		polygon();
		send();
		clear(ram[BASE] || ram[BASE + 1] ? 1 : 0);
		send();
		check("a cleared buffer", 1);

		/* VRAM written to by something else, and not with what the last
		   picture happened to have there */
		clear(0);
		scene(20);
		send();
		for (i = 0; i < (uint32_t) COLS * ROWS * depth * 8; i += depth * 8)
			vram[i + rnd(depth * 8)] ^= 0xa5;
		check("VRAM changed behind its back", 1);

		/* and the buffer */
		clear(0);
		scene(20);
		for (i = 0; i < (uint32_t) COLS * ROWS * depth * 8; i += depth * 8)
			ram[BASE + i + rnd(depth * 8)] ^= 0xa5;
		send();
		check("a buffer changed behind its back", 1);

		/* a state in the middle of a line, a frame ahead, and back */
		clear(0);
		scene(10);
		color();
		line_begin(100 << 8, 140 << 8, 300, -200, 90);
		stop = rnd(41);
		line_run(stop);
		S9xFxHiresStateSaved();
		memcpy(ram_kept, ram, sizeof(ram));
		memcpy(kept, truth, sizeof(truth));
		{
			struct FxRegs_s	was = GSU;
			uint32_t	x = line_x, n = line_n;

			line_run(256);
			scene(5);
			send();
			check("a frame ahead", 0);
			clear(0);
			scene(5);

			GSU    = was;
			line_x = x;
			line_n = n;
		}
		memcpy(ram, ram_kept, sizeof(ram));
		memcpy(truth, kept, sizeof(truth));
		S9xFxHiresStateLoaded();
		line_run(256);
		scene(5);
		send();
		check("after going back", 0);

		/* a state after the picture, and a picture ahead that is empty; what
		   is the same in VRAM stays decoded */
		clear(0);
		scene(6);
		send();
		check("before a state", 0);
		S9xFxHiresStateSaved();
		memcpy(ram_kept, ram, sizeof(ram));
		memcpy(vram_kept, vram, sizeof(vram));
		memcpy(kept, truth, sizeof(truth));
		clear(0);
		send();
		check("nothing", 0);
		for (i = 0; i < (uint32_t) COLS * ROWS; i++)
			if (memcmp(vram + i * depth * 8, vram_kept + i * depth * 8, depth * 8))
				buffered[i] = FALSE;
		memcpy(ram, ram_kept, sizeof(ram));
		memcpy(vram, vram_kept, sizeof(vram));
		memcpy(truth, kept, sizeof(truth));
		S9xFxHiresStateLoaded();
		check("after a state", 0);

		/* nothing lost */
		{
			uint32_t	held = 0;

			for (i = 1; i < FH_POOL; i++)
				held += fh.refs[i] != 0;
			if (held + fh.n_unused != FH_POOL - 1)
			{
				printf("FAIL %u tiles of %u are gone\n", FH_POOL - 1 - held - fh.n_unused, FH_POOL - 1);
				failed = 1;
			}
		}
		if (failed)
			return;
	}
	if (!seen)
	{
		printf("FAIL %dx, %d bits: nothing was finer\n", sc, depth);
		failed = 1;
	}
}

/* A flat wall: how large a texel is goes evenly from one side to the other. */
struct wall { double size, grows, eye, before, slope; int from, to, bottom, top, period, left, angle, far, start; };

static double wall_line (const struct wall *w, double x, double v)
{
	return FH_HORIZON + (w->eye - v) * (w->size + w->grows * x);
}

/* Its upper end, or that of something in front of it. */
static double wall_top (const struct wall *w, double x)
{
	const double	top = wall_line(w, x, w->top), before = w->before + w->slope * x;

	return top > before ? top : before;
}

/* How far along its texture a wall is, x pixels into this third. */
static int wall_place (const struct wall *w, double x)
{
	const double	angle = atan2(FH_MIDDLE - (w->left + (x - 1) / 2), FH_MIDDLE) - w->angle * 3.14159265358979 / 32768;

	return w->start - (int) floor(w->far * tan(angle) / 2);
}

/* A colour for every four texels up, and one of four for every eight along. */
static uint8_t wall_color (const struct wall *w, double v, double x)
{
	return (uint8_t) (1 + ((int) v % w->period) / 4 + 32 * ((wall_place(w, x) >> 3) & 3));
}

static void put_word (uint32_t at, uint32_t v)
{
	ram[at]     = (uint8_t) v;
	ram[at + 1] = (uint8_t) (v >> 8);
}

static uint8_t	texture[0x10000], maps[0x10000], sky[0x10000], columns[0x10000];

/* What is behind the walls: a ceiling or the sky down to the horizon, and two
 * floors that meet on a line. */
struct planes { double at, slope; int open, turn, left, sheet; };

static int plane_at (const struct planes *p, double x, double y)
{
	return (y < FH_HORIZON) ? (p->open ? 0 : 1) : (y < p->at + p->slope * x) ? 2 : 3;
}

/* Its colour, which for all but the sky is a little darker for every other
 * pixel. */
static uint8_t plane_color (const struct planes *p, int plane, int strip, int light, int x, int y)
{
	if (!plane)
		return (uint8_t) (240 + p->sheet * 8 + ((((((-p->turn * 4) >> 8) + p->left * 2 + strip * 2) & 0xff) >> 1) & 7));
	return (uint8_t) (200 + plane * 2 + ((light + ((x + y + 1) & 1)) & 1));
}

/* A picture that stands in front of it all, with holes. */
#define THING_W 40
#define THING_H 48
struct thing { int away, flip; double x, feet; };

static uint8_t	pictures[0x10000];

static uint8_t thing_texel (int u, int v)
{
	if (u < 0 || v < 0 || u >= THING_W || v >= THING_H || ((u >> 3) + (v >> 3)) % 4 == 3)
		return 0;
	return (uint8_t) (150 + (u >> 2) * 4 + (v >> 3) % 4);
}

/* x and y are pixels, and the console looks at the middle of a strip. */
static uint8_t thing_at (const struct thing *t, double x, double y)
{
	const int	u = (int) floor((x - 1 - t->x) * t->away * 5 / 512);
	const int	v = (int) floor((t->feet - y) * t->away * 2 / 256);

	return (u < 0 || u >= THING_W) ? 0 : thing_texel(t->flip ? THING_W - 1 - u : u, v);
}

static void make_pictures (void)
{
	int	u, v, at = 0x400;

	pictures[0] = THING_H;
	pictures[1] = THING_W;
	for (u = 0; u < THING_W; u++)
	{
		pictures[2 + u * 3]     = (uint8_t) at;
		pictures[2 + u * 3 + 1] = (uint8_t) (at >> 8);
		pictures[2 + u * 3 + 2] = 6;
		for (v = 0; v < THING_H; v += 8)
		{
			const uint8_t	c = thing_texel(u, v);

			if (!c || (v & 8))
			{
				pictures[at++] = 0;
				pictures[at++] = c ? 256 - 8 : 8;
				if (c)
					pictures[at++] = c;
			}
			else
			{
				memset(pictures + at, c, 8);
				at += 8;
			}
		}
		at += 2;
	}
}

/* Its record, and one for each strip.  Returns what is after the last. */
static uint32_t put_thing (const struct thing *t, uint32_t object, uint32_t at, uint32_t next, int left)
{
	const int	last = (int) (t->x + THING_W * 512 / (5.0 * t->away)) - 1;
	const int	y    = (t->feet - 0.5 > FH_STRIP_H - 1) ? FH_STRIP_H - 1 : (int) floor(t->feet - 0.5);
	const int	step = t->away * 2;
	const int	from = (int) floor((t->feet - y - 0.5) * step);
	int	k, n;

	put_word(object, t->away);
	put_word(object + FH_OBJ_NEXT, next);
	put_word(object + FH_OBJ_LEFT, (int) t->x + left * 2);
	put_word(object + FH_OBJ_LEFT + 2, last + left * 2);
	put_word(object + FH_OBJ_PICTURE, 0);
	ram[object + FH_OBJ_FLIP] = t->flip ? THING_W - 1 : 0;
	put_word(object + FH_OBJ_STRIPS, at);
	for (n = 0; n <= y && from + n * step < THING_H * 256; n++)
		;
	for (k = 0; k < FH_STRIPS; k++)
		if (k * 2 >= t->x && k * 2 <= last && n)
		{
			ram[at]     = (uint8_t) (from >> 8);
			ram[at + 1] = 0;
			put_word(at + 2, k | (y << 8));
			put_word(at + 4, 0);
			put_word(at + 6, 6);
			put_word(at + 8, (from & 0xff) | (n << 8));
			at += FH_OBJ_STRIP_BYTES;
		}
	put_word(object + FH_OBJ_STRIPS + 2, at);
	return at;
}

static void walls (int rounds)
{
	const uint32_t	table = 0x9d08;
	struct wall	w[2];
	struct planes	p;
	struct thing	thing[2];
	double	total = 0, edge = 0, meet = 0, shade = 0, off = 0, bad = 0;
	int	i, j, k, x, y, n, half, state;

	memset(rom + 0x8000, 0, FH_OBJECTS_TO);
	memcpy(rom + 0x8000, fh_wall, sizeof(fh_wall));
	rom[0x8001] = 3;
	rom[0x8003] = (uint8_t) (table - 2);
	rom[0x8004] = (uint8_t) ((table - 2) >> 8);
	memcpy(rom + 0x8000 + FH_WALL_PLOT, fh_wall_plot, sizeof(fh_wall_plot));
	memcpy(rom + 0x8000 + FH_FLOOR_PLOT, fh_floor_plot, sizeof(fh_floor_plot));
	memcpy(rom + 0x8000 + FH_PLANE_LIST, fh_plane_list, sizeof(fh_plane_list));
	memcpy(rom + 0x8000 + FH_PLANE_COLOR, fh_plane_color, sizeof(fh_plane_color));
	memcpy(rom + 0x8000 + FH_PLANE_RUN, fh_plane_run, sizeof(fh_plane_run));
	memcpy(rom + 0x8000 + FH_PLANE_SKY, fh_plane_sky, sizeof(fh_plane_sky));
	rom[0x8000 + FH_PLANE_LIST + 3] = 0x10;
	rom[0x8000 + FH_PLANE_SKY + 2]  = 0x11;
	rom[0x8000 + FH_PLANE_SKY + 10] = 0x12;
	rom[0x8000 + FH_SKY_SHEET]      = 0x13;
	rom[0x8000 + FH_SKY_BANK]       = 4;
	memset(rom + 0x9000, 0, FH_SEGMENT_CODE);
	memcpy(rom + 0x9000, fh_segment, sizeof(fh_segment));
	memcpy(rom + 0x9000 + FH_SEGMENT_ANGLE, fh_segment_angle, sizeof(fh_segment_angle));
	memcpy(rom + 0x9000 + FH_SEGMENT_FACE, fh_segment_face, sizeof(fh_segment_face));
	memcpy(rom + 0x9000 + FH_SEGMENT_COLUMN, fh_segment_column, sizeof(fh_segment_column));
	rom[0x9001] = 0x00;
	rom[0x9002] = 0x70;
	rom[0x9005] = 0x14;
	rom[0x9000 + FH_SEGMENT_COLUMN + 1] = 5;
	memset(rom + 0x9100, 0, FH_OBJECT_CODE);
	memcpy(rom + 0x9100, fh_object, sizeof(fh_object));
	memcpy(rom + 0x9100 + FH_OBJECT_SCALE, fh_object_scale, sizeof(fh_object_scale));
	memcpy(rom + 0x9100 + FH_OBJECT_COLUMN, fh_object_column, sizeof(fh_object_column));
	memcpy(rom + 0x8000 + FH_OBJECT_STRIP, fh_object_strip, sizeof(fh_object_strip));
	rom[0x9101] = 0x40 - 2;
	rom[0x9102] = 0;
	rom[0x9104] = 6;
	Memory.CalculatedSize = 0x9100 + FH_OBJECT_CODE;
	make_pictures();
	S9xFxHiresSetScale(1);
	S9xFxHiresDetect();
	if (!S9xFxHiresSupported() || !fh.strips || !fh.planes || !fh.segments || !fh.objects || S9xFxHiresSetScale(sc) != sc)
	{
		printf("FAIL the walls not found\n");
		failed = 1;
		return;
	}
	for (i = 0; i < 0x10000; i++)
	{
		maps[i] = (uint8_t) i;
		if (maps[i] >= 200)
			maps[i] += (i >> 8) & 1;
		sky[i]  = (uint8_t) (240 + ((i >> 7) & 7) + (((i >> 14) & 1) << 3));
	}
	/* 64 and 128 texels up, and a table of columns for each */
	for (i = 0; i < 2; i++)
	{
		for (n = 0; n < 4; n++)
		{
			j = i * 0x400 + n * 0x100;
			for (k = 0; k < (i ? 32 : 16); k++)
				if (k & 1)
				{
					texture[j++] = 256 - 4;
					texture[j++] = 1 + k + n * 32;
				}
				else
				{
					texture[j++] = 4;
					for (x = 0; x < 4; x++)
						texture[j++] = 1 + k + n * 32;
				}
		}
		for (k = 0; k < 128; k++)
		{
			columns[i * 0x400 + 2 + k * 3]     = 0;
			columns[i * 0x400 + 2 + k * 3 + 1] = i * 4 + ((k >> 3) & 3);
			columns[i * 0x400 + 2 + k * 3 + 2] = 2;
		}
	}
	for (i = 0; i < 0x80; i++)
		GSU.apvRomBank[i] = maps;
	GSU.apvRomBank[2]  = texture;
	GSU.apvRomBank[4]  = sky;
	GSU.apvRomBank[5]  = columns;
	GSU.apvRomBank[6]  = pictures;
	GSU.vPrgBankReg    = 1;
	GSU.vPlotOptionReg = 1;

	while (rounds-- && !failed)
	{
		uint32_t	at = 0xa000, record;

		clear(0);
		half   = 8 + rnd(20);
		p.left = rnd(3) * 36;
		for (i = 0; i < 2; i++)
		{
			double	a = 0.3 + rnd(700) / 100.0, b = a * (0.4 + rnd(200) / 100.0);

			w[i].from   = i ? half : 0;
			w[i].to     = i ? FH_STRIPS : half;
			w[i].grows  = (b - a) / ((w[i].to - w[i].from) * 2);
			w[i].size   = a - w[i].grows * w[i].from * 2;
			w[i].period = rnd(2) ? 64 : 128;
			w[i].bottom = rnd(4) * 8;
			w[i].top    = w[i].bottom + 8 + rnd(14) * 8;
			w[i].eye    = rnd(140) + rnd(256) / 256.0;
			w[i].before = rnd(2) ? (int) rnd(120) : -1e6;
			w[i].slope  = ((int) rnd(200) - 100) / 100.0;
			w[i].left   = p.left;
			w[i].angle  = ((int) rnd(200) - 100) * 0x10000 / 1000;
			/* at most this far from seeing it from straight ahead */
			w[i].angle += (int) (atan2(FH_MIDDLE - p.left - 18, FH_MIDDLE) * 32768 / 3.14159265358979);
			w[i].far    = 100 + rnd(400);
			w[i].start  = 10000 + rnd(1000);
		}

		/* the lists */
		for (k = 0; k < FH_STRIPS; k++)
		{
			const struct wall	*u = &w[k >= half];
			const double	size = u->size + u->grows * (k * 2 + 1);
			int	step = (int) (256 / size + 0.5);
			int	low  = (int) floor(wall_line(u, k * 2 + 1, u->bottom) + 0.5) - 1;
			int	high = (int) floor(wall_top(u, k * 2 + 1)    + 0.5);
			int	v, last = 0, y1;

			put_word(table + k * 2, 0);
			if (low > FH_STRIP_H - 1)
				low = FH_STRIP_H - 1;
			if (high < 0)
				high = 0;
			/* from the top down, a piece for each time the texture begins */
			for (y = high; y <= low; y = y1 + 1)
			{
				v = (int) (u->eye * 256) - ((2 * y + 1 - 2 * FH_HORIZON) * step) / 2;
				if (v < 0)
					v = 0;
				for (y1 = y; y1 < low && (v - (y1 + 1 - y) * step) / 256 >= v / 256 / u->period * u->period && v >= (y1 + 1 - y) * step; y1++)
					;
				v = v - (y1 - y) * step;
				v = v % (u->period * 256);
				/* where it begins again the console leaves some out */
				if (y1 < low && v < (u->period - 4) * 256)
					v += rnd(4) * 256;
				put_word(last ? last + 12 : table + k * 2, at);
				last = at;
				put_word(at,      y1 - y + 1);
				put_word(at + 2,  step);
				put_word(at + 4,  y1 | 0x200);
				put_word(at + 6,  (u->period == 64 ? 0 : 0x400) + (((wall_place(u, k * 2 + 1) >> 3) & 3) << 8));
				put_word(at + 8,  v);
				put_word(at + 10, 0x2c | ((p.left + k) << 8));
				put_word(at + 12, 0);
				at += 14;
			}
		}

		/* the records of the two, and one that is not seen */
		record = 0x7000 + FH_SEGMENT_BYTES;
		for (i = 0, n = 0xa000; i < 3; i++, record += FH_SEGMENT_BYTES)
		{
			const struct wall	*u = &w[i / 2];

			put_word(record, (i == 1) ? 0xffff : 0);
			put_word(record + FH_SEG_PIECES, n);
			if (i != 1)
				while (n < (int) at && ((ram[n + 11] - p.left >= half) == (i == 2)))
					n += 14;
			put_word(record + FH_SEG_PIECES + 2, n);
			put_word(record + FH_SEG_ANGLE, u->angle);
			put_word(record + FH_SEG_ANGLE + 2, u->far);
			ram[record + FH_SEG_FACE] = 100;
			put_word(record + FH_SEG_ANGLE + 4, u->start - 100);
			ram[record + 0x2c] = u->period + 1;
			ram[record + 0x2d] = 127;
			put_word(record + 0x2e, u->period == 64 ? 0 : 0x400);
		}
		put_word(0x28, record);

		/* two things, the first one nearer */
		for (i = 0; i < 2; i++)
		{
			thing[i].away = 60 + rnd(200) + i * 100;
			thing[i].flip = rnd(2);
			thing[i].x    = (int) rnd(90) - 20;
			thing[i].feet = 40 + rnd(120) + rnd(256) / 256.0;
		}
		put_word(0x40, 0x7c00);
		n = put_thing(&thing[0], 0x7c00, 0x7d00, 0x7c40, p.left);
		put_thing(&thing[1], 0x7c40, n, 0, p.left);

		/* the list of the planes, as long as each run is */
		p.at    = FH_HORIZON + rnd(90);
		p.slope = ((int) rnd(200) - 100) / 100.0;
		p.open  = rnd(2);
		p.turn  = rnd(0x10000);
		put_word(0x20, 0xc000);
		put_word(0x22, p.turn);
		put_word(0x24, p.left);
		p.sheet = rnd(2);
		put_word(0x26, rnd(2) | (p.sheet << 1));
		for (i = 1; i < 4; i++)
			ram[0x30 + i] = 200 + i * 2;
		at = 0xc000;
		for (y = 0; y < FH_STRIP_H; y++)
			for (k = 0; k < FH_STRIPS; k += n)
			{
				int	plane[FH_STRIPS];

				for (i = k; i < FH_STRIPS; i++)
				{
					const struct wall	*u = &w[i >= half];

					plane[i] = plane_at(&p, i * 2 + 1, y + 0.5);
					if (y >= (int) floor(wall_top(u, i * 2 + 1) + 0.5) && y < (int) floor(wall_line(u, i * 2 + 1, u->bottom) + 0.5))
						plane[i] = -1;
				}
				for (n = 1; k + n < FH_STRIPS && plane[k + n] == plane[k]; n++)
					;
				if (plane[k] < 0)
					continue;
				put_word(at, n | (plane[k] ? (y / 9 + 1) << 8 : 0));
				put_word(at + 2, k | (y << 8));
				put_word(at + 4, 0x30 + plane[k]);
				at += 6;
			}
		put_word(at, 0);

		/* and what draws them, with a state loaded somewhere */
		state = rnd(FH_STRIPS * 2);
		for (n = 0; n < 2; n++)
			for (k = 0; k < FH_STRIPS; k++)
			{
				const struct wall	*u = &w[k >= half];
				const double	low = wall_line(u, k * 2 + 1, u->bottom), high = wall_top(u, k * 2 + 1);

				if (n * FH_STRIPS + k == state)
				{
					S9xFxHiresStateSaved();
					S9xFxHiresStateLoaded();
				}
				for (y = 0; y < FH_STRIP_H; y++)
				{
					const int	in = y >= (int) floor(high + 0.5) && y < (int) floor(low + 0.5);

					if (in == n)
						continue;
					GSU.avReg[15]   = 0x8000 + (n ? FH_FLOOR_PLOT : FH_WALL_PLOT) + 1;
					GSU.vColorReg   = 199;
					if (in)
					{
						double	v = u->eye - (y + 0.5 - FH_HORIZON) / (u->size + u->grows * (k * 2 + 1));

						GSU.vColorReg = wall_color(u, v < 0 ? 0 : v, k * 2 + 1);
					}
					plot(k * 2, y);
					plot(k * 2 + 1, y);
				}
			}

		for (n = 1; n >= 0; n--)
			for (k = 0; k < FH_STRIPS; k++)
				for (y = 0; y < FH_STRIP_H; y++)
				{
					GSU.avReg[15] = 0x8000 + FH_OBJECTS_FROM + 0x10;
					GSU.vColorReg = thing_at(&thing[n], k * 2 + 1, y + 0.5);
					if (GSU.vColorReg && k * 2 <= thing[n].x + THING_W * 512 / (5.0 * thing[n].away) - 1)
					{
						plot(k * 2, y);
						plot(k * 2 + 1, y);
					}
				}

		/* the finer ones against the walls themselves */
		for (x = 0; x < FH_STRIP_W * sc; x++)
		{
			const struct wall	*u = &w[x >= half * 2 * sc];
			const double	xx = (x + 0.5) / sc, size = u->size + u->grows * xx;

			for (y = 0; y < FH_STRIP_H * sc; y++)
			{
				const uint32_t	id = fh.ram[tile_at(x / sc / 8, y / sc / 8) >> 5];
				const uint8_t	is = fh_pixels(id)[(y % (8 * sc)) * 8 * sc + x % (8 * sc)];
				double	d, yy, best = 99;
				int	seen, there = 0;

				truth[y][x] = is;
				total++;
				for (d = 0; d < 12 && best == 99; d += 0.25)
					for (i = -1; i <= 1; i += 2)
					{
						double	v;

						yy = (y + 0.5 + i * d) / sc;
						for (k = -1, seen = 0; k <= 1; k++)
						{
							uint8_t	c = thing_at(&thing[0], xx + k * 0.5 / sc, yy);

							if (!c)
								c = thing_at(&thing[1], xx + k * 0.5 / sc, yy);
							seen  += c != 0;
							there += c != 0;
							if (c && c == is)
								best = d;
						}
						if (seen == 3)
							continue;
						v  = u->eye - (yy - FH_HORIZON) / size;
						if (v >= u->bottom && yy >= wall_top(u, xx))
						{
							for (k = -1; k <= 1; k++)
								if (is == wall_color(u, v, xx + k * 0.5 / sc))
									best = d;
						}
						/* a light goes on past the end of its plane */
						else
							for (k = -2; k <= 2; k++)
								if (is == plane_color(&p, plane_at(&p, xx, yy), x / (2 * sc), y / sc / 9 + 1 + k / 2, x, y))
									best = d;
					}
				off  += best > 1.5;
				/* and what is wall and what is not, to the pixel */
				yy    = (y + 0.5) / sc;
				seen  = thing_at(&thing[0], xx, yy) ? thing_at(&thing[0], xx, yy) : thing_at(&thing[1], xx, yy);
				bad  += seen ? is != seen : is >= 150 && is < 199;
				if (seen || there || (is >= 150 && is < 199))
					continue;
				edge += (is >= 199) != !(yy >= wall_top(u, xx) && yy < wall_line(u, xx, u->bottom));
				if (is >= 200 && !(yy >= wall_top(u, xx) && yy < wall_line(u, xx, u->bottom)))
				{
					k      = plane_at(&p, xx, yy);
					meet  += k ? (is - 200) / 2 != k : is < 240;
					shade += is != plane_color(&p, k, x / (2 * sc), y / sc / 9 + 1, x, y);
				}
			}
		}
		send();
		check("walls", 0);
	}
	/* a state can hold anything: this is for the sanitizers */
	for (n = 0; n < 2000 && !failed; n++)
	{
		for (i = 1 + rnd(200); i; i--)
			ram[(rnd(3) ? 0xa000 : rnd(2) ? 0x7000 + rnd(2) * 0xc00 : table) + rnd(rnd(2) ? 1200 : 80) + (rnd(4) ? 0 : 0x2000)] = rnd(4) ? rnd(256) : rnd(2) * 0xff;
		S9xFxHiresStateLoaded();
		for (i = 0; i < 2; i++)
		{
			GSU.avReg[15] = 0x8000 + (i ? FH_FLOOR_PLOT : FH_WALL_PLOT) + 1;
			for (k = 0; k < 40; k++)
				plot(rnd(FH_STRIP_W), rnd(FH_STRIP_H));
		}
	}
	/* The console's own rounding of the steps is some of each. */
	if (!failed && (off * 100 / total > 0.15 || edge * 100 / total > 0.055
				|| bad * 100 / total > 0.03 || meet * 100 / total > 0.05 || shade * 100 / total > 0.065))
	{
		printf("FAIL walls, %dx: %.4f%% off, %.4f%% at the ends, %.4f%% where planes meet, %.4f%% shades, %.4f%% of things\n", sc,
				off * 100 / total, edge * 100 / total, meet * 100 / total, shade * 100 / total, bad * 100 / total);
		failed = 1;
	}
}

/* A line that is made of the same as in the last picture is left as it is.  One
 * thing at a time changes here, and that has to give what making all of it
 * again does, and what the rules say of each pixel. */
#define REUSE_TILES 6
static struct fh_record	again_records[REUSE_TILES * 4];
static uint16_t	again_picture[256 * 64 * 16], sub[WIDE * 240];
static uint8_t	sub_depth[WIDE * 240];
static uint16_t	halves[0x10000];         /* what the colour math looks up */

static void again_tile (uint32_t *id)
{
	uint32_t	i;

	*id = fh_new(rnd(2) ? 64 : 32);
	fh.fine[*id] = 1;
	for (i = 0; i < 64; i++)
		fh.key[*id][i] = (uint8_t) rnd(256);
	for (i = 0; i < fh.tile_bytes; i++)
		fh_pixels(*id)[i] = (uint8_t) (rnd(3) ? rnd(256) : 0);
}

static void again_compose (void)
{
	memcpy(fh.records, again_records, sizeof(again_records));
	fh.n_records = REUSE_TILES * 4;
	S9xFxHiresCompose();
}

/* What a finer pixel shows, by the rules and nothing kept from another. */
static uint16_t blended (const struct fh_record *rec, uint32_t v, uint32_t at)
{
	uint32_t	a = v, b = v;
	uint16_t	c;

	if (!v)
		return fh.under[at];
	if (fh.key_bytes[rec->tile] == 32)
	{
		a = v & 15;
		b = v >> 4;
	}
	c = rec->clip ? 0 : fh_average(rec->colors[a ? a : b], rec->colors[b ? b : a]);
	if (rec->math)
		c = fh_math(rec->math, c, sub[at], sub_depth[at], rec->clip);
	return (a && b) ? c : fh_average(c, fh.under[at]);
}

/* The whole picture that way, a tile after the other. */
static void again_expect (uint32_t lines)
{
	const uint32_t	wide = 256 * sc, size = 8 * sc;
	uint32_t	x, y, i, j;

	for (y = 0; y < lines * sc; y++)
		for (x = 0; x < wide; x++)
			again_picture[y * wide + x] = screen[y / sc * WIDE + x / sc];
	for (i = 0; i < REUSE_TILES * 4; i++)
	{
		const struct fh_record	*rec = &again_records[i];
		const uint8_t	*key = fh.key[rec->tile], *in = fh_pixels(rec->tile);

		for (y = 0; y < size; y++)
			for (x = 0; x < size; x++)
			{
				const uint32_t	at = (rec->y + y / sc) * WIDE + rec->x + x / sc;
				const uint32_t	tx = rec->hflip ? size - 1 - x : x, ty = rec->vflip ? size - 1 - y : y;
				const uint32_t	bit = 7 - tx / sc, line = ty / sc * 2;
				uint32_t	c = 0, same = 1;

				for (j = 0; j < fh.key_bytes[rec->tile] / 8u; j++)
					c |= (uint32_t) ((key[line + (j >> 1) * 16 + (j & 1)] >> bit) & 1) << j;
				if (fh.key_bytes[rec->tile] == 32)
					c *= 0x11;
				for (j = 0; j < (uint32_t) (sc * sc); j++)
					same &= in[(ty / sc * sc + j / sc) * size + tx / sc * sc + j % sc] == c;
				if (!same && fh.under_depth[at] < rec->z)
					again_picture[(rec->y * sc + y) * wide + rec->x * sc + x] = blended(rec, in[ty * size + tx], at);
			}
	}
}

static void reuse (int rounds)
{
	const uint32_t	lines = REUSE_TILES * 8;
	const size_t	bytes = (size_t) 256 * lines * sc * sc * sizeof(uint16_t);
	uint32_t	id[REUSE_TILES], i, at, what;
	uint16_t	mark;

	S9xFxHiresSetScale(1);
	S9xFxHiresSetScale(sc);
	regs.EndY       = lines - 1;
	GFX.SubScreen   = sub;
	GFX.SubZBuffer  = sub_depth;
	GFX.FixedColour = 0x1234;
	for (i = 0; i < 64; i++)
		brightness_cap[i] = (uint8_t) (i < 25 ? i : 25);
	GFX.X2          = halves;
	GFX.ZERO        = halves;
	for (i = 0; i < 0x10000; i++)
		halves[i] = (uint16_t) rnd(0x10000);
	for (i = 0; i < REUSE_TILES; i++)
		again_tile(&id[i]);
	for (i = 0; i < lines * WIDE; i++)
	{
		screen[i]         = (uint16_t) rnd(0x10000);
		sub[i]            = (uint16_t) rnd(0x10000);
		fh.under[i]       = (uint16_t) rnd(0x10000);
		fh.under_depth[i] = (uint8_t) (rnd(4) ? 1 : 60);
		sub_depth[i]      = (uint8_t) rnd(64);
	}
	for (i = 0; i < REUSE_TILES * 4; i++)
	{
		struct fh_record	*rec = &again_records[i];

		memset(rec, 0, sizeof(*rec));
		rec->tile   = (uint16_t) id[i / 4];
		rec->colors = colors;
		rec->x      = 16 + (i & 3) * 8;
		rec->y      = (uint16_t) (i / 4 * 8);
		rec->z      = 47;
		rec->width  = rec->lines = 8;
		rec->math   = (uint8_t) ((i & 1) ? 1 + rnd(8) : 0);
		rec->clip   = !rnd(4);
	}
	again_compose();

	/* what is not made again stays, whatever it is */
	mark         = (uint16_t) ~fh.frame[0];
	fh.frame[0]  = mark;
	again_compose();
	if (fh.frame[0] != mark)
	{
		printf("FAIL the same line made again\n");
		failed = 1;
	}
	memset(fh.made_of, 0, sizeof(fh.made_of));

	while (rounds-- && !failed)
	{
		struct fh_record	*rec = &again_records[rnd(REUSE_TILES * 4)];

		at   = (rec->y + rnd(8)) * WIDE + rec->x + rnd(8);
		again_compose();
		what = rnd(15);
		switch (what)
		{
			case 0: screen[at]         ^= 1 << rnd(16); break;
			case 1: fh.under[at]       ^= 1 << rnd(16); break;
			case 2: fh.under_depth[at] ^= 61; break;
			case 3: sub[at]            ^= 1 << rnd(16); break;
			case 4: sub_depth[at]      ^= 0x20; break;
			case 5: colors[rnd(256)]   ^= 1 << rnd(16); break;
			case 6: GFX.FixedColour    ^= 1 << rnd(16); break;
			case 7: rec->hflip         ^= 1; break;
			case 8: rec->vflip         ^= 1; break;
			case 9: rec->z             ^= 47 ^ 61; break;
			case 10: rec->math          = (uint8_t) rnd(9); break;
			case 11: rec->colors        = colors + rnd(16) * 16 % 128; break;
			case 12: rec->x            ^= 32; break;
			case 13: rec->clip         ^= 1; break;
			default:
				/* another one in the same place, as when one is let go */
				i  = rnd(REUSE_TILES);
				at = id[i];
				fh_drop(at);
				again_tile(&id[i]);
				if (at != id[i])
				{
					printf("FAIL a tile was not used again\n");
					failed = 1;
				}
		}
		again_compose();
		memcpy(again_picture, fh.frame, bytes);
		memset(fh.made_of, 0, sizeof(fh.made_of));
		again_compose();
		if (memcmp(again_picture, fh.frame, bytes))
		{
			printf("FAIL a line was not made again, %dx, change %u\n", sc, (unsigned) what);
			failed = 1;
		}
		again_expect(lines);
		if (memcmp(again_picture, fh.frame, bytes))
		{
			printf("FAIL another colour than by the rules, %dx, change %u\n", sc, (unsigned) what);
			failed = 1;
		}
	}
	S9xFxHiresSetScale(1);
}

/* What comes after has the same random numbers with this and without. */
static void run_tables (int rounds)
{
	const uint32_t	kept_seed = seed;

	for (depth = 4; depth <= 8; depth += 4)
		for (sc = 2; sc <= 4; sc += 2)
		{
			run(0);
			tables(rounds);
		}
	seed = kept_seed;
}

int main (int argc, char **argv)
{
	const int	rounds = argc > 1 ? atoi(argv[1]) : 40;
	uint32_t	i;

	memcpy(rom + 0x8000, fh_loop, sizeof(fh_loop));
	Memory.ROM            = rom;
	Memory.VRAM           = vram;
	Memory.CalculatedSize = 0x8000 + sizeof(fh_loop) - 1;
	Settings.SuperFX      = TRUE;
	S9xFxHiresDetect();
	if (S9xFxHiresSupported())
	{
		printf("FAIL found in part\n");
		return 1;
	}
	Memory.CalculatedSize++;
	S9xFxHiresDetect();
	if (!S9xFxHiresSupported())
	{
		printf("FAIL not found\n");
		return 1;
	}

	/* the other engine, by its fill */
	memset(rom + 0x8000, 0, sizeof(fh_loop));
	memcpy(rom + 0x8000, fh_fill, sizeof(fh_fill));
	Memory.CalculatedSize = 0x8000 + sizeof(fh_fill);
	S9xFxHiresDetect();
	if (!S9xFxHiresSupported() || !fh.marks)
	{
		printf("FAIL the edges not found\n");
		return 1;
	}
	memset(rom + 0x8000, 0, sizeof(fh_fill));
	memcpy(rom + 0x8000, fh_between, sizeof(fh_between));
	memcpy(rom + 0x8100, fh_side, sizeof(fh_side));
	Memory.CalculatedSize = 0x8100 + sizeof(fh_side);
	S9xFxHiresDetect();
	if (!S9xFxHiresSupported() || fh.marks != 2)
	{
		printf("FAIL the table not found\n");
		return 1;
	}
	memset(rom + 0x8100, 0, sizeof(fh_side));
	memset(rom + 0x8000, 0, sizeof(fh_between));
	memcpy(rom + 0x8000, fh_loop, sizeof(fh_loop));
	fh.marks = 1;

	for (i = 1; i < 256; i++)
		colors[i] = (uint16_t) rnd(0x10000);
	GSU.pvRam         = ram;
	GSU.nRamBanks     = 2;
	GSU.pvPrgBank     = rom;
	GFX.Pitch         = WIDE * 2;
	GFX.PPL           = WIDE;
	GFX.Screen        = screen;
	GFX.ZBuffer       = zbuffer;
	GFX.DB            = zbuffer;
	regs.Screen       = screen;
	regs.PPL          = WIDE;
	regs.EndY         = ROWS * 8 - 1;
	regs.ScreenColors = colors;
	BG.Buffered       = buffered;
	BG.BufferedFlip   = buffered;

	for (depth = 4; depth <= 8; depth += 4)
		for (sc = 2; sc <= 4; sc += 2)
			run(rounds);
	run_tables(rounds);
	depth = 8;
	for (sc = 2; sc <= 4; sc += 2)
		walls(rounds * 5);
	for (sc = 2; sc <= 4; sc += 2)
		reuse(rounds * 20);
	S9xFxHiresDeinit();
	if (!failed)
		printf("ok: 2x and 4x, 4 and 8 bits and walls, %d rounds each\n", rounds);
	return failed;
}
