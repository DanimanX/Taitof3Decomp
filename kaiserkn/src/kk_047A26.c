/* ROM 0x047A26: fill playfield layer 0x610000-0x610FFF with 0x01FE0001. */
#include "kk_auto.h"

int Kk_047A26(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt;

    r->a[0] = 0x00611000u;                                         /* 0x047A26 lea.l $611000.l,a0 */
    r->d[0] = 0x01FE0001u;                                         /* 0x047A2C move.l #$1fe0001,d0 */
    r->d[1] = set_word(r->d[1], 0x03FFu);                          /* 0x047A32 move.w #$3ff,d1 */
    for (;;) {
        r->a[0] -= 4u;                                             /* 0x047A36 move.l d0,-(a0) */
        wr32(m, r->a[0], r->d[0]);
        cnt = (uint16_t)((uint16_t)r->d[1] - 1u);                  /* 0x047A38 dbra d1,$47a36 */
        r->d[1] = set_word(r->d[1], cnt);
        if (cnt == 0xFFFFu) {
            break;
        }
    }
    r->a[7] += 4u;                                                 /* 0x047A3C rts */
    return 0;
}
