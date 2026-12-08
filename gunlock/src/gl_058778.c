/* ROM 0x058778: twin of 0x058620 for the A4+0xC4 phase: build the two
 * 4-corner boxes (tables 0x58718 / 0x58748), test them against the enemy box
 * map with 0x25676 and fold the hit bits into D6; the no-hit path returns. */
#include "gl_auto.h"

/* ---- ROM 0x025676 / 0x0256AA / 0x025930: enemy box-map test -------------
 * 0x25676 is not in gl_auto.h yet; it is a 3-instruction entry (jsr 0x256AA,
 * bra.w 0x25930) into the box scan 0x256AA and the overlay test 0x25930, both
 * leaves, so both are modelled here. */

static void sGl_025930(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0256AA: scan the 0x20/0x26-byte box records at A5-0x3CF0 for the
 * dirty rectangle (D2..D5) and accumulate the sprite-attribute bits in D1. */
static void sGl_0256AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, a1;
    uint32_t d0, d1, d2, d3, d4, d5;
    uint16_t cnt, w, rw;
    uint32_t v;

    d0 = r->d[0];

    /* 0x0256AA  move.l d7,-(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[7]);
    /* 0x0256AC  clr.w d1 */
    r->d[1] &= 0xFFFF0000u;
    /* 0x0256AE  move.w -$3cf8(a5),d7 ; 0x0256B2 bpl.b $256b8 */
    w = rd16(m, r->a[5] - 0x3CF8u);
    r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)w;
    if (w & 0x8000u) {
        /* 0x0256B4  move.l (a7)+,d7 ; 0x0256B6 rts */
        r->d[7] = rd32(m, r->a[7]);
        r->a[7] = sp + 4u;
        return;
    }
    cnt = w;
    /* 0x0256B8  lea -$3cf0(a5),a0 */
    a0 = r->a[5] - 0x3CF0u;

    for (;;) {
        d1 = r->d[1];
        d2 = r->d[2];
        d3 = r->d[3];
        d4 = r->d[4];
        d5 = r->d[5];
        r->a[0] = a0;

        /* 0x0256BC  cmp.l (a0)+,d5 ; 0x0256BE ble.b $256d8 */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d5 <= (int32_t)v)
            goto L_256D8;
        /* 0x0256C0  cmp.l (a0)+,d4 ; 0x0256C2 bgt.b $256e4 */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d4 > (int32_t)v)
            goto L_256E4;
        /* 0x0256C4  cmp.l (a0)+,d3 ; 0x0256C6 ble.b $256f0 */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d3 <= (int32_t)v)
            goto L_256F0;
        /* 0x0256C8  cmp.l (a0)+,d2 ; 0x0256CA ble.b $256fc */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d2 <= (int32_t)v)
            goto L_256FC;
        /* 0x0256CC  lea $10(a0),a0 ; 0x0256D0 dbra d7,$256bc */
        a0 += 0x10u;
        goto L_DBRA;

    L_256D8:
        /* 0x0256D8  lea $1c(a0),a0 */
        a0 += 0x1Cu;
        goto L_DBRA;
    L_256E4:
        /* 0x0256E4  lea $18(a0),a0 */
        a0 += 0x18u;
        goto L_DBRA;
    L_256F0:
        /* 0x0256F0  lea $14(a0),a0 */
        a0 += 0x14u;
        goto L_DBRA;

    L_256FC:
        /* 0x0256FC  tst.w (a0)+ ; 0x0256FE bne.b $2574e */
        rw = rd16(m, a0); a0 += 2u;
        if (rw != 0u)
            goto L_2574E;

        /* 0x025700  move.b ([$a,a0]),d0  (full ext 0x0161: bd 0x000A, A0)
         * 0x025706  andi.w #$3,d0 ; 0x02570A beq.w $257de */
        d0 = (d0 & 0xFFFFFF00u) | (uint32_t)rd8(m, rd32(m, a0 + 0x000Au));
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00000003u);
        if ((uint16_t)d0 == 0u)
            goto L_257DE;

        /* 0x02570E  movem.l d2-d3,-(a7) */
        push_movem(m, r, 0x000Cu);
        /* 0x025712  move.w #$3fff,d3 ; 0x025716 move.w (a0),d2
         * 0x025718 move.w d1,d0 ; 0x02571A and.w d3,d2 ; 0x02571C and.w d3,d0
         * 0x02571E add.w d2,d0 ; 0x025720 cmp.w d3,d0 ; 0x025722 bcs.b $25726
         * 0x025724 move.w d3,d0 */
        d3 = (d3 & 0xFFFF0000u) | 0x00003FFFu;
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0x0000FFFFu);
        d2 = (d2 & 0xFFFF0000u) | (d2 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) | (d0 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2);
        if (!((uint16_t)d0 < 0x3FFFu))
            d0 = (d0 & 0xFFFF0000u) | 0x00003FFFu;
        /* 0x025726  or.w (a0)+,d1 ; 0x025728 andi.w #$c000,d1
         * 0x02572C add.w d0,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)((uint16_t)d1 | rd16(m, a0));
        a0 += 2u;
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0000C000u);
        d1 = (d1 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d0);
        /* 0x02572E  tst.b -$34ee(a5) ; 0x025732 bne.b $25736 ; 0x025734 clr.w d1 */
        if (rd8(m, r->a[5] - 0x34EEu) == 0u)
            d1 &= 0xFFFF0000u;
        /* 0x025736  movem.l (a7)+,d2-d3 ; 0x02573A addq.l #$8,a0
         * 0x02573C movea.l (a0)+,a1 ; 0x02573E andi.b #$fc,(a1)
         * 0x025742 ori.b #$c,(a1) */
        d2 = rd32(m, r->a[7]);
        d3 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        a0 += 8u;
        a1 = rd32(m, a0); a0 += 4u;
        wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFCu));
        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x0Cu));
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;
        goto L_DBRA;

    L_2574E:
        /* 0x02574E  cmp.l $2(a0),d2 ; 0x025752 bgt.b $25796 */
        if ((int32_t)d2 > (int32_t)rd32(m, a0 + 0x0002u))
            goto L_25796;
        /* 0x025754  btst.b #$0,([$a,a0]) ; 0x02575C beq.b $25796 */
        if (!(rd8(m, rd32(m, a0 + 0x000Au)) & 0x01u))
            goto L_25796;
        /* 0x02575E  movem.l d2-d3,-(a7) */
        push_movem(m, r, 0x000Cu);
        /* 0x025762..0x025776 */
        d3 = (d3 & 0xFFFF0000u) | 0x00003FFFu;
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0x0000FFFFu);
        d2 = (d2 & 0xFFFF0000u) | (d2 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) | (d0 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2);
        if (!((uint16_t)d0 < 0x3FFFu))
            d0 = (d0 & 0xFFFF0000u) | 0x00003FFFu;
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)((uint16_t)d1 | rd16(m, a0));
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0000C000u);
        d1 = (d1 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d0);
        /* 0x02577E  movea.l $a(a0),a1 ; 0x025782 andi.b #$fe,(a1)
         * 0x025786 ori.b #$4,(a1) */
        a1 = rd32(m, a0 + 0x000Au);
        wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFEu));
        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x04u));
        /* 0x02578A  tst.b -$34ee(a5) ; 0x02578E bne.b $25792 ; 0x025790 clr.w d1 */
        if (rd8(m, r->a[5] - 0x34EEu) == 0u)
            d1 &= 0xFFFF0000u;
        /* 0x025792  movem.l (a7)+,d2-d3 */
        d2 = rd32(m, r->a[7]);
        d3 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

    L_25796:
        /* 0x025796  cmp.l $6(a0),d3 ; 0x02579A ble.b $257de */
        if ((int32_t)d3 <= (int32_t)rd32(m, a0 + 0x0006u))
            goto L_257DE;
        /* 0x02579C  btst.b #$1,([$a,a0]) ; 0x0257A4 beq.b $257de */
        if (!(rd8(m, rd32(m, a0 + 0x000Au)) & 0x02u))
            goto L_257DE;
        /* 0x0257A6  movem.l d2-d3,-(a7) */
        push_movem(m, r, 0x000Cu);
        /* 0x0257AA..0x0257BE */
        d3 = (d3 & 0xFFFF0000u) | 0x00003FFFu;
        d2 = (d2 & 0xFFFF0000u) | (uint32_t)rd16(m, a0);
        d0 = (d0 & 0xFFFF0000u) | (d1 & 0x0000FFFFu);
        d2 = (d2 & 0xFFFF0000u) | (d2 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) | (d0 & d3 & 0x0000FFFFu);
        d0 = (d0 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d0 + (uint16_t)d2);
        if (!((uint16_t)d0 < 0x3FFFu))
            d0 = (d0 & 0xFFFF0000u) | 0x00003FFFu;
        d1 = (d1 & 0xFFFF0000u) | (uint32_t)((uint16_t)d1 | rd16(m, a0));
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0000C000u);
        d1 = (d1 & 0xFFFF0000u) |
             (uint32_t)(uint16_t)((uint16_t)d1 + (uint16_t)d0);
        /* 0x0257C6  movea.l $a(a0),a1 ; 0x0257CA andi.b #$fd,(a1)
         * 0x0257CE ori.b #$8,(a1) */
        a1 = rd32(m, a0 + 0x000Au);
        wr8(m, a1, (uint8_t)(rd8(m, a1) & 0xFDu));
        wr8(m, a1, (uint8_t)(rd8(m, a1) | 0x08u));
        /* 0x0257D2  tst.b -$34ee(a5) ; 0x0257D6 bne.b $257da ; 0x0257D8 clr.w d1 */
        if (rd8(m, r->a[5] - 0x34EEu) == 0u)
            d1 &= 0xFFFF0000u;
        /* 0x0257DA  movem.l (a7)+,d2-d3 */
        d2 = rd32(m, r->a[7]);
        d3 = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        r->d[1] = d1;
        r->d[2] = d2;
        r->d[3] = d3;

    L_257DE:
        /* 0x0257DE  lea $e(a0),a0 */
        a0 += 0x0Eu;

    L_DBRA:
        /* 0x0256D0 / 0x0256DC / 0x025746 / 0x0257E2  dbra d7 */
        cnt = (uint16_t)(cnt - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint32_t)cnt;
        r->a[0] = a0;   /* A0 keeps the advanced 68k value */
        if (cnt != 0xFFFFu)
            continue;
        break;
    }

    /* 0x0256D4  move.l (a7)+,d7 ; 0x0256D6 rts */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] = sp + 4u;
}

