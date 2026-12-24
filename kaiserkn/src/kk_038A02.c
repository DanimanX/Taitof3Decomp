/* ROM 0x038A02: check AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x038E7C and exit to 0x037B98, else roll PRNG and exit to 0x037B98 if D6 bit 29 is clear. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_038A02(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038A30u: goto L_038A30;
    case 0x038A2Eu: goto L_038A2E;
    case 0x038A4Au: goto L_038A4A;
    default: goto L_038A02;
    }

L_038A02:
    push_long(m, r, 0x038A08u);                                        /* 0x038A02 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) goto L_038E6C;                        /* 0x038A08 beq.w $38e6c */
    push_long(m, r, 0x038A10u);                                        /* 0x038A0C jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 3u));             /* 0x038A10 andi.w #$3, d0 */
    if ((uint16_t)r->d[0] == 0u) goto L_038A30;                        /* 0x038A14 beq.b $38a30 */
L_038A16:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x037B98u);     /* 0x038A16 btst.b #$1d, d6; 0x038A1A beq.w $37b98 */
    push_long(m, r, 0x038A24u);                                        /* 0x038A1E jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038A24 clr.w $58(a2) */
    push_long(m, r, 0x038A2Eu);                                        /* 0x038A28 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_038A2E:
    goto L_038A16;                                                     /* 0x038A2E bra.b $38a16 */
L_038A30:
    if ((r->d[6] & 0x20000000u) == 0u) return leave(r, 0x037B98u);     /* 0x038A30 btst.b #$1d, d6; 0x038A34 beq.w $37b98 */
    push_long(m, r, 0x038A3Eu);                                        /* 0x038A38 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0x1Bu);                                   /* 0x038A3E move.w #$1b, $58(a2) */
    push_long(m, r, 0x038A4Au);                                        /* 0x038A44 jsr $2a8a2.l */
    return leave(r, 0x02A8A2u);
L_038A4A:
    goto L_038A30;                                                     /* 0x038A4A bra.b $38a30 */
L_038E6C:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x13BCu));           /* 0x038E6C move.w $13bc(a5), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + r->d[0]));        /* 0x038E70 add.w d0, d0 */
    wr16(m, r->a[2] + 0x11Eu, rd16(m, 0x038E7Cu + (uint32_t)(int16_t)r->d[0])); /* 0x038E72 move.w $38e7c(pc, d0.w), $11e(a2) */
    return leave(r, 0x037B98u);                                        /* 0x038E78 bra.w $37b98 */
}
