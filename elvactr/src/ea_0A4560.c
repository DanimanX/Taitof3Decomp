/* ROM 0x0A4560: draw the "INSERT COIN / ADD COIN / TO CONTINUE" credit line
 * for one player. Depending on the A5-0x6105 bit selected by D6 it asks
 * 0x000AD6 (coin count) or 0x000B00 (start-window flag) whether the player may
 * start, then stamps the matching ROM strings through 0x0069F4 and the count
 * through 0x006AA8. */
#include "ea_auto.h"

/* 0x000B00: D0.b = the show-line flag built from A5-0x7F5E/-0x7F6E/-0x7F70. */
static void s_000B00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x000B00 move.w -$7f5e(a5),d0 ; 0x000B04 beq.b $b16 */
    d0 = set_word(r->d[0], rd16(m, a5 - 0x7F5Eu));
    if ((uint16_t)d0 == 0u) {
        /* 0x000B16 tst.w -$7f70(a5) ; 0x000B1A seq.b d0 */
        if (rd16(m, a5 - 0x7F70u) == 0u)
            d0 = (d0 & 0xFFFFFF00u) | 0xFFu;
        else
            d0 &= 0xFFFFFF00u;
    } else {
        /* 0x000B06 sub.w -$7f6e(a5),d0 ; 0x000B0A ble.b $b12 ;
         * 0x000B0C tst.w -$7f70(a5) ; 0x000B10 beq.b $b14 */
        uint16_t v = (uint16_t)((uint16_t)d0 - rd16(m, a5 - 0x7F6Eu));

        d0 = set_word(d0, v);
        if ((int16_t)v <= 0 || rd16(m, a5 - 0x7F70u) != 0u)
            d0 = 0u;                                   /* 0x000B12 moveq #$0,d0 */
    }
    r->d[0] = d0;
    r->a[7] += 4u;                                     /* 0x000B1C rts */
}

/* 0x006AA8: write (count) decimal digits of the 32-bit value into buffer,
 * right to left in word steps; D0 returns buffer + count*2. */
static void call_006AA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4u;
    uint32_t a0 = rd32(m, sp + 10u);                   /* arg2 $e(a6) */
    uint32_t v = rd32(m, sp + 4u);                     /* arg0 $8(a6) */
    uint16_t d1 = rd16(m, sp + 8u);                    /* arg1 $c(a6) */
    uint16_t d2 = (uint16_t)((rd16(m, sp + 14u) & 0x003Fu) << 1) << 8; /* $12(a6) */
    uint32_t d3, d4, d0, d5;

    wr32(m, a6, r->a[6]);                              /* 0x006AA8 link.w a6,#0 */
    /* 0x006AAC movem.l d1-d5/a0, -(a7) */
    wr32(m, a6 - 4u, r->d[1]);
    wr32(m, a6 - 8u, r->d[2]);
    wr32(m, a6 - 12u, r->d[3]);
    wr32(m, a6 - 16u, r->d[4]);
    wr32(m, a6 - 20u, r->d[5]);
    wr32(m, a6 - 24u, r->a[0]);

    d4 = v & 0xFFFFu;                                  /* 0x006AD2/0x006AD4 */
    d3 = (v >> 16) & 0xFFFFu;                          /* 0x006AD6/0x006AD8 */

    /* 0x006AC8 move.w d1,d0 ; lsl.w #1,d0 ; adda.w d0,a0 ; subq.w #1,d1 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)(d1 << 1);
    d1 = (uint16_t)(d1 - 1u);
    d0 = a0;
    d5 = 0u;

    for (;;) {
        /* 0x006ADA tst.w d3 ; bne $6af4 ; tst.w d4 ; bne $6af4 ;
         * cmpa.l d0,a0 ; beq $6b10 */
        if (d3 == 0u && d4 == 0u && a0 == d0) {
            d2 = (uint16_t)((d2 & 0xFF00u) | 0x30u);   /* 0x006AEC move.b #$30 */
            goto write_digit;
        }
        /* 0x006AF4 divu.w #$a,d3 */
        {
            uint32_t q = d3 / 10u, rem = d3 % 10u;

            d3 = (rem << 16) | (q & 0xFFFFu);
        }
        d5 = d3 & 0xFFFF0000u;                          /* 0x006AF8/0x006AFA */
        d4 = d4 + d5;                                   /* 0x006AFC add.l d5,d4 */
        d3 = ((d3 << 16) | (d3 >> 16)) & 0xFFFF0000u;    /* 0x006AFE..0x006B02 */
        d3 = (d3 << 16) | (d3 >> 16);
        {
            uint32_t q = d4 / 10u, rem = d4 % 10u;       /* 0x006B04 divu.w #$a,d4 */

            d4 = ((rem & 0xFFFFu) << 16) | (q & 0xFFFFu);
        }
        d4 = (d4 << 16) | (d4 >> 16);                    /* 0x006B08 swap d4 */
        d2 = (uint16_t)((d2 & 0xFF00u) | (d4 & 0xFFu));  /* 0x006B0A move.b d4,d2 */
        d4 = (d4 & 0xFFFF0000u);                         /* 0x006B0C clr.w d4 */
        d4 = (d4 << 16) | (d4 >> 16);                    /* 0x006B0E swap d4 */
        d2 = (uint16_t)(d2 + 0x30u);                     /* 0x006B10 addi.b #$30 */

    write_digit:
        a0 -= 2u;                                        /* 0x006B14 move.w d2,-(a0) */
        wr16(m, a0, d2);
        if (d1 == 0u) {                                  /* 0x006B16 dbra d1 */
            d1 = 0xFFFFu;
            break;
        }
        d1 = (uint16_t)(d1 - 1u);
    }

    r->d[0] = d0;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;

    /* 0x006B1A movem.l (a7)+, d1-d5/a0 ; 0x006B1E unlk a6 ; 0x006B20 rts */
    r->d[1] = rd32(m, a6 - 4u);
    r->d[2] = rd32(m, a6 - 8u);
    r->d[3] = rd32(m, a6 - 12u);
    r->d[4] = rd32(m, a6 - 16u);
    r->d[5] = rd32(m, a6 - 20u);
    r->a[0] = rd32(m, a6 - 24u);
    r->a[6] = rd32(m, a6);
    r->a[7] = sp + 4u;
}

