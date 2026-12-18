/* ROM 0x041BA6: stream background tilemap columns into tile RAM as camera X (A5-0x7EC4) scrolls relative to A6-0x40. */
#include "kk_auto.h"

int Kk_041BA6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint32_t d0, d2, d3;
    uint16_t d0w, d3w;

    d0 = rd32(m, a6 - 0x40u);                                     /* 0x041BA6 move.l -$40(a6),d0 */
    d3 = rd32(m, a5 - 0x7EC4u);                                    /* 0x041BAA move.l -$7ec4(a5),d3 */
    wr32(m, a6 - 0x40u, d3);                                       /* 0x041BAE move.l d3,-$40(a6) */
    d2 = d3 - d0;                                                  /* 0x041BB2..0x041BB4 move.l d3,d2 ; sub.l d0,d2 */
    if (d2 == 0u) {                                                /* 0x041BB6 beq.w $41c42 */
        /* 0x041C42 (no capture reaches it yet, not counted) */
        r->d[0] = d0;
        r->d[2] = d2;
        r->d[3] = d3;
        r->a[7] += 4u;
        return 0;
    }

    d3 = (d3 << 16) | (d3 >> 16);                                  /* 0x041BBA swap d3 */
    d3w = (uint16_t)d3 & 0x01E0u;                                  /* 0x041BBC andi.w #$1e0,d3 */
    d3 = set_word(d3, d3w);

    r->d[0] = d0;
    r->d[2] = d2;
    r->d[3] = d3;

    while (d3w != rd16(m, a6 - 0x3Cu)) {                           /* 0x041BC0..0x041BC4 cmp.w -$3c(a6),d3 ; beq.w $41c42 */
        /* 0x041BC8..0x041C40 (no capture reaches it yet, not counted) */
        uint32_t a0;

        if ((int32_t)d2 < 0) {
            d0w = (uint16_t)((rd16(m, a6 - 0x3Cu) - 0x20u) & 0x01E0u);
            wr16(m, a6 - 0x3Cu, d0w);
            d0w >>= 2;
            a0 = 0x00612E08u + (uint32_t)(int32_t)(int16_t)d0w;

            d0w = (uint16_t)(rd16(m, a6 - 0x3Au) - 1u);
            if ((int16_t)d0w < 0) {
                d0 = 9u;
                d0w = 9u;
            } else {
                d0 = set_word(r->d[0], d0w);
            }
            wr16(m, a6 - 0x3Au, d0w);
        } else {
            d0w = (uint16_t)((rd16(m, a6 - 0x3Cu) + 0x20u) & 0x01E0u);
            wr16(m, a6 - 0x3Cu, d0w);
            d0w = (uint16_t)((d0w + 0x140u) & 0x01E0u);
            d0w >>= 2;
            a0 = 0x00612E08u + (uint32_t)(int32_t)(int16_t)d0w;

            d0w = (uint16_t)(rd16(m, a6 - 0x3Au) + 1u);
            if (d0w >= 0x000Au) {
                d0 = 0u;
                d0w = 0u;
            } else {
                d0 = set_word(r->d[0], d0w);
            }
            wr16(m, a6 - 0x3Au, d0w);
        }

        r->d[0] = d0;
        r->a[0] = a0;
        push_word(m, r, 0xC4C0u);
        push_long(m, r, a0);
        push_long(m, r, rd32(m, 0x0004160Cu + (uint32_t)(int32_t)(int16_t)d0w * 4u));
        push_long(m, r, 0x00041C04u);
        Kk_003FBE(m, r);
        r->a[7] += 10u;
    }

    r->a[7] += 4u;                                                 /* 0x041C42 rts */
    return 0;
}
