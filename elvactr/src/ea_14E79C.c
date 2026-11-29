/* ROM 0x14E79C: HUD timer readout.  Takes a 2-bit mode from the pad byte at
 * A5-0x6105; when the mode changed it latches it and re-arms the counters at
 * A5+0x3738 (0x257) / A5+0x373A (0x78).  A selector index built from the low
 * bits of A5+0x373E and A5+0x3748 is compared with that mode: on a match it
 * drops the counter, draws the fixed string at ROM 0x14F1E6 into 0x61CD22,
 * and runs Ea_14EE18, which latches the input flag at A5+0x3732 - if that flag
 * is set, both counters are cleared.  Finally, while A5+0x3738 is positive it
 * draws the "TIME:" string at ROM 0x14F1E0 and prints (counter / 0x3C) as one
 * decimal digit at 0x61CD2C. */
#include "ea_auto.h"

int Ea_14E79C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t q, rem, ab;

    /* 0x14E79C move.b -$6105(a5),d0 ; 0x14E7A0 andi.w #$3,d0 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a5 - 0x6105u);
    d0 = (d0 & 0xFFFF0000u) | ((d0 & 0xFFFFu) & 3u);

    /* 0x14E7A4 cmp.w $3730(a5),d0 ; 0x14E7A8 beq.w 0x14E7BC
     * 0x14E7AC..0x14E7B6 mode changed: latch it, re-arm both counters */
    if ((uint16_t)d0 != rd16(m, a5 + 0x3730u)) {
        wr16(m, a5 + 0x3730u, (uint16_t)d0);
        wr16(m, a5 + 0x3738u, 0x0257u);
        wr16(m, a5 + 0x373Au, 0x0078u);
    }

    /* 0x14E7BC move.w $373e(a5),d1 ; 0x14E7C4 andi.w #$1,d1
     * 0x14E7C0 move.w $3748(a5),d2 ; 0x14E7C8 andi.w #$1,d2
     * 0x14E7CC add.w d2,d2 ; 0x14E7CE add.w d2,d1
     * -> d1 = bit0(A5+0x373E) + 2 * bit0(A5+0x3748) */
    d1 = (d1 & 0xFFFF0000u) | (rd16(m, a5 + 0x373Eu) & 1u);
    d2 = (d2 & 0xFFFF0000u) | (rd16(m, a5 + 0x3748u) & 1u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + (d2 & 0xFFFFu));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + (d2 & 0xFFFFu));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x14E7D0 cmp.w d0,d1 ; 0x14E7D2 bne.w 0x14E80A */
    if ((uint16_t)d1 == (uint16_t)d0) {
        /* 0x14E7D6 move.w #$0,$3738(a5) */
        wr16(m, a5 + 0x3738u, 0u);

        /* 0x14E7DC move.w #$3a,-(a7) ; pea.l $61cd22 ; pea.l $14f1e6 ;
         * 0x14E7EC jsr $69f4 ; 0x14E7F2 lea $a(a7),a7
         * = Ea_0069F4(m, src = 0x14F1E6, dst = 0x61CD22, attr = 0x3A) */
        push_word(m, r, 0x003Au);
        push_long(m, r, 0x0061CD22u);
        push_long(m, r, 0x0014F1E6u);
        ab = r->a[7];                    /* stack level after the 3 arguments */
        push_long(m, r, 0x0014E7F2u);
        Ea_0069F4(m, r);
        /* Ea_0069F4's rts path leaves A7 = return-address + 4, so put back the
         * level the ROM's rts would leave: right after the arguments. */
        r->a[7] = ab + 10u;                            /* 0x14E7F2 lea $a(a7),a7 */

        /* 0x14E7F6 bsr.w 0x14EE18 ; 0x14E7FA beq.w 0x14E80A
         * The callee's last flag-setting instruction is tst.w $3732(a5), so
         * the beq skips the clear when that word is zero. */
        push_long(m, r, 0x0014E7FAu);
        Ea_14EE18(m, r);
        if (rd16(m, a5 + 0x3732u) != 0) {
            /* 0x14E7FE move.w #$0,$3738(a5) ; 0x14E804 move.w #$0,$373a(a5) */
            wr16(m, a5 + 0x3738u, 0u);
            wr16(m, a5 + 0x373Au, 0u);
        }
    }

    /* 0x14E80A tst.w $3738(a5) ; 0x14E80E ble.w 0x14E852 */
    if ((int16_t)rd16(m, a5 + 0x3738u) > 0) {
        /* 0x14E812 move.w #$3a,-(a7) ; pea.l $61cd22 ; pea.l $14f1e0 ;
         * 0x14E822 jsr $69f4 ; 0x14E828 lea $a(a7),a7 */
        push_word(m, r, 0x003Au);
        push_long(m, r, 0x0061CD22u);
        push_long(m, r, 0x0014F1E0u);
        ab = r->a[7];                    /* stack level after the 3 arguments */
        push_long(m, r, 0x0014E828u);
        Ea_0069F4(m, r);
        r->a[7] = ab + 10u;                            /* 0x14E828 lea $a(a7),a7 */

        /* 0x14E82C move.w $3738(a5),d0 ; 0x14E830 ext.l d0
         * 0x14E832 divu.w #$3c,d0 (quotient -> low word, remainder -> high
         * word of Dn; Dn unchanged on overflow) ; 0x14E836 ext.l d0 */
        d0 = (uint32_t)(int32_t)(int16_t)rd16(m, a5 + 0x3738u);
        q = d0 / 0x3Cu;
        rem = d0 % 0x3Cu;
        if (q <= 0xFFFFu)
            d0 = (rem << 16) | (q & 0xFFFFu);
        d0 = (uint32_t)(int32_t)(int16_t)(d0 & 0xFFFFu);
        r->d[0] = d0;

        /* 0x14E838 move.w #$3a,-(a7) ; pea.l $61cd2c ; move.w #$1,-(a7) ;
         * 0x14E846 move.l d0,-(a7) ; 0x14E848 jsr $6aa8 ; lea $c(a7),a7
         * = Ea_006AA8(m, value = d0, count = 1, dst = 0x61CD2C, attr = 0x3A) */
        push_word(m, r, 0x003Au);
        push_long(m, r, 0x0061CD2Cu);
        push_word(m, r, 0x0001u);
        push_long(m, r, d0);
        push_long(m, r, 0x0014E84Eu);
        Ea_006AA8(m, r);
        r->a[7] += 12u;                                /* 0x14E84E lea $c(a7),a7 */
    }

    r->a[7] = sp + 4u;                              /* 0x14E852 rts */
    return 0;
}
