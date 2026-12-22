/* ROM 0x0351A6: set D1.w to 0xC0, decrement to 0xBF, clear A2+0x58, call Kk_02A770, and yield 1 frame via 0x02A8A2 (jsr $A86). */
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

int Kk_0351A6(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0351C2u: goto L_0351C2;
    default: goto L_0351A6;
    }

L_0351A6:
    r->d[1] = set_word(r->d[1], 0xC0u);                                /* 0x0351A6 move.w #$c0, d1 */
L_0351AA:
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] - 1u));             /* 0x0351AA subq.w #$1, d1 */
    if ((uint16_t)r->d[1] == 0u) return leave(r, 0x0337C8u);           /* 0x0351AC tst.w d1; 0x0351AE beq.w $337c8 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x0351B2 clr.w $58(a2) */
    push_long(m, r, 0x0351BCu);                                        /* 0x0351B6 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x0351C2u);                                        /* 0x0351BC jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0351C2:
    if ((r->d[6] & 0x20000000u) == 0u) goto L_0351AA;                  /* 0x0351C2 btst.b #$1d, d6; 0x0351C6 beq.w $351aa */
    return leave(r, 0x0337C8u);                                        /* 0x0351CA bra.w $337c8 */
}
