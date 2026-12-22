/* ROM 0x03AE5E: AI handlers 0x03AE5E-0x03AFC9 (reached by bgt 0x03AE04), ending in 0x02A96A, 0x02AA50, 0x03A03E */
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

int Kk_03AE5E(const f3mem_t *m, f3regs_t *r)
{
    int borrow;

    switch (r->pc) {
    case 0x03AEC4u: goto L_03AEC4;   /* other entry of this span */
    case 0x03AF24u: goto L_03AF24;   /* other entry of this span */
    case 0x03AF84u: goto L_03AF84;   /* other entry of this span */
    case 0x03AFC0u: goto L_03AFC0;   /* other entry of this span */
    case 0x03AE84u: goto L_03AE84;
    case 0x03AE8Eu: goto L_03AE8E;
    case 0x03AEEAu: goto L_03AEEA;
    case 0x03AEF4u: goto L_03AEF4;
    case 0x03AF4Au: goto L_03AF4A;
    case 0x03AF54u: goto L_03AF54;
    case 0x03AFA6u: goto L_03AFA6;
    case 0x03AFACu: goto L_03AFAC;
    case 0x03AFBCu: goto L_03AFBC;
    default: goto L_03AE5E;
    }

L_03AE5E:
    if (rd16(m, r->a[3] + 0x56u) == 0xAu) {                            /* 0x03AE5E cmpi.w #$a, $56(a3); 0x03AE64 bne.b $3ae72 */
        push_long(m, r, 0x03AE6Au);                                    /* 0x03AE66 jsr $1ffa.w */
        if (Kk_001FFA(m, r) < 0) return -1;
        borrow = (uint16_t)r->d[0] < 0xAAAAu;                          /* 0x03AE6A subi.w #$aaaa, d0 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0xAAAAu));
        if (borrow) return leave(r, 0x03A636u);                        /* 0x03AE6E bcs.w $3a636 */
    }
L_03AE72:
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) <= 0) goto L_03AE86;         /* 0x03AE72 tst.l $3c(a3); 0x03AE76 ble.b $3ae86 */
    if ((uint16_t)r->d[3] > 0x26u) goto L_03AE86;                      /* 0x03AE78 cmpi.w #$26, d3; 0x03AE7C bhi.b $3ae86 */
    push_long(m, r, 0x03AE84u);                                        /* 0x03AE7E jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AE84:
    goto L_03AE72;                                                     /* 0x03AE84 bra.b $3ae72 */
L_03AE86:
    r->d[0] = 4u;                                                      /* 0x03AE86 moveq #$4, d0 */
    push_long(m, r, 0x03AE8Eu);                                        /* 0x03AE88 jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03AE8E:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                    /* 0x03AE8E move.w d0, d1 */
    push_long(m, r, 0x03AE94u);                                        /* 0x03AE90 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    borrow = (uint16_t)r->d[0] < 0x5555u;                              /* 0x03AE94 subi.w #$5555, d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 0x5555u));
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (borrow ? 0xFFu : 0u);         /* 0x03AE98 scs.b d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 1u));             /* 0x03AE9A andi.w #$1, d0 */
    if ((uint16_t)r->d[1] > 0x58u) {                                   /* 0x03AE9E cmpi.w #$58, d1; 0x03AEA2 bls.b $3aeae */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u));         /* 0x03AEA4 addq.w #$2, d0 */
        if ((uint16_t)r->d[1] > 0x80u) {                               /* 0x03AEA6 cmpi.w #$80, d1; 0x03AEAA bls.b $3aeae */
            r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 2u));     /* 0x03AEAC addq.w #$2, d0 */
        }
    }
    r->d[1] = rd32(m, 0x03AE32u + (uint32_t)(int16_t)r->d[0] * 8u);    /* 0x03AEAE move.l $3ae32(pc, d0.w), d1 */
    /* DATA 0x03AE2E-0x03AE5D: table of 6 entries of two longwords read by 0x03AEAE and 0x03AEB2 */
    r->d[0] = rd32(m, 0x03AE2Eu + (uint32_t)(int16_t)r->d[0] * 8u);    /* 0x03AEB2 move.l $ff7a(a16, d0.w * 8), d0 */
    wr8(m, r->a[2] + 0x67u, 0xFBu);                                    /* 0x03AEB8 move.b #$fb, $67(a2) */
    return leave(r, 0x02AA50u);                                        /* 0x03AEBE jmp $2aa50.l */
