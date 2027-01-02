/* One pixel of the picture, from what the PPU has for its line.
 *
 * The frame is as rhi.c packs it, and whoever includes this has word() to read a word
 * of it: for each line of the screen a record of 16, and what those point to, a record of the registers for each span, the sprites of
 * each line, palettes, and VRAM as it was for the span.  All of it is where the
 * software renderer has it too, and what is done with it here is what that does:
 * the numbers in the comments are its functions. */

/* a line's record */
#define L_SPAN     0u   /* its registers, 0 where there are none: a black line */
#define L_OBJ      1u   /* its sprites: how many, and two words for each */
#define L_BG       2u   /* four of H | V << 16 */
#define L_MATRIX   6u   /* A | B << 16, C | D << 16, centre X | Y, scroll H | V */
#define L_PICTURE  10u  /* drawn already, 0 if not: RGB565, two in a word */
#define L_WIDE     11u  /* how many pixels that has */
#define FIELD      (241u * 16u)   /* from a line to the same one of the second field */

/* a span's */
#define S_MODE     0u   /* mode | BG3 priority << 3 | flip H << 4, V << 5 | repeat << 6 |
                         * BG2 of Mode 7 << 8 | hires << 9 | interlace << 10 | field << 11 |
                         * how fine the SuperFX's tiles are << 12 */
#define S_LAYERS   1u   /* $212C | $212D << 8 | $212E << 16 | $212F << 24 */
#define S_MATH     2u   /* $2130 | $2131 << 8 | brightest << 16 | mosaic << 24 */
#define S_WINDOWS  3u   /* left and right of the first and of the second */
#define S_MASKS    4u   /* two words, three of six bits in each */
#define S_FIXED    6u   /* fixed colour | line the mosaic starts at << 16 */
#define S_BG       7u   /* four of two: map | tiles << 16; size | big << 2 | mosaic << 3 */
#define S_OBJ      15u  /* tiles | second table << 16 */
#define S_PALETTE  16u
#define S_VRAM     17u  /* where each of its 64 KB is */
#define S_LEVELS   18u  /* eight words: the five bits of a colour, by brightness */
#define S_FINER    26u  /* where finer tiles are for each 32 bytes of VRAM, or 0 */

/* the top bits of each colour, one further up, and that of green */
#define HI_BITS_X2 0x10820u
#define GREEN_TOP  32u

uint g_line, g_span, g_vram;

/* how far the pixel of the picture is into that of the screen, of g_scale */
uvec2 g_part;
uint g_scale;

/* layers of the main screen to leave out, whether half of what is behind the one in
 * front is to be seen, and which that is */
uint g_without, g_front;
bool g_through, g_half;

/* what a layer has for the pixel: its colour, whether there is one, how far in
 * front it is, and the top bit for a sprite that takes part in colour math */
uint g_colour, g_depth;
bool g_mathobj;

uint word16(uint a)
{
    return (word(word(g_vram + ((a >> 9) & 63u)) + ((a >> 1) & 255u)) >> ((a & 1u) << 4)) & 0xffffu;
}

uint byte8(uint a)
{
    return (word(word(g_vram + ((a >> 10) & 63u)) + ((a >> 2) & 255u)) >> ((a & 3u) << 3)) & 0xffu;
}

uint palette(uint i)
{
    return (word(word(g_span + S_PALETTE) + (i >> 1)) >> ((i & 1u) << 4)) & 0xffffu;
}

uint level(uint v)
{
    return (word(g_span + S_LEVELS + (v >> 2)) >> ((v & 3u) << 3)) & 0xffu;
}

uint pack565(uint r, uint g, uint b)
{
    return (r << 11) | (g << 6) | ((g & 16u) << 1) | b;
}

/* COLOR_ADD1_2 */
uint colour_add_half(uint a, uint b)
{
    return (((a & 0xf7deu) + (b & 0xf7deu)) >> 1) + (a & b & 0x0821u);
}

/* DirectColourMaps */
uint direct_colour(uint p, uint c)
{
    return pack565(level(((c & 7u) << 2) | ((p & 1u) << 1)), level(((c & 0x38u) >> 1) | (p & 2u)),
        level(((c & 0xc0u) >> 3) | (p & 4u)));
}

