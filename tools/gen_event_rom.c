/* gen_event_rom.c - writes a ROM that is hard on the events of a scanline.
 *
 * What a game does with the timers is mostly the same in every frame.  This is a
 * random program that sets them, the NMI, HDMA, the mode and the height of the
 * screen at any time, with waits of any length in between, loops that read $4212
 * or a counter of the interrupts, WAI and DMA.  The interrupts take down where the
 * beam was.  Each seed is another program.
 *
 * A core that schedules differently, but right, has the same picture, sound and
 * state with it: build one of before and one of after, and compare them with
 * tools/framehash.c for some hundred seeds.  They also show what is missing from a
 * state, with tools/state_test.c.
 *
 *   cc -O2 -o gen_event_rom tools/gen_event_rom.c
 *   ./gen_event_rom seed out.sfc [title [all|waits|any]]
 *
 * With "SUPER MARIOWORLD" for a title it runs with that game's speedhack, and has
 * a loop where that waits.
 *
 * With "all" it writes to every register of the picture as well, at any time.
 * Those before a change have to look as they did, so the frames are the same with
 * the render thread on.
 *
 * With "waits" it has more of the loops that S9xIdleLoopProbe does not execute, some
 * of them in RAM, and HDMA that writes to what a loop reads or to the loop itself.
 * For these, compare with a build that never sets IDLE_PROBE_FLAG.
 *
 * With "any" the program is any bytes at all but STP.  In each frame the NMI goes
 * on at another place, with other widths of the registers.  Every instruction is
 * run with any operands and at any time, which is for changes to the CPU. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CODE_END	0x6800
#define TABLES		0x7000	/* for HDMA */
#define TO_RAM		0x7f00	/* the table of the HDMA to a loop */
#define LOOPS		0x1000	/* where there are loops in RAM */
#define LOOP_HDMA	0x1800	/* the one that HDMA writes to */

static unsigned char	rom[0x40000];
static unsigned	at;
static unsigned long	rng;

static unsigned rnd (unsigned n)
{
	rng ^= (rng << 13) & 0xffffffffUL;
	rng ^= rng >> 17;
	rng ^= (rng << 5) & 0xffffffffUL;
	return (unsigned) ((rng >> 3) % n);
}

static unsigned pick (const unsigned char *of, unsigned n)
{
	return of[rnd(n)];
}
#define PICK(LIST)	pick(LIST, sizeof(LIST))

static void put (const void *bytes, unsigned n)
{
	memcpy(rom + at, bytes, n);
	at += n;
}
#define PUT(LIST)	put(LIST, sizeof(LIST))

static void set (unsigned address, unsigned value)
{
	/* LDA #value, STA address */
	const unsigned char	code[5] = { 0xa9, (unsigned char) value, 0x8d, (unsigned char) address, (unsigned char) (address >> 8) };

	PUT(code);
}

static void set_loop (unsigned address, const unsigned char *code, unsigned n)
{
	unsigned	i;

	for (i = 0; i < n; i++)
		set(address + i, code[i]);
}

static void vector (unsigned where, unsigned to)
{
	rom[where]     = (unsigned char) to;
	rom[where + 1] = (unsigned char) ((to + 0x8000) >> 8);
}

