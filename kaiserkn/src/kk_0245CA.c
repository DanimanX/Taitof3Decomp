/* ROM 0x0245CA: task segment; branch to 0x02418E, turn to face opponent via 0x02449E if out of range, and advance one animation frame via 0x024688 (yields at jsr $A86). */
#include "kk_auto.h"

/* 0x024688 (no capture reaches it yet, not counted): advance animation frame for A2/A4, update velocity/position, call Kk_024780 + optional Kk_03C5CC/Kk_03C546, then yield 1 frame via jsr $A86. */
static int kk_024688(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a4 = r->a[4];
    int16_t d0, d1;
    uint32_t y;

L_024688:
    /* 0x024688  addq.w #$1, $62(a2) */
    wr16(m, a2 + 0x62u, (uint16_t)(rd16(m, a2 + 0x62u) + 1u));
    /* 0x02468C  move.w $62(a2), d0 */
    d0 = (int16_t)rd16(m, a2 + 0x62u);
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
L_024690:
    /* 0x024690  move.w (a4), d1 */
    d1 = (int16_t)rd16(m, a4);
    r->d[1] = set_word(r->d[1], (uint16_t)d1);
    /* 0x024692  bpl.b $2469e */
    if (d1 < 0) {
        /* 0x024694  movea.l $2(a4), a4 */
        a4 = rd32(m, a4 + 2u);
        r->a[4] = a4;
        /* 0x024698  clr.w $62(a2) */
        wr16(m, a2 + 0x62u, 0u);
        /* 0x02469C  bra.b $24688 */
        goto L_024688;
    }
    /* 0x02469E  cmp.w d1, d0 ; 0x0246A0  ble.b $246b4 */
    if (d0 > d1) {
        /* 0x0246A2  tst.l $c(a4) */
        if (rd32(m, a4 + 0x0Cu) != 0u) {
            /* 0x0246A8  lea.l $1a(a4), a4 */
            a4 += 0x1Au;
        } else {
            /* 0x0246AE  lea.l $10(a4), a4 */
            a4 += 0x10u;
        }
        r->a[4] = a4;
        /* 0x0246AC/0x0246B2  bra.b $24690 */
        goto L_024690;
    }
    /* 0x0246B4  move.l $34(a2), d1 ; 0x0246B8  add.l d1, $4(a2) */
    r->d[1] = rd32(m, a2 + 0x34u);
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + r->d[1]);
    /* 0x0246BC  move.l $38(a2), d1 ; 0x0246C0  add.l d1, $34(a2) */
    r->d[1] = rd32(m, a2 + 0x38u);
    wr32(m, a2 + 0x34u, rd32(m, a2 + 0x34u) + r->d[1]);
    /* 0x0246C4  move.l $3c(a2), d1 ; 0x0246C8  add.l d1, $8(a2) */
    r->d[1] = rd32(m, a2 + 0x3Cu);
    y = rd32(m, a2 + 8u) + r->d[1];
    /* 0x0246CC  bpl.b $246d2 ; 0x0246CE  clr.l $8(a2) */
    wr32(m, a2 + 8u, (y & 0x80000000u) ? 0u : y);
    /* 0x0246D2  move.l $40(a2), d1 ; 0x0246D6  add.l d1, $3c(a2) */
    r->d[1] = rd32(m, a2 + 0x40u);
    wr32(m, a2 + 0x3Cu, rd32(m, a2 + 0x3Cu) + r->d[1]);
    /* 0x0246DA  cmpi.w #$1d, $14(a2) ; 0x0246E2  cmpi.w #$3, $58(a2) ; 0x0246EA  tst.b $1(a2) */
    if (rd16(m, a2 + 0x14u) == 0x1Du && (int16_t)rd16(m, a2 + 0x58u) > 3 && rd8(m, a2 + 1u) != 0u) {
        /* 0x0246F0..0x02471A (no capture reaches it yet, not counted) */
        wr16(m, a2 + 0x4Au, rd16(m, a2 + 0x48u));
        wr16(m, a2 + 0x48u, rd16(m, a2 + 0x46u));
        wr16(m, a2 + 0x46u, rd16(m, a2 + 0x44u));
        wr16(m, a2 + 0x44u, rd16(m, a2 + 4u));
        wr16(m, a2 + 0x2Au, rd16(m, a2 + 0x28u));
        wr16(m, a2 + 0x28u, rd16(m, a2 + 0x26u));
        wr16(m, a2 + 0x26u, rd16(m, a2 + 0x24u));
        wr16(m, a2 + 0x24u, rd16(m, a2 + 8u));
    }
    /* 0x024720  jsr $24780(pc) */
    push_long(m, r, 0x00024724u);
    if (Kk_024780(m, r) != 0)
        return -1;
    /* 0x024724  tst.l $c(a4) */
    if (rd32(m, r->a[4] + 0x0Cu) != 0u) {
        /* 0x02472A  movea.l a4, a0 */
        r->a[0] = r->a[4];
        /* 0x02472C  jsr $3c5cc.l */
        push_long(m, r, 0x00024732u);
        if (Kk_03C5CC(m, r) != 0)
            return -1;
    }
    /* 0x024732  tst.l $8(a4) */
    if (rd32(m, r->a[4] + 8u) != 0u) {
        /* 0x024738  movea.l a4, a0 */
        r->a[0] = r->a[4];
        /* 0x02473A  jsr $3c546.l */
        push_long(m, r, 0x00024740u);
        if (Kk_03C546(m, r) != 0)
            return -1;
    }
    /* 0x024740  move.w #$1, -(a7) */
    push_word(m, r, 1u);
    /* 0x024744  jsr $a86.w */
    push_long(m, r, 0x00024748u);
    r->pc = 0x000A86u;
    return 0;
}

