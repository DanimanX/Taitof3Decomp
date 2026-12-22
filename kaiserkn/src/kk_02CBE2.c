/* ROM 0x02CBE2: CPU fighter decision and action handlers. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02CBE2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0002CBF8u: goto L_02CBF8;
    default: goto L_02CBE2;
    }

L_02CBE2:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0002C068u);             /* 0x02CBE2 tst.l d6; 0x02CBE4 bpl.w $2c068 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x02CBE8 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x02CBEC move.b #$ff, $67(a2) */
    push_long(m, r, 0x0002CBF8u);                                        /* 0x02CBF2 jsr $2a8a2.l */
    return leave(r, 0x0002A8A2u);
L_02CBF8:
    goto L_02CBE2;                                                     /* 0x02CBF8 bra.b $2cbe2 */
}
