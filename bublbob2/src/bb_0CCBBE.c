/* ROM 0x0CCBBE: boss phase-3 return-to-(0xA0,0x60) step; when flags bit 0/1
 * of +1(A6) are set, advance +0x73, compute angle to (0xA0,0x60) via 0x0BDC16,
 * velocity at speed 0x40 via 0x0BDD3E, and facing bit 0 of +3(A6); otherwise
 * integrate +0x68/+0x6C velocity into +6/+0xA. */
#include "bb_auto.h"

int Bb_0CCBBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if ((rd8(m, a6 + 1u) & 0x03u) != 0u) {            /* 0x0CCBBE-0x0CCBCC */
        uint16_t d0w;
        uint8_t b;

        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0CCBD0 */
        push_long(m, r, 0x00A00000u);                 /* 0x0CCBD4 */
        push_long(m, r, 0x00600000u);                 /* 0x0CCBDA */
        push_long(m, r, rd32(m, a6 + 6u));            /* 0x0CCBE0 */
        push_long(m, r, rd32(m, a6 + 0x0Au));         /* 0x0CCBE4 */
        push_word(m, r, 0u);                          /* 0x0CCBE8 */
        push_long(m, r, 0u);                          /* 0x0CCBEC */
        push_long(m, r, 0x000CCBF8u);                 /* 0x0CCBF2 jsr 0x0BDC16 */
        if (Bb_0BDC16(m, r) < 0)
            return -1;
        d0w = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8); /* 0x0CCBF8-0x0CCC02 */
        r->d[1] = rd32(m, r->a[7]);                   /* 0x0CCBFC */
        r->a[7] += 0x16u;                             /* 0x0CCBFE */
        r->d[0] = set_word(r->d[0], d0w);

        push_word(m, r, d0w);                         /* 0x0CCC04 */
        push_word(m, r, 0x0040u);                     /* 0x0CCC06 */
        push_long(m, r, 0u);                          /* 0x0CCC0A */
        push_long(m, r, 0u);                          /* 0x0CCC10 */
        push_long(m, r, 0x000CCC1Cu);                 /* 0x0CCC16 jsr 0x0BDD3E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u));   /* 0x0CCC1C */
        wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));        /* 0x0CCC22 */
        r->a[7] += 0x0Cu;                             /* 0x0CCC26 */

        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CCC2A */
        b = (uint8_t)((r->d[0] & 0xFFu) + 0x40u);     /* 0x0CCC30 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
        if (b & 0x80u)                                /* 0x0CCC34-0x0CCC36 bpl */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CCC38 */
    } else {
        uint32_t vx = rd32(m, a6 + 0x68u);            /* 0x0CCC40 */
        uint32_t vy = rd32(m, a6 + 0x6Cu);            /* 0x0CCC44 */

        r->d[0] = vx;
        r->d[1] = vy;
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);      /* 0x0CCC48 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CCC4C */
    }
    r->a[7] += 4u;                                    /* 0x0CCC50 rts */
    return 0;
}
