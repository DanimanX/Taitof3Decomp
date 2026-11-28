/* ROM 0x0BEF1A: draw the object's portrait/ID number into the F3 text RAM
 * tile map: pick the tile base from +0x50 & 0xF, write the two tile-map longs
 * at 0x61C000/0x61C080 (or 0x61C04C/0x61C0CC when +0x4 has its high word
 * set), and when the number +0x106 changed, either store one digit tile at
 * 0x61C104 (0x61C14E) or format the number into 0x61C102 (0x61C14C) with the
 * decimal writer at 0x006AA8. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* divu.w: 32/16 unsigned; quotient in the low word, remainder in the high;
 * the register is unchanged on overflow. */
static uint32_t divu_w(uint32_t value, uint16_t divisor)
{
    uint32_t q = value / divisor, rm = value % divisor;
    if (q > 0xFFFFu)
        return value;
    return (rm << 16) | q;
}

/* 0x006AA8: write `count` tiles of the decimal number at 0x8(A6) backwards
 * from 0xE(A6), each word carrying the base colour (0x12(A6) & 0x3F) << 9.
 * Entered by jsr, so it pops its own return address. */
static void Sub_006AA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t a0 = r->a[0], a6;

    r->a[7] -= 4u;                               /* 0x006AA8 link.w a6,#0 */
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[7] -= 4u; wr32(m, r->a[7], a0);         /* 0x006AAC movem.l d1-d5/a0 */
    r->a[7] -= 4u; wr32(m, r->a[7], d5);
    r->a[7] -= 4u; wr32(m, r->a[7], d4);
    r->a[7] -= 4u; wr32(m, r->a[7], d3);
    r->a[7] -= 4u; wr32(m, r->a[7], d2);
    r->a[7] -= 4u; wr32(m, r->a[7], d1);

    d3 = rd32(m, a6 + 0x08u);                    /* 0x006AB0 move.l $8(a6),d3 */
    d1 = wset(d1, rd16(m, a6 + 0x0Cu));          /* 0x006AB4 move.w $c(a6),d1 */
    a0 = rd32(m, a6 + 0x0Eu);                    /* 0x006AB8 movea.l $e(a6),a0 */
    d2 = rd16(m, a6 + 0x12u) & 0x3Fu;            /* 0x006ABC/0x006AC0 andi.w #$3f */
    d2 = (uint16_t)(d2 + d2);                    /* 0x006AC4 add.w d2,d2 */
    d2 = (uint16_t)(d2 << 8);                    /* 0x006AC6 lsl.w #8,d2 */
    d0 = wset(d0, (uint16_t)d1);                 /* 0x006AC8 move.w d1,d0 */
    d0 = (uint16_t)(d0 << 1);                    /* 0x006ACA lsl.w #1,d0 */
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0; /* 0x006ACC adda.w d0,a0 */
    d1 = wset(d1, (uint16_t)(d1 - 1u));          /* 0x006ACE subq.w #1,d1 */
    d0 = a0;                                     /* 0x006AD0 move.l a0,d0 */
    d4 = 0u;                                     /* 0x006AD2 moveq #0,d4 */
    d4 = (uint16_t)d3;                           /* 0x006AD4 move.w d3,d4 */
    d3 = wset(d3, 0u);                           /* 0x006AD6 clr.w d3 */
    d3 = (d3 << 16) | (d3 >> 16);                /* 0x006AD8 swap d3 */

    for (;;) {
        if ((uint16_t)d3 != 0u || (uint16_t)d4 != 0u) {   /* 0x006ADA / 0x006AE0 */
            d3 = divu_w(d3, 10u);                /* 0x006AF4 divu.w #$a,d3 */
            d5 = d3;                             /* 0x006AF8 move.l d3,d5 */
            d5 = wset(d5, 0u);                   /* 0x006AFA clr.w d5 */
            d4 = d4 + d5;                        /* 0x006AFC add.l d5,d4 */
            d3 = (d3 << 16) | (d3 >> 16);        /* 0x006AFE swap d3 */
            d3 = wset(d3, 0u);                   /* 0x006B00 clr.w d3 */
            d3 = (d3 << 16) | (d3 >> 16);        /* 0x006B02 swap d3 */
            d4 = divu_w(d4, 10u);                /* 0x006B04 divu.w #$a,d4 */
            d4 = (d4 << 16) | (d4 >> 16);        /* 0x006B08 swap d4 */
            d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) | (d4 & 0xFFu))); /* 0x006B0A move.b d4,d2 */
            d4 = wset(d4, 0u);                   /* 0x006B0C clr.w d4 */
            d4 = (d4 << 16) | (d4 >> 16);        /* 0x006B0E swap d4 */
        } else if (a0 == d0) {                   /* 0x006AE6 cmpa.l d0,a0 */
            /* 0x006AE8 beq.w $6B10 */
        } else {
            d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) | 0x30u)); /* 0x006AEC move.b #$30,d2 */
        }
        if ((uint16_t)d3 == 0u && (uint16_t)d4 == 0u && a0 != d0) {
            /* 0x006AF0 bra.w $6B14: the 0x30 above already set the digit */
        }
        d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) |
                     (uint16_t)(((d2 & 0xFFu) + 0x30u) & 0xFFu))); /* 0x006B10 addi.b #$30,d2 */
        a0 -= 2u;                                /* 0x006B14 move.w d2,-(a0) */
        wr16(m, a0, d2 & 0xFFFFu);
        d1 = wset(d1, (uint16_t)(d1 - 1u));      /* 0x006B16 dbra d1,$6ADA */
        if ((uint16_t)d1 == 0xFFFFu)
            break;
    }

    d1 = rd32(m, r->a[7] + 0u);                  /* 0x006B1A movem.l (a7)+,d1-d5/a0 */
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d4 = rd32(m, r->a[7] + 12u);
    d5 = rd32(m, r->a[7] + 16u);
    a0 = rd32(m, r->a[7] + 20u);
    r->a[7] += 24u;
    r->a[6] = rd32(m, r->a[7]);                  /* 0x006B1E unlk a6 */
    r->a[7] += 4u;

    r->d[0] = d0;                                /* D0 = end pointer, not saved */
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = a0;
    r->a[7] += 4u;                               /* 0x006B20 rts */
}

