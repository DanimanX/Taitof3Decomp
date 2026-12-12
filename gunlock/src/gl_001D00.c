/* ROM 0x001D00: injected entry at the last two bytes of the INST label. */
#include "gl_auto.h"

/* ROM 0x001D58: print an inline diagnostic string. */
static void print_inline(const f3mem_t *m, f3regs_t *r)
{
    r->a[1] = rd32(m, r->a[7]);                          /* 0x001D58 */
    for (;;) {
        uint8_t glyph = rd8(m, r->a[1]++);              /* 0x001D5A */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        if (glyph == 0u)                               /* 0x001D5C */
            break;
        wr16(m, r->a[0], (uint16_t)r->d[1]);           /* 0x001D5E */
        r->a[0] += 0x80u;                               /* 0x001D60, 0x001D64 */
    }
    r->d[0] = (r->a[1] + 1u) & ~1u;                    /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                          /* 0x001D6E */
    r->a[7] += 4u;                                      /* 0x001D70 */
}

/* ROM 0x001E64: print a word as four hexadecimal tiles. */
static void print_hex_word(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, (uint16_t)r->d[2]);                  /* 0x001E64 */
    push_word(m, r, 3u);                                /* 0x001E66 */
    uint32_t rotated = (r->d[0] << 16) | (r->d[0] >> 16); /* 0x001E6A, 0x001E6C */
    for (uint16_t digit = 4u; digit > 0u; --digit) {
        rotated = (rotated << 4) | (rotated >> 28);      /* 0x001E74 */
        uint32_t index = rotated & 0xFu;                 /* 0x001E76, 0x001E78 */
        uint8_t glyph = rd8(m, 0x001E90u + index);        /* 0x001E7C */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | glyph;
        wr16(m, r->a[0], (uint16_t)r->d[1]);             /* 0x001E80 */
        r->a[0] += 0x80u;                                /* 0x001E82 */
        wr16(m, r->a[7], (uint16_t)(digit - 2u));         /* 0x001E86, 0x001E88 */
    }
    r->a[7] += 2u;                                      /* 0x001E8A */
    uint16_t saved = rd16(m, r->a[7]);                   /* 0x001E8C */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | saved;
    /* The final decrement sets X. The restore sets N/Z and clears V/C. */
    r->sr = (r->sr & 0xFFE0u) | 0x10u | ((saved >> 12) & 8u) | (saved == 0u ? 4u : 0u);
    r->a[7] += 6u;                                      /* 0x001E8E */
}

static void print_frame_word(const f3mem_t *m, f3regs_t *r, uint32_t offset, uint32_t return_pc)
{
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + offset);
    push_long(m, r, return_pc);
    print_hex_word(m, r);
}

int Gl_001D00(const f3mem_t *m, f3regs_t *r)
{
    /* 0x001D00 move.l d0,d0 when the string tail is executed as code. */
    print_frame_word(m, r, 6u, 0x001D0Cu);              /* 0x001D02, 0x001D06 */
    r->a[0] = 0x61C1A0u;                                /* 0x001D0C */
    push_long(m, r, 0x001D18u);                         /* 0x001D12 */
    print_inline(m, r);
    print_frame_word(m, r, 8u, 0x001D2Cu);              /* 0x001D22, 0x001D26 */
    r->a[0] = 0x61C19Eu;                                /* 0x001D2C */
    push_long(m, r, 0x001D38u);                         /* 0x001D32 */
    print_inline(m, r);
    print_frame_word(m, r, 0xAu, 0x001D4Cu);            /* 0x001D42, 0x001D46 */
    print_frame_word(m, r, 0xCu, 0x001D56u);            /* 0x001D4C, 0x001D50 */
    r->pc = 0x001D56u;                                  /* 0x001D56 */
    return 0;
}
