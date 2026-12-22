/* ROM 0x033AAC: AI handlers 0x033AAC-0x033ADB (bra 033A68), ending in 0x0337C8, 0x033ADC */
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

int Kk_033AAC(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x033AD0u: goto L_033AD0;   /* other entry of this span */
    case 0x033AC0u: goto L_033AC0;
    default: goto L_033AAC;
    }

L_033AAC:
    r->d[1] = set_word(r->d[1], 0x3Cu);                                /* 0x033AAC move.w #$3c, d1 */
L_033AB0:
    push_long(m, r, 0x033AB6u);                                        /* 0x033AB0 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x033AB6 clr.w $58(a2) */
    push_long(m, r, 0x033AC0u);                                        /* 0x033ABA jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_033AC0:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x0337C8u);     /* 0x033AC0 btst.b #$1f, d6; 0x033AC4 beq.w $337c8 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u));   /* 0x033AC8 dbra d1, $33ab0 */
    if ((uint16_t)r->d[1] != 0xFFFFu) goto L_033AB0;                   /* 0x033AC8 dbra d1, $33ab0 */
    return leave(r, 0x0337C8u);                                        /* 0x033ACC bra.w $337c8 */
L_033AD0:
    if ((uint16_t)r->d[2] > 0x68u) return leave(r, 0x0337C8u);         /* 0x033AD0 cmpi.w #$68, d2; 0x033AD4 bhi.w $337c8 */
    return leave(r, 0x033ADCu);                                        /* 0x033AD8 bra.w $33adc */
}
