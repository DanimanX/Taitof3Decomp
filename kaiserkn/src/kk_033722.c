/* ROM 0x033722: block up to 0xC0 frames until the opponent is inside the box A0+2/A0+4, then action (A0); 0x0336B6 uses the box 0x031F4C */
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

int Kk_033722(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03374Cu: goto L_03374C;
    case 0x0336B6u: goto L_0336B6;   /* other entry of this span */
    case 0x033736u: goto L_033736;
    case 0x033754u: goto L_033754;
    default: goto L_033722;
    }

L_0336B6:
    r->a[0] = 0x031F4Cu;                                               /* 0x0336B6 lea.l $31f4c.l, a0 */
    goto L_033722;                                                     /* 0x0336BC bra.w $33722 */
L_033722:
    r->d[4] = set_word(r->d[4], 0xC0u);                                /* 0x033722 move.w #$c0, d4 */
L_033726:
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033726 clr.w $58(a2) */
    push_long(m, r, 0x033730u);                                        /* 0x03372A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x033736u);                                        /* 0x033730 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033736:
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));             /* 0x033736 subq.w #$1, d4 */
    if ((uint16_t)r->d[4] == 0u) return leave(r, 0x030FBCu);           /* 0x033738 beq.w $30fbc */
    if ((uint16_t)r->d[2] > rd16(m, r->a[0] + 2u)) goto L_033726;      /* 0x03373C cmp.w $2(a0), d2; 0x033740 bhi.w $33726 */
    if ((uint16_t)r->d[3] > rd16(m, r->a[0] + 4u)) goto L_033726;      /* 0x033744 cmp.w $4(a0), d3; 0x033748 bhi.w $33726 */
L_03374C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[0]));                     /* 0x03374C move.w (a0), d0 */
    push_long(m, r, 0x033754u);                                        /* 0x03374E jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_033754:
    wr16(m, r->a[2] + 0x138u, 0u);                                     /* 0x033754 clr.w $138(a2) */
    return leave(r, 0x030FBCu);                                        /* 0x033758 bra.w $30fbc */
}
