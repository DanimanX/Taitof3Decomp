/* ROM 0x055C24: stage/title screen transition task (handles side A/B scroll-in, background load, and yield loops) */
#include "kk_auto.h"

/* 0x0024FE helper (used by 0x05EDCE when entry word == 1) */
static int helper_0024FE(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0024FE lea.l $611000.l, a0 */
    r->a[0] = 0x00611000u;
    /* 0x002504 move.l #$1000, d1 */
    r->d[1] = 0x00001000u;
    /* 0x00250A jsr $1fc4.l */
    push_long(m, r, 0x00002510u);
    if (Kk_001FC4(m, r) != 0) return -1;
    /* 0x002510 lea.l $62a200.l, a0 */
    r->a[0] = 0x0062A200u;
    /* 0x002516 move.l #$200, d1 */
    r->d[1] = 0x00000200u;
    /* 0x00251C move.w #$3f, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x003Fu;
    /* 0x002520 jmp $1fc6.l */
    return Kk_001FC6(m, r);
}

/* 0x05EDCE helper: load BG layer graphics from table at 0x05E70E + (d0.w << 4) */
static int helper_05EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w, type, arg_w, off_w;
    uint32_t src_addr;
    int16_t d1hi;

    /* 0x05EDCE movem.l d0-d1/a0, -(a7) */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    /* 0x05EDD2 move.l d0, d1 */
    r->d[1] = r->d[0];
    /* 0x05EDD4 lsl.w #$4, d0 */
    d0w = (uint16_t)((r->d[0] & 0xFFFFu) << 4);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    /* 0x05EDD6 lea.l (0x05E70E, d0.w), a0 (PC full: base=0x05EDD8-0x06CA=0x05E70E + (int16_t)d0.w) */
    r->a[0] = (uint32_t)((int32_t)0x0005E70Eu + (int16_t)d0w);
    /* 0x05EDDC..0x05EDF4 dispatch on (a0) */
    type = rd16(m, r->a[0]);
    if (type == 0u) {
        /* 0x05EE08 (not counted: impossible, all the pictures used here are of type 1) */
        return -1;
    } else if (type == 1u) {
        /* 0x05EE18 lea.l $611000.l, a1 */
        r->a[1] = 0x00611000u;
        /* 0x05EE1E lea.l $24fe.l, a2 */
        r->a[2] = 0x000024FEu;
    } else if (type == 2u) {
        /* 0x05EE28 (not counted: impossible, all the pictures used here are of type 1) */
        return -1;
    } else {
        /* 0x05EDF8 (not counted: impossible, all the pictures used here are of type 1) */
        return -1;
    }
    /* 0x05EE34 swap d1 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);
    /* 0x05EE36 tst.w d1 ; 0x05EE38 bmi.w $5ee46 */
    d1hi = (int16_t)(r->d[1] & 0xFFFFu);
    if (d1hi >= 0) {
        /* 0x05EE3C movem.l a0-a1, -(a7) */
        push_long(m, r, r->a[1]);
        push_long(m, r, r->a[0]);
        /* 0x05EE40 jsr (a2) */
        push_long(m, r, 0x0005EE42u);
        if (r->a[2] == 0x000024FEu) {
            if (helper_0024FE(m, r) != 0) return -1;
        } else {
            return -1; /* not counted: impossible, all the pictures used here are of type 1 */
        }
        /* 0x05EE42 movem.l (a7)+, a0-a1 */
        r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
        r->a[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    }
    /* 0x05EE46 move.w $2(a0), d0 */
    arg_w = rd16(m, r->a[0] + 2u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | arg_w;
    /* 0x05EE4A move.w d0, -(a7) */
    push_word(m, r, arg_w);
    /* 0x05EE4C moveq #$0, d0 */
    r->d[0] = 0u;
    /* 0x05EE4E move.w $4(a0), d0 */
    off_w = rd16(m, r->a[0] + 4u);
    r->d[0] = off_w;
    /* 0x05EE52 adda.w d0, a1 */
    r->a[1] = (uint32_t)((int32_t)r->a[1] + (int16_t)off_w);
    /* 0x05EE54 move.l a1, -(a7) */
    push_long(m, r, r->a[1]);
    /* 0x05EE56 move.l $6(a0), d0 */
    src_addr = rd32(m, r->a[0] + 6u);
    r->d[0] = src_addr;
    /* 0x05EE5A move.l d0, -(a7) */
    push_long(m, r, src_addr);
    /* 0x05EE5C tst.l $a(a0) ; 0x05EE60 bmi.w $5ee74 */
    if ((int32_t)rd32(m, r->a[0] + 10u) >= 0) {
        /* 0x05EE64 jsr $3fbe.l */
        push_long(m, r, 0x0005EE6Au);
        if (Kk_003FBE(m, r) != 0) return -1;
    } else {
        /* 0x05EE74 jsr $3f94.l */
        push_long(m, r, 0x0005EE7Au);
        if (Kk_003F94(m, r) != 0) return -1;
    }
    /* 0x05EE6A/0x05EE7A lea.l $a(a7), a7 */
    r->a[7] += 10u;
    /* 0x05EE6E/0x05EE7E movem.l (a7)+, d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->d[1] = rd32(m, r->a[7]); r->a[7] += 4u;
    r->a[0] = rd32(m, r->a[7]); r->a[7] += 4u;
    /* 0x05EE72/0x05EE82 rts */
    r->a[7] += 4u;
    return 0;
}

/* ROM 0x054D84: clear the 10 x 20 tile block that ends at 0x611750. */
static int sKk_054D84(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00611750u;                                             /* 0x054D84 movea.l #$611750, a0 */
    r->d[0] = set_word(r->d[0], 0x0009u);                              /* 0x054D8A move.w #$9, d0 */
    r->d[1] = set_word(r->d[1], 0x0013u);                              /* 0x054D8E move.w #$13, d1 */
    push_long(m, r, 0x00054D98u);                                      /* 0x054D92 jsr $54d64.l */
    if (Kk_054D64(m, r) < 0) return -1;
    r->a[7] += 4u;                                                     /* 0x054D98 rts */
    return 0;
}

int Kk_055C24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x055E30u: goto L_055E30;
    case 0x00055C24u: goto L_055C24;
    case 0x00055C80u: goto L_055C80;
    case 0x00055C90u: goto L_055C90;
    case 0x00055CC2u: goto L_055CC2;
    case 0x00055CFCu: goto L_055CFC;
    case 0x00055D1Eu: goto L_055D1E;
    case 0x00055D3Au: goto L_055D3A;
    case 0x00055D92u: goto L_055D92;
    case 0x00055DA2u: goto L_055DA2;
    case 0x00055DECu: goto L_055DEC;
    case 0x00055DFEu: goto L_055DFE;
    case 0x00055E1Au: goto L_055E1A;
    case 0x00055E38u: goto L_055E38;
    case 0x00055E5Cu: goto L_055E5C;
    case 0x00055E7Eu: goto L_055E7E;
    case 0x00055ED0u: goto L_055ED0;
    case 0x00055EF2u: goto L_055EF2;
    case 0x00055F0Eu: goto L_055F0E;
    case 0x00055F6Eu: goto L_055F6E;
    case 0x00055FB8u: goto L_055FB8;
    case 0x00055FCAu: goto L_055FCA;
    default: return -1;
    }

