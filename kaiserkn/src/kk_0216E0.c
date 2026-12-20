/* ROM 0x0216E0: Multi-wave ground/energy projectile task with animation loop and edge cleanup. */
#include "kk_auto.h"

/* ROM 0x000CFE: deactivate current task slot and exit to scheduler at 0x000A92. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = rd32(m, 0x0040E162u);                            /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, a6 - 2u, 0u);                                          /* 0x000D04 clr.w -$2(a6) */
    r->a[6] = a6;
    r->pc = 0x000A92u;                                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_0216E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2, a3, a4, d1, v;
    uint16_t d0w, d1w;

    switch (r->pc) {
    case 0x0216E0u: goto L_0216E0;
    case 0x021798u: goto L_021798;
    case 0x02187Eu: goto L_02187E;
    case 0x021912u: goto L_021912;
    default: return -1;
    }

L_0216E0:
    a2 = rd32(m, r->a[7]); r->a[7] += 4u;                          /* 0x0216E0 movea.l (a7)+,a2 */
    a3 = rd32(m, a2 + 0x2Cu);                                      /* 0x0216E2 movea.l $2c(a2),a3 */
    a4 = 0x00022288u;                                              /* 0x0216E6 lea.l $22288(pc),a4 */
    r->a[2] = a2;
    r->a[3] = a3;
    r->a[4] = a4;
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 4u));                 /* 0x0216EA move.w $4(a2),d0 */
    push_long(m, r, 0x000216F4u);                                  /* 0x0216EE jsr $4f858.l */
    if (Kk_04F858(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 1u) {                                 /* 0x0216F4..0x0216FA */
        /* 0x0216FC (no capture reaches it yet, not counted) */
        r->a[4] = 0x000222DCu;                                     /* 0x0216FC lea.l $222dc(pc),a4 */
        wr16(m, a2 + 0x12u, 0x003Au);                              /* 0x021700 move.w #$3a,$12(a2) */
    }
    d0w = rd16(m, a2 + 0x56u);                                     /* 0x021706 move.w $56(a2),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr32(m, a2 + 0x34u, rd32(m, 0x0002159Cu + (uint32_t)(int32_t)(int16_t)d0w * 4u)); /* 0x02170A */
    wr16(m, a2 + 0x16u, 0x0120u);                                  /* 0x021712 move.w #$120,$16(a2) */
    wr16(m, a2 + 0x0Eu, 0u);                                       /* 0x021718 clr.w $e(a2) */
    d1 = 0x00380000u;                                              /* 0x02171C move.l #$380000,d1 */
    wr32(m, a2 + 0x08u, 0x00380000u);                              /* 0x021722 move.l #$380000,$8(a2) */
    wr32(m, a2 + 0x38u, 0u);                                       /* 0x02172A clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                       /* 0x02172E clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                       /* 0x021732 clr.l $40(a2) */
    wr16(m, a2 + 0x58u, 0u);                                       /* 0x021736 clr.w $58(a2) */
    wr16(m, a2 + 0x1Cu, 0x0010u);                                  /* 0x02173A move.w #$10,$1c(a2) */
    wr16(m, a2 + 0x54u, 0u);                                       /* 0x021740 clr.w $54(a2) */
    wr16(m, a2 + 0x6Au, 0u);                                       /* 0x021744 clr.w $6a(a2) */
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x021748..0x02174E */
        wr32(m, a2 + 0x34u, (uint32_t)(-(int32_t)rd32(m, a2 + 0x34u))); /* 0x021750 neg.l $34(a2) */
        d1 = (uint32_t)(-(int32_t)d1);                             /* 0x021754 neg.l d1 */
    }
    r->d[1] = d1;
    wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d1);                 /* 0x021756 add.l d1,$4(a2) */
    if ((int16_t)rd16(m, a2 + 0x56u) < 3) {                        /* 0x02175A..0x021760 */
        /* 0x021762 (no capture reaches it yet, not counted) */
        if (rd16(m, a2 + 0x54u) == 0u) {                           /* 0x021762..0x021766 */
            push_long(m, r, 0x0002176Cu);                          /* 0x021768 jsr $220b6(pc) */
            r->pc = 0x0220B6u;
            return Kk_0220B6(m, r);
        }
        wr16(m, a2 + 0x12u, 0x0010u);                              /* 0x02176E move.w #$10,$12(a2) */
        if (rd16(m, a3 + 0x14u) != 6u) {                           /* 0x021774..0x02177A */
            wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u)); /* 0x02177C */
        }
        push_long(m, r, a2);                                       /* 0x021780 move.l a2,-(a7) */
        push_word(m, r, 0x40u);                                    /* 0x021782 move.w #$40,-(a7) */
        push_long(m, r, 0x0002178Au);                              /* 0x021786 jsr $cc4.w */
        if (Kk_000CC4(m, r) < 0) {
            return -1;
        }
        r->a[7] += 6u;                                             /* 0x02178A addq.l #$6,a7 */
        push_long(m, r, 0x00021790u);                              /* 0x02178C jsr $22196(pc) */
        r->a[7] += 4u;                                             /* 0x022196 rts */
        push_word(m, r, 1u);                                       /* 0x021790 move.w #$1,-(a7) */
        push_long(m, r, 0x00021798u);                              /* 0x021794 jsr $a86.w */
        r->pc = 0x000A86u;
        return 0;
    }

    if (rd16(m, a2 + 0x56u) == 3u) {                               /* 0x0217A2..0x0217A8 */
        a4 = (rd16(m, a2 + 0x12u) == 0x3Au) ? 0x00022398u : 0x00022344u; /* 0x0217AA..0x0217B6 */
        wr16(m, a2 + 0x4Au, 0xFFFFu);                              /* 0x0217BA move.w #$ffff,$4a(a2) */
        wr16(m, a2 + 0x44u, 0u);                                   /* 0x0217C0 clr.w $44(a2) */
        wr16(m, a2 + 0x46u, 0x007Fu);                              /* 0x0217C4 move.w #$7f,$46(a2) */
    } else {
        /* 0x0217CC (no capture reaches it yet, not counted) */
        a4 = (rd16(m, a2 + 0x12u) == 0x3Au) ? 0x00022454u : 0x00022400u; /* 0x0217CC..0x0217D8 */
        wr16(m, a2 + 0x4Au, 0u);                                   /* 0x0217DC clr.w $4a(a2) */
        wr16(m, a2 + 0x44u, 0u);                                   /* 0x0217E0 clr.w $44(a2) */
        wr16(m, a2 + 0x46u, 0x0055u);                              /* 0x0217E4 move.w #$55,$46(a2) */
        wr16(m, a2 + 0x48u, 0x00AAu);                              /* 0x0217EA move.w #$aa,$48(a2) */
    }
    r->a[4] = a4;
    goto L_0217F0;