/* 0x02449E (no capture reaches it yet, not counted): if facing differs from A3, play turn animation 0x024BCA (6 frames via 0x024688) and flip bit 8 of A2+0x0C. */
static int kk_02449E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t d0 = rd16(m, a2 + 0x0Cu);
    uint16_t d1 = rd16(m, r->a[3] + 0x0Cu);

    /* 0x02449E  move.w $c(a2), d0 */
    r->d[0] = set_word(r->d[0], d0);
    /* 0x0244A2  move.w $c(a3), d1 */
    r->d[1] = set_word(r->d[1], d1);
    /* 0x0244A6  eor.w d1, d0 */
    d0 ^= d1;
    r->d[0] = set_word(r->d[0], d0);
    /* 0x0244A8  beq.b $244e0 */
    if (d0 == 0u) {
        /* 0x0244E0  rts (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0244AA  bra.b $244b8 */
    /* 0x0244B8  lea.l $24bca(pc), a4 */
    r->a[4] = 0x00024BCAu;
    /* 0x0244BC  clr.l $34(a2) */
    wr32(m, a2 + 0x34u, 0u);
    /* 0x0244C0  clr.l $38(a2) */
    wr32(m, a2 + 0x38u, 0u);
    /* 0x0244C4  clr.l $3c(a2) */
    wr32(m, a2 + 0x3Cu, 0u);
    /* 0x0244C8  clr.l $40(a2) */
    wr32(m, a2 + 0x40u, 0u);
    /* 0x0244CC  clr.w $62(a2) */
    wr16(m, a2 + 0x62u, 0u);
    /* 0x0244D0  moveq #$5, d7 */
    r->d[7] = 5u;
    /* 0x0244D2  jsr $24688(pc) */
    push_long(m, r, 0x000244D6u);
    return kk_024688(m, r);
}

int Kk_0245CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    int16_t d0, d1, cmp_x;

    switch (r->pc) {
    case 0x000245CAu:
        goto L_0245CA;
    default:
        return -1;
    }