/* A pixel of a tile of so many bits, whose first byte is at a */
uint tile_pixel(uint a, uint row, uint col, uint bits)
{
    uint at = (a + row * 2u) >> 1, s = 7u - col;
    uint v = word16(at);
    uint p = ((v >> s) & 1u) | (((v >> (s + 8u)) & 1u) << 1);

    if (bits >= 4u)
    {
        v  = word16(at + 8u);
        p |= (((v >> s) & 1u) << 2) | (((v >> (s + 8u)) & 1u) << 3);
    }
    if (bits == 8u)
    {
        v  = word16(at + 16u);
        p |= (((v >> s) & 1u) << 4) | (((v >> (s + 8u)) & 1u) << 5);
        v  = word16(at + 24u);
        p |= (((v >> s) & 1u) << 6) | (((v >> (s + 8u)) & 1u) << 7);
    }
    return p;
}

/* Where the entry for a cell of a layer's map is, of 64 by 64 */
uint map_cell(uint bg, uint row, bool right, uint col)
{
    uint base = word(g_span + S_BG + bg * 2u) & 0xffffu, size = word(g_span + S_BG + bg * 2u + 1u) & 3u;

    if ((row & 32u) != 0u && (size & 2u) != 0u)
        base += ((size & 1u) != 0u) ? 2048u : 1024u;
    if (right && (size & 1u) != 0u)
        base += 1024u;
    return base + ((row & 31u) << 5) + (col & 31u);
}

uint tile_plus(uint t, uint n)
{
    return (t & 0xfc00u) | ((t + n) & 0x3ffu);
}

/* A pixel of the SuperFX's finer tile, src/fxhires.c, for that which begins at a: two
 * numbers of four bits that are both there in a chequered pattern, or one of eight.
 * 256 if there is none, and the tile is as it is. */
uint finer_pixel(uint a, bool deep, uint hx, uint vy, uint t)
{
    uint table = word(g_span + S_FINER), sc = (word(g_span + S_MODE) >> 12) & 7u;

    if (table == 0u)
        return 256u;

    uint tile = word(table + (a >> 5));

    if (tile == 0u || ((tile & 1u) != 0u) != deep)
        return 256u;

    uint x = (hx & 7u) * sc + g_part.x * sc / g_scale, y = (vy & 7u) * sc + g_part.y * sc / g_scale;

    if ((t & 0x4000u) != 0u)
        x = sc * 8u - 1u - x;
    if ((t & 0x8000u) != 0u)
        y = sc * 8u - 1u - y;
    x += y * sc * 8u;
    return (word((tile >> 1) + (x >> 2)) >> ((x & 3u) << 3)) & 255u;
}

/* DrawBackground, DrawBackgroundMosaic and the two with offsets for each tile.  The
 * offsets for V are vrow lines below those for H, or with them if that is 0.  In
 * hires a tile is two next to each other, and half is which of every two pixels. */