int main (int argc, char **argv)
{
	static const unsigned char	modes[]   = { 1, 2, 7, 5, 0 };
	static const unsigned char	transfer[] = { 0, 1, 2, 3, 4, 0x40, 0x42 };
	static const unsigned char	to_reg[]  = { 0x21, 0x0d, 0x0e, 0x11, 0x32, 0x1b };
	static const unsigned char	enable[]  = { 0x81, 0x90, 0xa0, 0xb0, 0x10, 0x20, 0x30, 0x80, 0x00, 0xb1 };
	static const unsigned char	lines[]   = { 0, 1, 2, 5, 224, 225, 226, 238, 239, 240, 241 };
	static const unsigned char	screen[]  = { 0, 4, 1, 8, 5 };
	static const unsigned char	counts[]  = { 1, 1, 5, 9, 0x81, 0x90, 0xff };
	/* JMP $8080, and at $806b the loop that the speedhack knows */
	static const unsigned char	entry[]   = { 0x4c, 0x80, 0x80 };
	static const unsigned char	wait[]    = { 0xa2, 0x40, 0x00, 0xca, 0xd0, 0xfd, 0x4c, 0x00, 0x83 };
	/* native mode, 8 bits for A and 16 for X, and a stack */
	static const unsigned char	start[]   = { 0x78, 0x18, 0xfb, 0xc2, 0x10, 0xe2, 0x20, 0xa2, 0xff, 0x1f, 0x9a };
	static const unsigned char	again[]   = { 0x4c, 0x68, 0x80 };
	static const unsigned char	cli[]     = { 0x58 };
	static const unsigned char	latch[]   = { 0xad, 0x37, 0x21, 0xad, 0x3c, 0x21, 0x85, 0x20, 0xad, 0x3d, 0x21, 0x85, 0x21 };
	static const unsigned char	status[]  = { 0xad, 0x12, 0x42, 0x65, 0x22, 0x85, 0x22 };
	static const unsigned char	vblank[]  = { 0xad, 0x12, 0x42, 0x30, 0xfb, 0xad, 0x12, 0x42, 0x10, 0xfb };
	static const unsigned char	hblank[]  = { 0xad, 0x12, 0x42, 0x29, 0x40, 0xf0, 0xf9 };
	static const unsigned char	wai[]     = { 0xcb };
	static const unsigned char	for_nmi[] = { 0xa5, 0x10, 0xc5, 0x10, 0xf0, 0xfc };
	static const unsigned char	timeup[]  = { 0xad, 0x11, 0x42 };
	static const unsigned char	irq[]     = { 0x08, 0xe2, 0x20, 0x48, 0xad, 0x11, 0x42, 0xe6, 0x12, 0xad, 0x37, 0x21, 0xad, 0x3c, 0x21,
		0x65, 0x14, 0x85, 0x14, 0xad, 0x3d, 0x21, 0x65, 0x15, 0x85, 0x15, 0x68, 0x28, 0x40 };
	static const unsigned char	nmi[]     = { 0x08, 0xe2, 0x20, 0x48, 0xad, 0x10, 0x42, 0xe6, 0x10, 0xd0, 0x02, 0xe6, 0x11, 0x68, 0x28, 0x40 };
	/* what is drawn, except for where in VRAM it is written to: brightness and
	   blanking, sprites, tiles, scrolling, mosaic, mode 7, palette, windows and
	   colour math */
	static const unsigned char	picture[] = { 0x00, 0x00, 0x01, 0x02, 0x03, 0x04, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c,
		0x0d, 0x0e, 0x0f, 0x10, 0x11, 0x12, 0x13, 0x14, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x1f, 0x20, 0x21, 0x22, 0x22, 0x23, 0x24, 0x25,
		0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x2e, 0x2f, 0x30, 0x31, 0x32, 0x33 };
	const char	*title = (argc > 3) ? argv[3] : "EVENT TEST";
	/* until $10, which the NMI counts, is not $2f any more, or $30 is not 0 */
	static const unsigned char	count[]   = { 0xa5, 0x10, 0x85, 0x2f };
	static const unsigned char	either[]  = { 0xa5, 0x10, 0x45, 0x2f, 0x05, 0x30, 0xf0, 0xf8, 0x60 };
	/* the same with a number in the loop instead of $30 */
	static const unsigned char	itself[]  = { 0xa5, 0x10, 0x45, 0x2f, 0x09, 0x00, 0xf0, 0xf8, 0x60 };
	static const unsigned char	rdnmi[]   = { 0xad, 0x10, 0x42, 0x10, 0xfb, 0x60 };
	static const unsigned char	blanks[]  = { 0xad, 0x12, 0x42, 0x30, 0xfb, 0xad, 0x12, 0x42, 0x10, 0xfb, 0x60 };
	static const unsigned char	delay[]   = { 0xa2, 0x40, 0x00, 0xca, 0xd0, 0xfd };
	const int	waits = argc > 4 && !strcmp(argv[4], "waits");
	const int	any = argc > 4 && !strcmp(argv[4], "any");
	const int	all = argc > 4 && !waits && !any;
	/* A program that goes on somewhere else.  To native mode with 16 bits, and a
	   new stack, direct page and data bank: */
	static const unsigned char	jump[]    = { 0x18, 0xfb, 0xc2, 0x38, 0xa2, 0xff, 0x1f, 0x9a, 0xa9, 0x00, 0x00, 0x5b, 0x4b, 0xab,
	/* the count of frames is the place in two tables, for the status and the address */
		0xa5, 0x10, 0x1a, 0x85, 0x10, 0x29, 0xff, 0x00, 0x0a, 0xaa, 0xe2, 0x20, 0xa9, 0x81, 0x8d, 0x00, 0x42, 0xad, 0x10, 0x42,
		0xbd, 0x00, 0xf0, 0x85, 0x30, 0xbd, 0x01, 0xf0, 0x85, 0x31, 0xa9, 0x5c, 0x85, 0x2f, 0x64, 0x32,
		0xbd, 0x00, 0xf2, 0x48, 0x28, 0x5c, 0x2f, 0x00, 0x00 };
	unsigned	i, enabled = 0;
	unsigned long	sum = 0;
	FILE	*f;

	if (argc < 3)
	{
		printf("usage: %s seed out.sfc [title [all|waits|any]]\n", argv[0]);
		return 1;
	}
	rng = (strtoul(argv[1], NULL, 0) + 1) * 2654435761UL & 0xffffffffUL;
	memset(rom, 0xea, 0x300);	/* NOP */
	PUT(entry);
	at = 0x68;
	PUT(wait);
	at = 0x80;
	PUT(start);
	set(0x2100, 0x0f);
	set(0x2105, PICK(modes));
	set(0x212c, 0x13);
	for (i = 0; i < 8; i++)
	{
		const unsigned	channel = 0x4300 + i * 16;

		set(channel, PICK(transfer));
		set(channel + 1, all ? PICK(picture) : PICK(to_reg));
		set(channel + 2, rnd(256));
		set(channel + 3, 0xf0 | rnd(8));
		set(channel + 4, 0);
		set(channel + 7, 0);
	}
	if (waits)
	{
		static const unsigned char	enter[] = { 0x4c, 0x00, 0x83 };

		at = 0x6c00;
		set_loop(LOOPS, rdnmi, sizeof(rdnmi));
		set_loop(LOOPS + 0x10, blanks, sizeof(blanks));
		set_loop(LOOPS + 0x20, either, sizeof(either));
		PUT(cli);
		PUT(enter);
		rom[0x2f0] = 0x4c;
		rom[0x2f1] = 0x00;
		rom[0x2f2] = 0xec;
	}
	else
		PUT(cli);
	at = 0x300;

	while (at < CODE_END)
	{
		const unsigned	what = rnd(100);

		if (all && rnd(3))
		{
			const unsigned	to = PICK(picture);

			for (i = 1 + rnd(3); i; i--)
				set(0x2100 + to, to ? rnd(256) : rnd(8) ? 1 + rnd(15) : 0x8f);
			continue;
		}
		if (waits && !rnd(4))
		{
			unsigned char	call[3] = { 0x20, 0, LOOPS >> 8 };
			const unsigned	kind = rnd(8);

			if (!(enabled & 0x80))
			{
				set(0x4200, enabled = 0x80 | (rnd(4) << 4));
				PUT(cli);
			}
			if (kind == 0)
				put(rdnmi, sizeof(rdnmi) - 1);
			else if (kind < 3)
			{
				/* where the NMI does not read it first */
				set(0x4200, enabled &= 0x7f);
				PUT(call);
			}
			else if (kind == 3)
			{
				call[1] = 0x10;
				PUT(call);
			}
			else
			{
				const int	code = kind > 5;
				const unsigned	to = code ? LOOP_HDMA + 5 : 0x30;

				set(0x420c, 0);
				set(0x4370, 0);
				set(0x4371, 0x80);
				set(0x4372, TO_RAM & 0xff);
				set(0x4373, (TO_RAM + 0x8000) >> 8);
				set(0x4374, 0);
				PUT(count);
				set(0x30, 0);
				if (code)
					set_loop(LOOP_HDMA, itself, sizeof(itself));
				set(0x2181, to & 0xff);
				set(0x2182, to >> 8);
				set(0x2183, 0);
				if (rnd(4))
					set(0x420c, 0x80);
				if (code || rnd(2))
				{
					call[1] = code ? 0 : 0x20;
					call[2] = (unsigned char) ((code ? LOOP_HDMA : LOOPS) >> 8);
					PUT(call);
				}
				else
					put(either, sizeof(either) - 1);
				set(0x420c, 0);
			}
			if (rnd(2))
				PUT(delay);
			continue;
		}
		if (what < 12)
			set(0x4200, enabled = PICK(enable));
		else if (what < 22)
			set(0x4207, rnd(rnd(2) ? 256 : 12));
		else if (what < 26)
			set(0x4208, rnd(2));
		else if (what < 34)
			set(0x4209, rnd(3) ? PICK(lines) : rnd(256));
		else if (what < 37)
			set(0x420a, !rnd(4));
		else if (what < 43)
			set(0x420c, rnd(2) ? 0 : rnd(256));
		else if (what < 47)
			set(0x2133, PICK(screen));
		else if (what < 50)
			set(0x2105, PICK(modes));
		else if (what < 55)
			PUT(latch);
		else if (what < 60)
			PUT(status);
		else if (what < 63)
			PUT(vblank);
		else if (what < 66)
			PUT(hblank);
		else if (what < 69 && (enabled & 0x80))
			PUT(wai);
		else if (what < 72 && (enabled & 0x80))
			PUT(for_nmi);
		else if (what < 74)
		{
			/* to VRAM, up to 4 KB */
			set(0x4375, rnd(256));
			set(0x4376, rnd(17));
			set(0x4372, rnd(256));
			set(0x4371, 0x18);
			set(0x4370, 1);
			set(0x420b, 0x80);
			set(0x4376, 0);
		}
		else if (what < 78)
			PUT(timeup);
		else if (what < 80)
			set(0x420d, rnd(2));
		else if (what < 90)
		{
			const unsigned	n = 1 + rnd(rnd(3) ? 300 : 3000);
			unsigned char	loop[6] = { 0xa2, 0, 0, 0xca, 0xd0, 0xfd };

			loop[1] = (unsigned char) n;
			loop[2] = (unsigned char) (n >> 8);
			PUT(loop);
		}
		else
			for (i = 1 + rnd(20); i; i--)
				rom[at++] = 0xea;
	}
	PUT(again);

	for (i = TABLES; i < 0x7f00; i++)
		rom[i] = (unsigned char) (!rnd(50) ? 0 : rnd(2) ? rnd(256) : PICK(counts));
	if (any)
	{
		for (i = 0x300; i < sizeof(rom); i++)
			if (i < CODE_END || i >= 0x8000)
				while ((rom[i] = (unsigned char) rnd(256)) == 0xdb)
					;
		for (i = 0; i < 0x100; i++)
		{
			const unsigned	to = 0x8300 + rnd(CODE_END - 0x300);

			rom[TABLES + i * 2]     = (unsigned char) to;
			rom[TABLES + i * 2 + 1] = (unsigned char) (to >> 8);
			rom[TABLES + 0x200 + i * 2] = (unsigned char) (rnd(256) & 0xf7);
		}
		memcpy(rom + 0x6e00, jump, sizeof(jump));
		at = 0x300;
		set(0x4200, 0x81);
		PUT(wai);
	}

	/* one byte in each line */
	for (i = TO_RAM; waits && i < 0x7fb0; i++)
		rom[i] = (unsigned char) (1 + rnd(255));
	rom[TO_RAM] = waits ? 0xff : rom[TO_RAM];
	memcpy(rom + 0x6f00, irq, sizeof(irq));
	memcpy(rom + 0x6f40, nmi, sizeof(nmi));

	memset(rom + 0x7fc0, ' ', 21);
	memcpy(rom + 0x7fc0, title, strlen(title) < 21 ? strlen(title) : 21);
	rom[0x7fd5] = 0x20;	/* LoROM */
	rom[0x7fd7] = 8;
	rom[0x7fd9] = 1;
	vector(0x7fea, 0x6f40);
	vector(0x7fee, 0x6f00);
	vector(0x7ffa, 0x6f40);
	vector(0x7ffe, 0x6f00);
	vector(0x7ffc, 0);
	if (any)
		for (i = 0x7fe4; i < 0x7ffc; i += 2)
			if (i != 0x7fec && i != 0x7ff0 && i != 0x7ff2)
				vector(i, 0x6e00);
	for (i = 0; i < sizeof(rom); i++)
		sum += rom[i];
	sum += 2 * 0xff;
	rom[0x7fde] = (unsigned char) sum;
	rom[0x7fdf] = (unsigned char) (sum >> 8);
	rom[0x7fdc] = (unsigned char) ~sum;
	rom[0x7fdd] = (unsigned char) (~sum >> 8);

	f = fopen(argv[2], "wb");
	if (!f || fwrite(rom, 1, sizeof(rom), f) != sizeof(rom) || fclose(f))
	{
		printf("cannot write %s\n", argv[2]);
		return 1;
	}
	return 0;
}
