/* ROM 0x047A3E: fill playfield layer 0x611000-0x611FFF with 0x01FC0001. */
#include "kk_auto.h"

int Kk_047A3E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    r->a[0] = 0x00612000u;                                         /* 0x047A3E lea.l $612000.l,a0 */
    r->d[0] = 0x01FC0001u;                                         /* 0x047A44 move.l #$1fc0001,d0 */
    r->d[1] = set_word(r->d[1], 0x03FFu);                          /* 0x047A4A move.w #$3ff,d1 */
    for (;;) {
        r->a[0] -= 4u;                                             /* 0x047A4E move.l d0,-(a0) */
        wr32(m, r->a[0], r->d[0]);
        cnt = (uint16_t)((uint16_t)r->d[1] - 1u);                  /* 0x047A50 dbra d1,$47a4e */
        r->d[1] = set_word(r->d[1], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x047A54 rts */
    return 0;
}
