/* ROM 0x038966: AI handlers 0x038966-0x038A01 (targets of the jump table 0x038304), ending in 0x037B98, 0x038E6C */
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

int Kk_038966(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x038992u: goto L_038992;
    case 0x0389A2u: goto L_0389A2;
    case 0x0389CEu: goto L_0389CE;
    case 0x0389F0u: goto L_0389F0;
    case 0x0389FEu: goto L_0389FE;
    default: goto L_038966;
    }

L_038966:
    push_long(m, r, 0x03896Cu);                                        /* 0x038966 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] == 0u) return leave(r, 0x038E6Cu);           /* 0x03896C beq.w $38e6c */
    push_long(m, r, 0x038976u);                                        /* 0x038970 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
L_038976:
    if (rd16(m, r->a[3] + 0x5Cu) != 2u) return leave(r, 0x037B98u);    /* 0x038976 cmpi.w #$2, $5c(a3); 0x03897C bne.w $37b98 */
    if ((uint16_t)r->d[2] <= 0x3Eu) goto L_038994;                     /* 0x038980 cmpi.w #$3e, d2; 0x038984 bls.b $38994 */
    wr16(m, r->a[2] + 0x58u, 1u);                                      /* 0x038986 move.w #$1, $58(a2) */
    push_long(m, r, 0x038992u);                                        /* 0x03898C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_038992:
    goto L_038976;                                                     /* 0x038992 bra.b $38976 */
L_038994:
    if ((int32_t)r->d[6] >= 0) goto L_0389A4;                          /* 0x038994 tst.l d6; 0x038996 bpl.b $389a4 */
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x038998 clr.w $58(a2) */
    push_long(m, r, 0x0389A2u);                                        /* 0x03899C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_0389A2:
    goto L_038994;                                                     /* 0x0389A2 bra.b $38994 */
L_0389A4:
    if ((int8_t)rd8(m, r->a[5] + 0x1398u) > 0) goto L_0389D2;          /* 0x0389A4 tst.b $1398(a5); 0x0389A8 bgt.b $389d2 */
    if (rd16(m, r->a[5] + 0x13A6u) == 1u) goto L_0389D2;               /* 0x0389AA cmpi.w #$1, $13a6(a5); 0x0389B0 beq.b $389d2 */
    if ((int16_t)rd16(m, r->a[2] + 0x60u) > 0x22) goto L_0389D2;       /* 0x0389B2 cmpi.w #$22, $60(a2); 0x0389B8 bgt.b $389d2 */
    push_long(m, r, 0x0389BEu);                                        /* 0x0389BA jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0xFu));           /* 0x0389BE andi.w #$f, d0 */
    if ((uint16_t)r->d[0] != 0u) goto L_0389D2;                        /* 0x0389C2 bne.b $389d2 */
    r->d[0] = set_word(r->d[0], 0x42u);                                /* 0x0389C4 move.w #$42, d0 */
    push_long(m, r, 0x0389CEu);                                        /* 0x0389C8 jsr $2a96a.l */
    r->pc = 0x02A96Au;
    if (Kk_02A96A(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0389CE:
    return leave(r, 0x037B98u);                                        /* 0x0389CE bra.w $37b98 */
L_0389D2:
    r->d[0] = 0u;                                                      /* 0x0389D2 moveq #$0, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFBu;                         /* 0x0389D4 move.b #$fb, d0 */
    if ((rd8(m, r->a[2] + 0xCu) & 0x1u) != 0u) {                       /* 0x0389D8 btst.b #$0, $c(a2); 0x0389DE beq.b $389e4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xF7u;                     /* 0x0389E0 move.b #$f7, d0 */
    }
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                       /* 0x0389E4 swap d0 */
    r->d[0] = set_word(r->d[0], 9u);                                   /* 0x0389E6 move.w #$9, d0 */
    push_long(m, r, 0x0389F0u);                                        /* 0x0389EA jsr $2a902.l */
    r->pc = 0x02A902u;
    if (Kk_02A902(m, r) < 0) return -1;
    if (r->pc == 0x000A86u) return 0;
    r->sr = (uint16_t)(r->d[0] == 0u ? 4u : (r->d[0] >> 28) & 8u);
L_0389F0:
    if ((r->sr & 4u) != 0u) return leave(r, 0x037B98u);                /* 0x0389F0 beq.w $37b98 */
    r->d[0] = set_word(r->d[0], 6u);                                   /* 0x0389F4 move.w #$6, d0 */
    push_long(m, r, 0x0389FEu);                                        /* 0x0389F8 jsr $2aa3c.l */
    return leave(r, 0x02AA3Cu);
L_0389FE:
    return leave(r, 0x037B98u);                                        /* 0x0389FE bra.w $37b98 */
}
