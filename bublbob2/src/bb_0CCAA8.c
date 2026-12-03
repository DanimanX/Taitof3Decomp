/* ROM 0x0CCAA8: boss phase-2 dash/homing step; marks bit 4 of +0x76(A6),
 * integrates velocity if +1(A6) bits 0-1 are clear, otherwise advances +0x73
 * and aims at (0xA0,0x60) (+0x76 bit 2) or the alternate player (+0x76 bit 3). */
#include "bb_auto.h"

int Bb_0CCAA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t f76;

    f76 = (uint8_t)(rd8(m, a6 + 0x76u) | 0x10u);      /* 0x0CCAA8 */
    wr8(m, a6 + 0x76u, f76);
    if ((rd8(m, a6 + 1u) & 0x03u) != 0u) {            /* 0x0CCAAE-0x0CCABC */
        uint16_t d0w;
        int calc_vel = 0;

        wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0CCAC0 */
        if (f76 & 0x04u) {                            /* 0x0CCAC4 */
            wr8(m, a6 + 0x73u, (uint8_t)(rd8(m, a6 + 0x73u) + 1u)); /* 0x0CCACC */
            push_long(m, r, 0x00A00000u);             /* 0x0CCAD0 */
            push_long(m, r, 0x00600000u);             /* 0x0CCAD6 */
            push_long(m, r, rd32(m, a6 + 6u));        /* 0x0CCADC */
            push_long(m, r, rd32(m, a6 + 0x0Au));     /* 0x0CCAE0 */
            push_word(m, r, 0u);                      /* 0x0CCAE4 */
            push_long(m, r, 0u);                      /* 0x0CCAE8 */
            push_long(m, r, 0x000CCAF4u);             /* 0x0CCAEE jsr 0x0BDC16 */
            if (Bb_0BDC16(m, r) < 0)
                return -1;
            d0w = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8); /* 0x0CCAF4, 0x0CCAFC */
            r->a[7] += 0x16u;                         /* 0x0CCAF8 */
            r->d[0] = set_word(r->d[0], d0w);
            wr32(m, a6 + 0x26u, 0x000CC2D8u);         /* 0x0CCAFE */
            wr32(m, a6 + 0x2Au, 0x000CC2D8u);         /* 0x0CCB06 */
            wr16(m, a6 + 0x2Eu, 0u);                  /* 0x0CCB0E */
            calc_vel = 1;
        } else if (f76 & 0x08u) {                     /* 0x0CCB14 */
            uint32_t a0 = rd32(m, a6 + 0x7Cu);        /* 0x0CCB1E */
            uint32_t p1 = a5 - 0x36B8u;               /* 0x0CCB22 */
            uint32_t p2 = p1 + 0x80u;                 /* 0x0CCB2E / 0x0CCB38 */
            uint32_t a1 = (a0 == p1) ? p2 : ((a0 == p2) ? p1 : p2); /* 0x0CCB26-0x0CCB40 */

            r->a[0] = a0;
            r->a[1] = a1;
            push_long(m, r, rd32(m, a1 + 6u));        /* 0x0CCB44 */
            push_long(m, r, rd32(m, a1 + 0x0Au));     /* 0x0CCB48 */
            push_long(m, r, rd32(m, a6 + 6u));        /* 0x0CCB4C */
            push_long(m, r, rd32(m, a6 + 0x0Au));     /* 0x0CCB50 */
            push_word(m, r, 0u);                      /* 0x0CCB54 */
            push_long(m, r, 0u);                      /* 0x0CCB58 */
            push_long(m, r, 0x000CCB64u);             /* 0x0CCB5E jsr 0x0BDC16 */
            if (Bb_0BDC16(m, r) < 0)
                return -1;
            d0w = (uint16_t)(rd16(m, r->a[7] + 4u) >> 8); /* 0x0CCB64, 0x0CCB6E */
            r->d[1] = rd32(m, r->a[7]);               /* 0x0CCB68 */
            r->a[7] += 0x16u;                         /* 0x0CCB6A */
            r->d[0] = set_word(r->d[0], d0w);
            calc_vel = 1;
        }
        if (calc_vel) {
            uint8_t b;

            push_word(m, r, d0w);                     /* 0x0CCB70 */
            push_word(m, r, 0x0040u);                 /* 0x0CCB72 */
            push_long(m, r, 0u);                      /* 0x0CCB76 */
            push_long(m, r, 0u);                      /* 0x0CCB7C */
            push_long(m, r, 0x000CCB88u);             /* 0x0CCB82 jsr 0x0BDD3E */
            if (Bb_0BDD3E(m, r) < 0)
                return -1;
            wr32(m, a6 + 0x68u, rd32(m, r->a[7] + 4u)); /* 0x0CCB88 */
            wr32(m, a6 + 0x6Cu, rd32(m, r->a[7]));    /* 0x0CCB8E */
            r->a[7] += 0x0Cu;                         /* 0x0CCB92 */
            wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~1u)); /* 0x0CCB96 */
            b = (uint8_t)((r->d[0] & 0xFFu) + 0x40u); /* 0x0CCB9C */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | b;
            if (b & 0x80u)                            /* 0x0CCBA0-0x0CCBA2 bpl */
                wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) | 1u)); /* 0x0CCBA4 */
        }
    } else {
        uint32_t vx = rd32(m, a6 + 0x68u);            /* 0x0CCBAC */
        uint32_t vy = rd32(m, a6 + 0x6Cu);            /* 0x0CCBB0 */

        r->d[0] = vx;
        r->d[1] = vy;
        wr32(m, a6 + 6u, rd32(m, a6 + 6u) + vx);      /* 0x0CCBB4 */
        wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + vy); /* 0x0CCBB8 */
    }
    r->a[7] += 4u;                                    /* 0x0CCBBC rts */
    return 0;
}
