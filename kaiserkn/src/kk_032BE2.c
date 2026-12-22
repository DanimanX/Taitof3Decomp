/* ROM 0x032BE2: AI hold loop: request action 0x1B in A2+0x58 and yield a frame through 0x02A8A2 (then repeat while D6 bit 29 is set, else go to 0x032B90). */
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

int Kk_032BE2(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032BEEu: goto L_032BEE;
    default: goto L_032BE2;
    }

L_032BE2:
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x032BE2 move.w #$1b, $58(a2) */
    push_long(m, r, 0x032BEEu);                                        /* 0x032BE8 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032BEE:
    if ((r->sr & 4u) != 0u) return leave(r, 0x032B90u);                /* 0x032BEE beq.w $32b90 */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x032B90u);     /* 0x032BF2 btst.b #$1d, d6; 0x032BF6 beq.w $32b90 */
    goto L_032BE2;                                                     /* 0x032BFA bra.w $32be2 */
}
