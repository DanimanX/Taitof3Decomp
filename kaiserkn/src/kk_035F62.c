/* ROM 0x035F62: AI handlers 0x035F62-0x035F7F (reached by call 0x035F62), ending in 0x0337C8 */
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

int Kk_035F62(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x035F72u: goto L_035F72;
    default: goto L_035F62;
    }

L_035F62:
    push_long(m, r, 0x035F68u);                                        /* 0x035F62 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x035F68 clr.w $58(a2) */
    push_long(m, r, 0x035F72u);                                        /* 0x035F6C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_035F72:
    if (rd16(m, r->a[3] + 0x5Cu) == 5u) goto L_035F62;                 /* 0x035F72 cmpi.w #$5, $5c(a3); 0x035F78 beq.w $35f62 */
    return leave(r, 0x0337C8u);                                        /* 0x035F7C bra.w $337c8 */
}
