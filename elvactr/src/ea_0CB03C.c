/* ROM 0x0CB03C: drive the stage-1 elevator "floor indicator" arrow. The two
 * actor columns (A5-0x840 / A5+0x9C, words at -0x788 / +0x154) are compared
 * with the two cmp2 window pairs at 0x0CB034 / 0x0CB038; a move request arms
 * either the up (A5+0x1C50 = 1, +0x1C4E = 1) or the down (-1 / 0x0F) ramp, the
 * ramp is expanded into 0x0C92A8 tile rows, and the final state picks one of
 * three 0x0C9302 arrow rows at 0x62B400. */
#include "ea_auto.h"

/* cmp2.w (ea),Dn on the signed pair at ea/ea+2: C set when outside. */
static int cmp2_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0C92A8: fill 0xE8 words with D0, at 0x626230 (0x626200 when A5-0x7EC2
 * is set). A1/D1 come back as the ROM leaves them. */
static void s_C92A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00626230u;
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0x00E7u;

    /* 0x0C92A8 move.w #$e7,d1 ; 0x0C92AC lea.l $626230.l,a0 ;
     * 0x0C92B2 tst.w -$7ec2(a5) ; 0x0C92B6 beq.b $c92be ;
     * 0x0C92B8 lea.l $626200.l,a0 */
    if (rd16(m, a5 - 0x7EC2u) != 0u)
        a0 = 0x00626200u;
    for (;;) {
        /* 0x0C92BE move.w d0,(a0)+ ; 0x0C92C0 dbra d1,$c92be */
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        if (d1 == 0u) {
            d1 = 0xFFFFu;
            break;
        }
        d1 = (uint16_t)(d1 - 1u);
    }
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                     /* 0x0C92C4 rts */
}

/* 0x0C9302: fill 0xE8 words with D0 from A0 (offset by 0x30 when
 * A5-0x7EC2 is clear). */
static void s_C9302(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0];
    uint32_t d1 = 0x00E7u;

    /* 0x0C9302 move.w #$e7,d1 ; 0x0C9306 tst.w -$7ec2(a5) ;
     * 0x0C930A bne.b $c9310 ; 0x0C930C lea.l $30(a0),a0 */
    if (rd16(m, a5 - 0x7EC2u) == 0u)
        a0 += 0x30u;
    for (;;) {
        /* 0x0C9310 move.w d0,(a0)+ ; 0x0C9312 dbra d1,$c9310 */
        wr16(m, a0, (uint16_t)d0);
        a0 += 2u;
        if (d1 == 0u) {
            d1 = 0xFFFFu;
            break;
        }
        d1 = (uint16_t)(d1 - 1u);
    }
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    r->a[7] += 4u;                                     /* 0x0C9316 rts */
}