void background(uint bg, uint bits, uint first, bool offsets, uint vrow, uint x, uint y, uint front, uint back, uint sub)
{
    uint info   = word(g_span + S_BG + bg * 2u + 1u);
    uint mosaic = word(g_span + S_MATH) >> 24;
    bool tall   = (info & 4u) != 0u;
    uint mode   = word(g_span + S_MODE);
    bool pairs  = (mode & 7u) == 5u || (mode & 7u) == 6u, big = tall && !pairs;
    bool lace   = (mode & 1024u) != 0u;
    uint line   = g_line, field = (mode >> 11) & 1u, half = 1u - sub;
    bool blocks = (info & 8u) != 0u && mosaic > 1u;

    if ((info & 8u) != 0u)
        half = field = 0u;

    if (blocks)
    {
        uint above = (y - (word(g_span + S_FIXED) >> 16)) % mosaic;

        y    -= above;
        x    -= x % mosaic;
        line -= above * 16u;
    }

    uint scroll = word(line + L_BG + bg);
    uint h = scroll & 0xffffu, v = scroll >> 16;

    /* not for the first of the screen, which can be less than a tile */
    if (offsets && x >= 8u - (h & 7u))
    {
        uint third = word(line + L_BG + 2u);
        uint left  = x - ((x + h) & 7u);
        bool high  = (word(g_span + S_BG + 5u) & 4u) != 0u, wide = high && !pairs;
        uint shift = high ? 4u : 3u;
        uint hrow  = ((third >> 16) - 1u) >> shift;
        uint cell  = (((third & 0xffffu) + left - 1u) & (wide ? 0x3ffu : 0x1ffu)) >> 3;
        uint at    = map_cell(2u, hrow, cell > (wide ? 63u : 31u), wide ? cell >> 1 : cell);
        uint hoff  = word16(at), voff = 0u;
        uint on    = 0x2000u << bg;

        if (vrow != 0u)
        {
            /* as far from the other as the two rows are in the left half */
            uint down = ((third >> 16) - 1u + vrow) >> shift;

            voff = word16(at + map_cell(2u, down, false, 0u) - map_cell(2u, hrow, false, 0u));
        }
        else if ((hoff & 0x8000u) != 0u)
        {
            voff = hoff;
            hoff = 0u;
        }
        if ((voff & on) != 0u)
            v = voff + 1u;
        if ((hoff & on) != 0u)
            h = (hoff & 0xfff8u) | (h & 7u);
    }

    /* a line of each of two fields, with the second of them as the first */
    uint vy   = lace ? v + 1u + y * 2u + field : v + y;
    uint hx   = (h + x) & (big ? 0x3ffu : 0x1ffu);
    uint cell = hx >> 3;
    uint t    = word16(map_cell(bg, vy >> (tall ? 4u : 3u), cell > (big ? 63u : 31u), big ? cell >> 1 : cell));
    uint z    = ((t & 0x2000u) != 0u) ? front : back;

    if (z <= g_depth)
        return;
    if (tall)
    {
        uint lower = ((vy & 8u) != 0u) ? 16u : 0u;

        t = tile_plus(t, ((t & 0x8000u) != 0u) ? 16u - lower : lower);
    }
    if (big)
        t = tile_plus(t, ((t & 0x4000u) != 0u) ? 1u - (cell & 1u) : (cell & 1u));

    uint col = hx & 7u;

    if (pairs)
    {
        col = col * 2u + half;
        if ((t & 0x4000u) != 0u)
            col = 15u - col;
        if (col >= 8u)
            t = tile_plus(t, 1u);
        col &= 7u;
    }
    else if ((t & 0x4000u) != 0u)
        col = 7u - col;

    uint a   = ((word(g_span + S_BG + bg * 2u) >> 16) << 1) + (t & 0x3ffu) * (bits * 8u);
    uint row = ((t & 0x8000u) != 0u) ? 7u - (vy & 7u) : (vy & 7u);
    uint p   = 256u, q = 0u;

    /* only the main screen has it finer, and only the two in front */
    if (sub == 0u && !blocks && bg < 2u && bits >= 4u && !pairs)
        p = finer_pixel(a & 0xffffu, bits == 8u, hx, vy, t);
    if (p == 256u)
        p = tile_pixel(a & 0xffffu, row, col, bits);
    else if (bits == 4u)
    {
        q = p >> 4;
        p = p & 15u;
        if (p == q)
            q = 0u;
        else if (p == 0u || q == 0u)
        {
            /* a colour in turns with none */
            p = p | q;
            q = 256u;
        }
    }
    if (p == 0u)
        return;
    g_depth   = z;
    g_mathobj = false;
    g_through = q == 256u;
    if (bits == 8u)
        g_colour = ((word(g_span + S_MATH) & 1u) != 0u) ? direct_colour((t >> 10) & 7u, p) : palette(p);
    else
        g_colour = palette(first + ((t >> 10) & 7u) * (1u << bits) + p);
    if (q != 0u && q != 256u)
        g_colour = colour_add_half(g_colour, palette(((t >> 10) & 7u) * 16u + q));
}