int Ea_0BEF1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d0 = wset(d0, rd16(m, a4 + 0x0106u));        /* 0x0BEF1A move.w $106(a4),d0 */
    if ((int16_t)d0 < 0)                         /* 0x0BEF1E bpl.b */
        d0 = 0u;                                 /* 0x0BEF20 moveq #0,d0 */
    d1 = wset(d1, rd16(m, a4 + 0x0050u));        /* 0x0BEF22 move.w $50(a4),d1 */
    if ((int16_t)d1 <= 0)                        /* 0x0BEF26 bgt.b */
        d1 = 0u;                                 /* 0x0BEF28 moveq #0,d1 */
    d1 &= 0xFu;                                  /* 0x0BEF2A andi.l #$f,d1 */

    if ((int16_t)rd16(m, a4 + 0x04u) == 0) {     /* 0x0BEF30 tst.w $4(a4) */
        wr32(m, 0x0061C000u, 0x08310850u);       /* 0x0BEF36 */
        d1 += 0x102A1030u;                       /* 0x0BEF40 addi.l #$102a1030,d1 */
        wr32(m, 0x0061C080u, d1);                /* 0x0BEF46 move.l d1,$61c080.l */
        if ((uint16_t)d0 != rd16(m, a4 + 0x0852u)) {   /* 0x0BEF4C beq.b $bef84 */
            wr16(m, a4 + 0x0852u, (uint16_t)d0); /* 0x0BEF52 */
            wr16(m, 0x0061C100u, 0x0442u);       /* 0x0BEF56 move.w #$442,$61c100 */
            if ((int16_t)d0 < 0x0A) {            /* 0x0BEF5E blt.b $bef86 */
                wr16(m, 0x0061C102u, 0u);        /* 0x0BEF86 clr.w $61c102 */
                d0 = (uint16_t)((d0 & 0xFu) + 0x1030u); /* 0x0BEF8C/0x0BEF90 */
                wr16(m, 0x0061C104u, (uint16_t)d0); /* 0x0BEF94 */
            } else {
                d0 &= 0x7Fu;                     /* 0x0BEF64 andi.l #$7f,d0 */
                push_word(m, r, 8u);             /* 0x0BEF6A move.w #$8,-(a7) */
                push_long(m, r, 0x0061C102u);    /* 0x0BEF6E pea.l $61c102 */
                push_word(m, r, 2u);             /* 0x0BEF74 move.w #$2,-(a7) */
                push_long(m, r, d0);             /* 0x0BEF78 move.l d0,-(a7) */
                push_long(m, r, 0x0BEF80u);      /* 0x0BEF7A jsr $6aa8 */
                Sub_006AA8(m, r);
                r->a[7] += 12u;                  /* 0x0BEF80 lea $c(a7),a7 */
            }
        }
    } else {
        wr32(m, 0x0061C04Cu, 0x06320650u);       /* 0x0BEF9C */
        d1 += 0x102A1030u;                       /* 0x0BEFA6 addi.l #$102a1030,d1 */
        wr32(m, 0x0061C0CCu, d1);                /* 0x0BEFAC move.l d1,$61c0cc.l */
        if ((uint16_t)d0 != rd16(m, a4 + 0x0852u)) {   /* 0x0BEFB2 beq.b $befea */
            wr16(m, a4 + 0x0852u, (uint16_t)d0); /* 0x0BEFB8 */
            wr16(m, 0x0061C14Au, 0x0442u);       /* 0x0BEFBC move.w #$442,$61c14a */
            if ((int16_t)d0 < 0x0A) {            /* 0x0BEFC4 blt.b $befec */
                wr16(m, 0x0061C14Cu, 0u);        /* 0x0BEFEC clr.w $61c14c */
                d0 = (uint16_t)((d0 & 0xFu) + 0x1030u); /* 0x0BEFF2/0x0BEFF6 */
                wr16(m, 0x0061C14Eu, (uint16_t)d0); /* 0x0BEFFA */
            } else {
                d0 &= 0x7Fu;                     /* 0x0BEFCA andi.l #$7f,d0 */
                push_word(m, r, 8u);             /* 0x0BEFD0 move.w #$8,-(a7) */
                push_long(m, r, 0x0061C14Cu);    /* 0x0BEFD4 pea.l $61c14c */
                push_word(m, r, 2u);             /* 0x0BEFDA move.w #$2,-(a7) */
                push_long(m, r, d0);             /* 0x0BEFDE move.l d0,-(a7) */
                push_long(m, r, 0x0BEFE6u);      /* 0x0BEFE0 jsr $6aa8 */
                Sub_006AA8(m, r);
                r->a[7] += 12u;                  /* 0x0BEFE6 lea $c(a7),a7 */
            }
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                               /* 0x0BEF84 / 0x0BEF9A / 0x0BF000 rts */
    return 0;
}