L_0245CA:
    /* 0x0245CA  bra.w $2418e */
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
    /* 0x0241BA  jsr $2449e(pc) (no capture reaches it yet, not counted) */
    push_long(m, r, 0x000241BEu);
    return kk_02449E(m, r);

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
    /* 0x0241DC  tst.w $58(a2) ; 0x0241E0  bne.w $244e2 */
    if (rd16(m, a2 + 0x58u) != 0u) {
        /* 0x0244E2 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x0241E4  cmpi.w #$4a, $58(a3) ; 0x0241EA  beq.w $24640 */
    if (rd16(m, a3 + 0x58u) == 0x004Au) {
        /* 0x024640 (no capture reaches it yet, not counted) */
        return -1;
    }
    /* 0x0241EE  tst.l $34(a3) ; 0x0241F2  bne.b $24224 */
    if (rd32(m, a3 + 0x34u) == 0u) {
        /* 0x0241F4  move.w $4(a2), d0 */
        d0 = (int16_t)rd16(m, a2 + 4u);
        /* 0x0241F8  move.w $4(a3), d1 */
        d1 = (int16_t)rd16(m, a3 + 4u);
        /* 0x0241FC  btst.b #$0, $c(a3) ; 0x024202  bne.b $24206 */
        if ((rd8(m, a3 + 0x0Cu) & 1u) == 0u) {
            /* 0x024204  exg.l d0, d1 */
            int16_t tmp = d0;
            d0 = d1;
            d1 = tmp;
            uint32_t td = (r->d[0] & 0xFFFF0000u) | (uint16_t)d1;
            r->d[0] = (r->d[1] & 0xFFFF0000u) | (uint16_t)d0;
            r->d[1] = td;
        } else {
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            r->d[1] = set_word(r->d[1], (uint16_t)d1);
        }
        /* 0x024206  subi.w #$20, d0 */
        d0 = (int16_t)((uint16_t)d0 - 0x20u);
        /* 0x02420A  sub.w d1, d0 */
        cmp_x = d0; /* the signed branches test N^V: they compare the two operands */
        d0 = (int16_t)((uint16_t)d0 - (uint16_t)d1);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        /* 0x02420C  blt.w $24380 */
        if (cmp_x < d1)
            goto L_024380;
        /* 0x024210  bgt.b $2427a */
        if (cmp_x > d1)
            goto L_02427A;
        /* 0x024212  cmpi.b #$1, $139a(a5) (no capture reaches it yet, not counted) */
        if (rd8(m, r->a[5] + 0x139Au) == 1u)
            return -1;
        /* 0x02421C  move.w $c(a3), $c(a2) */
        wr16(m, a2 + 0x0Cu, rd16(m, a3 + 0x0Cu));
        /* 0x024222  bra.b $2426e */
        goto L_02426E;
    } else {
        /* 0x024224  btst.b #$0, $c(a3) ; 0x02422A  beq.b $2424e */
        if ((rd8(m, a3 + 0x0Cu) & 1u) != 0u) {
            /* 0x02422C  move.w $4(a2), d0 */
            d0 = (int16_t)rd16(m, a2 + 4u);
            /* 0x024230  subi.w #$20, d0 */
            d0 = (int16_t)((uint16_t)d0 - 0x20u);
            /* 0x024234  sub.w $4(a3), d0 */
            d0 = (int16_t)((uint16_t)d0 - rd16(m, a3 + 4u));
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            /* 0x024238  bpl.b $24246 */
            if (d0 < 0) {
                /* 0x02423A  neg.w d0 */
                d0 = (int16_t)(0u - (uint16_t)d0);
                r->d[0] = set_word(r->d[0], (uint16_t)d0);
                /* 0x02423C  cmpi.w #$30, d0 ; 0x024240  bge.w $24380 */
                if (d0 >= 0x0030)
                    goto L_024380;
            } else {
                /* 0x024246  cmpi.w #$30, d0 ; 0x02424A  bge.b $2427a */
                if (d0 >= 0x0030)
                    goto L_02427A;
            }
        } else {
            /* 0x02424E  move.w $4(a3), d0 */
            d0 = (int16_t)rd16(m, a3 + 4u);
            /* 0x024252  subi.w #$20, d0 */
            d0 = (int16_t)((uint16_t)d0 - 0x20u);
            /* 0x024256  sub.w $4(a2), d0 */
            d0 = (int16_t)((uint16_t)d0 - rd16(m, a2 + 4u));
            r->d[0] = set_word(r->d[0], (uint16_t)d0);
            /* 0x02425A  bpl.b $24268 */
            if (d0 < 0) {
                /* 0x02425C  neg.w d0 */
                d0 = (int16_t)(0u - (uint16_t)d0);
                r->d[0] = set_word(r->d[0], (uint16_t)d0);
                /* 0x02425E  cmpi.w #$30, d0 ; 0x024262  bge.w $24380 */
                if (d0 >= 0x0030)
                    goto L_024380;
            } else {
                /* 0x024268  cmpi.w #$30, d0 ; 0x02426C  bge.b $2427a */
                if (d0 >= 0x0030)
                    goto L_02427A;
            }
        }
    }

L_02426E:
    /* 0x02426E  clr.w $5a(a2) (no capture reaches it yet, not counted) */
    wr16(m, a2 + 0x5Au, 0u);
    /* 0x024272  jsr $24688(pc) */
    push_long(m, r, 0x00024276u);
    return kk_024688(m, r);

L_02427A:
    /* 0x02427A  move.b $c(a3), d6 (no capture reaches it yet, not counted) */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Cu);
    /* 0x02427E  movem.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x024282  jsr $2449e(pc) */
    push_long(m, r, 0x00024286u);
    return kk_02449E(m, r);

L_024380:
    /* 0x024380  move.b $c(a3), d6 */
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | rd8(m, a3 + 0x0Cu);
    /* 0x024384  movem.l d6, -(a7) */
    push_long(m, r, r->d[6]);
    /* 0x024388  jsr $244ac(pc) */
    push_long(m, r, 0x0002438Cu);
    r->pc = 0x000244ACu;
    return Kk_0244AC(m, r);
}