/* DrawOBJS.  The first in the list that has a pixel there is the one. */
void sprites(uint x)
{
    uint at = word(g_line + L_OBJ), n = word(at), i;

    for (i = 0u; i < n; i++)
    {
        /* X + 256 | columns that are left << 10 | flip << 16 | priority << 17 |
         * palette << 19 | width / 8 - 1 << 22; then name | row of it << 16 */
        uint e = word(at + 1u + i * 2u);
        uint across = x + 256u - (e & 0x3ffu);

        /* past it or before it: this is unsigned */
        if (across > (((e >> 22) & 7u) << 3) + 7u)
            continue;

        uint column = across >> 3, out_of = 256u - min(e & 0x3ffu, 256u);

        if (column - (out_of >> 3) >= ((e >> 10) & 63u))
            continue;

        uint name = word(at + 2u + i * 2u), row = name >> 16;
        bool flip = (e & 0x10000u) != 0u;
        uint tx   = flip ? (name & 15u) + ((e >> 22) & 7u) - column : (name & 15u) + column;
        uint t    = (((row << 1) + (name & 0xf0u)) & 0xf0u) | (name & 0x100u) | (tx & 15u);
        uint a    = (word(g_span + S_OBJ) & 0xffffu) + t * 32u + (((t & 0x100u) != 0u) ? word(g_span + S_OBJ) >> 16 : 0u);
        uint p    = tile_pixel(a & 0xffffu, row & 7u, flip ? 7u - (across & 7u) : (across & 7u), 4u);

        if (p == 0u)
            continue;
        g_depth   = 4u + ((e >> 17) & 3u) * 4u;
        g_colour  = palette(128u + ((e >> 19) & 7u) * 16u + p);
        g_mathobj = (e & 0x200000u) != 0u;
        return;
    }
}

int signed16(uint v)
{
    return int(v << 16) >> 16;
}

int signed13(uint v)
{
    return int(v << 19) >> 19;
}

/* CLIP_10_BIT_SIGNED */
int scroll10(int v)
{
    return ((v & 0x2000) != 0) ? (v | ~0x3ff) : (v & 0x3ff);
}

/* Where a line has its first pixel in the map, tile_mode7_way_of */
ivec2 mode7_start(uint line, uint y, bool flip_h, bool flip_v)
{
    uint ab = word(line + L_MATRIX), cd = word(line + L_MATRIX + 1u), at = word(line + L_MATRIX + 2u), by = word(line + L_MATRIX + 3u);
    int a = signed16(ab), b = signed16(ab >> 16), c = signed16(cd), e = signed16(cd >> 16);
    int cx = signed13(at), cy = signed13(at >> 16);
    int xx = scroll10(signed13(by) - cx), yy = scroll10(signed13(by >> 16) - cy);
    int sy = int((y + 1u) & 255u), sx = flip_h ? 255 : 0;

    if (flip_v)
        sy = 255 - sy;
    return ivec2(a * sx + ((a * xx) & ~63) + ((b * sy) & ~63) + ((b * yy) & ~63) + cx * 256,
        c * sx + ((c * xx) & ~63) + ((e * sy) & ~63) + ((e * yy) & ~63) + cy * 256);
}

/* The pixel of the map that a place is in, 0 for none */
uint mode7_pixel(ivec2 at, uint repeat)
{
    uint px = uint(at.x >> 8), py = uint(at.y >> 8);

    if (repeat != 0u && ((px | py) & 0xfffffc00u) != 0u)
    {
        if (repeat != 3u)
            return 0u;
        return byte8((((py & 7u) << 4) | ((px & 7u) << 1)) + 1u);
    }
    px &= 1023u;
    py &= 1023u;
    return byte8((byte8(((py >> 3) << 8) | ((px >> 3) << 1)) << 7 | ((py & 7u) << 4) | ((px & 7u) << 1)) + 1u);
}

