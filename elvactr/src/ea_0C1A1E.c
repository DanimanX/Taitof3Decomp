/* ROM 0x0C1A1E: refresh the "carried" word pair at A4+0x48/0x4A from the
 * object whose pointer sits in A4+0x42 (fields +4, +0x18, +0x1A), dropping the
 * pointer and clearing the pair when the pointer is non-positive, the object's
 * +4 word is zero, its +0x18|+0x1A word is zero, or A4+0x86 is negative. */
#include "ea_auto.h"

int Ea_0C1A1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0 = r->a[0];
    uint32_t d0 = rd32(m, a4 + 0x42u);              /* 0x0C1A1E move.l $42(A4),D0 */

    if ((int32_t)d0 <= 0)                           /* 0x0C1A22 ble.s 0C1A4C */
        goto clear;

    a0 = d0;                                        /* 0x0C1A24 movea.l D0,A0 */
    if (rd16(m, a0 + 0x04u) == 0)                   /* 0x0C1A26 tst.w $4(A0) */
        goto drop;                                  /* 0x0C1A2A beq.s 0C1A48 */

    d0 = set_word(d0, rd16(m, a0 + 0x18u));         /* 0x0C1A2C move.w $18(A0),D0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a0 + 0x18u) |
                                 rd16(m, a0 + 0x1Au))); /* 0x0C1A30 or.w $1a(A0),D0 */
    if ((uint16_t)d0 == 0)                          /* 0x0C1A34 beq.s 0C1A48 */
        goto drop;

    wr16(m, a4 + 0x48u, rd16(m, a0 + 0x18u));       /* 0x0C1A36 */
    wr16(m, a4 + 0x4Au, rd16(m, a0 + 0x1Au));       /* 0x0C1A3C */
    if ((int16_t)rd16(m, a4 + 0x86u) >= 0)          /* 0x0C1A42 tst.w $86(A4) */
        goto done;                                  /* 0x0C1A46 bpl.s 0C1A54 */

drop:                                               /* 0x0C1A48 clr.l $42(A4) */
    wr32(m, a4 + 0x42u, 0u);

clear:                                              /* 0x0C1A4C */
    wr16(m, a4 + 0x48u, 0u);
    wr16(m, a4 + 0x4Au, 0u);                        /* 0x0C1A50 */

done:                                               /* 0x0C1A54 rts */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;
    return 0;
}
