/* ROM 0x032F1C: task segment; while A2+0x138 != 0 and D6 bit 29 is set, call 0x02A770, clear A2+0x58, and yield via 0x02A8A2; otherwise jump to 0x030FBC (reset SP from A2+0x122 and yield via 0x02A8A2 when D7 bit 26/29/31 is set). */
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

int Kk_032F1C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032F3Cu: goto L_032F3C;
    default: goto L_032F1C;
    }

L_032F1C:
    if (rd16(m, r->a[2] + 0x138u) == 0u) { r->pc = 0x030FBCu; return Kk_030FBC(m, r); } /* 0x032F1C tst.w $138(a2); 0x032F20 beq.w $30fbc */
    if ((r->d[6] & 0x20000000u) == 0u) { r->pc = 0x030FBCu; return Kk_030FBC(m, r); } /* 0x032F24 btst.b #$1d, d6; 0x032F28 beq.w $30fbc */
    push_long(m, r, 0x032F32u);                                        /* 0x032F2C jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x032F32 clr.w $58(a2) */
    push_long(m, r, 0x032F3Cu);                                        /* 0x032F36 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032F3C:
    goto L_032F1C;                                                     /* 0x032F3C bra.w $32f1c */
}