/* part is how far the pixel of the picture is into that of the screen, of scale */
void mode7(uint bg, uint x, uint y, uvec2 part, uint scale)
{
    uint mode   = word(g_span + S_MODE), repeat = (mode >> 6) & 3u;
    bool flip_h = (mode & 16u) != 0u, flip_v = (mode & 32u) != 0u;
    uint mosaic = word(g_span + S_MATH) >> 24;
    uint line   = g_line;

    if (mosaic > 1u && (word(g_span + S_BG + bg * 2u + 1u) & 8u) != 0u)
    {
        x   -= x % mosaic;
        part = uvec2(0u);
        /* how high the blocks are is BG1's to say for both */
        if ((word(g_span + S_BG + 1u) & 8u) != 0u)
        {
            uint above = (y - (word(g_span + S_FIXED) >> 16)) % mosaic;

            y    -= above;
            line -= above * 16u;
        }
    }

    int   a = signed16(word(line + L_MATRIX)), c = signed16(word(line + L_MATRIX + 1u)), s = int(scale);
    ivec2 at = mode7_start(line, y, flip_h, flip_v);
    ivec2 way = flip_h ? ivec2(-a, -c) : ivec2(a, c);

    if (part.y != 0u)
    {
        /* towards the next line, if that goes on from this one */
        uint next = g_line + 16u;

        if (word(next + L_SPAN) != 0u && word(next + L_PICTURE) == 0u && (word(word(next + L_SPAN) + S_MODE) & 0xf7u) == (mode & 0xf7u))
        {
            ivec2 to  = mode7_start(next, y + 1u, flip_h, flip_v);
            int   na  = signed16(word(next + L_MATRIX)), nc = signed16(word(next + L_MATRIX + 1u));
            ivec2 nw  = flip_h ? ivec2(-na, -nc) : ivec2(na, nc);
            ivec2 far = abs(to + nw * 128 - at - way * 128);

            if (max(far.x, far.y) < 64 * 256)
            {
                at  += (to - at) * int(part.y) / s;
                way += (nw - way) * int(part.y) / s;
            }
        }
    }
    at += way * int(x) + way * int(part.x) / s;

    uint p = mode7_pixel(at, repeat);

    if (bg == 0u)
    {
        if (p == 0u || g_depth >= 7u)
            return;
        g_depth   = 7u;
        g_colour  = ((word(g_span + S_MATH) & 1u) != 0u) ? direct_colour(0u, p) : palette(p);
        g_mathobj = false;
    }
    else
    {
        uint z = ((p & 128u) != 0u) ? 11u : 3u;

        if ((p & 127u) == 0u || g_depth >= z)
            return;
        g_depth   = z;
        g_colour  = palette(p & 127u);
        g_mathobj = false;
    }
}

/* CalcWindowMask, for the one pixel.  Layer 4 is the sprites and 5 the colours. */
bool window(uint layer, uint x)
{
    uint at = word(g_span + S_WINDOWS);
    uint on = (word(g_span + S_MASKS + layer / 3u) >> ((layer % 3u) * 6u)) & 63u;
    bool one = x >= (at & 255u) && x <= ((at >> 8) & 255u);
    bool two = x >= ((at >> 16) & 255u) && x <= (at >> 24);

    if ((on & 4u) == 0u)
        one = !one;
    if ((on & 8u) == 0u)
        two = !two;
    if ((on & 1u) == 0u)
        return (on & 2u) != 0u && two;
    if ((on & 2u) == 0u)
        return one;
    switch (on >> 4)
    {
        case 0u: return one || two;
        case 1u: return one && two;
        case 2u: return one != two;
        default: return one == two;
    }
}

/* RenderScreen: what is in front, of the main screen or of the other one.  What
 * it is, 0 to 3 for a background, 4 for a sprite, 5 for nothing. */
