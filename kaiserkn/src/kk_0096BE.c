/* ROM 0x0096BE: fill 13 rows of D1.w sequential long tile words backwards from 0x6106D0 (row stride -0x80). */
#include "kk_auto.h"

int Kk_0096BE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = 0x006106D0u;                                     /* 0x0096BE lea.l $6106d0.l,a4 */
    uint32_t d7 = r->d[0];                                         /* 0x0096C4 move.l d0,d7 */
    uint16_t d5w = 0x000Cu;                                        /* 0x0096C6 move.w #$c,d5 */
    uint16_t d1w = (uint16_t)r->d[1];
    uint32_t a3 = a4;

    for (;;) {
        uint16_t d6w;
        a3 = a4;                                                   /* 0x0096CA movea.l a4,a3 */
        d6w = (uint16_t)(d1w - 1u);                                /* 0x0096CC..0x0096CE move.w d1,d6 ; subq.w #$1,d6 */
        for (;;) {
            a3 -= 4u;                                              /* 0x0096D0 move.l d7,-(a3) */
            wr32(m, a3, d7);
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 + 1u));      /* 0x0096D2 addq.w #$1,d7 */
            d6w = (uint16_t)(d6w - 1u);                            /* 0x0096D4 dbra d6,$96d0 */
            if (d6w == 0xFFFFu) {
                break;
            }
        }
        a4 -= 0x80u;                                               /* 0x0096D8 lea.l -$80(a4),a4 */
        d5w = (uint16_t)(d5w - 1u);                                /* 0x0096DC dbra d5,$96ca */
        if (d5w == 0xFFFFu) {
            break;
        }
    }

    r->d[5] = set_word(r->d[5], 0xFFFFu);
    r->d[6] = set_word(r->d[6], 0xFFFFu);
    r->d[7] = d7;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x0096E0 rts */
    return 0;
}
