/* ROM 0x054D64: clear (D0.w+1) longs backwards per row for (D1.w+1) rows (stride -0x80) at A0. */
#include "kk_auto.h"

int Kk_054D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w = 0u;                                             /* 0x054D64 moveq #$0,d2 */
    uint16_t d3w = d0w;                                            /* 0x054D66 move.w d0,d3 */

    for (;;) {
        for (;;) {
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d2w, 0u);     /* 0x054D68 move.l #$0,(a0,d2.w) */
            d2w = (uint16_t)(d2w - 4u);                            /* 0x054D70 subq.w #$4,d2 */
            d0w = (uint16_t)(d0w - 1u);                            /* 0x054D72 dbra d0,$54d68 */
            if (d0w == 0xFFFFu) {
                break;
            }
        }
        a0 -= 0x80u;                                               /* 0x054D76 suba.w #$80,a0 */
        d2w = 0u;                                                  /* 0x054D7A moveq #$0,d2 */
        d0w = d3w;                                                 /* 0x054D7C move.w d3,d0 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x054D7E dbra d1,$54d68 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->a[0] = a0;
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = 0u;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x054D82 rts */
    return 0;
}
