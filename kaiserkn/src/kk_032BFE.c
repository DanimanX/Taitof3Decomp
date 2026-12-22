/* ROM 0x032BFE: AI hold loop: request action 0x1C in A2+0x58 and yield a frame through 0x02A8A2 (then repeat while D6 bit 29 is set, else go to 0x032B90). */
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

int Kk_032BFE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x032C0Au: goto L_032C0A;
    default: goto L_032BFE;
    }

L_032BFE:
    wr16(m, r->a[2] + 0x58u, 0x1Cu);                                   /* 0x032BFE move.w #$1c, $58(a2) */
    push_long(m, r, 0x032C0Au);                                        /* 0x032C04 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_032C0A:
    if ((r->sr & 4u) != 0u) return leave(r, 0x032B90u);                /* 0x032C0A beq.w $32b90 */
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x032B90u);     /* 0x032C0E btst.b #$1d, d6; 0x032C12 beq.w $32b90 */
    goto L_032BFE;                                                     /* 0x032C16 bra.w $32bfe */
}