L_03AEC4:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03AEC4 btst.b #$1f, d6; 0x03AEC8 beq.w $3a03e */
    if ((r->d[6] & 0x20000000u) != 0u) return leave(r, 0x03A03Eu);     /* 0x03AECC btst.b #$1d, d6; 0x03AED0 bne.w $3a03e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03AEEC;          /* 0x03AED4 tst.l $3c(a3); 0x03AED8 bmi.b $3aeec */
L_03AEDA:
    push_long(m, r, 0x03AEE0u);                                        /* 0x03AEDA jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03AEE0 clr.w $58(a2) */
    push_long(m, r, 0x03AEEAu);                                        /* 0x03AEE4 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AEEA:
    goto L_03AEC4;                                                     /* 0x03AEEA bra.b $3aec4 */
L_03AEEC:
    r->d[0] = 6u;                                                      /* 0x03AEEC moveq #$6, d0 */
    push_long(m, r, 0x03AEF4u);                                        /* 0x03AEEE jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03AEF4:
    if ((uint16_t)r->d[0] > 0x5Au) {                                   /* 0x03AEF4 cmpi.w #$5a, d0; 0x03AEF8 bls.w $3af10 */
        if ((int16_t)r->d[1] < 0x18) goto L_03AEDA;                    /* 0x03AEFC cmpi.w #$18, d1; 0x03AF00 blt.b $3aeda */
        if ((int16_t)r->d[1] > 0x40) goto L_03AEDA;                    /* 0x03AF02 cmpi.w #$40, d1; 0x03AF06 bgt.b $3aeda */
        r->d[0] = 0xBu;                                                /* 0x03AF08 moveq #$b, d0 */
        return leave(r, 0x02A96Au);                                    /* 0x03AF0A jmp $2a96a.l */
    }
    if ((int16_t)r->d[1] < 0x18) goto L_03AEDA;                        /* 0x03AF10 cmpi.w #$18, d1; 0x03AF14 blt.b $3aeda */
    if ((int16_t)r->d[1] > 0x48) goto L_03AEDA;                        /* 0x03AF16 cmpi.w #$48, d1; 0x03AF1A bgt.b $3aeda */
    r->d[0] = 9u;                                                      /* 0x03AF1C moveq #$9, d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03AF1E jmp $2a96a.l */
L_03AF24:
    if ((r->d[6] & 0x80000000u) == 0u) return leave(r, 0x03A03Eu);     /* 0x03AF24 btst.b #$1f, d6; 0x03AF28 beq.w $3a03e */
    if ((r->d[6] & 0x20000000u) != 0u) return leave(r, 0x03A03Eu);     /* 0x03AF2C btst.b #$1d, d6; 0x03AF30 bne.w $3a03e */
    if ((int32_t)rd32(m, r->a[3] + 0x3Cu) < 0) goto L_03AF4C;          /* 0x03AF34 tst.l $3c(a3); 0x03AF38 bmi.b $3af4c */
L_03AF3A:
    push_long(m, r, 0x03AF40u);                                        /* 0x03AF3A jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03AF40 clr.w $58(a2) */
    push_long(m, r, 0x03AF4Au);                                        /* 0x03AF44 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AF4A:
    goto L_03AF24;                                                     /* 0x03AF4A bra.b $3af24 */
L_03AF4C:
    r->d[0] = 7u;                                                      /* 0x03AF4C moveq #$7, d0 */
    push_long(m, r, 0x03AF54u);                                        /* 0x03AF4E jsr $2ad9e.l */
    return leave(r, 0x02AD9Eu);