/* ROM 0x025930: the two overlay-rectangle tests at A5-0x34AC / A5-0x33AC. */
static void sGl_025930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d0, d2, d3, d4, d5;
    uint32_t v;

    d2 = r->d[2]; d3 = r->d[3]; d4 = r->d[4]; d5 = r->d[5];
    a0 = r->a[0];
    /* 0x025930  moveq #$0,d0 ; 0x025932 btst.b #$0,-$34ee(a5)
     * 0x025938 beq.b $25956 */
    d0 = 0u;
    if (rd8(m, r->a[5] - 0x34EEu) & 0x01u) {
        /* 0x02593A  lea -$34ac(a5),a0 */
        a0 = r->a[5] - 0x34ACu;
        /* 0x02593E  cmp.l (a0)+,d3 ; 0x025940 ble.b $25956 */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d3 > (int32_t)v) {
            /* 0x025942  cmp.l (a0)+,d2 ; 0x025944 bgt.b $25956 */
            v = rd32(m, a0); a0 += 4u;
            if ((int32_t)d2 <= (int32_t)v) {
                /* 0x025946  cmp.l (a0)+,d5 ; 0x025948 ble.b $25956 */
                v = rd32(m, a0); a0 += 4u;
                if ((int32_t)d5 > (int32_t)v) {
                    /* 0x02594A  cmp.l (a0)+,d4 ; 0x02594C bgt.b $25956 */
                    v = rd32(m, a0); a0 += 4u;
                    if ((int32_t)d4 <= (int32_t)v) {
                        /* 0x02594E  bset.b #$7,-$34c4(a5) ; 0x025954 moveq #$ff,d0 */
                        wr8(m, r->a[5] - 0x34C4u,
                            (uint8_t)(rd8(m, r->a[5] - 0x34C4u) | 0x80u));
                        d0 = 0xFFFFFFFFu;
                    }
                }
            }
        }
    }
    /* 0x025956  btst.b #$1,-$34ee(a5) ; 0x02595C beq.b $2597a */
    if (rd8(m, r->a[5] - 0x34EEu) & 0x02u) {
        /* 0x02595E  lea -$33ac(a5),a0 */
        a0 = r->a[5] - 0x33ACu;
        /* 0x025962  cmp.l (a0)+,d3 ; 0x025964 ble.b $2597a */
        v = rd32(m, a0); a0 += 4u;
        if ((int32_t)d3 > (int32_t)v) {
            /* 0x025966  cmp.l (a0)+,d2 ; 0x025968 bgt.b $2597a */
            v = rd32(m, a0); a0 += 4u;
            if ((int32_t)d2 <= (int32_t)v) {
                /* 0x02596A  cmp.l (a0)+,d5 ; 0x02596C ble.b $2597a */
                v = rd32(m, a0); a0 += 4u;
                if ((int32_t)d5 > (int32_t)v) {
                    /* 0x02596E  cmp.l (a0)+,d4 ; 0x025970 bgt.b $2597a */
                    v = rd32(m, a0); a0 += 4u;
                    if ((int32_t)d4 <= (int32_t)v) {
                        /* 0x025972  bset.b #$7,-$33c4(a5) ; 0x025978 moveq #$ff,d0 */
                        wr8(m, r->a[5] - 0x33C4u,
                            (uint8_t)(rd8(m, r->a[5] - 0x33C4u) | 0x80u));
                        d0 = 0xFFFFFFFFu;
                    }
                }
            }
        }
    }
    /* 0x02597A  tst.w d0 ; 0x02597C rts */
    r->d[0] = d0;
    r->a[0] = a0;   /* A0 keeps the last (a0)+ cursor */
    r->a[7] = sp + 4u;
}

