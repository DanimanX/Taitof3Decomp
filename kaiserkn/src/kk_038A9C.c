/* ROM 0x038A9C: AI handlers 0x038A9C-0x038AF7 (targets of the jump table 0x038304), ending in 0x037B98, 0x038A68, 0x038A80 */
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

int Kk_038A9C(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038ACCu: goto L_038ACC;   /* other entry of this span */
    case 0x038ACAu: goto L_038ACA;
    case 0x038AE8u: goto L_038AE8;
    case 0x038AF4u: goto L_038AF4;
    default: goto L_038A9C;
    }

L_038A9C:
    push_long(m, r, 0x038AA2u);                                        /* 0x038A9C jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038AA2 beq.w $38e6c */
    push_long(m, r, 0x038AAAu);                                        /* 0x038AA6 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038AAA andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038A68u);           /* 0x038AAE beq.b $38a68 */
L_038AB0:
    if (rd16(m, r->a[3] + 0x5Cu) != 4u) return leave(r, 0x037B98u);    /* 0x038AB0 cmpi.w #$4, $5c(a3); 0x038AB6 bne.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x44u) return leave(r, 0x038A80u);        /* 0x038ABA cmpi.w #$44, d2; 0x038ABE bls.b $38a80 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038AC0 clr.w $58(a2) */
    push_long(m, r, 0x038ACAu);                                        /* 0x038AC4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038ACA:
    goto L_038AB0;                                                     /* 0x038ACA bra.b $38ab0 */
L_038ACC:
    push_long(m, r, 0x038AD2u);                                        /* 0x038ACC jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x038AD2 beq.w $38e6c */
L_038AD6:
    if ((uint16_t)r->d[2] <= 0x70u) goto L_038AEA;                     /* 0x038AD6 cmpi.w #$70, d2; 0x038ADA bls.b $38aea */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x038ADC move.w #$1, $58(a2) */
    push_long(m, r, 0x038AE8u);                                        /* 0x038AE2 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038AE8:
    goto L_038AD6;                                                     /* 0x038AE8 bra.b $38ad6 */
L_038AEA:
    r->d[0] = set_word(r->d[0], 0x1Du);                                /* 0x038AEA move.w #$1d, d0 */
    push_long(m, r, 0x038AF4u);                                        /* 0x038AEE jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_038AF4:
    return leave(r, 0x037B98u);                                        /* 0x038AF4 bra.w $37b98 */
}
