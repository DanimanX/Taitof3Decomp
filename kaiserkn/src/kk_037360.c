/* ROM 0x037360: if D6 >= 0 exit to 0x0367D6; else clear A2+0x58, call Kk_02A770, and yield via 0x02A8A2 (0x000A86). */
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

int Kk_037360(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x037376u: goto L_037376;
    default: goto L_037360;
    }

L_037360:
    if ((int32_t)r->d[6] >= 0) return leave(r, 0x0367D6u);             /* 0x037360 tst.l d6; 0x037362 bpl.w $367d6 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x037366 clr.w $58(a2) */
    push_long(m, r, 0x037370u);                                        /* 0x03736A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x037376u);                                        /* 0x037370 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_037376:
    goto L_037360;                                                     /* 0x037376 bra.b $37360 */
}