L_055C24:
    r->d[0] = rd32(m, r->a[7]); r->a[7] += 4u;                         /* 0x055C24 movem.l (a7)+, d0 */
    wr8(m, a5 + 0x635Eu, 0u);                                          /* 0x055C28 clr.b $635e(a5) */
    if ((uint8_t)r->d[0] == 0u) goto L_055C80;                         /* 0x055C2C..0x055C2E tst.b d0 ; beq.w $55c80 */
    goto L_055E4C;                                                     /* 0x055C32 bra.w $55e4c */
L_055C80:
    wr32(m, a5 - 0x7ED4u, 0x01610000u);                                /* 0x055C80 move.l #$1610000, -$7ed4(a5) */
    push_word(m, r, 0x0008u);                                          /* 0x055C88 move.w #$8, -(a7) */
    push_long(m, r, 0x00055C90u);                                      /* 0x055C8C jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055C90:
    r->a[7] += 2u;                                                     /* 0x055C90 addq.l #$2, a7 */
    r->a[3] = a5 + 0x33CCu;                                            /* 0x055C92 lea.l $33cc(a5), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x055C96 move.w $56(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x005Au)); /* 0x055C9A addi.w #$5a, d0 */
    push_long(m, r, 0x00055CA4u);                                      /* 0x055C9E jsr $5edce.l */
    if (helper_05EDCE(m, r) < 0) return -1;
    push_long(m, r, 0x00055CAAu);                                      /* 0x055CA4 jsr $54d1c.l */
    if (Kk_054D1C(m, r) < 0) return -1;
    push_long(m, r, 0x00055C46u);                                      /* 0x055CAA move.l #$55c46, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x055CB0 move.w #$3, -(a7) */
    push_long(m, r, 0x00055CB8u);                                      /* 0x055CB4 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x055CB8 addq.l #$6, a7 */
    push_word(m, r, 0x0001u);                                          /* 0x055CBA move.w #$1, -(a7) */
    push_long(m, r, 0x00055CC2u);                                      /* 0x055CBE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055CC2:
    r->a[7] += 2u;                                                     /* 0x055CC2 addq.l #$2, a7 */
    push_long(m, r, 0x00055CC8u);                                      /* 0x055CC4 jsr $55c36(pc) */
    if (Kk_055C36(m, r) < 0) return -1;
    r->d[5] = 0u;                                                      /* 0x055CC8 moveq #$0, d5 */
    r->d[4] = 0x0000E800u;                                             /* 0x055CCA move.l #$e800, d4 */
