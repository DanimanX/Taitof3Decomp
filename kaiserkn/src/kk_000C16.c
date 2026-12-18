/* ROM 0x000C16: decrement high byte of each active positive task timer across 0x408162..0x40E162. */
#include "kk_auto.h"

int Kk_000C16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6;

    push_long(m, r, r->a[6]);                                      /* 0x000C16 move.l a6,-(a7) */

    a6 = 0x00408162u;                                              /* 0x000C18 lea.l $408162.l,a6 */
    do {
        if ((int16_t)rd16(m, a6) > 0) {                            /* 0x000C1E..0x000C20 tst.w (a6) ; ble.b $c24 */
            wr8(m, a6, (uint8_t)(rd8(m, a6) - 1u));                /* 0x000C22 subq.b #1,(a6) */
        }
        a6 += 0x0200u;                                             /* 0x000C24 lea.l $200(a6),a6 */
    } while (a6 < 0x0040E162u);                                    /* 0x000C28..0x000C2E cmpa.l #$40e162,a6 ; bcs.b $c1e */

    r->a[6] = rd32(m, r->a[7]);                                    /* 0x000C30 movea.l (a7)+,a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x000C32 rts */
    return 0;
}
