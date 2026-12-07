/* ROM 0x0BEE80: refresh the object's HUD block, the sibling of 0x0BEE92 but
 * with the pointer table passed in A0 instead of the fixed 0xD1120:
 *
 *   0BEE80  A0 = long (A0 + D1.w*4)            (HUD tile-block pointer table)
 *   0BEE84  D0.w = word (A0 + D0.w*2) ; A0 += sign-extended D0.w
 *   0BEE8A  A1 = 0x61C084 ; copy D2+1 tile words from A0 to A1
 *   0BEEAE  bsr 0x0BEF1A (portrait/id text) ; bsr 0x0BF03A (3-digit counter)
 *   0BEEB6  clamp the time value at A4+0x5E to 0..999999 and, when it changed,
 *           rewrite the 6-digit decimal at 0x61C004 (A4+0x4 clear) or
 *           0x61C040 (A4+0x4 set)
 *
 * The helpers are the ones of the accepted 0x0BEE92 translation (the tile
 * writer 0x006AA8, the counter 0x0BF03A and its number writer). */
#include "ea_auto.h"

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
            d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) | (d4 & 0xFFu))); /* 0x006B0A */
            d4 = wset(d4, 0u);                   /* 0x006B0C clr.w d4 */
            d4 = (d4 << 16) | (d4 >> 16);        /* 0x006B0E swap d4 */
            d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) |
                         (uint16_t)(((d2 & 0xFFu) + 0x30u) & 0xFFu))); /* 0x006B10 addi.b #$30 */
        } else {
            /* 0x006AE6 cmpa.l d0,a0 ; 0x006AEC move.b #$30,d2 ; bra.w $6b14:
             * the value is exhausted -> '0' (the first position reaches the
             * same digit through the addi.b above, so both land on 0x30). */
            d2 = wset(d2, (uint16_t)((d2 & 0xFF00u) | 0x30u));
        }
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

/* 0x0BF090-family: push (value, digits, buffer, 8) and call the decimal writer. */
static void num_write(const f3mem_t *m, f3regs_t *r, uint32_t value, uint16_t digits,
                      uint32_t buffer)
{
    push_word(m, r, 8u);
    push_long(m, r, buffer);
    push_word(m, r, digits);
    push_long(m, r, value);
    push_long(m, r, 0u);                         /* jsr $6aa8 pops it */
    Sub_006AA8(m, r);
    r->a[7] += 12u;                              /* lea $c(a7),a7 */
}

/* 0x0BF03A: HUD counter for the id at A4+0xB2 and the 10-bit count at A4+0xB4,
 * drawn into the 0x61C10x tile words (or 0x61C14x when A4+0x4 is set). Also
 * entered from other callers at 0x0BF002 (clear) and 0x0BF038 (bare rts). */
static void h_BF03A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = wset(r->d[0], rd16(m, a4 + 0x0B2u));   /* 0x0BF03A */
    uint32_t d1 = r->d[1];

    if ((uint16_t)d0 == 0u) {                    /* 0x0BF03E beq.b $bf002 */
        wr16(m, a4 + 0x854u, 0u);                /* 0x0BF002 clr.w $854(a4) */
        wr16(m, a4 + 0x856u, 0u);                /* 0x0BF006 clr.w $856(a4) */
        if ((int16_t)rd16(m, a4 + 0x04u) == 0) {  /* 0x0BF00A tst.w $4(a4) ; bne */
            wr32(m, 0x0061C106u, 0u);            /* 0x0BF010 clr.l $61c106 */
            wr32(m, 0x0061C10Au, 0u);            /* 0x0BF016 clr.l $61c10a */
            wr16(m, 0x0061C10Eu, 0u);            /* 0x0BF01C clr.w $61c10e */
        } else {
            wr16(m, 0x0061C140u, 0u);            /* 0x0BF024 clr.w $61c140 */
            wr32(m, 0x0061C142u, 0u);            /* 0x0BF02A clr.l $61c142 */
            wr32(m, 0x0061C146u, 0u);            /* 0x0BF030 clr.l $61c146 */
        }
        r->d[0] = d0;
        r->d[1] = d1;
        return;                                  /* 0x0BF022 / 0x0BF036 rts */
    }
    if ((uint16_t)d0 != rd16(m, a4 + 0x856u)) {  /* 0x0BF040 cmp.w $856(a4),d0 */
        /* 0x0BF056: new id -> pick the tile for the id icon */
        uint32_t d2;

        wr16(m, a4 + 0x856u, (uint16_t)d0);
        d2 = 0x044Du;                            /* 0x0BF05A move.w #$44d,d2 */
        if ((uint16_t)d0 != 1u)                  /* 0x0BF05E cmpi.w #$1,d0 ; beq */
            d2 = 0x044Cu;                        /* 0x0BF064 move.w #$44c,d2 */
        if ((int16_t)rd16(m, a4 + 0x04u) == 0)   /* 0x0BF068 tst.w $4(a4) ; bne */
            wr16(m, 0x0061C108u, (uint16_t)d2);  /* 0x0BF06E */
        else
            wr16(m, 0x0061C140u, (uint16_t)d2);  /* 0x0BF076 */
        r->d[2] = wset(r->d[2], (uint16_t)d2);
        d1 = wset(d1, rd16(m, a4 + 0x0B4u));     /* 0x0BF07C move.w $b4(a4),d1 */
    } else {
        /* 0x0BF046 tst.w d0 ; beq $bf002 is dead (d0 was just found nonzero) */
        d1 = wset(d1, rd16(m, a4 + 0x0B4u));     /* 0x0BF04A move.w $b4(a4),d1 */
        if ((uint16_t)d1 == rd16(m, a4 + 0x854u)) {  /* 0x0BF04E beq.b $bf038 */
            r->d[0] = d0;
            r->d[1] = d1;
            return;                              /* 0x0BF038 bare rts */
        }
    }

    /* 0x0BF080 move.w d1,$854(a4) ; 0x0BF084 andi.l #$3ff,d1 */
    wr16(m, a4 + 0x854u, (uint16_t)d1);
    d1 &= 0x3FFu;
    r->d[0] = d0;
    r->d[1] = d1;

    if ((int16_t)rd16(m, a4 + 0x04u) == 0) {     /* 0x0BF08A tst.w $4(a4) ; bne */
        if ((int16_t)d1 >= 0x64) {               /* 0x0BF090 cmpi.w #$64 ; blt */
            num_write(m, r, d1, 3u, 0x0061C10Au); /* 0x0BF096..0x0BF0B0 */
            return;
        }
        if ((int16_t)d1 >= 0x0A) {               /* 0x0BF0B2 cmpi.w #$a ; blt */
            wr16(m, 0x0061C10Au, 0u);            /* 0x0BF0B8 */
            num_write(m, r, d1, 2u, 0x0061C10Cu); /* 0x0BF0BE..0x0BF0D8 */
            return;
        }
        wr16(m, 0x0061C10Au, 0u);                /* 0x0BF0DA */
        wr16(m, 0x0061C10Cu, 0u);                /* 0x0BF0E0 */
        d1 = (d1 & 0x0Fu) + 0x1030u;             /* 0x0BF0E6/0x0BF0EA */
        wr16(m, 0x0061C10Eu, (uint16_t)d1);      /* 0x0BF0EE */
    } else {
        if ((int16_t)d1 >= 0x64) {               /* 0x0BF0F6 cmpi.w #$64 ; blt */
            num_write(m, r, d1, 3u, 0x0061C142u); /* 0x0BF0FC..0x0BF116 */
            return;
        }
        if ((int16_t)d1 >= 0x0A) {               /* 0x0BF118 cmpi.w #$a ; blt */
            wr16(m, 0x0061C142u, 0u);            /* 0x0BF11E */
            num_write(m, r, d1, 2u, 0x0061C144u); /* 0x0BF124..0x0BF13E */
            return;
        }
        wr16(m, 0x0061C142u, 0u);                /* 0x0BF140 */
        wr16(m, 0x0061C144u, 0u);                /* 0x0BF146 */
        d1 = (d1 & 0x0Fu) + 0x1030u;             /* 0x0BF14C/0x0BF150 */
        wr16(m, 0x0061C146u, (uint16_t)d1);      /* 0x0BF154 */
    }
    r->d[1] = d1;
}

