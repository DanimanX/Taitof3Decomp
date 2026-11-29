/* ROM 0x0A8202: set D0 to 6, test word at A4+0xAC, negate D0 if non-zero, store D0 to A4+0x52 */
#include "ea_auto.h"

int Ea_0A8202(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint16_t val;

    d0 = (d0 & 0xFFFF0000u) | 6u;                         /* 0x0A8202 move.w #$6, d0 */

    val = rd16(m, a4 + 0xACu);                            /* 0x0A8206 tst.w $ac(a4) */
    if (val != 0) {                                       /* 0x0A820A beq.b $a820e */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(-(int16_t)(d0 & 0xFFFFu)); /* 0x0A820C neg.w d0 */
    }

    wr16(m, a4 + 0x52u, (uint16_t)d0);                    /* 0x0A820E move.w d0, $52(a4) */

    r->d[0] = d0;
    r->a[7] = r->a[7] + 4u;                               /* 0x0A8212 rts */
    return 0;
}