L_055CD0:
    r->d[3] = set_word(r->d[3], 0x0000u);                              /* 0x055CD0 move.w #$0, d3 */
    if (rd16(m, a5 - 0x1E96u) == 0u) goto L_055CDE;                    /* 0x055CD4..0x055CD8 tst.w -$1e96(a5) ; beq.b $55cde */
    r->d[3] = set_word(r->d[3], 0x0001u);                              /* 0x055CDA move.w #$1, d3 */
L_055CDE:
    r->d[5] += r->d[4];                                                /* 0x055CDE add.l d4, d5 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) - r->d[5]);            /* 0x055CE0 sub.l d5, -$7ed4(a5) */
    r->d[4] -= 0x00000800u;                                            /* 0x055CE4..0x055CEA subi.l #$800, d4 ; beq.b $55d06 */
    if (r->d[4] == 0u) goto L_055D06;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x055CEC dbra d3, $55cde */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_055CDE;
    push_long(m, r, 0x00055CF4u);                                      /* 0x055CF0 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055CF4 move.w #$1, -(a7) */
    push_long(m, r, 0x00055CFCu);                                      /* 0x055CF8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055CFC:
    r->a[7] += 2u;                                                     /* 0x055CFC addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) == 0u) goto L_055CD0;            /* 0x055CFE..0x055D04 btst.b #$1, $6316(a5) ; beq.b $55cd0 */
L_055D06:
    r->d[4] = set_word(r->d[4], 0x001Fu);                              /* 0x055D06 move.w #$1f, d4 */
L_055D0A:
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00008000u);        /* 0x055D0A addi.l #$8000, -$7ed4(a5) */
    push_long(m, r, 0x00055D16u);                                      /* 0x055D12 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055D16 move.w #$1, -(a7) */
    push_long(m, r, 0x00055D1Eu);                                      /* 0x055D1A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055D1E:
    r->a[7] += 2u;                                                     /* 0x055D1E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) != 0u) goto L_055DF2;            /* 0x055D20..0x055D26 btst.b #$1, $6316(a5) ; bne.w $55df2 */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));             /* 0x055D2A dbra d4, $55d0a */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_055D0A;
