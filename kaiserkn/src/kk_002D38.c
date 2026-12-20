/* ROM 0x002D38: populate a DMA slot at A0 (mid-function tail from callers with saved A0/A1 on stack), assign sequence id via Kk_002CAE, and return to caller's caller. */
#include "kk_auto.h"

int Kk_002D38(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    wr32(m, r->a[0] + 6u, r->d[0]);                                /* 0x002D38 move.l d0,$6(a0) */
    wr32(m, r->a[0] + 0x0Eu, rd32(m, sp + 4u));                    /* 0x002D3C move.l $4(a7),$e(a0) */

    push_long(m, r, 0x00002D46u);                                  /* 0x002D42 jsr $2cae(pc) */
    if (Kk_002CAE(m, r) != 0) {
        return -1;
    }

    wr32(m, r->a[0] - 4u, r->a[1]);                                /* 0x002D46 move.l a1,-$4(a0) */
    r->d[1] = 0u;                                                  /* 0x002D4A moveq #$0,d1 */
    r->a[7] = sp + 4u;                                             /* 0x002D4C bra.w $2c86 ; 0x002C86 addq.w #$4,a7 */
    r->a[1] = rd32(m, r->a[7]);                                    /* 0x002C88 movea.l (a7)+,a1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x002C8A rts */
    return 0;
}