L_021798:
    r->a[7] += 2u;                                                 /* 0x021798 addq.l #$2,a7 */
    push_long(m, r, 0x0002179Eu);                                  /* 0x02179A jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x000217A2u);                                  /* 0x02179E jsr $cfe.w */
    return sKk_000CFE(m, r);

L_02187E:
    r->a[7] += 2u;                                                 /* 0x02187E addq.l #$2,a7 */
    a2 = r->a[2];
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x021880..0x021886 */
        goto L_021848;
    }
    if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                         /* 0x021888..0x02188E */
        wr16(m, a2 + 0x44u, (uint16_t)((rd16(m, a2 + 0x44u) + 0x10u) & 0x00FFu)); /* 0x021890, 0x0218A2 */
        wr16(m, a2 + 0x46u, (uint16_t)((rd16(m, a2 + 0x46u) + 0x10u) & 0x00FFu)); /* 0x021896, 0x0218A8 */
        wr16(m, a2 + 0x48u, (uint16_t)((rd16(m, a2 + 0x48u) + 0x10u) & 0x00FFu)); /* 0x02189C, 0x0218AE */
    } else {
        wr16(m, a2 + 0x44u, (uint16_t)((rd16(m, a2 + 0x44u) - 0x10u) & 0x00FFu)); /* 0x0218B8, 0x0218CA */
        wr16(m, a2 + 0x46u, (uint16_t)((rd16(m, a2 + 0x46u) - 0x10u) & 0x00FFu)); /* 0x0218BE, 0x0218D0 */
        wr16(m, a2 + 0x48u, (uint16_t)((rd16(m, a2 + 0x48u) - 0x10u) & 0x00FFu)); /* 0x0218C4, 0x0218D6 */
    }