L_055D2E:
    push_long(m, r, 0x00055D32u);                                      /* 0x055D2E jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055D32 move.w #$1, -(a7) */
    push_long(m, r, 0x00055D3Au);                                      /* 0x055D36 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055D3A:
    r->a[7] += 2u;                                                     /* 0x055D3A addq.l #$2, a7 */
    wr8(m, a5 + 0x635Eu, (uint8_t)(rd8(m, a5 + 0x635Eu) & ~0x1u));     /* 0x055D3C bclr.b #$0, $635e(a5) */
    if ((int8_t)((uint8_t)r->d[6]) < 0) goto L_055D2E;                 /* 0x055D42..0x055D44 tst.b d6 ; bmi.w $55d2e */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) != 0u) goto L_055D60;           /* 0x055D48..0x055D4E btst.b #$6, $6316(a5) ; bne.w $55d60 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) != 0u) goto L_055DF2;            /* 0x055D52..0x055D58 btst.b #$1, $6316(a5) ; bne.w $55df2 */
    goto L_055D2E;                                                     /* 0x055D5C bra.w $55d2e */
L_055D60:
    wr16(m, a5 - 0x7ED2u, 0u);                                         /* 0x055D60 clr.w -$7ed2(a5) */
    push_long(m, r, 0x00055C64u);                                      /* 0x055D64 move.l #$55c64, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x055D6A move.w #$3, -(a7) */
    push_long(m, r, 0x00055D72u);                                      /* 0x055D6E jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x055D72 addq.l #$6, a7 */
L_055D74:
    if ((int16_t)rd16(m, a5 - 0x7ED4u) >= 336) goto L_055D96;          /* 0x055D74..0x055D7A cmpi.w #$150, -$7ed4(a5) ; bge.w $55d96 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00004000u);        /* 0x055D7E addi.l #$4000, -$7ed4(a5) */
    push_long(m, r, 0x00055D8Au);                                      /* 0x055D86 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055D8A move.w #$1, -(a7) */
    push_long(m, r, 0x00055D92u);                                      /* 0x055D8E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055D92:
    r->a[7] += 2u;                                                     /* 0x055D92 addq.l #$2, a7 */
    goto L_055DA4;                                                     /* 0x055D94 bra.b $55da4 */
L_055D96:
    push_long(m, r, 0x00055D9Au);                                      /* 0x055D96 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055D9A move.w #$1, -(a7) */
    push_long(m, r, 0x00055DA2u);                                      /* 0x055D9E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055DA2:
    r->a[7] += 2u;                                                     /* 0x055DA2 addq.l #$2, a7 */
L_055DA4:
    if ((rd8(m, a5 + 0x6316u) & 0x10u) != 0u) goto L_055DF2;           /* 0x055DA4..0x055DAA btst.b #$4, $6316(a5) ; bne.w $55df2 */
    if ((rd8(m, a5 + 0x631Au) & 0x2u) != 0u) goto L_055DC6;            /* 0x055DAE..0x055DB4 btst.b #$1, $631a(a5) ; bne.w $55dc6 */
    if ((rd8(m, a5 + 0x631Au) & 0x1u) != 0u) goto L_055DC6;            /* 0x055DB8..0x055DBE btst.b #$0, $631a(a5) ; bne.w $55dc6 */
    goto L_055D74;                                                     /* 0x055DC2 bra.w $55d74 */
L_055DC6:
    if ((rd8(m, a5 + 0x631Au) & 0x1u) != 0u) goto L_055DE0;            /* 0x055DC6..0x055DCC btst.b #$0, $631a(a5) ; bne.b $55de0 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) >= 336) goto L_055DF2;          /* 0x055DCE..0x055DD4 cmpi.w #$150, -$7ed4(a5) ; bge.w $55df2 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00028000u);        /* 0x055DD8 addi.l #$28000, -$7ed4(a5) */
L_055DE0:
    push_long(m, r, 0x00055DE4u);                                      /* 0x055DE0 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055DE4 move.w #$1, -(a7) */
    push_long(m, r, 0x00055DECu);                                      /* 0x055DE8 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055DEC:
    r->a[7] += 2u;                                                     /* 0x055DEC addq.l #$2, a7 */
    goto L_055DC6;                                                     /* 0x055DEE bra.w $55dc6 */
