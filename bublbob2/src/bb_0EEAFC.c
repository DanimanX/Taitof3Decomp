/* ROM 0x0EEAFC: blit helper: D3+1 rows of D2+1 reversed word pairs (the data
 * word from A0 first, then D0|0x4000) ending at D1 + D2*4 + 4; every row is
 * 0x100 above the previous one and D1 ends on the next row address. */
#include "bb_auto.h"

int Bb_0EEAFC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1, d1;
    uint16_t d3, d4;

    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] | 0x4000u)); /* 0x0EEAFC */
    d4 = (uint16_t)r->d[2];                            /* 0x0EEB00 */
    d4 = (uint16_t)(d4 << 2);                          /* 0x0EEB02 asl.w #2 */
    d1 = r->d[1] + (uint32_t)(int32_t)(int16_t)d4;     /* 0x0EEB04 ext.l / 0x0EEB06 */
    d1 += 4u;                                          /* 0x0EEB08 addq.l #4 */
    d3 = (uint16_t)r->d[3];

    for (;;) {
        a1 = d1;                                       /* 0x0EEB0A movea.l d1,a1 */
        d1 += 0x100u;                                  /* 0x0EEB0C */
        d4 = (uint16_t)r->d[2];                        /* 0x0EEB12 */
        for (;;) {
            uint16_t w = rd16(m, r->a[0]);             /* 0x0EEB14 move.w (a0)+,-(a1) */
            r->a[0] += 2u;
            a1 -= 2u;
            wr16(m, a1, w);
            a1 -= 2u;
            wr16(m, a1, (uint16_t)r->d[0]);            /* 0x0EEB16 move.w d0,-(a1) */
            d4 = (uint16_t)(d4 - 1u);
            if (d4 == 0xFFFFu)                         /* 0x0EEB18 dbra d4 */
                break;
        }
        d3 = (uint16_t)(d3 - 1u);
        if (d3 == 0xFFFFu)                             /* 0x0EEB1C dbra d3 */
            break;
    }

    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4;
    r->a[1] = a1;
    r->a[7] += 4u;                                     /* 0x0EEB20 rts */
    return 0;
}
