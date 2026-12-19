/* ROM 0x0028E2: scan 8 longs starting at A5-0x1E30 (stride 0x19A) for a non-zero entry;
 * leave A1 pointing at the first non-zero slot (or past the last if all zero). */
#include "kk_auto.h"

int Kk_0028E2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 - 0x1E30u;   /* 0x0028E2 lea.l -$1e30(a5), a1 */
    int d1 = 7;                   /* 0x0028E6 moveq #$7, d1 */

    /* Loop: 0x0028E8 tst.l (a1) / 0x0028EA beq.b $28F4 / 0x0028EC lea.l $19A(a1), a1 / 0x0028F0 dbra d1, $28E8 */
    for (;;) {
        if (rd32(m, a1) == 0)     /* 0x0028E8 tst.l (a1) — beq taken when zero */
            break;                /* 0x0028EA beq.b $28F4 */
        a1 += 0x19A;              /* 0x0028EC lea.l $19A(a1), a1 */
        d1--;                     /* 0x0028F0 dbra d1, $28E8 */
        if (d1 < 0)
            break;
    }

    r->a[1] = a1;
    r->d[1] = (uint32_t)(int32_t)(d1 & 0xFF);  /* dbra leaves D1 as sign-extended byte */
    r->a[7] = r->a[7] + 4u;       /* 0x0028F4 rts */
    return 0;
}
