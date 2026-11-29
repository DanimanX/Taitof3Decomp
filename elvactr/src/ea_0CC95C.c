/* ROM 0x0CC95C: draw the "REST TIME" counter. When the A5+0x1C4A enable byte
 * is set it lays the three 0x13-tile runs of the 0x61C9A6 row to blank, prints
 * the remaining-time value there through 0x006AA8 (two digits, plus a leading
 * one), stamps "REST TIME" at 0x61C91E through 0x0069F4 and, once the blink
 * frame counters allow it, sprites the value at 0x1F4/0x1FE/0x208 with
 * 0x0CCAB8. */
#include "ea_auto.h"

/* 0x006AA8: write (count) decimal digits of the 32-bit value into buffer,
 * right to left in word steps; D0 returns buffer + count*2. Attribute word
 * arg's low 6 bits * 2 << 8 rides in the high byte of every digit. */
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

/* 0x0CCAB8: queue the sprite records of the digit list selected by arg2
 * (index into the 0x0CCB1C pointer table) at (arg0,arg1), each 16-byte entry
 * contributing its two offsets and four words. */
static void s_CCAB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint32_t sv_d3 = r->d[3], sv_d4 = r->d[4];
    uint32_t sv_a0 = r->a[0], sv_a4 = r->a[4];
    uint32_t d0, d1, d2, d3, d4, a0, a4;

    /* 0x0CCAB8 movem.l d0-d4/a0/a4, -(a7) */
    r->a[7] = sp - 28u;
    wr32(m, sp - 28u, sv_d0);
    wr32(m, sp - 24u, sv_d1);
    wr32(m, sp - 20u, sv_d2);
    wr32(m, sp - 16u, sv_d3);
    wr32(m, sp - 12u, sv_d4);
    wr32(m, sp - 8u, sv_a0);
    wr32(m, sp - 4u, sv_a4);

    /* 0x0CCABC move.w $20(a7),d3 ; 0x0CCAC0 cmpi.w #$fff0,d3 ; 0x0CCAC4 ble */
    d3 = rd16(m, sp + 0x04u);
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    if ((int16_t)d3 <= (int16_t)0xFFF0)
        goto out;
    /* 0x0CCAC6 move.w $22(a7),d4 ; 0x0CCACA cmpi.w #$e8,d4 ; 0x0CCACE bge */
    d4 = rd16(m, sp + 0x06u);
    r->d[4] = set_word(r->d[4], (uint16_t)d4);
    if ((int16_t)d4 >= 0x00E8)
        goto out;
    /* 0x0CCAD0 lea.l $ccb1c(pc),a4 ; 0x0CCAD4 move.w $24(a7),d0 ;
     * 0x0CCAD8 movea.l (a4,d0.w*4),a4 ; 0x0CCADC bra.b $ccb12 */
    a4 = 0x000CCB1Cu;
    d0 = rd16(m, sp + 0x08u);
    r->d[0] = set_word(r->d[0], (uint16_t)d0);
    a4 = rd32(m, 0x000CCB1Cu +
              (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u);

    for (;;) {
        /* 0x0CCB12 move.l (a4)+,d2 ; 0x0CCB14 bne.b $ccade */
        d2 = rd32(m, a4);
        a4 += 4u;
        if (d2 == 0u)
            break;
        r->d[2] = d2;
        /* 0x0CCADE move.w d3,d0 ; 0x0CCAE0 move.w d4,d1 ;
         * 0x0CCAE2 add.w (a4)+,d0 ; 0x0CCAE4 add.w (a4)+,d1 */
        d0 = set_word(r->d[0], (uint16_t)d3);
        d1 = set_word(r->d[1], (uint16_t)d4);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4)));
        a4 += 2u;
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4)));
        a4 += 2u;
        /* 0x0CCAE6 tst.w $1cfe(a5) ; 0x0CCAEA beq.b $ccb10 */
        if (rd16(m, a5 + 0x1CFEu) != 0u) {
            /* 0x0CCAEC movea.l $1d1c(a5),a0 ; 0x0CCAF0..0x0CCB06 */
            a0 = rd32(m, a5 + 0x1D1Cu);
            a0 -= 2u; wr16(m, a0, rd16(m, a4 + 6u));
            a0 -= 2u; wr16(m, a0, rd16(m, a4 + 4u));
            a0 -= 2u; wr16(m, a0, 0x0038u);
            a0 -= 2u; wr16(m, a0, (uint16_t)d1);
            a0 -= 2u; wr16(m, a0, (uint16_t)d0);
            a0 -= 2u; wr16(m, a0, rd16(m, a4));
            a0 -= 2u; wr16(m, a0, rd16(m, a4 + 2u));
            a0 -= 4u; wr32(m, a0, d2);
            /* 0x0CCB08 subq.w #$1,$1cfe(a5) ; 0x0CCB0C move.l a0,$1d1c(a5) */
            wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
            wr32(m, a5 + 0x1D1Cu, a0);
        }
        /* 0x0CCB10 addq.w #$8,a4 */
        a4 += 8u;
    }