uint screen(uint sub, uint x, uint y, uvec2 part, uint scale)
{
    uint layers = word(g_span + S_LAYERS), mode = word(g_span + S_MODE);
    uint on = (layers >> (sub * 8u)) & 31u, masked = (layers >> (16u + sub * 8u)) & 31u;
    uint is = 5u, was = 0u;

    g_depth   = 0u;
    g_colour  = 0u;
    g_mathobj = false;
    g_through = false;
    if (sub == 0u)
        on &= ~g_without;
    if ((on & masked & 1u)  != 0u && window(0u, x)) on &= ~1u;
    if ((on & masked & 2u)  != 0u && window(1u, x)) on &= ~2u;
    if ((on & masked & 4u)  != 0u && window(2u, x)) on &= ~4u;
    if ((on & masked & 8u)  != 0u && window(3u, x)) on &= ~8u;
    if ((on & masked & 16u) != 0u && window(4u, x)) on &= ~16u;

    if ((on & 16u) != 0u)
        sprites(x);
    if (g_depth != was) { is = 4u; was = g_depth; }

    uint kind = mode & 7u, i;
    uint n    = (kind == 7u) ? (((mode & 256u) != 0u) ? 2u : 1u) : ((kind < 2u) ? 4u - kind : ((kind == 6u) ? 1u : 2u));

    /* All of it is in a loop, so that there is one place each that a layer is drawn
     * from: bytecode without functions has as many copies as there are places. */
    for (i = 0u; i < n; i++)
    {
        if (((on >> i) & 1u) == 0u)
            continue;
        if (kind == 7u)
            mode7(i, x, y, part, scale);
        else
        {
            /* the two in front have another order in the first modes */
            uint front = (((kind < 2u) ? 0x06070e0fu : 0x0b0fu) >> (i * 8u)) & 255u;
            uint back  = (((kind < 2u) ? 0x02030a0bu : 0x0307u) >> (i * 8u)) & 255u;
            uint bits;

            if (i == 0u)
                bits = (kind == 0u) ? 2u : ((kind == 3u || kind == 4u) ? 8u : 4u);
            else
                bits = (i >= 2u || kind == 0u || kind == 4u || kind == 5u) ? 2u : 4u;
            if (kind == 1u && i == 2u && (mode & 8u) != 0u)
                front = 17u;
            background(i, bits, (kind == 0u) ? i * 32u : 0u, kind == 2u || kind == 4u || kind == 6u,
                (kind == 4u) ? 0u : 8u, x, y, front, back, sub);
        }
        if (g_depth != was)
        {
            is  = i;
            was = g_depth;
        }
    }
    return is;
}

uint colour_add(uint a, uint b, uint most)
{
    return pack565(min((a >> 11) + (b >> 11), most), min(((a >> 6) & 31u) + ((b >> 6) & 31u), most),
        min((a & 31u) + (b & 31u), most));
}

uint colour_sub(uint a, uint b)
{
    return pack565((a >> 11) - min(a >> 11, b >> 11), ((a >> 6) & 31u) - min((a >> 6) & 31u, (b >> 6) & 31u),
        (a & 31u) - min(a & 31u, b & 31u));
}

/* COLOR_SUB1_2 */
uint colour_sub_half(uint a, uint b)
{
    uint v = ((a | HI_BITS_X2) - (b & 0xf7deu)) >> 1;
    uint r = (v >> 11) & 31u, g = (v >> 5) & 63u, l = v & 31u;

    r = ((r & 16u) != 0u) ? r & 15u : 0u;
    g = ((g & GREEN_TOP) != 0u) ? g & ~GREEN_TOP : 0u;
    l = ((l & 16u) != 0u) ? l & 15u : 0u;
    return (r << 11) | (g << 5) | l;
}

/* One colour and the other, or the fixed one if that is not there */
uint colour_math(uint colour, uint other, bool there, bool clipped)
{
    uint math = word(g_span + S_MATH), which = (math >> 8) & 255u;
    /* not by half if it is black, or if there is nothing of the other screen */
    bool halve = (which & 64u) != 0u && !clipped && (there || (math & 2u) == 0u);

    if (!there)
        other = word(g_span + S_FIXED) & 0xffffu;
    if ((which & 128u) != 0u)
        return halve ? colour_sub_half(colour, other) : colour_sub(colour, other);
    return halve ? colour_add_half(colour, other) : colour_add(colour, other, (math >> 16) & 255u);
}

/* The pixel, in RGB565.  Which pixel of the picture it is, of scale for each of the
 * screen each way, how many of those Mode 7 is to have of its own, and how many
 * fields there are. */
