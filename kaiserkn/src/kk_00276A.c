/* ROM 0x00276A: zero 8 structs of 0x19A bytes each starting at A5-0x1E30 */
#include "kk_auto.h"

int Kk_00276A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1E30u;   /* 0x00276A lea.l -$1e30(a5), a0 */
    int d0;

    for (d0 = 7; d0 >= 0; d0--) { /* 0x00277A dbra d0, $2770 */
        wr32(m, a0, 0u);          /* 0x002770 clr.l (a0) */
        wr16(m, a0 + 4u, 0u);     /* 0x002772 clr.w $4(a0) */
        a0 += 0x19A;              /* 0x002776 lea.l $19a(a0), a0 */
    }

    r->d[0] = 0x0000FFFFu;        /* 0x00276E moveq #$7, d0 → dbra leaves 0xFFFF */
    r->a[0] = a0;                 /* A0 = final value after loop */
    r->a[7] = r->a[7] + 4u;       /* 0x00277E rts */
    return 0;
}
