/* Test for the SuperFX polygons at a multiple of the resolution.
 *
 * Runs src/fxhires.c on its own, with a GSU of a few registers.  Random
 * polygons, lines and single pixels are plotted the way the games' loops do
 * it, sent to VRAM, and drawn as tiles, in 4 and 8 bits per pixel and at both
 * scales.  Next to it the same scene is filled into one large bitmap by that
 * loop with every coordinate multiplied, which is what each picture has to
 * match, pixel for pixel, through flips, clipping and what is in front.
 *
 * And what must not show does not: a buffer that was cleared, one something
 * else has written to, and tiles of a state that is not the loaded one.
 *
 *   cc -std=gnu89 -O2 -w -o fxhires_test tools/fxhires_test.c \
 *      -Isrc -Ilibretro -Ilibretro/libretro-common/include
 *   ./fxhires_test [rounds]
 *
 * Build it with -fsanitize=address,undefined as well.  It needs no ROM. */

#include <stdio.h>

#include "../src/fxhires.c"

struct FxRegs_s	GSU;
struct SGFX	GFX;
struct SBG	BG;
CMemory	Memory;
struct SSettings	Settings;
static struct SRenderRegs	regs;
const struct SRenderRegs	*S9xCurRenderRegs = &regs;
uint8_t	brightness_cap[64];

#define COLS   28
#define ROWS   24
#define WIDE    300
#define BASE   0x2c00           /* of the bitmap in GSU RAM */

static uint8_t	ram[0x20000], vram[0x10000], rom[0x10000];
static uint8_t	truth[ROWS * 8 * 4][COLS * 8 * 4], kept[ROWS * 8 * 4][COLS * 8 * 4];
static uint8_t	ram_kept[0x20000];
static uint16_t	screen[WIDE * 240], colors[256];
static uint8_t	zbuffer[WIDE * 240];
static uint8_t	buffered[2048], flipped[2048];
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
	uint8_t	*t = ram + tile_at(x >> 3, y >> 3);
	uint32_t	c = GSU.vColorReg, b;

	if (depth == 4 && (GSU.vPlotOptionReg & 2) && ((x ^ y) & 1))
		c >>= 4;
	S9xFxHiresPlotBefore(x, y, t);
	for (b = 0; b < (uint32_t) depth; b++)
	{
		uint8_t	*p = t + (b >> 1) * 16 + (b & 1) + (y & 7) * 2;

		*p &= ~(0x80 >> (x & 7));
		if (c & (1u << b))
			*p |= 0x80 >> (x & 7);
	}
	S9xFxHiresPlotAfter(t);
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
	return (uint8_t) (GSU.vColorReg * 0x11);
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
		S9xFxHiresDMA(0x70, (uint16_t) (BASE + at), (uint16_t) (at >> 1), n);
		memcpy(vram + at, ram + BASE + at, n);
		at += n;
	}
	memset(buffered, 0, sizeof(buffered));
	memset(flipped, 0, sizeof(flipped));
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
	BG.PaletteMask  = 0;

	S9xFxHiresSetScale(1);
	if (S9xFxHiresSetScale(sc) != sc)
	{
		printf("FAIL scale %d not set\n", sc);
		failed = 1;
		return;
	}

	seen = 0;
	while (rounds--)
	{
		clear(rnd(3) ? 0 : 1 + rnd(15));
		scene(1 + rnd(30));
		send();
		check("a scene", 0);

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
	BG.BufferedFlip   = flipped;

	for (depth = 4; depth <= 8; depth += 4)
		for (sc = 2; sc <= 4; sc += 2)
			run(rounds);
	S9xFxHiresDeinit();
	if (!failed)
		printf("ok: 2x and 4x, 4 and 8 bits, %d rounds each\n", rounds);
	return failed;
}
