/* sdd1_test.c - runs the S-DD1 decoder against one that goes bit by bit.
 *
 * Any data is a valid stream, so that it gets random bytes, with more or fewer
 * ones in them, for each of the four plane layouts and the four contexts.  With a
 * ROM as an argument it also decodes from random places in that.
 *
 * Build and run from the top of the tree:
 *
 *   cc -O2 -Isrc -Ilibretro -Ilibretro/libretro-common/include \
 *      -D__LIBRETRO__ -DINLINE=inline -o sdd1_test tools/sdd1_test.c
 *   ./sdd1_test [rom]
 *
 * It includes sdd1.c, and needs nothing else of the core. */

#include <stdio.h>
#include <stdlib.h>

#include "../src/sdd1.c"

CMemory Memory;

/* The decoder as it was, one function for each step that the chip takes. */

static int valid_bits;
static uint16_t in_stream;
static uint8_t *in_buf;
static uint8_t bit_ctr[8];
static uint8_t context_states[32];
static int context_MPS[32];
static int bitplane_type;
static int high_context_bits;
static int low_context_bits;
static uint32_t prev_bits[8];	/* a shift history: bits fall off the top */

static INLINE uint8_t GetCodeword(int bits)
{
	uint8_t tmp;

	if(!valid_bits)
	{
		in_stream|=*(in_buf++);
		valid_bits=8;
	}

	in_stream <<= 1;
	valid_bits--;
	in_stream^=0x8000;

	if(in_stream&0x8000)
		return 0x80+(1<<bits);

	tmp=(in_stream>>8) | (0x7f>>bits);
	in_stream<<=bits;
	valid_bits-=bits;

	if(valid_bits<0)
	{
		in_stream |= (*(in_buf++))<<(-valid_bits);
		valid_bits+=8;
	}

	return run_table[tmp];
}

static INLINE uint8_t GolombGetBit(int code_size)
{
	if(!bit_ctr[code_size])
		bit_ctr[code_size]=GetCodeword(code_size);
	bit_ctr[code_size]--;
	if(bit_ctr[code_size] == 0x80)
	{
		bit_ctr[code_size] = 0;
		return 2; /* secret code for 'last zero'. ones are always last. */
	}
	return (bit_ctr[code_size] == 0) ? 1 : 0;
}

static INLINE uint8_t ProbGetBit(uint8_t context)
{
	uint8_t state=context_states[context];
	uint8_t bit=GolombGetBit(sdd1_evolution_table[state].code_size);

	if(bit&1)
	{
		context_states[context] = sdd1_evolution_table[state].LPS_next;
		if(state < 2)
		{
			context_MPS[context]^=1;
			return context_MPS[context]; /* just inverted, so just return it */
		}
		else
			return context_MPS[context]^1; /* we know bit is 1, so use a constant */
	}
	else if(bit)
		context_states[context] = sdd1_evolution_table[state].MPS_next;	/* zero here, zero there, no difference so drop through. */
	return context_MPS[context]; /* we know bit is 0, so don't bother xoring */
}

static INLINE uint8_t GetBit(uint8_t cur_bitplane)
{
	uint8_t bit = ProbGetBit(((cur_bitplane&1)<<4)
			| ((prev_bits[cur_bitplane]&high_context_bits)>>5)
			| (prev_bits[cur_bitplane]&low_context_bits));

	prev_bits[cur_bitplane] <<= 1;
	prev_bits[cur_bitplane] |= bit;
	return bit;
}