L_03AF54:
    if ((uint16_t)r->d[0] > 0x50u) {                                   /* 0x03AF54 cmpi.w #$50, d0; 0x03AF58 bls.w $3af70 */
        if ((int16_t)r->d[1] < 0) goto L_03AF3A;                       /* 0x03AF5C cmpi.w #$0, d1; 0x03AF60 blt.b $3af3a */
        if ((int16_t)r->d[1] > 0x20) goto L_03AF3A;                    /* 0x03AF62 cmpi.w #$20, d1; 0x03AF66 bgt.b $3af3a */
        r->d[0] = 0x1Du;                                               /* 0x03AF68 moveq #$1d, d0 */
        return leave(r, 0x02A96Au);                                    /* 0x03AF6A jmp $2a96a.l */
    }
    if ((int16_t)r->d[1] < 0x28) goto L_03AF3A;                        /* 0x03AF70 cmpi.w #$28, d1; 0x03AF74 blt.b $3af3a */
    if ((int16_t)r->d[1] > 0x60) goto L_03AF3A;                        /* 0x03AF76 cmpi.w #$60, d1; 0x03AF7A bgt.b $3af3a */
    r->d[0] = 0x19u;                                                   /* 0x03AF7C moveq #$19, d0 */
    return leave(r, 0x02A96Au);                                        /* 0x03AF7E jmp $2a96a.l */
L_03AF84:
    if ((r->d[6] & 0x80000000u) == 0u) goto L_03AFB0;                  /* 0x03AF84 btst.b #$1f, d6; 0x03AF88 beq.b $3afb0 */
    if ((uint16_t)r->d[2] <= 0x48u) {                                  /* 0x03AF8A cmpi.w #$48, d2; 0x03AF8E bhi.b $3af96 */
        if ((int16_t)r->d[3] <= 0x50) goto L_03AFA8;                   /* 0x03AF90 cmpi.w #$50, d3; 0x03AF94 ble.b $3afa8 */
    }
    push_long(m, r, 0x03AF9Cu);                                        /* 0x03AF96 jsr $2a770.l */
    if (Kk_02A770(m, r) < 0) return -1;
    wr16(m, r->a[2] + 0x58u, 0u);                                      /* 0x03AF9C clr.w $58(a2) */
    push_long(m, r, 0x03AFA6u);                                        /* 0x03AFA0 jsr $2a8a2.l */
    return yield_02A8A2(m, r);
L_03AFA6:
    goto L_03AF84;                                                     /* 0x03AFA6 bra.b $3af84 */
L_03AFA8:
    push_long(m, r, 0x03AFACu);                                        /* 0x03AFA8 jsr $3a5c8(pc) */
    return leave(r, 0x03A5C8u);
L_03AFAC:
    return leave(r, 0x03A03Eu);                                        /* 0x03AFAC bra.w $3a03e */
L_03AFB0:
    if ((int16_t)r->d[2] > 0x4C) return leave(r, 0x03A03Eu);           /* 0x03AFB0 cmpi.w #$4c, d2; 0x03AFB4 bgt.w $3a03e */
    push_long(m, r, 0x03AFBCu);                                        /* 0x03AFB8 jsr $3a668(pc) */
    return leave(r, 0x03A668u);
L_03AFBC:
    return leave(r, 0x03A03Eu);                                        /* 0x03AFBC bra.w $3a03e */
L_03AFC0:
    push_long(m, r, 0x03AFC4u);                                        /* 0x03AFC0 jsr $1ffa.w */
    if (Kk_001FFA(m, r) < 0) return -1;
    if ((int16_t)r->d[0] < 0) return leave(r, 0x03ADCEu);              /* 0x03AFC4 bmi.w $3adce */
    goto L_03AF84;                                                     /* 0x03AFC8 bra.b $3af84 */
}
