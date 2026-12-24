/* ROM 0x0245CA: other entry (bra) of the companion task loop 0x02418E: turn to face the opponent with 0x02449E when it is on the wrong side, clear the speeds and go on in 0x0241DC (Kk_0241DC); a branch back to 0x02418E stays in here. */
#include "kk_auto.h"

/* ROM 0x024688: advance the animation record list A4 of object A2, integrate its position, draw it and yield one frame
 * (returns with r->pc = 0x000A86; the task resumes at 0x024748). */
static int sKk_024688(const f3mem_t *m, f3regs_t *r)
{
L_024688:
    wr16(m, r->a[2] + 0x62u, (uint16_t)(rd16(m, r->a[2] + 0x62u) + 0x0001u)); /* 0x024688 addq.w #$1, $62(a2) */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x62u));             /* 0x02468C move.w $62(a2), d0 */
L_024690:
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4]));                     /* 0x024690..0x024692 move.w (a4), d1 ; bpl.b $2469e */
    if ((int16_t)r->d[1] >= 0) goto L_02469E;
    r->a[4] = rd32(m, r->a[4] + 0x2u);                                 /* 0x024694 movea.l $2(a4), a4 */
    wr16(m, r->a[2] + 0x62u, 0u);                                      /* 0x024698 clr.w $62(a2) */
    goto L_024688;                                                     /* 0x02469C bra.b $24688 */
L_02469E:
    if ((int16_t)r->d[0] <= (int16_t)r->d[1]) goto L_0246B4;           /* 0x02469E..0x0246A0 cmp.w d1, d0 ; ble.b $246b4 */
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_0246AE;                  /* 0x0246A2..0x0246A6 tst.l $c(a4) ; beq.b $246ae */
    r->a[4] += 0x1Au;                                                  /* 0x0246A8 lea.l $1a(a4), a4 */
    goto L_024690;                                                     /* 0x0246AC bra.b $24690 */
L_0246AE:
    r->a[4] += 0x10u;                                                  /* 0x0246AE lea.l $10(a4), a4 */
    goto L_024690;                                                     /* 0x0246B2 bra.b $24690 */
L_0246B4:
    r->d[1] = rd32(m, r->a[2] + 0x34u);                                /* 0x0246B4 move.l $34(a2), d1 */
    wr32(m, r->a[2] + 0x4u, rd32(m, r->a[2] + 0x4u) + r->d[1]);        /* 0x0246B8 add.l d1, $4(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x38u);                                /* 0x0246BC move.l $38(a2), d1 */
    wr32(m, r->a[2] + 0x34u, rd32(m, r->a[2] + 0x34u) + r->d[1]);      /* 0x0246C0 add.l d1, $34(a2) */
    r->d[1] = rd32(m, r->a[2] + 0x3Cu);                                /* 0x0246C4 move.l $3c(a2), d1 */
    wr32(m, r->a[2] + 0x8u, rd32(m, r->a[2] + 0x8u) + r->d[1]);        /* 0x0246C8..0x0246CC add.l d1, $8(a2) ; bpl.b $246d2 */
    if ((int32_t)rd32(m, r->a[2] + 0x8u) >= 0) goto L_0246D2;
    wr32(m, r->a[2] + 0x8u, 0u);                                       /* 0x0246CE clr.l $8(a2) */
L_0246D2:
    r->d[1] = rd32(m, r->a[2] + 0x40u);                                /* 0x0246D2 move.l $40(a2), d1 */
    wr32(m, r->a[2] + 0x3Cu, rd32(m, r->a[2] + 0x3Cu) + r->d[1]);      /* 0x0246D6 add.l d1, $3c(a2) */
    if (rd16(m, r->a[2] + 0x14u) != 0x001Du) goto L_024720;            /* 0x0246DA..0x0246E0 cmpi.w #$1d, $14(a2) ; bne.b $24720 */
    if ((int16_t)rd16(m, r->a[2] + 0x58u) <= 3) goto L_024720;         /* 0x0246E2..0x0246E8 cmpi.w #$3, $58(a2) ; ble.b $24720 */
    if (rd8(m, r->a[2] + 0x1u) == 0u) goto L_024720;                   /* 0x0246EA..0x0246EE tst.b $1(a2) ; beq.b $24720 */
    wr16(m, r->a[2] + 0x4Au, rd16(m, r->a[2] + 0x48u));                /* 0x0246F0 move.w $48(a2), $4a(a2) */
    wr16(m, r->a[2] + 0x48u, rd16(m, r->a[2] + 0x46u));                /* 0x0246F6 move.w $46(a2), $48(a2) */
    wr16(m, r->a[2] + 0x46u, rd16(m, r->a[2] + 0x44u));                /* 0x0246FC move.w $44(a2), $46(a2) */
    wr16(m, r->a[2] + 0x44u, rd16(m, r->a[2] + 0x4u));                 /* 0x024702 move.w $4(a2), $44(a2) */
    wr16(m, r->a[2] + 0x2Au, rd16(m, r->a[2] + 0x28u));                /* 0x024708 move.w $28(a2), $2a(a2) */
    wr16(m, r->a[2] + 0x28u, rd16(m, r->a[2] + 0x26u));                /* 0x02470E move.w $26(a2), $28(a2) */
    wr16(m, r->a[2] + 0x26u, rd16(m, r->a[2] + 0x24u));                /* 0x024714 move.w $24(a2), $26(a2) */
    wr16(m, r->a[2] + 0x24u, rd16(m, r->a[2] + 0x8u));                 /* 0x02471A move.w $8(a2), $24(a2) */