uint ppu_one(uvec2 at, uint scale, uint fine, uint fields)
{
    uint  x = at.x / scale, y = at.y / scale;
    uvec2 part = uvec2(at.x % scale, at.y % scale);

    g_line = y * 16u + part.y * fields / scale * FIELD;
    if (word(g_line + L_PICTURE) != 0u)
    {
        uint i = at.x * (word(g_line + L_WIDE) / 256u) / scale;

        return (word(word(g_line + L_PICTURE) + (i >> 1)) >> ((i & 1u) << 4)) & 0xffffu;
    }
    g_span = word(g_line + L_SPAN);
    if (g_span == 0u)
        return 0u;
    g_vram = word(g_span + S_VRAM);

    /* The first half of a pixel in hires is the other screen's.  What is done with
     * it is as for the pixel of the main screen before, that one being the other
     * colour. */
    uint math  = word(g_span + S_MATH), which = (math >> 8) & 255u, k;
    bool first = (word(g_span + S_MODE) & 512u) != 0u && part.x * 2u / scale == 0u;
    bool with_sub = (math & 2u) != 0u && ((word(g_span + S_LAYERS) >> 8) & 31u) != 0u;
    uint at_x  = (first && x != 0u) ? x - 1u : x;
    uint shown = 0u, main_one = 0u, other = 0u;
    bool there = false, clipped = false, blend = true;

    part   -= part % (scale / fine);
    g_part  = part;
    g_scale = scale;
    g_half  = false;
    /* the main screen, the other one for a first half, and the other one for math */
    for (k = 0u; k < 3u; k++)
    {
        if (k == 1u && !first)
            continue;
        if (k == 2u && !(blend && with_sub))
            continue;

        uint is = screen(min(k, 1u), (k == 1u) ? x : at_x, y, part, scale);

        if (k == 0u)
        {
            /* whether it is black, and whether it has colour math, by
             * S9xComputeClipWindows */
            bool inside = window(5u, at_x);

            g_half   = g_through;
            g_front  = is;
            main_one = (is == 5u) ? palette(0u) : g_colour;
            switch ((math >> 6) & 3u)
            {
                case 1u: clipped = !inside; break;
                case 2u: clipped = inside;  break;
                case 3u: clipped = true;    break;
                default: break;
            }
            switch ((math >> 4) & 3u)
            {
                case 1u: blend = inside;  break;
                case 2u: blend = !inside; break;
                case 3u: blend = false;   break;
                default: break;
            }
            blend = blend && (which & (1u << is)) != 0u && !(is == 4u && !g_mathobj);
        }
        else if (k == 1u)
            shown = (is == 5u) ? palette(0u) : g_colour;
        else
        {
            there = is != 5u;
            other = g_colour;
        }
    }
    if (first)
        other = main_one;
    else
        shown = main_one;
    if (clipped)
        shown = 0u;
    return blend ? colour_math(shown, other, there, clipped) : shown;
}

/* That, with half of what is behind it if it lets that through, or with blend for
 * pseudo-hires each half pixel with the one before it */
uint ppu_pixel(uvec2 at, uint scale, uint fine, uint fields, bool blend)
{
    uint colour = 0u, before = 0u, n = (blend && at.x >= scale / 2u) ? 2u : 1u, i;

    for (i = 0u; i < n; i++)
    {
        uint k, first = 0u;

        before    = colour;
        g_without = 0u;
        for (k = 0u; k < 2u; k++)
        {
            colour = ppu_one(uvec2(at.x - i * (scale / 2u), at.y), scale, fine, fields);
            if (k != 0u)
                colour = colour_add_half(first, colour);
            else if (!g_half)
                break;
            first     = colour;
            g_without = 1u << g_front;
        }
    }
    return (n == 2u) ? colour_add_half(colour, before) : colour;
}

/* The same as a colour, for the constants that rhi.c gives: the picture's width and
 * height; how many of its pixels one of the screen is, and << 8 how many fields it
 * has, and << 16 whether pseudo-hires is blended; and how many of them Mode 7 has:
 * less where the picture is this fine for hires */
vec4 ppu_colour(uvec2 at, uvec4 size)
{
    uint c = ppu_pixel(at, size.z & 255u, size.w, (size.z >> 8) & 255u, (size.z & 0x10000u) != 0u);
    uint r = c >> 11, g = (c >> 5) & 63u, b = c & 31u;

    return vec4(float((r << 3) | (r >> 2)), float((g << 2) | (g >> 4)), float((b << 3) | (b >> 2)), 255.0) / 255.0;
}
