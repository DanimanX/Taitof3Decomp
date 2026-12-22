/* ROM 0x03ADCE: AI wait/hitstun loop; jumps to 0x03A03E if D6 bit 31 is 0, else clears A2+0x58, calls Kk_02A770, and yields 1 frame via 0x02A8A2 (jsr $A86). */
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

int Kk_03ADCE(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03ADE6u: goto L_03ADE6;
    default: goto L_03ADCE;
    }

L_03ADCE:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03ADCE btst.b #$1f, d6; 0x03ADD2 beq.w $3a03e */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03ADD6 clr.w $58(a2) */
    push_long(m, r, 0x03ADE0u);                                        /* 0x03ADDA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03ADE6u);                                        /* 0x03ADE0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03ADE6:
    goto L_03ADCE;                                                     /* 0x03ADE6 bra.b $3adce */
}