L_055DF2:
    push_long(m, r, 0x00055DF6u);                                      /* 0x055DF2 jsr $54f58(pc) */
    if (Kk_054F58(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055DF6 move.w #$1, -(a7) */
    push_long(m, r, 0x00055DFEu);                                      /* 0x055DFA jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055DFE:
    r->a[7] += 2u;                                                     /* 0x055DFE addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) == 0u) goto L_055DF2;            /* 0x055E00..0x055E06 btst.b #$1, $6317(a5) ; beq.b $55df2 */
    push_long(m, r, 0x00055E0Eu);                                      /* 0x055E08 jsr $24fe.l */
    if (helper_0024FE(m, r) < 0) return -1;
    push_long(m, r, 0x00055E12u);                                      /* 0x055E0E jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_055E12:
    push_word(m, r, 0x0001u);                                          /* 0x055E12 move.w #$1, -(a7) */
    push_long(m, r, 0x00055E1Au);                                      /* 0x055E16 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055E1A:
    r->a[7] += 2u;                                                     /* 0x055E1A addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) <= -144) goto L_055E12;         /* 0x055E1C..0x055E22 cmpi.w #$ff70, -$7ed4(a5) ; ble.w $55e12 */
    push_long(m, r, 0x00055E2Cu);                                      /* 0x055E26 jsr $54d1c.l */
    if (Kk_054D1C(m, r) < 0) return -1;
    push_long(m, r, 0x00055E30u);                                      /* 0x055E2C jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_055E30:
    push_word(m, r, 0x0001u);                                          /* 0x055E30 move.w #$1, -(a7) */
    push_long(m, r, 0x00055E38u);                                      /* 0x055E34 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055E38:
    r->a[7] += 2u;                                                     /* 0x055E38 addq.l #$2, a7 */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) >= -152) goto L_055E30;         /* 0x055E3A..0x055E40 cmpi.w #$ff68, -$7ed4(a5) ; bge.w $55e30 */
    push_long(m, r, 0x00055E48u);                                      /* 0x055E44 jsr $54d84(pc) */
    if (sKk_054D84(m, r) < 0) return -1;
    push_long(m, r, 0x00055E4Cu);                                      /* 0x055E48 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
L_055E4C:
    wr32(m, a5 - 0x7ED4u, 0xFEE00000u);                                /* 0x055E4C move.l #$fee00000, -$7ed4(a5) */
    push_word(m, r, 0x0008u);                                          /* 0x055E54 move.w #$8, -(a7) */
    push_long(m, r, 0x00055E5Cu);                                      /* 0x055E58 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055E5C:
    r->a[7] += 2u;                                                     /* 0x055E5C addq.l #$2, a7 */
    r->a[3] = a5 + 0x31CCu;                                            /* 0x055E5E lea.l $31cc(a5), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[3] + 0x56u));             /* 0x055E62 move.w $56(a3), d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + 0x004Eu)); /* 0x055E66 addi.w #$4e, d0 */
    push_long(m, r, 0x00055E70u);                                      /* 0x055E6A jsr $5edce.l */
    if (helper_05EDCE(m, r) < 0) return -1;
    push_long(m, r, 0x00055E76u);                                      /* 0x055E70 jsr $54d40.l */
    if (Kk_054D40(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055E76 move.w #$1, -(a7) */
    push_long(m, r, 0x00055E7Eu);                                      /* 0x055E7A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055E7E:
    r->a[7] += 2u;                                                     /* 0x055E7E addq.l #$2, a7 */
    wr32(m, a5 + 0x6328u, 0x02610000u);                                /* 0x055E80 move.l #$2610000, $6328(a5) */
    push_long(m, r, 0x00055E12u);                                      /* 0x055E88 move.l #$55e12, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x055E8E move.w #$3, -(a7) */
    push_long(m, r, 0x00055E96u);                                      /* 0x055E92 jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x055E96 addq.l #$6, a7 */
    push_long(m, r, 0x00055E9Cu);                                      /* 0x055E98 jsr $55c36(pc) */
    if (Kk_055C36(m, r) < 0) return -1;
    r->d[5] = 0u;                                                      /* 0x055E9C moveq #$0, d5 */
    r->d[4] = 0x0000E800u;                                             /* 0x055E9E move.l #$e800, d4 */
L_055EA4:
    r->d[3] = set_word(r->d[3], 0x0000u);                              /* 0x055EA4 move.w #$0, d3 */
    if (rd16(m, a5 - 0x1E96u) == 0u) goto L_055EB2;                    /* 0x055EA8..0x055EAC tst.w -$1e96(a5) ; beq.b $55eb2 */
    r->d[3] = set_word(r->d[3], 0x0001u);                              /* 0x055EAE move.w #$1, d3 */
L_055EB2:
    r->d[5] += r->d[4];                                                /* 0x055EB2 add.l d4, d5 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + r->d[5]);            /* 0x055EB4 add.l d5, -$7ed4(a5) */
    r->d[4] -= 0x00000800u;                                            /* 0x055EB8..0x055EBE subi.l #$800, d4 ; beq.b $55eda */
    if (r->d[4] == 0u) goto L_055EDA;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[3] - 1u));             /* 0x055EC0 dbra d3, $55eb2 */
    if ((uint16_t)r->d[3] != 0xFFFFu) goto L_055EB2;
    push_long(m, r, 0x00055EC8u);                                      /* 0x055EC4 jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055EC8 move.w #$1, -(a7) */
    push_long(m, r, 0x00055ED0u);                                      /* 0x055ECC jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055ED0:
    r->a[7] += 2u;                                                     /* 0x055ED0 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) == 0u) goto L_055EA4;            /* 0x055ED2..0x055ED8 btst.b #$1, $6316(a5) ; beq.b $55ea4 */