/* ROM 0x025676: jsr 0x256AA ; bra.w 0x25930 (0x25930 does the rts). */
static void sGl_025676(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002567Au);
    sGl_0256AA(m, r);
    sGl_025930(m, r);
}


int Gl_058778(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a2, x, y, d0, d1, d6, d7;
    uint16_t cnt;

    /* 0x058778  move.b $c4(a4),d0 ; 0x05877C bne.b $58794 */
    d0 = (r->d[0] & 0xFFFFFF00u) | (uint32_t)rd8(m, a4 + 0x00C4u);
    r->d[0] = d0;
    if ((uint8_t)d0 == 0u) {
        /* 0x05877E  lea $58718(pc),a2 ; 0x058782 moveq #$2,d7
         * 0x058784 moveq #$0,d6 ; 0x058786 move.w #$23f,$2dc(a4)
         * 0x05878C move.b #$1,$2de(a4) ; 0x058792 bra.b $587a6 */
        a2 = 0x00058718u;
        d7 = 2u;
        d6 = 0u;
        wr16(m, a4 + 0x02DCu, 0x023Fu);
        wr8(m, a4 + 0x02DEu, 0x01u);
    } else {
        /* 0x058794  lea $58748(pc),a2 ; 0x058798 moveq #$2,d7
         * 0x05879A moveq #$0,d6 ; 0x05879C move.b #$2,$2de(a4)
         * 0x0587A2 clr.w $2dc(a4) */
        a2 = 0x00058748u;
        d7 = 2u;
        d6 = 0u;
        wr8(m, a4 + 0x02DEu, 0x02u);
        wr16(m, a4 + 0x02DCu, 0u);
    }
    r->a[2] = a2;
    r->d[6] = d6;
    r->d[7] = d7;

    for (;;) {
        /* 0x0587A6  movem.l (a2)+,d2-d5 */
        r->d[2] = rd32(m, a2);
        r->d[3] = rd32(m, a2 + 4u);
        r->d[4] = rd32(m, a2 + 8u);
        r->d[5] = rd32(m, a2 + 12u);
        a2 += 16u;
        r->a[2] = a2;
        /* 0x0587AA  add.l $8(a4),d2 ; 0x0587AE add.l $8(a4),d3
         * 0x0587B2 add.l $c(a4),d4 ; 0x0587B6 add.l $c(a4),d5 */
        x = rd32(m, a4 + 0x0008u);
        y = rd32(m, a4 + 0x000Cu);
        r->d[2] += x;
        r->d[3] += x;
        r->d[4] += y;
        r->d[5] += y;
        /* 0x0587BA  jsr $25676.l */
        push_long(m, r, 0x000587C0u);
        sGl_025676(m, r);

        /* 0x0587C0  move.w d1,d0 ; 0x0587C2 andi.w #$c000,d1
         * 0x0587C6 andi.w #$3fff,d0 ; 0x0587CA add.l d0,d6
         * 0x0587CC andi.w #$3fff,d6 ; 0x0587D0 swap d6 ; 0x0587D2 or.w d1,d6
         * 0x0587D4 swap d6 */
        d1 = r->d[1];
        d0 = (r->d[0] & 0xFFFF0000u) | (d1 & 0x0000FFFFu);
        d1 = (d1 & 0xFFFF0000u) | (d1 & 0x0000C000u);
        d0 = (d0 & 0xFFFF0000u) | (d0 & 0x00003FFFu);
        d6 = r->d[6] + d0;
        d6 = (d6 & 0xFFFF0000u) | (d6 & 0x00003FFFu);
        d6 = (d6 << 16) | (d6 >> 16);
        d6 = (d6 & 0xFFFF0000u) | ((d6 | d1) & 0x0000FFFFu);
        d6 = (d6 << 16) | (d6 >> 16);
        r->d[1] = d1;
        r->d[6] = d6;
        /* 0x0587D6  dbra d7,$587a6 */
        cnt = (uint16_t)((uint16_t)d7 - 1u);
        d7 = (d7 & 0xFFFF0000u) | (uint32_t)cnt;
        r->d[7] = d7;
        if (cnt != 0xFFFFu)
            continue;
        break;
    }

    /* 0x0587DA  move.w d6,d0 ; 0x0587DC beq.w $5886e */
    d0 = (r->d[0] & 0xFFFF0000u) | (d6 & 0x0000FFFFu);
    r->d[0] = d0;
    if ((uint16_t)d6 == 0u) {
        /* 0x05886E  rts */
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0587E0..0x058866: hit reaction (writes A4+0x78, phase A4+0xC4, calls
     * 0x3BBAA which is not translated): no captured call reaches it
     * (D6 == 0 in every pair) -> 0x0587E0 */
    return -1;
}
