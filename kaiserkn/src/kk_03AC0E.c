/* ROM 0x03AC0E: AI handlers 0x03AC0E-0x03AC95 (reached by call 0x03AA94), ending in 0x02A9E0, 0x03A03E, 0x03A640 */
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

/* ROM 0x02AA22 up to its first yield: action D0.w to A2+0x58, 8-frame counter in D1. */
static int s_02AA22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x58u, (uint16_t)r->d[0]);                       /* 0x02AA22 move.w d0, $58(a2) */
    r->d[1] = 7u;                                                      /* 0x02AA26 moveq #$8, d1; 0x02AA28 subq.w #$1, d1 */
    push_long(m, r, 0x02AA32u);                                        /* 0x02AA2E jsr $2a8a2(pc) */
    return yield_02A8A2(m, r);
}

int Kk_03AC0E(const f3mem_t *m, f3regs_t *r)
{
    switch (r->pc) {
    case 0x03AC42u: goto L_03AC42;
    case 0x03AC54u: goto L_03AC54;
    case 0x03AC82u: goto L_03AC82;
    default: goto L_03AC0E;
    }

L_03AC0E:
    push_long(m, r, 0x03AC14u);                                        /* 0x03AC0E jsr $2add8.l */
    if (Kk_02ADD8(m, r) < 0) return -1;
    r->d[4] = set_word(r->d[4], (uint16_t)r->d[0]);                    /* 0x03AC14 move.w d0, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[0]);                    /* 0x03AC16 move.w d0, d5 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] + 8u));             /* 0x03AC18 addq.w #$8, d4 */
    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 4u));             /* 0x03AC1A addq.w #$4, d5 */
L_03AC1C:
    push_long(m, r, 0x03AC22u);                                        /* 0x03AC1C jsr $2acb4.l */
    if (Kk_02ACB4(m, r) < 0) return -1;
    if ((uint16_t)r->d[0] > 0x1000u) return leave(r, 0x03A03Eu);       /* 0x03AC22 cmpi.w #$1000, d0; 0x03AC26 bhi.w $3a03e */
    if ((uint16_t)r->d[0] <= (uint16_t)r->d[5]) return leave(r, 0x03AAF8u); /* 0x03AC2A cmp.w d5, d0; 0x03AC2C bls.w $3aaf8 */
    if ((uint16_t)r->d[0] <= (uint16_t)r->d[4]) goto L_03AC44;         /* 0x03AC30 cmp.w d4, d0; 0x03AC32 bls.w $3ac44 */
    push_long(m, r, 0x03AC3Cu);                                        /* 0x03AC36 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    push_long(m, r, 0x03AC42u);                                        /* 0x03AC3C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AC42:
    goto L_03AC1C;                                                     /* 0x03AC42 bra.b $3ac1c */
L_03AC44:
    push_long(m, r, 0x03AC48u);                                        /* 0x03AC44 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x03AC48 andi.w #$1, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 4u));             /* 0x03AC4C addq.w #$4, d0 */
    push_long(m, r, 0x03AC54u);                                        /* 0x03AC4E jsr $2aa22.l */
    return s_02AA22(m, r);
L_03AC54:
    if ((int16_t)rd16(m, r->a[2] + 0x3Cu) < 0) {                       /* 0x03AC54 tst.w $3c(a2); 0x03AC58 bpl.b $3ac7c */
        if (rd16(m, r->a[2] + 8u) > 0x4Cu) {                           /* 0x03AC5A cmpi.w #$4c, $8(a2); 0x03AC60 bls.b $3ac70 */
            if ((uint16_t)r->d[2] > 0x80u) goto L_03AC7C;              /* 0x03AC62 cmpi.w #$80, d2; 0x03AC66 bhi.b $3ac7c */
            if (rd16(m, r->a[3] + 0x5Cu) == 1u) goto L_03AC7C;         /* 0x03AC68 cmpi.w #$1, $5c(a3); 0x03AC6E beq.b $3ac7c */
        }
        if ((r->d[6] & 0x20000000u) != 0u) goto L_03AC8C;              /* 0x03AC70 btst.b #$1d, d6; 0x03AC74 bne.b $3ac8c */
        if ((uint16_t)r->d[2] > 0x88u) return leave(r, 0x03AC9Eu);     /* 0x03AC76 cmpi.w #$88, d2; 0x03AC7A bhi.b $3ac9e */
    }
L_03AC7C:
    push_long(m, r, 0x03AC82u);                                        /* 0x03AC7C jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AC82:
    if ((r->d[7] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03AC82 btst.b #$1f, d7; 0x03AC86 beq.w $3a03e */
    goto L_03AC54;                                                     /* 0x03AC8A bra.b $3ac54 */
L_03AC8C:
    r->d[0] = set_word(r->d[0], 0x2Cu);                                /* 0x03AC8C move.w #$2c, d0 */
    return leave(r, 0x02A9E0u);                                        /* 0x03AC90 jmp $2a9e0.l */
}