L_055EDA:
    r->d[4] = set_word(r->d[4], 0x001Fu);                              /* 0x055EDA move.w #$1f, d4 */
L_055EDE:
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) - 0x00008000u);        /* 0x055EDE subi.l #$8000, -$7ed4(a5) */
    push_long(m, r, 0x00055EEAu);                                      /* 0x055EE6 jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055EEA move.w #$1, -(a7) */
    push_long(m, r, 0x00055EF2u);                                      /* 0x055EEE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055EF2:
    r->a[7] += 2u;                                                     /* 0x055EF2 addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) != 0u) goto L_055FBE;            /* 0x055EF4..0x055EFA btst.b #$1, $6316(a5) ; bne.w $55fbe */
    r->d[4] = set_word(r->d[4], (uint16_t)(r->d[4] - 1u));             /* 0x055EFE dbra d4, $55ede */
    if ((uint16_t)r->d[4] != 0xFFFFu) goto L_055EDE;
L_055F02:
    push_long(m, r, 0x00055F06u);                                      /* 0x055F02 jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055F06 move.w #$1, -(a7) */
    push_long(m, r, 0x00055F0Eu);                                      /* 0x055F0A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055F0E:
    r->a[7] += 2u;                                                     /* 0x055F0E addq.l #$2, a7 */
    wr8(m, a5 + 0x635Eu, (uint8_t)(rd8(m, a5 + 0x635Eu) & ~0x1u));     /* 0x055F10 bclr.b #$0, $635e(a5) */
    if ((int8_t)((uint8_t)r->d[6]) < 0) goto L_055F02;                 /* 0x055F16..0x055F18 tst.b d6 ; bmi.w $55f02 */
    if ((rd8(m, a5 + 0x6316u) & 0x40u) != 0u) goto L_055F34;           /* 0x055F1C..0x055F22 btst.b #$6, $6316(a5) ; bne.w $55f34 */
    if ((rd8(m, a5 + 0x6316u) & 0x2u) != 0u) goto L_055FBE;            /* 0x055F26..0x055F2C btst.b #$1, $6316(a5) ; bne.w $55fbe */
    goto L_055F02;                                                     /* 0x055F30 bra.w $55f02 */