/* 0x0069F4 (attr 5): push the attribute, the destination and the ROM string,
 * then the return address. */
static void ea_text(const f3mem_t *m, f3regs_t *r, uint32_t dst, uint32_t str,
                    uint32_t ret)
{
    uint32_t sp = r->a[7];

    push_word(m, r, 0x0005u);
    push_long(m, r, dst);
    push_long(m, r, str);
    push_long(m, r, ret);
    Ea_0069F4(m, r);
    /* 0x006A1C rts then the caller's 0x0A45CC-style lea.l $a(a7),a7: the
     * callee's own pop is rebuilt here so the three argument words are dropped
     * from the stack image this call started from. */
    r->a[7] = sp;
}

/* btst.l D6,<mem>: a memory operand uses bit (D6 mod 8), MSB first. */
static int ea_btst_mem(const f3mem_t *m, uint32_t ea, uint32_t bit)
{
    return (rd8(m, ea) >> (7u - (bit & 7u))) & 1u;
}

int Ea_0A4560(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d2, d7;

    /* 0x0A4560 btst.l d6,-$6105(a5) ; 0x0A4564 bne.b $a457c */
    if (ea_btst_mem(m, a5 - 0x6105u, r->d[6]) != 0) {
        /* 0x0A457C jsr $b00.l ; 0x0A4582 tst.b d0 ; 0x0A4584 beq.w $a463a ;
         * 0x0A4588 tst.w -$7f2d(a5) ; 0x0A458C bne.w $a463a */
        push_long(m, r, 0x0A4582u);
        s_000B00(m, r);
        if ((uint8_t)r->d[0] == 0u || rd16(m, a5 - 0x7F2Du) != 0u)
            goto l463A;
    } else {
        /* 0x0A4566 jsr $ad6.l ; 0x0A456C tst.b d0 ; 0x0A456E beq.w $a463a ;
         * 0x0A4572 tst.w -$7f2d(a5) ; 0x0A4576 bne.w $a463a */
        push_long(m, r, 0x0A456Cu);
        Ea_000AD6(m, r);
        if ((uint8_t)r->d[0] == 0u || rd16(m, a5 - 0x7F2Du) != 0u)
            goto l463A;
    }

    /* 0x0A4590 move.w d0,d7 ; 0x0A4592 bgt.b $a4598 ;
     * 0x0A4594 move.w -$7f5c(a5),d7 */
    d7 = set_word(r->d[7], (uint16_t)r->d[0]);
    if ((int16_t)(uint16_t)d7 <= 0)
        d7 = set_word(d7, rd16(m, a5 - 0x7F5Cu));      /* 0x0A4594 */
    r->d[7] = d7;

    /* 0x0A4598 jsr $ad6.l ; 0x0A459E tst.b d0 ; 0x0A45A0 bgt.b $a45ba */
    push_long(m, r, 0x0A459Eu);
    Ea_000AD6(m, r);
    if ((int8_t)(uint8_t)r->d[0] > 0) {
        /* 0x0A45BA move.w #$5,-(a7) ; move.l d2,-(a7) ; pea.l $a4ea9 ;
         * 0x0A45C6 jsr $69f4.l ; 0x0A45CC lea.l $a(a7),a7 */
        ea_text(m, r, r->d[2], 0x000A4EA9u, 0x0A45CCu);
    } else {
        /* 0x0A45A2 move.w #$5,-(a7) ; move.l d2,-(a7) ; pea.l $a4ea1 ;
         * 0x0A45AE jsr $69f4.l ; 0x0A45B4 lea.l $a(a7),a7 ; bra.b $a45d0 */
        ea_text(m, r, r->d[2], 0x000A4EA1u, 0x0A45B4u);
    }

    /* 0x0A45D0 move.w d0,d2 ; 0x0A45D2 move.w #$5,-(a7) ; move.l d2,-(a7) ;
     * 0x0A45D8 move.w #$1,-(a7) ; 0x0A45DC move.l d7,-(a7) ;
     * 0x0A45DE jsr $6aa8.l ; 0x0A45E4 lea.l $c(a7),a7 */
    d2 = set_word(r->d[2], (uint16_t)r->d[0]);
    r->d[2] = d2;
    push_word(m, r, 0x0005u);
    push_long(m, r, d2);
    push_word(m, r, 0x0001u);
    push_long(m, r, d7);
    push_long(m, r, 0x0A45E4u);
    call_006AA8(m, r);
    r->a[7] += 12u;

    /* 0x0A45E8 move.w #$5,-(a7) ; move.l d0,-(a7) ; pea.l $a4eae ;
     * 0x0A45F4 jsr $69f4.l ; 0x0A45FA lea.l $a(a7),a7 */
    ea_text(m, r, r->d[0], 0x000A4EAEu, 0x0A45FAu);

    /* 0x0A45FE subq.w #$1,d7 ; 0x0A4600 bne.b $a4604 ;
     * 0x0A4602 subq.w #$2,d0 */
    d7 = set_word(r->d[7], (uint16_t)((uint16_t)r->d[7] - 1u));
    r->d[7] = d7;
    if ((uint16_t)d7 == 0u) {
        d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 2u));
        r->d[0] = d0;
    }

    /* 0x0A4604 btst.l d6,-$6105(a5) ; 0x0A4608 bne.b $a4622 */
    if (ea_btst_mem(m, a5 - 0x6105u, r->d[6]) != 0) {
        /* 0x0A4622 .. 0x0A4638: " TO CONTINUE     " */
        ea_text(m, r, r->d[0], 0x000A4E6Cu, 0x0A4634u);
        goto done;
    }
    /* 0x0A460A .. 0x0A4620: "TO START        " */
    ea_text(m, r, r->d[0], 0x000A4E7Eu, 0x0A461Cu);
    goto done;

