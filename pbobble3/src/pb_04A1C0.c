/* ROM 0x04A1C0: initialize struct at arg1 (C(A6)) with pointer arg0 (8(A6)), initial word *(arg0), and zero word at +2. */
#include "pb_auto.h"

int Pb_04A1C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0, a1;

    wr32(m, a6, r->a[6]);                           /* 0x04A1C0 link.w a6,#$0 */
    r->a[6] = a6;
    r->a[7] = a6 - 8u;                              /* 0x04A1C4 movem.l a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->a[0]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    a0 = rd32(m, a6 + 0x0Cu);                       /* 0x04A1C8 movea.l $c(a6),a0 */
    a1 = rd32(m, a6 + 0x08u);                       /* 0x04A1CC movea.l $8(a6),a1 */
    wr32(m, a0 + 4u, a1);                           /* 0x04A1D0 move.l a1,$4(a0) */
    wr16(m, a0, rd16(m, a1));                       /* 0x04A1D4 move.w (a1),(a0) */
    wr16(m, a0 + 2u, 0u);                           /* 0x04A1D6 clr.w $2(a0) */

    r->a[0] = rd32(m, r->a[7] + 0u);                /* 0x04A1DA movem.l (a7)+,a0-a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = a6;                                   /* 0x04A1DE unlk a6 */
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;                              /* 0x04A1E0 rts */
    return 0;
}
