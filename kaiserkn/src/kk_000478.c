/* ROM 0x000478: fill 0xE0 words at (A1) with D0.w, then advance A1 by 0x40. */
#include "kk_auto.h"

int Kk_000478(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = 0x00DFu;                                        /* 0x000478 move.w #$df,d1 */

    do {
        wr16(m, a1, d0w);                                          /* 0x00047C move.w d0,(a1)+ */
        a1 += 2u;
    } while (d1w-- != 0u);                                         /* 0x00047E dbra d1,$47c */

    a1 += 0x40u;                                                   /* 0x000482 lea.l $40(a1),a1 */
    r->d[1] = set_word(r->d[1], d1w);
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x000486 rts */
    return 0;
}
