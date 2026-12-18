/* ROM 0x000BEA: decrement active task lock byte for tasks matching arg0. */
#include "kk_auto.h"

int Kk_000BEA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0];
    uint32_t a6 = r->a[6];
    uint16_t target;

    r->a[7] = sp - 8u;                                             /* 0x000BEA movem.l d0/a6,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, a6);

    target = rd16(m, r->a[7] + 0x0Cu);                             /* 0x000BEE move.w $c(a7),d0 */
    d0 = (d0 & 0xFFFF0000u) | target;
    a6 = 0x00408162u;                                              /* 0x000BF2 lea.l $408162.l,a6 */

    do {
        if ((int16_t)rd16(m, a6) > 0) {                            /* 0x000BF8 tst.w (a6) ; 0x000BFA ble.b $c04 */
            if (rd16(m, a6 + 6u) == target)                        /* 0x000BFC cmp.w $6(a6),d0 ; 0x000C00 bne.b $c04 */
                wr8(m, a6, (uint8_t)(rd8(m, a6) - 1u));            /* 0x000C02 subq.b #$1,(a6) */
        }
        a6 += 0x200u;                                              /* 0x000C04 lea.l $200(a6),a6 */
    } while (a6 < 0x0040E162u);                                    /* 0x000C08 cmpa.l #$40e162,a6 ; 0x000C0E bcs.b $bf8 */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x000C10 movem.l (a7)+,d0/a6 */
    r->a[6] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                                             /* 0x000C14 rts */
    return 0;
}