L_0217F0:
    a2 = r->a[2];
    a4 = r->a[4];
    if (rd16(m, a2 + 0x54u) != 0u) {                               /* 0x0217F0..0x0217F4 */
        goto L_0218E8;
    }
    d0w = (uint16_t)(rd16(m, a2 + 0x62u) + 1u);                    /* 0x0217F8..0x0217FC */
    wr16(m, a2 + 0x62u, d0w);
    r->d[0] = set_word(r->d[0], d0w);
    for (;;) {
        d1w = rd16(m, a4);                                         /* 0x021800 move.w (a4),d1 */
        r->d[1] = set_word(r->d[1], d1w);
        if ((int16_t)d1w < 0) {                                    /* 0x021802 bpl.b $2180e */
            a4 = rd32(m, a4 + 2u);                                 /* 0x021804 movea.l $2(a4),a4 */
            r->a[4] = a4;
            wr16(m, a2 + 0x62u, 0u);                               /* 0x021808 clr.w $62(a2) */
            goto L_0217F0;                                         /* 0x02180C bra.b $217f0 */
        }
        if ((int16_t)d0w <= (int16_t)d1w) {                        /* 0x02180E..0x021810 */
            break;
        }
        a4 += 0x1Au;                                               /* 0x021812 lea.l $1a(a4),a4 */
        r->a[4] = a4;
    }
    d1 = rd32(m, a2 + 0x34u);                                      /* 0x021818 move.l $34(a2),d1 */
    r->d[1] = d1;
    wr32(m, a2 + 0x04u, rd32(m, a2 + 0x04u) + d1);                 /* 0x02181C add.l d1,$4(a2) */
    r->d[1] = 0xFFA00000u;                                         /* 0x021820 move.l #$ffa00000,d1 */
    push_long(m, r, 0x0002182Au);                                  /* 0x021826 jsr $7a12.w */
    if (Kk_007A12(m, r) < 0) {
        return -1;
    }
    if ((r->sr & 0x0004u) == 0u) {                                 /* 0x02182A bne.w $218e0 */
        push_long(m, r, 0x000218E4u);                              /* 0x0218E0 jsr $2218a(pc) */
        if (Kk_02218A(m, r) < 0) {
            return -1;
        }
        push_long(m, r, 0x000218E8u);                              /* 0x0218E4 jsr $cfe.w */
        return sKk_000CFE(m, r);
    }
    d1 = rd32(m, a2 + 0x3Cu);                                      /* 0x02182E..0x021832 */
    r->d[1] = d1;
    v = rd32(m, a2 + 0x08u) + d1;                                  /* 0x021836 add.l d1,$8(a2) */
    if ((int32_t)v < 0) {                                          /* 0x02183A bpl.b $21840 */
        v = 0u;                                                    /* 0x02183C clr.l $8(a2) */
    }
    wr32(m, a2 + 0x08u, v);
    d1 = rd32(m, a2 + 0x40u);                                      /* 0x021840 move.l $40(a2),d1 */
    r->d[1] = d1;
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + d1);                 /* 0x021844 add.l d1,$3c(a2) */

L_021848:
    a2 = r->a[2];
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x44u));              /* 0x021848 move.w $44(a2),d2 */
    push_long(m, r, 0x00021850u);                                  /* 0x02184C jsr $2191c(pc) */
    if (Kk_02191C(m, r) < 0) {
        return -1;
    }
    r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x46u));              /* 0x021850 move.w $46(a2),d2 */
    push_long(m, r, 0x00021858u);                                  /* 0x021854 jsr $2191c(pc) */
    if (Kk_02191C(m, r) < 0) {
        return -1;
    }
    if (rd16(m, a2 + 0x4Au) == 0u) {                               /* 0x021858..0x02185C */
        r->d[2] = set_word(r->d[2], rd16(m, a2 + 0x48u));          /* 0x02185E move.w $48(a2),d2 */
        push_long(m, r, 0x00021866u);                              /* 0x021862 jsr $2191c(pc) */
        if (Kk_02191C(m, r) < 0) {
            return -1;
        }
    }
    r->a[0] = r->a[4];                                             /* 0x021866 movea.l a4,a0 */
    push_long(m, r, 0x0002186Eu);                                  /* 0x021868 jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) {
        return -1;
    }
    r->a[0] = r->a[4];                                             /* 0x02186E movea.l a4,a0 */
    push_long(m, r, 0x00021876u);                                  /* 0x021870 jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) {
        return -1;
    }
    push_word(m, r, 1u);                                           /* 0x021876 move.w #$1,-(a7) */
    push_long(m, r, 0x0002187Eu);                                  /* 0x02187A jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_0218E8:
    a2 = r->a[2];
    a3 = r->a[3];
    wr16(m, a2 + 0x12u, 0x0010u);                                  /* 0x0218E8 move.w #$10,$12(a2) */
    if (rd16(m, a3 + 0x14u) != 6u) {                               /* 0x0218EE..0x0218F4 */
        wr16(m, a2 + 0x12u, (uint16_t)(rd16(m, a2 + 0x12u) + 2u)); /* 0x0218F6 addq.w #$2,$12(a2) */
    }
    push_long(m, r, a2);                                           /* 0x0218FA move.l a2,-(a7) */
    push_word(m, r, 0x41u);                                        /* 0x0218FC move.w #$41,-(a7) */
    push_long(m, r, 0x00021904u);                                  /* 0x021900 jsr $cc4.w */
    if (Kk_000CC4(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x021904 addq.l #$6,a7 */
    push_long(m, r, 0x0002190Au);                                  /* 0x021906 jsr $22196(pc) */
    r->a[7] += 4u;                                                 /* 0x022196 rts */
    push_word(m, r, 1u);                                           /* 0x02190A move.w #$1,-(a7) */
    push_long(m, r, 0x00021912u);                                  /* 0x02190E jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;

L_021912:
    r->a[7] += 2u;                                                 /* 0x021912 addq.l #$2,a7 */
    push_long(m, r, 0x00021918u);                                  /* 0x021914 jsr $2218a(pc) */
    if (Kk_02218A(m, r) < 0) {
        return -1;
    }
    push_long(m, r, 0x0002191Cu);                                  /* 0x021918 jsr $cfe.w */
    return sKk_000CFE(m, r);
}