int Ea_0BEE80(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0, a1, d0, d2;

    /* 0x0BEE80 movea.l (a0,d1.w*4),a0 -- the caller's A0 is the table base */
    a0 = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[1] * 4u);
    /* 0x0BEE84 move.w (a0,d0.w*2),d0 ; 0x0BEE88 adda.w d0,a0 */
    d0 = wset(r->d[0], rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u));
    a0 += (uint32_t)(int32_t)(int16_t)(uint16_t)d0;

    /* 0x0BEE8A lea.l $61c084,a1 ; 0x0BEE90 bra ; 0x0BEEA8/0x0BEEAA copy D2+1 */
    a1 = 0x0061C084u;
    d2 = r->d[2] & 0xFFFFu;
    for (;;) {
        wr16(m, a1, rd16(m, a0));
        a0 += 2u;
        a1 += 2u;
        d2 = (uint16_t)(d2 - 1u);                /* 0x0BEEAA dbra d2,$beea8 */
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = wset(r->d[2], (uint16_t)d2);

    /* 0x0BEEAE bsr.w $bef1a ; 0x0BEEB2 bsr.w $bf03a */
    push_long(m, r, 0x0BEEB2u);
    Ea_0BEF1A(m, r);
    push_long(m, r, 0x0BEEB6u);
    h_BF03A(m, r);

    /* 0x0BEEB6 move.l $5e(a4),d0 ; 0x0BEEBA bpl.b $beec0 */
    d0 = rd32(m, a4 + 0x05Eu);
    if ((int32_t)d0 < 0) {
        d0 = 0u;                                 /* 0x0BEEBC moveq #0,d0 */
    } else if ((int32_t)d0 > 0xF423F) {          /* 0x0BEEC0 cmpi.l #$f423f ; ble */
        d0 = 0xF423Fu;                           /* 0x0BEEC8 move.l #$f423f,d0 */
        wr32(m, a4 + 0x05Eu, d0);                /* 0x0BEECE */
    }

    /* 0x0BEED2 cmp.l $84c(a4),d0 ; 0x0BEED6 beq.b $bef18 */
    r->d[0] = d0;                                /* the rts at $0BEF18 keeps it */
    if (d0 != rd32(m, a4 + 0x84Cu)) {
        wr32(m, a4 + 0x84Cu, d0);                /* 0x0BEED8 */
        if ((int16_t)rd16(m, a4 + 0x04u) == 0)   /* 0x0BEEDC tst.w $4(a4) ; bne */
            num_write(m, r, d0, 6u, 0x0061C004u); /* 0x0BEEE2..0x0BEEFC */
        else
            num_write(m, r, d0, 6u, 0x0061C040u); /* 0x0BEEFE..0x0BEF18 */
        /* the writer leaves D0 = its end pointer (not restored by 0x006AA8) */
    }

    r->a[7] = sp0 + 4u;                          /* 0x0BEEFC / 0x0BEF18 rts */
    return 0;
}
