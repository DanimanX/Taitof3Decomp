/* ROM 0x03874E: AI handlers 0x03874E-0x038765 (targets of the weight table 0x038642), ending in 0x037B98 */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

/* 0x02A8A2 up to its jsr $A86.w: give the frame back to the scheduler */
static int yield_02A8A2(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 1u);                                           /* 0x02A8A2 move.w #$1, -(a7) */
    push_long(m, r, 0x02A8AAu);                                    /* 0x02A8A6 jsr $a86.w */
    return leave(r, 0x000A86u);
}

int Kk_03874E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038764u: goto L_038764;
    default: goto L_03874E;
    }

L_03874E:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x037B98u);             /* 0x03874E tst.l d6; 0x038750 bpl.w $37b98 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038754 clr.w $58(a2) */
    wr8(m, r->a[2] + 0x67u, 0xFFu);                                    /* 0x038758 move.b #$ff, $67(a2) */
    push_long(m, r, 0x038764u);                                        /* 0x03875E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038764:
    goto L_03874E;                                                     /* 0x038764 bra.b $3874e */
}