int Ea_0CB03C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d7;

    /* 0x0CB03C moveq #$0,d1 ; 0x0CB03E tst.w -$840(a5) ; 0x0CB042 beq.b $cb05e */
    d1 = 0u;
    if (rd16(m, a5 - 0x0840u) != 0u) {
        /* 0x0CB044 move.w -$788(a5),d0 ; 0x0CB048 cmp2.w {0x00C0,0x01E0},d0 ;
         * 0x0CB04E bcc.b $cb054 ; 0x0CB050 moveq #$1,d1 ; 0x0CB052 bra.b $cb05e */
        d0 = set_word(r->d[0], rd16(m, a5 - 0x0788u));
        if (cmp2_out(m, 0x0CB038u, (uint16_t)d0)) {
            d1 = 1u;                               /* outside the outer window */
        } else {
            /* 0x0CB054 cmp2.w {0x00D0,0x01D0},d0 ; 0x0CB05A bcs.b $cb05e ;
             * 0x0CB05C moveq #$ff,d1 */
            if (!cmp2_out(m, 0x0CB034u, (uint16_t)d0))
                d1 = 0xFFFFFFFFu;                  /* moveq #$ff sign-extends */
        }
    }
    r->d[1] = d1;

    /* 0x0CB05E moveq #$0,d2 ; 0x0CB060 tst.w $9c(a5) ; 0x0CB064 beq.b $cb080 */
    d2 = 0u;
    if (rd16(m, a5 + 0x009Cu) != 0u) {
        /* 0x0CB066 move.w $154(a5),d0 ; 0x0CB06A cmp2.w {0x00C0,0x01E0},d0 ;
         * 0x0CB070 bcc.b $cb076 ; 0x0CB072 moveq #$1,d2 ; 0x0CB074 bra.b $cb080 */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x0154u));
        if (cmp2_out(m, 0x0CB038u, (uint16_t)d0)) {
            d2 = 1u;
        } else {
            /* 0x0CB076 cmp2.w {0x00D0,0x01D0},d0 ; 0x0CB07C bcs.b $cb080 ;
             * 0x0CB07E moveq #$ff,d2 */
            if (!cmp2_out(m, 0x0CB034u, (uint16_t)d0))
                d2 = 0xFFFFFFFFu;
        }
    }
    r->d[2] = d2;

    /* 0x0CB080 move.w d1,d3 ; 0x0CB082 or.w d2,d3 ; 0x0CB084 beq.w $cb0c0 */
    d3 = set_word(r->d[3], (uint16_t)d1);
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 | (uint16_t)d2));
    r->d[3] = d3;
    if ((uint16_t)d3 != 0u) {
        /* 0x0CB088 bpl.b $cb0a6 */
        if ((int16_t)(uint16_t)d3 < 0) {
            /* 0x0CB08A tst.b $1c4c(a5) ; 0x0CB08E bne.w $cb0c0 */
            if (rd8(m, a5 + 0x1C4Cu) == 0u) {
                /* 0x0CB092 move.w #$1,$1c50(a5) ; 0x0CB098 move.w #$1,$1c4e(a5) ;
                 * 0x0CB09E move.b #$1,$1c4c(a5) */
                wr16(m, a5 + 0x1C50u, 0x0001u);
                wr16(m, a5 + 0x1C4Eu, 0x0001u);
                wr8(m, a5 + 0x1C4Cu, 0x01u);
            }
        } else {
            /* 0x0CB0A6 tst.b $1c4c(a5) ; 0x0CB0AA bpl.w $cb0c0 */
            if ((rd8(m, a5 + 0x1C4Cu) & 0x80u) != 0u) {
                /* 0x0CB0AE move.w #$ffff,$1c50(a5) ;
                 * 0x0CB0B4 move.w #$f,$1c4e(a5) ;
                 * 0x0CB0BA move.b #$1,$1c4c(a5) */
                wr16(m, a5 + 0x1C50u, 0xFFFFu);
                wr16(m, a5 + 0x1C4Eu, 0x000Fu);
                wr8(m, a5 + 0x1C4Cu, 0x01u);
            }
        }
    }

    /* 0x0CB0C0 tst.b $1c4c(a5) ; 0x0CB0C4 ble.b $cb118 */
    if ((int8_t)rd8(m, a5 + 0x1C4Cu) > 0) {
        /* 0x0CB0C6 move.w $1c50(a5),d0 ; 0x0CB0CA add.w d0,$1c4e(a5) ;
         * 0x0CB0CE move.w $1c4e(a5),d0 ; 0x0CB0D2 lsr.w #$1,d0 ;
         * 0x0CB0D4 move.w d0,d7 */
        d0 = set_word(r->d[0], rd16(m, a5 + 0x1C50u));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a5 + 0x1C4Eu)));
        wr16(m, a5 + 0x1C4Eu, (uint16_t)d0);
        d0 = set_word(d0, rd16(m, a5 + 0x1C4Eu));
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> 1));
        d7 = set_word(r->d[7], (uint16_t)d0);
        /* 0x0CB0D6 moveq #$8,d1 ; 0x0CB0D8 sub.w d0,d1 ;
         * 0x0CB0DA lsl.w #$4,d0 ; 0x0CB0DC or.w d7,d0 ;
         * 0x0CB0DE addi.w #$77,d0 */
        d1 = 8u;
        d1 = (uint16_t)((uint16_t)d1 - (uint16_t)d0);
        d0 = (uint16_t)((uint16_t)d0 << 4);
        d0 = (uint16_t)((uint16_t)d0 | (uint16_t)d7);
        d0 = (uint16_t)((uint16_t)d0 + 0x0077u);
        /* 0x0CB0E2 move.w d1,d2 ; 0x0CB0E4 lsl.w #$4,d1 ; 0x0CB0E6 or.w d2,d1 ;
         * 0x0CB0E8 addi.w #$77,d1 */
        d2 = (uint16_t)d1;
        d1 = (uint16_t)((uint16_t)d1 << 4);
        d1 = (uint16_t)((uint16_t)d1 | (uint16_t)d2);
        d1 = (uint16_t)((uint16_t)d1 + 0x0077u);
        /* 0x0CB0EC lsl.w #$8,d0 ; 0x0CB0EE or.w d1,d0 ; 0x0CB0F0 bsr.w $c92a8 */
        d0 = (uint16_t)((uint16_t)d0 << 8);
        d0 = (uint16_t)((uint16_t)d0 | (uint16_t)d1);
        r->d[0] = set_word(r->d[0], (uint16_t)d0);
        r->d[1] = set_word(r->d[1], (uint16_t)d1);
        r->d[2] = set_word(r->d[2], (uint16_t)d2);
        r->d[7] = d7;
        push_long(m, r, 0x0CB0F4u);
        s_C92A8(m, r);
        /* 0x0CB0F4 tst.w d7 ; 0x0CB0F6 bne.b $cb106 */
        if ((uint16_t)d7 == 0u) {
            /* 0x0CB0F8 sf.b $1c4c(a5) ; 0x0CB0FC move.w #$bbbb,d0 ;
             * 0x0CB100 bsr.w $c92a8 ; 0x0CB104 bra.b $cb118 */
            wr8(m, a5 + 0x1C4Cu, 0x00u);
            r->d[0] = set_word(r->d[0], 0xBBBBu);
            push_long(m, r, 0x0CB104u);
            s_C92A8(m, r);
        } else if ((uint16_t)d7 == 8u) {
            /* 0x0CB106 cmpi.w #$8,d7 ; 0x0CB10A bne.b $cb118 ;
             * 0x0CB10C st.b $1c4c(a5) ; 0x0CB110 move.w #$bbbb,d0 ;
             * 0x0CB114 bsr.w $c92a8 */
            wr8(m, a5 + 0x1C4Cu, 0xFFu);
            r->d[0] = set_word(r->d[0], 0xBBBBu);
            push_long(m, r, 0x0CB118u);
            s_C92A8(m, r);
        }
    }

    /* 0x0CB118 move.w $1c4c(a5),d0 ; 0x0CB11C cmp.b $1c4c(a5),d0 ;
     * 0x0CB120 beq.b $cb174 */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x1C4Cu));
    r->d[0] = d0;
    if ((uint8_t)d0 == rd8(m, a5 + 0x1C4Cu))
        goto done;
    /* 0x0CB122 tst.b $1c4c(a5) ; 0x0CB126 bgt.b $cb142 ; 0x0CB128 bmi.b $cb15c */
    if ((int8_t)rd8(m, a5 + 0x1C4Cu) > 0) {
        /* 0x0CB142 move.w #$700d,d0 ; lea.l $62b400,a0 ; bsr.w $c9302 ;
         * 0x0CB150 st.b $1c36(a5) ; 0x0CB154 move.w #$101,$1c4c(a5) */
        r->d[0] = set_word(r->d[0], 0x700Du);
        r->a[0] = 0x0062B400u;
        push_long(m, r, 0x0CB150u);
        s_C9302(m, r);
        wr8(m, a5 + 0x1C36u, 0xFFu);
        wr16(m, a5 + 0x1C4Cu, 0x0101u);
    } else if ((int8_t)rd8(m, a5 + 0x1C4Cu) < 0) {
        /* 0x0CB15C move.w #$f00d,d0 ; lea.l $62b400,a0 ; bsr.w $c9302 ;
         * 0x0CB16A sf.b $1c36(a5) ; 0x0CB16E move.w #$ffff,$1c4c(a5) */
        r->d[0] = set_word(r->d[0], 0xF00Du);
        r->a[0] = 0x0062B400u;
        push_long(m, r, 0x0CB16Au);
        s_C9302(m, r);
        wr8(m, a5 + 0x1C36u, 0x00u);
        wr16(m, a5 + 0x1C4Cu, 0xFFFFu);
    } else {
        /* 0x0CB12A move.w #$300d,d0 ; lea.l $62b400,a0 ; bsr.w $c9302 ;
         * 0x0CB138 sf.b $1c36(a5) ; 0x0CB13C clr.w $1c4c(a5) */
        r->d[0] = set_word(r->d[0], 0x300Du);
        r->a[0] = 0x0062B400u;
        push_long(m, r, 0x0CB138u);
        s_C9302(m, r);
        wr8(m, a5 + 0x1C36u, 0x00u);
        wr16(m, a5 + 0x1C4Cu, 0x0000u);
    }

done:
    r->a[7] += 4u;                                     /* 0x0CB174 rts */
    return 0;
}