L_055F34:
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0x00u;                         /* 0x055F34 move.b #$0, d0 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) + 0x00008000u);        /* 0x055F38 addi.l #$8000, -$7ed4(a5) */
    push_long(m, r, 0x00055E30u);                                      /* 0x055F40 move.l #$55e30, -(a7) */
    push_word(m, r, 0x0003u);                                          /* 0x055F46 move.w #$3, -(a7) */
    push_long(m, r, 0x00055F4Eu);                                      /* 0x055F4A jsr $cdc.w */
    if (Kk_000CDC(m, r) < 0) return -1;
    r->a[7] += 6u;                                                     /* 0x055F4E addq.l #$6, a7 */
L_055F50:
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < -256) goto L_055F62;          /* 0x055F50..0x055F56 cmpi.w #$ff00, -$7ed4(a5) ; blt.w $55f62 */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) - 0x00004000u);        /* 0x055F5A subi.l #$4000, -$7ed4(a5) */
L_055F62:
    push_long(m, r, 0x00055F66u);                                      /* 0x055F62 jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055F66 move.w #$1, -(a7) */
    push_long(m, r, 0x00055F6Eu);                                      /* 0x055F6A jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055F6E:
    r->a[7] += 2u;                                                     /* 0x055F6E addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6316u) & 0x10u) != 0u) goto L_055FBE;           /* 0x055F70..0x055F76 btst.b #$4, $6316(a5) ; bne.w $55fbe */
    if ((rd8(m, a5 + 0x631Au) & 0x2u) != 0u) goto L_055F92;            /* 0x055F7A..0x055F80 btst.b #$1, $631a(a5) ; bne.w $55f92 */
    if ((rd8(m, a5 + 0x631Au) & 0x1u) != 0u) goto L_055F92;            /* 0x055F84..0x055F8A btst.b #$0, $631a(a5) ; bne.w $55f92 */
    goto L_055F50;                                                     /* 0x055F8E bra.w $55f50 */
L_055F92:
    if ((rd8(m, a5 + 0x631Au) & 0x1u) != 0u) goto L_055FAC;            /* 0x055F92..0x055F98 btst.b #$0, $631a(a5) ; bne.b $55fac */
    if ((int16_t)rd16(m, a5 - 0x7ED4u) < -256) goto L_055FBE;          /* 0x055F9A..0x055FA0 cmpi.w #$ff00, -$7ed4(a5) ; blt.w $55fbe */
    wr32(m, a5 - 0x7ED4u, rd32(m, a5 - 0x7ED4u) - 0x00028000u);        /* 0x055FA4 subi.l #$28000, -$7ed4(a5) */
L_055FAC:
    push_long(m, r, 0x00055FB0u);                                      /* 0x055FAC jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055FB0 move.w #$1, -(a7) */
    push_long(m, r, 0x00055FB8u);                                      /* 0x055FB4 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055FB8:
    r->a[7] += 2u;                                                     /* 0x055FB8 addq.l #$2, a7 */
    goto L_055F92;                                                     /* 0x055FBA bra.w $55f92 */
L_055FBE:
    push_long(m, r, 0x00055FC2u);                                      /* 0x055FBE jsr $54f28(pc) */
    if (Kk_054F28(m, r) < 0) return -1;
    push_word(m, r, 0x0001u);                                          /* 0x055FC2 move.w #$1, -(a7) */
    push_long(m, r, 0x00055FCAu);                                      /* 0x055FC6 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
L_055FCA:
    r->a[7] += 2u;                                                     /* 0x055FCA addq.l #$2, a7 */
    if ((rd8(m, a5 + 0x6317u) & 0x2u) == 0u) goto L_055FBE;            /* 0x055FCC..0x055FD2 btst.b #$1, $6317(a5) ; beq.b $55fbe */
    push_long(m, r, 0x00055FDAu);                                      /* 0x055FD4 jsr $24fe.l */
    if (helper_0024FE(m, r) < 0) return -1;
    push_long(m, r, 0x00055FDEu);                                      /* 0x055FDA jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
