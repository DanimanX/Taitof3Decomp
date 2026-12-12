/* ROM 0x06ED10: Draw paired side effects and an optional central sprite. */
#include "gl_auto.h"

/* ROM 0x047E0A: Apply a polar offset before drawing. */
static int draw_offset(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x047E10u);                        /* 0x047E0A */
    if (Gl_04B65C(m, r) < 0) return -1;
    uint32_t obj = r->a[4];
    r->d[0] += rd32(m, obj+8);                        /* 0x047E10 */
    r->d[1] += rd32(m, obj+12);                       /* 0x047E14 */
    r->d[2] = rd32(m, obj+16);                        /* 0x047E18 */
    r->d[3] = set_word(r->d[3], rd16(m, obj+70));     /* 0x047E1C */
    return Gl_047E32(m, r);                           /* 0x047E20 */
}

int Gl_06ED10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], *d = r->d;
    if (rd8(m, obj+0x66) & 1) {                       /* 0x06ED10, 0x06ED16 */
        for (unsigned side = 0; side < 2; ++side) {
            /* 0x06ED18..0x06ED24, 0x06ED4E..0x06ED5A */
            d[0] = rd32(m, obj+0x94) + (side ? 0x1200 : -0x1200);
            d[1] = rd32(m, obj+0x98) - 0x1400;
            d[2] = rd32(m, obj+0x9C);
            d[3] = set_word(d[3], rd16(m, obj+0x46)); /* 0x06ED2A, 0x06ED60 */
            /* 0x06ED2E..0x06ED3E, 0x06ED64..0x06ED74: byte write preserves bit 8 */
            d[4] = rd8(m, obj+0x44) + 0x60;
            if (d[4] > 255) d[4] |= 255;
            d[5] = 3;                                 /* 0x06ED42, 0x06ED78 */
            r->a[3] = obj+0xC0+16*side;               /* 0x06ED44, 0x06ED7A */
            push_long(m, r, side ? 0x06ED84 : 0x06ED4E); /* 0x06ED48, 0x06ED7E */
            if (Gl_047E32(m, r) < 0) return -1;
        }
    }
    if (rd8(m, obj+0x66) & 2) {                       /* 0x06ED84, 0x06ED8A */
        d[0] = set_word(d[0], 0x80);                  /* 0x06ED8C */
        d[1] = 16;                                    /* 0x06ED90 */
        uint8_t angle = (rd8(m, obj+0x38)+8) & 0xF0;  /* 0x06ED92..0x06ED9A */
        d[5] = (d[5] & 0xFFFFFF00u) | angle;
        d[0] ^= angle;                                /* 0x06ED9E: add.b to 0x80 */
        r->a[3] = obj+0xB0;                           /* 0x06EDA0 */
        return draw_offset(m, r);                     /* 0x06EDA4 */
    }
    r->a[7] += 4;                                     /* 0x06EDAA */
    return 0;
}
