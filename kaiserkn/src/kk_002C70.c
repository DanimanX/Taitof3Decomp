/* ROM 0x002C70: populate a DMA slot at A0 (caller tail with saved A0/A1 on stack) and return to caller's caller. */
#include "kk_auto.h"

int Kk_002C70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002C70 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Au, rd32(m, sp + 0u));                    /* 0x002C74 move.l (a7),$a(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, sp + 4u));                    /* 0x002C78 move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002C80u);                                  /* 0x002C7E bsr.b $2cae */
    Kk_002CAE(m, r);

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002C80 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002C84 moveq #$0,d1 */
    r->a[7] = sp + 4u;                                             /* 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}
