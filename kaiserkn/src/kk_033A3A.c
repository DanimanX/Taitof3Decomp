/* ROM 0x033A3A: AI handlers 0x033A3A-0x033A6B (beq 033A42), ending in 0x0337C8, 0x033AAC, 0x033AD0 */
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

int Kk_033A3A(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033A4Eu: goto L_033A4E;
    default: goto L_033A3A;
    }

L_033A3A:
    r->a[7] = rd32(m, r->a[2] + 0x122u);                               /* 0x033A3A movea.l $122(a2), a7 */
    if ((r->d[6] & 0x4000000u) == 0u) goto L_033A52;                   /* 0x033A3E btst.b #$1a, d6; 0x033A42 beq.b $33a52 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033A44 clr.w $58(a2) */
    push_long(m, r, 0x033A4Eu);                                        /* 0x033A48 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033A4E:
    goto L_033A3A;                                                     /* 0x033A4E bra.w $33a3a */
L_033A52:
    wr16(m, r->a[2] + 0x13Au, 0u);                                     /* 0x033A52 clr.w $13a(a2) */
    push_long(m, r, 0x033A5Cu);                                        /* 0x033A56 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x0337C8u);           /* 0x033A5C beq.w $337c8 */
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x033AD0u);     /* 0x033A60 btst.b #$1f, d6; 0x033A64 beq.w $33ad0 */
    return leave(r, 0x033AACu);                                        /* 0x033A68 bra.w $33aac */
}