L_024720:
    push_long(m, r, 0x00024724u);                                      /* 0x024720 jsr $24780(pc) */
    if (Kk_024780(m, r) < 0) return -1;
    if (rd32(m, r->a[4] + 0xCu) == 0u) goto L_024732;                  /* 0x024724..0x024728 tst.l $c(a4) ; beq.b $24732 */
    r->a[0] = r->a[4];                                                 /* 0x02472A movea.l a4, a0 */
    push_long(m, r, 0x00024732u);                                      /* 0x02472C jsr $3c5cc.l */
    if (Kk_03C5CC(m, r) < 0) return -1;
L_024732:
    if (rd32(m, r->a[4] + 0x8u) == 0u) goto L_024740;                  /* 0x024732..0x024736 tst.l $8(a4) ; beq.b $24740 */
    r->a[0] = r->a[4];                                                 /* 0x024738 movea.l a4, a0 */
    push_long(m, r, 0x00024740u);                                      /* 0x02473A jsr $3c546.l */
    if (Kk_03C546(m, r) < 0) return -1;
L_024740:
    push_word(m, r, 0x0001u);                                          /* 0x024740 move.w #$1, -(a7) */
    push_long(m, r, 0x00024748u);                                      /* 0x024744 jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}

/* 0x02449E: turn-around animation (6 frames) when the facings of A2 and A3 differ; yields if it runs */
static int sKk_02449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w = rd16(m, a2 + 0x0Cu);                           /* 0x02449E move.w $c(a2),d0 */
    uint16_t d1w = rd16(m, a3 + 0x0Cu);                           /* 0x0244A2 move.w $c(a3),d1 */
    d0w ^= d1w;                                                   /* 0x0244A6 eor.w d1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    if (d0w == 0u) {                                              /* 0x0244A8 beq.b $244e0 */
        r->a[7] += 4u;                                            /* 0x0244E0 rts */
        return 0;
    }

    r->a[4] = 0x00024BCAu;                                        /* 0x0244B8 lea.l $24bca(pc),a4 */
    wr32(m, a2 + 0x34u, 0u);                                      /* 0x0244BC clr.l $34(a2) */
    wr32(m, a2 + 0x38u, 0u);                                      /* 0x0244C0 clr.l $38(a2) */
    wr32(m, a2 + 0x3Cu, 0u);                                      /* 0x0244C4 clr.l $3c(a2) */
    wr32(m, a2 + 0x40u, 0u);                                      /* 0x0244C8 clr.l $40(a2) */
    wr16(m, a2 + 0x62u, 0u);                                      /* 0x0244CC clr.w $62(a2) */
    r->d[7] = 5u;                                                 /* 0x0244D0 moveq #$5,d7 */
    push_long(m, r, 0x000244D6u);                                 /* 0x0244D2 jsr $24688(pc) */
    return sKk_024688(m, r);
}

int Kk_0245CA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    const uint32_t a3 = r->a[3];
    int16_t d0, cmp_x;

    if (r->pc == 0x0002418Eu) goto L_02418E;         /* the restart jump of the other parts of this task */
    if (r->pc != 0x000245CAu) return -1;

    /* 0x0245CA  bra.w $2418e */
L_02418E:
    /* 0x02418E  move.w $4(a3), d0 */
    d0 = (int16_t)rd16(m, a3 + 4u);
    /* 0x024192  sub.w ([$6c, a3], $4), d0 */
    d0 = (int16_t)((uint16_t)d0 - rd16(m, rd32(m, a3 + 0x6Cu) + 4u));
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    /* 0x02419A  bmi.b $241ac */
    if (d0 >= 0) {
        /* 0x02419C  move.w $4(a3), d0 ; 0x0241A0  addi.w #$20, d0 */
        d0 = (int16_t)(rd16(m, a3 + 4u) + 0x20u);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        /* 0x0241A4  cmp.w $4(a2), d0 ; 0x0241A8  bgt.b $241be */
        cmp_x = (int16_t)rd16(m, a2 + 4u);
        if (d0 > cmp_x)
            goto L_0241BE;
        /* 0x0241AA  bra.b $241ba */
    } else {
        /* 0x0241AC  move.w $4(a3), d0 ; 0x0241B0  subi.w #$20, d0 */
        d0 = (int16_t)(rd16(m, a3 + 4u) - 0x20u);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        /* 0x0241B4  cmp.w $4(a2), d0 ; 0x0241B8  blt.b $241be */
        cmp_x = (int16_t)rd16(m, a2 + 4u);
        if (d0 < cmp_x)
            goto L_0241BE;
    }
    /* 0x0241BA  jsr $2449e(pc) */
    push_long(m, r, 0x000241BEu);
    if (sKk_02449E(m, r) < 0) return -1;
    if (r->pc == 0x00000A86u) return 0;              /* it waits in the middle of the turn */

L_0241BE:
    /* 0x0241BE  lea.l $24a4e(pc), a4 */
    r->a[4] = 0x00024A4Eu;
    /* 0x0241C2  clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x0241C6  clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x0241CA  clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x0241CE  clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x0241D2  clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x0241D6  move.w #$f, $10(a2) */
    wr16(m, a2 + 0x10u, 0x000Fu);
    r->pc = 0x000241DCu;
    if (Kk_0241DC(m, r) < 0) return -1;
    if (r->pc == 0x0002418Eu) goto L_02418E;         /* 0x02431A, 0x02437C, 0x02441E, 0x024482, 0x02467E bra.w $2418e */
    return 0;
}
