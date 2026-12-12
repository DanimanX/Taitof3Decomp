/* ROM 0x004900: synthetic entry in the immediate at 0x0048FE.
 * Advance the scroll or queue the alternating palettes up to the task yield. */
#include "gl_auto.h"

/* ROM 0x001D58: print inline glyphs and advance the stacked return PC. */
static void inline_text(const f3mem_t *m, f3regs_t *r)
{
    uint32_t p = rd32(m, r->a[7]);                         /* 0x001D58 */
    uint8_t ch;
    while ((ch = rd8(m, p++)) != 0) {                      /* 0x001D5A..0x001D5C */
        wr16(m, r->a[0], (r->d[1] & 0xFF00u) | ch);        /* 0x001D5E */
        r->a[0] += 0x80u;                                  /* 0x001D60..0x001D64 */
    }
    r->a[1] = p;
    r->d[0] = (p + 1u) & ~1u;                             /* 0x001D66..0x001D6A */
    wr32(m, r->a[7], r->d[0]);                             /* 0x001D6E */
    r->a[7] += 4u;                                         /* 0x001D70 */
}

/* ROM 0x001E74: print hexadecimal digits using the stacked counter. */
static void digits(const f3mem_t *m, f3regs_t *r)
{
    uint16_t n;
    do {
        r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);         /* 0x001E74 */
        unsigned digit = r->d[0] & 15u;                    /* 0x001E76..0x001E78 */
        uint8_t ch = rd8(m, 0x001E90u + digit);            /* 0x001E7C */
        wr16(m, r->a[0], (r->d[1] & 0xFF00u) | ch);        /* 0x001E80 */
        r->a[0] += 0x80u;                                  /* 0x001E82 */
        n = rd16(m, r->a[7]) - 1u;                         /* 0x001E86 */
        wr16(m, r->a[7], n);
    } while ((int16_t)n >= 0);                             /* 0x001E88 */
    r->a[7] += 8u;                                         /* 0x001E8A..0x001E8E */
}

/* ROM 0x001E50: select two digits of D0. */
static void hex_byte(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[2]);                              /* 0x001E50 */
    push_word(m, r, 1);                                    /* 0x001E52 */
    r->d[0] = (r->d[0] >> 8) | (r->d[0] << 24);            /* 0x001E56 */
    digits(m, r);                                          /* 0x001E58 */
}

/* ROM 0x004A1C: draw the counter and restore the display registers. */
static void counter(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x4600u);                  /* 0x004A1C */
    r->a[0] = 0x61C680u;                                   /* 0x004A20 */
    r->d[0] = (r->d[0] & ~255u) | rd8(m, r->a[5] - 0x5D9Bu); /* 0x004A26 */
    push_long(m, r, 0x004A30u);                            /* 0x004A2A */
    hex_byte(m, r);
    uint32_t sp = r->a[7];                                 /* 0x004A30 */
    r->d[0] = rd32(m, sp);
    r->d[1] = rd32(m, sp + 4u);
    r->a[0] = rd32(m, sp + 8u);
    r->a[1] = rd32(m, sp + 12u);
    r->a[7] += 16u;
}


static void display(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->a[1]);                              /* 0x004A02 */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    r->d[1] = set_word(r->d[1], 0x4400u);                  /* 0x004A06 */
    r->a[0] = 0x61C602u;                                   /* 0x004A0A */
    push_long(m, r, 0x004A16u);                            /* 0x004A10 */
    inline_text(m, r);
    counter(m, r);
}

int Gl_004900(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] |= 0xB9u;                                      /* 0x004900 */
    r->d[0] |= 0xF2u;                                      /* 0x004904 */
    r->a[7] += 2u;                                         /* 0x004908 */
    if (r->d[6]) {                                         /* 0x00490A..0x00490C */
        r->d[0] = (int32_t)(0xFFFC0000u - r->d[6]) >> 4;   /* 0x0048E6..0x0048EE */
        r->d[6] += r->d[0];                                /* 0x0048F0 */
        if ((int32_t)r->d[6] < 0) r->d[6] = 0;             /* 0x0048F2..0x0048F4 */
        wr16(m, r->a[5] - 0x7F36u, r->d[6] >> 16);         /* 0x0048F6..0x0048FC */
        push_word(m, r, 1);                                /* 0x0048FE */
        push_long(m, r, 0x004908u);                        /* 0x004902 */
    } else {
        r->d[7] = set_word(r->d[7], 0xC0u);                /* 0x00490E */
        r->d[2] = set_word(r->d[2], 0xC0u);                /* 0x004912..0x004916 */
        r->d[1] = 13;                                      /* 0x004918 */
        unsigned odd = rd8(m, r->a[5] - 0x5D9Fu) & 1u;     /* 0x00491A..0x004920 */
        uint32_t delta = odd ? 0x72u : 0;
        for (unsigned i = 0; i < 5; ++i) {                 /* 0x004922..0x004964, 0x004994..0x0049D6 */
            r->d[0] = set_word(r->d[0], 0x848u + i * 0x40u);
            r->a[0] = 0x319Au + odd * 0x1Cu + i * 0x38u;
            push_long(m, r, 0x004930u + delta + 14u * i);
            if (Gl_002D74(m, r) < 0) return -1;
        }
        r->d[1] = 14;                                      /* 0x004968, 0x0049DA */
        r->d[0] = set_word(r->d[0], odd ? 0xD44 : 0xC04); /* 0x00496A, 0x0049DC */
        r->a[0] = odd ? 0x0B2834u : 0x0B2794u;            /* 0x00496E, 0x0049E0 */
        push_long(m, r, 0x004978u + delta);                /* 0x004974, 0x0049E6 */
        if (Gl_002D74(m, r) < 0) return -1;
        r->d[1] = 3;                                       /* 0x004978, 0x0049EA */
        r->a[0] = odd ? 0x335Au : 0x3352u;                /* 0x00497A, 0x0049EC */
        r->d[0] = set_word(r->d[0], 0xC6Cu);               /* 0x004980, 0x0049F2 */
        push_long(m, r, 0x004988u + delta);                /* 0x004984, 0x0049F6 */
        if (Gl_002D74(m, r) < 0) return -1;
        r->d[0] = set_word(r->d[0], 0xCACu);               /* 0x004988, 0x0049FA */
        push_long(m, r, 0x004990u + delta);                /* 0x00498C, 0x0049FE */
        if (Gl_002D74(m, r) < 0) return -1;
        display(m, r);                                     /* 0x004990, 0x004A02 */
        push_word(m, r, 1);                                /* 0x004A34 */
        push_long(m, r, 0x004A3Eu);                        /* 0x004A38 */
    }
    r->pc = 0x0014F2u;
    return 0;
}