static void reference(uint8_t *out, uint8_t *in, int len)
{
	uint8_t bit, i, plane;
	uint8_t byte1, byte2;

	if(len==0)
		len=0x10000;

	bitplane_type = in[0]>>6;

	switch(in[0]&0x30)
	{
		case 0x00:
			high_context_bits=0x01c0;
			low_context_bits =0x0001;
			break;
		case 0x10:
			high_context_bits=0x0180;
			low_context_bits =0x0001;
			break;
		case 0x20:
			high_context_bits=0x00c0;
			low_context_bits =0x0001;
			break;
		case 0x30:
			high_context_bits=0x0180;
			low_context_bits =0x0003;
			break;
	}

	in_stream = (in[0]<<11) | (in[1]<<3);
	valid_bits = 5;
	in_buf = in+2;
	memset(bit_ctr, 0, sizeof(bit_ctr));
	memset(context_states, 0, sizeof(context_states));
	memset(context_MPS, 0, sizeof(context_MPS));
	memset(prev_bits, 0, sizeof(prev_bits));

	switch(bitplane_type)
	{
		case 0:
			while(1)
         {
            for(byte1=byte2=0, bit=0x80; bit; bit>>=1)
            {
               if(GetBit(0))
                  byte1 |= bit;
               if(GetBit(1))
                  byte2 |= bit;
            }
            *(out++)=byte1;
            if(!--len)
               break;
            *(out++)=byte2;
            if(!--len)
               break;
         }
			break;
		case 1:
			i=plane=0;
			while(1)
			{
				for(byte1=byte2=0, bit=0x80; bit; bit>>=1)
				{
					if(GetBit(plane))
						byte1 |= bit;
					if(GetBit(plane+1))
						byte2 |= bit;
				}
				*(out++)=byte1;
				if(!--len)
               break;
				*(out++)=byte2;
				if(!--len)
               break;
				if(!(i+=32)) plane = (plane+2)&7;
			}
			break;
		case 2:
			i=plane=0;
			while(1)
         {
            for(byte1 = byte2 = 0, bit = 0x80; bit; bit >>= 1)
            {
               if(GetBit(plane))
                  byte1 |= bit;
               if(GetBit(plane+1))
                  byte2 |= bit;
            }
            *(out++)=byte1;
            if(!--len)
               break;
            *(out++)=byte2;
            if(!--len)
               break;
            if(!(i+=32)) plane ^= 2;
         }
			break;
		case 3:
			do
			{
				for(byte1=plane=0, bit=1; bit; bit<<=1, plane++)
					if(GetBit(plane)) byte1 |= bit;
				*(out++)=byte1;
			} while(--len);
			break;
	}
}

#define ROUNDS	20000

static uint8_t	stream[0x20000];
static uint8_t	expected[0x10000 + 16];
static uint8_t	decoded[0x10000 + 16];

static uint32_t	rng = 2463534242u;

static uint32_t rnd (void)
{
	rng ^= rng << 13;
	rng ^= rng >> 17;
	rng ^= rng << 5;
	return rng >> 3;
}

static int check (uint8_t *from, int len, const char *what)
{
	int	i;

	memset(expected, 0x55, sizeof(expected));
	memset(decoded, 0x55, sizeof(decoded));
	reference(expected, from, len);
	SDD1_decompress(decoded, from, len);
	if (!memcmp(expected, decoded, sizeof(decoded)))
		return 0;
	for (i = 0; expected[i] == decoded[i]; i++)
		;
	printf("FAIL: %s, kind %x, %d bytes, different at %d\n", what, from[0] >> 4, len, i);
	return 1;
}

int main (int argc, char **argv)
{
	static uint8_t	rom[0x620000];
	uint32_t	size = 0;
	int	round;

	for (round = 0; round < ROUNDS; round++)
	{
		const uint32_t	kind = rnd() % 4;
		const int	len = (rnd() % 64) ? 1 + (int) (rnd() % 2048) : (int) (rnd() & 0xffff);
		uint32_t	i;

		for (i = 0; i < sizeof(stream); i++)
		{
			const uint32_t	r = rnd();

			if (len && len <= 2048 && i > 8192)
				break;
			stream[i] = (uint8_t) (kind == 0 ? r : kind == 1 ? ((r & 0x300) ? 0 : r) : kind == 2 ? ((r & 0x300) ? 0xff : r) : (r & (r >> 8)));
		}
		stream[0] = (uint8_t) ((stream[0] & 15) | (round << 4));
		if (check(stream, len, "random"))
			return 1;
	}
	if (argc > 1)
	{
		FILE	*f = fopen(argv[1], "rb");

		if (!f || (size = (uint32_t) fread(rom, 1, 0x600000, f)) < 0x20000)
		{
			printf("cannot read %s\n", argv[1]);
			return 1;
		}
		fclose(f);
		for (round = 0; round < ROUNDS; round++)
			if (check(rom + rnd() % (size - 0x10000), 1 + (int) (rnd() % 4096), "rom"))
				return 1;
	}
	printf("ok, %d streams%s\n", ROUNDS, size ? ", and the rom" : "");
	return 0;
}