l463A:
    /* 0x0A463A move.w #$5,-(a7) ; move.l d2,-(a7) ; pea.l $a4e4c ;
     * 0x0A4646 jsr $69f4.l ; 0x0A464C lea.l $a(a7),a7 */
    ea_text(m, r, r->d[2], 0x000A4E4Cu, 0x0A464Cu);
    /* 0x0A4650 btst.l d6,-$6105(a5) ; 0x0A4654 bne.b $a466e */
    if (ea_btst_mem(m, a5 - 0x6105u, r->d[6]) != 0) {
        /* 0x0A466E move.w #$1,-$7850(a5) ;
         * 0x0A4674 move.w #$5,-(a7) ; move.l d0,-(a7) ; pea.l $a4e6c ;
         * 0x0A4680 jsr $69f4.l ; 0x0A4686 lea.l $a(a7),a7 */
        wr16(m, a5 - 0x7850u, 0x0001u);
        ea_text(m, r, r->d[0], 0x000A4E6Cu, 0x0A4686u);
        goto done;
    }
    /* 0x0A4656 .. 0x0A466C: "TO START        " */
    ea_text(m, r, r->d[0], 0x000A4E7Eu, 0x0A4668u);

done:
    r->a[7] += 4u;                                     /* rts */
    return 0;
}
