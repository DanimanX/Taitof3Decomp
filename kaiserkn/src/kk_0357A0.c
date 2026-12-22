/* ROM 0x0357A0: AI handlers 0x0357A0-0x0357C3 (targets of the weight table 0x035D10), ending in 0x0357C4, 0x035D7C */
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

int Kk_0357A0(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x0357B6u: goto L_0357B6;
    default: goto L_0357A0;
    }

L_0357A0:
    if ((uint16_t)r->d[3] < 0x18u) return leave(r, 0x0357C4u);         /* 0x0357A0 cmpi.w #$18, d3; 0x0357A4 bcs.w $357c4 */
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x0357C4u);     /* 0x0357A8 btst.b #$1f, d6; 0x0357AC beq.w $357c4 */
    push_long(m, r, 0x0357B6u);                                        /* 0x0357B0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0357B6:
    if (rd16(m, r->a[3] + 0x5Cu) == 0xCu) return leave(r, 0x035D7Cu);  /* 0x0357B6 cmpi.w #$c, $5c(a3); 0x0357BC beq.w $35d7c */
    goto L_0357A0;                                                     /* 0x0357C0 bra.w $357a0 */
}