out:
    /* 0x0CCB16 movem.l (a7)+,d0-d4/a0/a4 ; 0x0CCB1A rts */
    r->d[0] = sv_d0;
    r->d[1] = sv_d1;
    r->d[2] = sv_d2;
    r->d[3] = sv_d3;
    r->d[4] = sv_d4;
    r->a[0] = sv_a0;
    r->a[4] = sv_a4;
    r->a[7] = sp + 4u;
}

int Ea_0CC95C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d7;

    /* 0x0CC95C tst.b $1c4a(a5) ; 0x0CC960 beq.w $ccaaa */
    if (rd8(m, a5 + 0x1C4Au) == 0u)
        goto done;

    /* 0x0CC964 move.w $1c5a(a5),d0 ; 0x0CC968 bpl.b $cc96c ;
     * 0x0CC96A moveq #$0,d0 ; 0x0CC96C ext.l d0 */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x1C5Au));
    if ((int16_t)(uint16_t)d0 < 0)
        d0 = 0u;
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;    /* ext.l d0: sign-extends the whole register */
    r->d[0] = d0;

    /* 0x0CC96E lea.l $61c9a6.l,a0 ; 0x0CC974..0x0CC978 clr.w (a0)+ x3 */
    r->a[0] = 0x0061C9A6u;
    wr16(m, 0x0061C9A6u, 0u);
    wr16(m, 0x0061C9A8u, 0u);
    wr16(m, 0x0061C9AAu, 0u);
    r->a[0] = 0x0061C9ACu;

    /* 0x0CC97A moveq #$13,d1 ; 0x0CC97C moveq #$13,d2 ; 0x0CC97E moveq #$3,d3 ;
     * 0x0CC980 cmpi.w #$64,d0 ; 0x0CC984 bcc.b $cc994 */
    d1 = 0x13u;
    d2 = 0x13u;
    d3 = 3u;
    if ((uint16_t)d0 < 0x0064u) {
        d2 = (uint16_t)(d2 + 1u);                      /* 0x0CC986 addq.w #$1,d2 */
        d3 = (uint16_t)(d3 - 1u);                      /* 0x0CC988 subq.w #$1,d3 */
        /* 0x0CC98A cmpi.w #$a,d0 ; 0x0CC98E bcc.b $cc994 */
        if ((uint16_t)d0 < 0x000Au) {
            d2 = (uint16_t)(d2 + 1u);                  /* 0x0CC990 */
            d3 = (uint16_t)(d3 - 1u);                  /* 0x0CC992 */
        }
    }

    /* 0x0CC994 movem.l d1-d2,-(a7) ; 0x0CC998 move.w #$5,-(a7) ;
     * 0x0CC99C lsl.w #$7,d1 ; 0x0CC99E add.w d2,d2 ; 0x0CC9A0 add.w d1,d2 ;
     * 0x0CC9A2 ext.l d2 ; 0x0CC9A4 addi.l #$61c000,d2 ;
     * 0x0CC9AA move.l d2,-(a7) ; 0x0CC9AC move.w d3,-(a7) ;
     * 0x0CC9AE move.l d0,-(a7) ; 0x0CC9B0 jsr $6aa8.l */
    {
        /* movem.l d1-d2 saves the PRE-shift values: the ROM restores 0x13/0x13
         * at 0x0CC9BA (the shifted D1/D2 only live inside the 0x006AA8 call). */
        uint32_t s1 = d1, s2 = d2;

        d1 = (uint16_t)((uint16_t)d1 << 7);
        d2 = (uint16_t)((uint16_t)d2 + (uint16_t)d2);
        d2 = (uint16_t)((uint16_t)d2 + (uint16_t)d1);
        {
            uint32_t buf = (uint32_t)(int32_t)(int16_t)(uint16_t)d2 + 0x0061C000u;

            r->d[1] = set_word(r->d[1], (uint16_t)d1);
            r->d[2] = set_word(r->d[2], (uint16_t)d2);
            r->d[3] = set_word(r->d[3], (uint16_t)d3);

            push_long(m, r, s1);                           /* 0x0CC994 movem.l d1-d2 */
            push_long(m, r, s2);
            push_word(m, r, 0x0005u);                      /* 0x0CC998 */
            push_long(m, r, buf);                          /* 0x0CC9AA */
            push_word(m, r, (uint16_t)d3);                 /* 0x0CC9AC */
            push_long(m, r, d0);                           /* 0x0CC9AE */
            push_long(m, r, 0x0CC9B6u);
            call_006AA8(m, r);
            r->a[7] += 12u;                                /* 0x0CC9B6 lea.l $c(a7),a7 */
            /* 0x0CC9BA movem.l (a7)+,d1-d2 */
            r->d[1] = rd32(m, r->a[7]);
            r->d[2] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
        }
        d1 = s1;
        d2 = s2;
    }

    /* 0x0CC9BE move.w #$8,-(a7) ; 0x0CC9C2 pea.l $61c91e.l ;
     * 0x0CC9C8 pea.l $ccaac.l ; 0x0CC9CE jsr $69f4.l ;
     * 0x0CC9D4 lea.l $a(a7),a7 */
    push_word(m, r, 0x0008u);
    push_long(m, r, 0x0061C91Eu);
    push_long(m, r, 0x000CCAACu);
    push_long(m, r, 0x0CC9D4u);
    Ea_0069F4(m, r);
    r->a[7] += 10u;

    /* 0x0CC9D8 move.w $1c82(a5),d0 ; 0x0CC9DC cmp.w $1c5a(a5),d0 ;
     * 0x0CC9E0 beq.w $ccaaa */
    d0 = set_word(r->d[0], rd16(m, a5 + 0x1C82u));
    r->d[0] = d0;
    if ((uint16_t)d0 == rd16(m, a5 + 0x1C5Au))
        goto done;
    /* 0x0CC9E4 cmpi.w #$1e,$1c5c(a5) ; 0x0CC9EA bcs.w $ccaaa */
    if ((uint16_t)rd16(m, a5 + 0x1C5Cu) < 0x001Eu)
        goto done;
    /* 0x0CC9EE btst.b #$0,$1c5d(a5) ; 0x0CC9F4 bne.w $ccaaa */
    if ((rd8(m, a5 + 0x1C5Du) & 1u) != 0u)
        goto done;

    /* 0x0CC9F8 moveq #$0,d7 ; 0x0CC9FA move.w $1c5a(a5),d7 ;
     * 0x0CC9FC bpl.b $cca02 ; 0x0CCA00 moveq #$0,d7 */
    d7 = rd16(m, a5 + 0x1C5Au);
    if ((int16_t)(uint16_t)d7 < 0)
        d7 = 0u;
    r->d[7] = set_word(r->d[7], (uint16_t)d7);

    /* 0x0CCA02 cmpi.w #$64,d7 ; 0x0CCA06 blt.b $cca54 */
    if ((int16_t)(uint16_t)d7 < 0x0064) {
        /* ---- two digits ---- */
        /* 0x0CCA54 cmpi.w #$a,d7 ; blt.b $cca8e */
        if ((int16_t)(uint16_t)d7 < 0x000A) {
            /* 0x0CCA8E move.w #$208,d0 ; move.w #$428,d1 ;
             * sub.w $1bc4(a5),d0 ; sub.w $1bc6(a5),d1 ;
             * move.w d7,-(a7) ; move.w d1,-(a7) ; move.w d0,-(a7) ;
             * bsr.w $ccab8 ; addq.w #$6,a7 */
            d0 = set_word(r->d[0], 0x0208u);
            d1 = set_word(r->d[1], 0x0428u);
            d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
            d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
            r->d[0] = d0;
            r->d[1] = d1;
            push_word(m, r, (uint16_t)d7);
            push_word(m, r, (uint16_t)d1);
            push_word(m, r, (uint16_t)d0);
            push_long(m, r, 0x0CCAA8u);
            s_CCAB8(m, r);
            r->a[7] += 6u;
            goto done;
        }
        /* 0x0CCA5A move.w #$1fe,d0 ; move.w #$428,d1 ; subs ;
         * 0x0CCA6A divu.w #$a,d7 */
        d0 = set_word(r->d[0], 0x01FEu);
        d1 = set_word(r->d[1], 0x0428u);
        d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
        {
            uint32_t dd = d7 & 0xFFFFu, q = dd / 10u;

            if (q <= 0xFFFFu)
                d7 = ((dd % 10u) << 16) | q;
        }
        r->d[0] = d0;
        r->d[1] = d1;
        r->d[7] = d7;
        /* 0x0CCA6E..0x0CCA74 */
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, (uint16_t)d1);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x0CCA78u);
        s_CCAB8(m, r);
        r->a[7] += 6u;
        /* 0x0CCA7A swap d7 ; 0x0CCA7C addi.w #$14,d0 ;
         * 0x0CCA80 move.w d7,-(a7) ; ... ; bsr.w $ccab8 ; addq.w #$6,a7 */
        d7 = ((d7 << 16) | (d7 >> 16)) & 0xFFFF0000u;
        d0 = set_word(r->d[0], (uint16_t)(0x01FEu - rd16(m, a5 + 0x1BC4u) + 0x14u));
        r->d[0] = d0;
        r->d[7] = d7;
        push_word(m, r, (uint16_t)d7);
        push_word(m, r, (uint16_t)d1);
        push_word(m, r, (uint16_t)d0);
        push_long(m, r, 0x0CCA8Au);
        s_CCAB8(m, r);
        r->a[7] += 6u;
        goto done;
    }

    /* ---- three digits ---- */
    /* 0x0CCA08 move.w #$1f4,d0 ; move.w #$428,d1 ;
     * sub.w $1bc4(a5),d0 ; sub.w $1bc6(a5),d1 ; 0x0CCA18 divu.w #$64,d7 */
    d0 = set_word(r->d[0], 0x01F4u);
    d1 = set_word(r->d[1], 0x0428u);
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x1BC6u)));
    {
        uint32_t dd = d7 & 0xFFFFu, q = dd / 100u;

        if (q <= 0xFFFFu)
            d7 = ((dd % 100u) << 16) | q;
    }
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    /* 0x0CCA1C..0x0CCA22 */
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x0CCA26u);
    s_CCAB8(m, r);
    r->a[7] += 6u;
    /* 0x0CCA28 swap d7 ; 0x0CCA2A ext.l d7 ; 0x0CCA2C divu.w #$a,d7 ;
     * 0x0CCA30 addi.w #$14,d0 */
    d7 = ((d7 << 16) | (d7 >> 16)) & 0xFFFF0000u;
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)(int16_t)(uint16_t)d7;
    {
        uint32_t dd = d7, q = dd / 10u;

        if (q <= 0xFFFFu)
            d7 = ((dd % 10u) << 16) | q;
    }
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)d0 + 0x14u));
    r->d[0] = d0;
    r->d[7] = d7;
    /* 0x0CCA34..0x0CCA3A */
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x0CCA3Eu);
    s_CCAB8(m, r);
    r->a[7] += 6u;
    /* 0x0CCA40 swap d7 ; 0x0CCA42 addi.w #$14,d0 ;
     * 0x0CCA46..0x0CCA4C */
    d7 = ((d7 << 16) | (d7 >> 16)) & 0xFFFF0000u;
    d0 = set_word(r->d[0], (uint16_t)((uint16_t)d0 + 0x14u));
    r->d[0] = d0;
    r->d[7] = d7;
    push_word(m, r, (uint16_t)d7);
    push_word(m, r, (uint16_t)d1);
    push_word(m, r, (uint16_t)d0);
    push_long(m, r, 0x0CCA50u);
    s_CCAB8(m, r);
    r->a[7] += 6u;

done:
    r->a[7] += 4u;                                     /* 0x0CCAAA / 0x0CCA52 rts */
    return 0;
}
