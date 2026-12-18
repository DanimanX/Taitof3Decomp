/* ROM 0x009BBE: clear 15 rows of 40 words (stride 0x80) in tilemap RAM starting at 0x61C000. */
#include "kk_auto.h"

int Kk_009BBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x0061C000u;                                     /* 0x009BBE lea.l $61c000.l,a0 */
    uint16_t d0w = 0x000Eu;                                        /* 0x009BC4 move.w #$e,d0 */
    uint16_t d1w;
    uint16_t d2w;

    for (;;) {
        d1w = 0x0027u;                                             /* 0x009BC8 move.w #$27,d1 */
        d2w = 0u;                                                  /* 0x009BCC clr.w d2 */
        for (;;) {
            wr16(m, a0 + (uint32_t)(int32_t)(int16_t)d2w, 0u);     /* 0x009BCE move.w #$0,(a0,d2.w) */
            d2w = (uint16_t)(d2w + 2u);                            /* 0x009BD4 addq.w #$2,d2 */
            d1w = (uint16_t)(d1w - 1u);                            /* 0x009BD6 dbra d1,$9bce */
            if (d1w == 0xFFFFu) {
                break;
            }
        }
        a0 += 0x80u;                                               /* 0x009BDA adda.w #$80,a0 */
        d0w = (uint16_t)(d0w - 1u);                                /* 0x009BDE dbra d0,$9bc8 */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x009BE2 rts */
    return 0;
}
