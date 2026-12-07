/* ROM 0x135A3C: the alternate frame body of the backdrop/foreground renderer
 * on object A4 -- the same ten passes as 0x135A06 (0x1357FC, 0x1358D6,
 * 0x135A72, 0x135B46, 0x135BFC, 0x135CE6, 0x135DD4, 0x135E6E, 0x136108,
 * 0x13622A) but ending in the three cyan-band passes 0x1364A6, 0x13659A and
 * 0x13660E instead of 0x1362A2/0x1363C8:
 *
 *   135A3C  bsr $1357fc ; bsr $1358d6 ; bsr $135a72 ; bsr $135b46
 *   135A4C  bsr $135bfc ; bsr $135ce6 ; bsr $135dd4 ; bsr $135e6e
 *   135A5C  bsr $136108 ; bsr $13622a ; bsr $1364a6 ; bsr $13659a
 *   135A6C  bsr $13660e ; rts
 */
#include "ea_auto.h"

/* dbra Dn: decrement the low word, repeat while it is not -1. */
static int dbra(uint32_t *dn)
{
    uint16_t v = (uint16_t)((uint16_t)*dn - 1u);

    *dn = (*dn & 0xFFFF0000u) | v;
    return v != 0xFFFFu;
}

/* asr.l Dn,Dn: arithmetic shift right by the register count (mod 64). */
static uint32_t asr_l(uint32_t v, uint32_t n)
{
    int32_t s = (int32_t)v;

    n &= 63u;
    if (n == 0u)
        return v;
    return (uint32_t)(s >> n);
}

/* The 18-byte sprite-queue record used all over this routine: the queue grows
 * downwards from the pointer at A5+prt while A5+cnt is non-zero. The three
 * words are written in the ROM's order (first written sits highest). */
static void push18(const f3mem_t *m, uint32_t a5, uint32_t cnt, uint32_t prt,
                   uint16_t w1, uint16_t w2, uint16_t w3, uint32_t tile)
{
    uint32_t a0 = rd32(m, a5 + prt);

    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, w1);
    a0 -= 2u; wr16(m, a0, w2);
    a0 -= 2u; wr16(m, a0, w3);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 2u; wr16(m, a0, 0u);
    a0 -= 4u; wr32(m, a0, tile);
    wr16(m, a5 + cnt, (uint16_t)(rd16(m, a5 + cnt) - 1u));
    wr32(m, a5 + prt, a0);
}

/* ROM 0x1358D6: feed the eight (nine-slot) backdrop scroll bands at A5+0x367C.
 * When the A5+0x3676 timer runs out and the script pointer at A5+0x3678 still
 * has an entry, the first free slot is armed with it (value 1, rate 0x1400000,
 * record pointer) and the timer reloaded as (count+1)*8; every busy slot then
 * decays its rate by 0x20000 and retires once the negative (count+1)*16 offset
 * reaches it. */
static int s_1358d6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];

    /* 0x1358D6 cmpi.w #$1,$1ffffe.l ; 0x1358DE bne.w $135980 */
    if (rd16(m, 0x001FFFFEu) == 1u) {
        /* 0x1358E2 subq.w #1,$3676(a5) ; 0x1358E6 bgt.w $135938 */
        wr16(m, a5 + 0x3676u, (uint16_t)(rd16(m, a5 + 0x3676u) - 1u));
        if ((int16_t)rd16(m, a5 + 0x3676u) <= 0
            && rd32(m, a5 + 0x3678u) != 0u) {      /* 0x1358EA tst.l ; beq */
            a0 = rd32(m, a5 + 0x3678u);            /* 0x1358F2 */
            if (rd32(m, a0) != 0u) {               /* 0x1358F6 tst.l (a0) ; beq */
                a1 = rd32(m, a0);                  /* 0x1358FC movea.l (a0)+,a1 */
                a0 += 4u;
                a4 = a5 + 0x367Cu;                 /* 0x1358FE lea $367c(a5),a4 */
                d7 = 8u;                           /* 0x135902 move.w #$8,d7 */
                for (;;) {
                    if (rd16(m, a4) == 0u) {       /* 0x135906 tst.w (a4) ; bne */
                        wr32(m, a5 + 0x3678u, a0); /* 0x13590C */
                        d0 = set_word(d0, (uint16_t)(rd16(m, a1 + 2u) + 1u)); /* 0x135910 */
                        d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 3)); /* 0x135916 */
                        wr16(m, a5 + 0x3676u, (uint16_t)d0);  /* 0x135918 */
                        wr16(m, a4, 1u);           /* 0x13591C */
                        wr32(m, a4 + 2u, 0x01400000u); /* 0x135920 */
                        wr32(m, a4 + 6u, a1);      /* 0x135928 */
                        break;
                    }
                    a4 += 0x0Au;                   /* 0x135930 lea $a(a4),a4 */
                    if (!dbra(&d7))                /* 0x135934 dbra d7 */
                        break;
                }
            }
        }

        /* 0x135938 lea $367c(a5),a4 ; 0x13593C move.w #$8,d7 */
        a4 = a5 + 0x367Cu;
        d7 = 8u;
        for (;;) {
            if (rd16(m, a4) != 0u) {               /* 0x135940 tst.w ; beq */
                uint16_t v;

                /* 0x135946 subi.l #$20000,$2(a4) */
                wr32(m, a4 + 2u, rd32(m, a4 + 2u) - 0x00020000u);
                a0 = rd32(m, a4 + 6u);             /* 0x13594E */
                d0 = set_word(d0, (uint16_t)(rd16(m, a0 + 2u) + 1u)); /* 0x135952 */
                d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 4));     /* 0x135958 */
                d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));     /* 0x13595A neg.w */
                v = rd16(m, a4 + 2u);              /* 0x13595C cmp.w $2(a4),d0 */
                if ((int16_t)d0 >= (int16_t)v) {   /* 0x135960 blt -> keep */
                    wr16(m, a4, 0u);               /* 0x135964 */
                    wr32(m, a4 + 2u, 0u);          /* 0x135968 */
                    wr32(m, a4 + 6u, 0u);          /* 0x135970 */
                }
            }
            a4 += 0x0Au;                           /* 0x135978 lea $a(a4),a4 */
            if (!dbra(&d7))                        /* 0x13597C dbra d7 */
                break;
        }
    }

    r->d[0] = d0;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x135980 rts */
    return 0;
}

/* ROM 0x135A72: draw the eight backdrop scroll bands of A5+0x367C with the
 * per-player tile word from the table at 0x135B36 (indexed by the slot number
 * at A5-0x6104 & 7), then the two fixed 0x3409E panels at x = 0 and 0x130. */
static int s_135a72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a4 = r->a[4];

    /* 0x135A72 cmpi.w #$1,$1ffffe.l ; 0x135A7A bne.w $135adc */
    if (rd16(m, 0x001FFFFEu) == 1u) {
        /* 0x135A7E move.w -$6104(a5),d0 ; 0x135A82 andi.w #$7,d0 */
        d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
        /* 0x135A86 tst.w $ae(pc,d0.w*2) : table 0x135B36 */
        if (rd16(m, 0x00135B36u + (uint32_t)(uint16_t)d0 * 2u) != 0u) {
            /* 0x135A92 move.w $a2(pc,d0.w*2),d1 : same table */
            d1 = set_word(d1, rd16(m, 0x00135B36u + (uint32_t)(uint16_t)d0 * 2u));
            a4 = a5 + 0x367Cu;                     /* 0x135A9A */
            d7 = 8u;                               /* 0x135A9E */
            for (;;) {
                if (rd16(m, a4) != 0u) {           /* 0x135AA2 tst.w ; beq */
                    d0 = set_word(d0, rd16(m, a4 + 2u)); /* 0x135AA8 */
                    a0 = rd32(m, a4 + 6u);         /* 0x135AAC */
                    if (rd16(m, a5 + 0x1CF0u) != 0u) {   /* 0x135AB0 */
                        push18(m, a5, 0x1CF0u, 0x1D00u, (uint16_t)d1, 0x00BAu,
                               (uint16_t)d0, a0);
                        a1 = rd32(m, a5 + 0x1D00u); /* the queue pointer moves */
                    }
                }
                a4 += 0x0Au;                       /* 0x135AD4 */
                if (!dbra(&d7))                    /* 0x135AD8 dbra d7 */
                    break;
            }
        }
    }

    /* 0x135ADC tst.w $1cf0(a5) ; 0x135AE0 beq.b $135b08 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push18(m, a5, 0x1CF0u, 0x1D00u, 0x0040u, 0x00BAu, 0x0000u, 0x0003409Eu);
        a0 = rd32(m, a5 + 0x1D00u);
    }
    /* 0x135B08 tst.w $1cf0(a5) ; 0x135B0C beq.b $135b34 */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        push18(m, a5, 0x1CF0u, 0x1D00u, 0x0040u, 0x00BAu, 0x0130u, 0x0003409Eu);
        a0 = rd32(m, a5 + 0x1D00u);
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x135B34 rts */
    return 0;
}

/* ROM 0x135B46: animate the per-player backdrop tile. After four frames it
 * steps the A5+0x36D8 frame counter through 0..13 and, when the slot table at
 * 0x135BB4 says the player has a tile, queues one 0x9E-band record with the
 * tile at 0x135BC4 + frame*4. */
static int s_135b46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];

    /* 0x135B46 subq.w #1,$36d6(a5) ; 0x135B4A bgt.w $135b68 */
    wr16(m, a5 + 0x36D6u, (uint16_t)(rd16(m, a5 + 0x36D6u) - 1u));
    if ((int16_t)rd16(m, a5 + 0x36D6u) <= 0) {
        wr16(m, a5 + 0x36D6u, 4u);                 /* 0x135B4E move.w #$4 */
        wr16(m, a5 + 0x36D8u,                      /* 0x135B54 addq.w #1 */
             (uint16_t)(rd16(m, a5 + 0x36D8u) + 1u));
        if ((uint16_t)rd16(m, a5 + 0x36D8u) > 0x000Du) /* 0x135B58 cmpi.w #$d ; bls */
            wr16(m, a5 + 0x36D8u, 0u);             /* 0x135B62 */
    }

    /* 0x135B68 move.w -$6104(a5),d0 ; 0x135B6C andi.w #$7,d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
    /* 0x135B70 tst.w $135bb4(pc,d0.w*2) ; 0x135B78 beq */
    if (rd16(m, 0x00135BB4u + (uint32_t)(uint16_t)d0 * 2u) != 0u) {
        d1 = set_word(d1, rd16(m, a5 + 0x36D8u));  /* 0x135B7C */
        if (rd16(m, a5 + 0x1CF0u) != 0u) {         /* 0x135B80 tst.w ; beq */
            push18(m, a5, 0x1CF0u, 0x1D00u,
                   rd16(m, 0x00135BB4u + (uint32_t)(uint16_t)d0 * 2u), /* 0x135B8E */
                   0x0000u, 0x0008u,
                   rd32(m, 0x00135BC4u + (uint32_t)(uint16_t)d1 * 4u)); /* 0x135BA2 */
            a0 = rd32(m, a5 + 0x1D00u);
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x135BB2 rts */
    return 0;
}

/* ROM 0x135D04: queue the two 0x9E / 0x9D HUD panel records for the sprite
 * bank in A0 (D0 = the x). The bank is D1 = 3, unless the panel word at (A0)
 * is negative, in which case its own +0x4E picks one of four banks; the tile
 * comes from the per-bank, per-player table at 0x135D94 (stride 8) and the
 * panel long from 0x135D84 + bank*4. */
static void s_135d04(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t d0in)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = d0in, d1, d2, d3 = 0u;

    d1 = 3u;                                       /* 0x135D04 moveq #$3,d1 */
    if ((int16_t)rd16(m, a0) < 0) {                /* 0x135D06 tst.w ; 0x135D08 bpl */
        d1 = set_word(d1, rd16(m, a0 + 0x4Eu));    /* 0x135D0C */
        d1 = set_word(d1, (uint16_t)((uint16_t)d1 & 3u)); /* 0x135D10 andi.w #$3 */
    }
    d2 = d1;                                       /* 0x135D14 move.w d1,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 3)); /* 0x135D16 lsl.w #$3 */
    d3 = set_word(d3, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u)); /* 0x135D18/0x135D1C */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d3)); /* 0x135D20 add.w d3,d2 */

    if (rd16(m, a5 + 0x1CF0u) != 0u) {              /* 0x135D22 tst.w ; beq */
        push18(m, a5, 0x1CF0u, 0x1D00u,
               rd16(m, 0x00135D94u + (uint32_t)(uint16_t)d2 * 2u), /* 0x135D30 */
               0x009Eu,
               (uint16_t)d0,
               rd32(m, 0x00135D84u + (uint32_t)(uint16_t)d1 * 4u)); /* 0x135D42 */
    }
    if (rd16(m, a5 + 0x1CF0u) != 0u) {              /* 0x135D52 tst.w ; beq */
        push18(m, a5, 0x1CF0u, 0x1D00u,
               rd16(m, 0x00135D94u + (uint32_t)(uint16_t)d2 * 2u), /* 0x135D60 */
               0x009Du,
               (uint16_t)d0,
               rd32(m, 0x00135D84u + (uint32_t)(uint16_t)d1 * 4u)); /* 0x135D72 */
    }
}

/* ROM 0x135CE6: the two per-player HUD panels at A5-0x842 and A5+0x9A. */
static int s_135ce6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;

    a0 = 0x004077BEu;                              /* 0x135CE6 lea.l $4077be.l,a0 */
    s_135d04(m, r, a0, 0x00D5u);                   /* 0x135CEC/0x135CF0 */
    a0 = 0x0040809Au;                              /* 0x135CF4 lea.l $40809a.l,a0 */
    s_135d04(m, r, a0, 0x0101u);                   /* 0x135CFA/0x135CFE */
    r->a[7] += 4u;                                 /* 0x135D02 rts */
    return 0;
}

/* ROM 0x135DD4: queue the eight icon slots at A5+0x362E on the A5+0x1D04
 * ring, one 18-byte record each: the slot's word +0 selects the tile long
 * from the table at 0x135E3E, +4/+6 are the x/y, and the band word comes from
 * 0x135E2E indexed by the player slot. A negative +0 disables the slot. */
static int s_135dd4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d7 = r->d[7];
    uint32_t a0 = r->a[0], a1 = r->a[1], a3 = r->a[3], a4 = r->a[4];

    /* 0x135DD4 move.w -$6104(a5),d0 ; 0x135DD8 andi.w #$7,d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
    /* 0x135DDC move.w $135e2e(pc,d0.w*2),d2 */
    d2 = set_word(d2, rd16(m, 0x00135E2Eu + (uint32_t)(uint16_t)d0 * 2u));
    a3 = 0x00135E3Eu;                              /* 0x135DE4 lea.l $135e3e(pc),a3 */
    a4 = a5 + 0x362Eu;                             /* 0x135DE8 lea.l $362e(a5),a4 */
    d7 = 8u;                                       /* 0x135DEC move.w #$8,d7 */
    for (;;) {
        d0 = set_word(d0, rd16(m, a4));            /* 0x135DF0 move.w (a4),d0 */
        if ((int16_t)d0 >= 0) {                    /* 0x135DF2 bmi.w $135e24 */
            a1 = rd32(m, a3 + (uint32_t)(uint16_t)d0 * 4u); /* 0x135DF6 */
            d0 = set_word(d0, rd16(m, a4 + 4u));   /* 0x135DFA */
            d1 = set_word(d1, rd16(m, a4 + 6u));   /* 0x135DFE */
            if (rd16(m, a5 + 0x1CF2u) != 0u) {     /* 0x135E02 tst.w ; beq */
                push18(m, a5, 0x1CF2u, 0x1D04u, (uint16_t)d2, (uint16_t)d1,
                       (uint16_t)d0, a1);
                a0 = rd32(m, a5 + 0x1D04u);
            }
        }
        a4 += 8u;                                  /* 0x135E24 lea.l $8(a4),a4 */
        if (!dbra(&d7))                            /* 0x135E28 dbra d7 */
            break;
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                 /* 0x135E2C rts */
    return 0;
}

/* ROM 0x13622A: queue the per-player life/score bar record (band 0xD0, x
 * 0x20) on the A5+0x1D10 ring while the table at 0x136272 has an entry for
 * the player slot; the tile is that entry and the colour word 0x136292. */
static int s_13622a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t a0 = r->a[0];

    /* 0x13622A move.w -$6104(a5),d0 ; 0x13622E andi.w #$7,d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
    /* 0x136232 tst.l $136272(pc,d0.w*4) ; 0x13623A beq */
    if (rd32(m, 0x00136272u + (uint32_t)(uint16_t)d0 * 4u) != 0u) {
        if (rd16(m, a5 + 0x1CF8u) != 0u) {         /* 0x13623E tst.w ; beq */
            push18(m, a5, 0x1CF8u, 0x1D10u,
                   rd16(m, 0x00136292u + (uint32_t)(uint16_t)d0 * 2u), /* 0x13624C */
                   0x0020u, 0x00D0u,
                   rd32(m, 0x00136272u + (uint32_t)(uint16_t)d0 * 4u)); /* 0x136260 */
            a0 = rd32(m, a5 + 0x1D10u);
        }
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x136270 rts */
    return 0;
}

/* ROM 0x000D9C: expand D2.w entries of 16-bit RGB pairs (A0 -> A1 is the
 * gradient) into the 0x18-byte palette blocks at 0x410000+D6, shifting the
 * deltas right by D1.w. */
static void s_000d9c(const f3mem_t *m, uint32_t *a0, uint32_t *a1, uint32_t *d1,
                     uint32_t *d2, uint32_t d6, uint32_t *d7)
{
    uint32_t a2 = 0x00410000u + d6;                /* 0x000D9C lea $410000.l,a2 */
    uint32_t shift = (uint16_t)*d1;                /* 0x000DA4 move.w d1,d6 */

    *d7 = set_word(*d7, (uint16_t)((uint16_t)*d2 - 1u));
    for (;;) {
        uint32_t dd0, dd1, dd2, dd3, dd4, dd5;

        dd0 = rd32(m, *a0); *a0 += 4u;             /* 0x000DAA move.l (a0)+,d0 */
        dd1 = dd0;                                 /* 0x000DAC */
        dd2 = dd0;                                 /* 0x000DAE */
        dd3 = rd32(m, *a1); *a1 += 4u;             /* 0x000DB0 move.l (a1)+,d3 */
        dd4 = dd3;                                 /* 0x000DB2 */
        dd5 = dd3;                                 /* 0x000DB4 */
        dd0 &= 0x00FF0000u; wr32(m, a2, dd0);      /* 0x000DB6 / 0x000DBC */
        dd3 &= 0x00FF0000u;                        /* 0x000DBE */
        dd3 -= dd0;                                /* 0x000DC4 */
        dd3 = asr_l(dd3, shift);                   /* 0x000DC6 asr.l d6,d3 */
        wr32(m, a2 + 0x0Cu, dd3);                  /* 0x000DC8 */
        dd1 &= 0x0000FF00u; dd1 <<= 8;             /* 0x000DCC / 0x000DD2 */
        wr32(m, a2 + 0x04u, dd1);                  /* 0x000DD4 */
        dd4 &= 0x0000FF00u; dd4 <<= 8;             /* 0x000DD8 / 0x000DDE */
        dd4 -= dd1;                                /* 0x000DE0 */
        dd4 = asr_l(dd4, shift);                   /* 0x000DE2 */
        wr32(m, a2 + 0x10u, dd4);                  /* 0x000DE4 */
        dd2 &= 0x000000FFu; dd2 = (dd2 << 16) | (dd2 >> 16); /* 0x000DE8/0x000DEE */
        wr32(m, a2 + 0x08u, dd2);                  /* 0x000DF0 */
        dd5 &= 0x000000FFu; dd5 = (dd5 << 16) | (dd5 >> 16); /* 0x000DF4/0x000DFA */
        dd5 -= dd2;                                /* 0x000DFC */
        dd5 = asr_l(dd5, shift);                   /* 0x000DFE */
        wr32(m, a2 + 0x14u, dd5);                  /* 0x000E00 */
        a2 += 0x18u;                               /* 0x000E04 */
        if (!dbra(d7))                             /* 0x000E08 dbra d7 */
            break;
    }
}

/* ROM 0x000D54: allocate one of the 32 palette slots at 0x416180 (6 bytes
 * each: count, mask, value), remember them there and expand the gradient into
 * the matching 0x300-byte block at 0x410000. Returns the slot address in A0,
 * or -1. D0-D7/A1-A3 survive. */
static uint32_t s_000d54(const f3mem_t *m, uint32_t a0, uint32_t a1,
                         uint32_t d0, uint32_t d1, uint32_t d2)
{
    uint32_t a3 = 0x00416180u;                     /* 0x000D5C lea.l $416180.l,a3 */
    uint32_t d6 = 0u, d7 = 0x1Fu;

    for (;;) {
        if (rd16(m, a3) == 0u) {                   /* 0x000D66 tst.w ; bne.b $d82 */
            wr16(m, a3, (uint16_t)d2);             /* 0x000D6A move.w d2,(a3) */
            if ((uint16_t)d2 == 0u)                /* 0x000D6C beq.b $d8e */
                return 0xFFFFFFFFu;
            wr16(m, a3 + 2u,                      /* 0x000D6E/0x000D70/0x000D72 */
                 (uint16_t)(1u << ((uint16_t)d1 & 31u)));
            wr16(m, a3 + 4u, (uint16_t)d0);        /* 0x000D76 */
            {
                uint32_t aa0 = a0, aa1 = a1, dd1 = d1, dd2 = d2, dd6 = d6, dd7 = d7;

                s_000d9c(m, &aa0, &aa1, &dd1, &dd2, dd6, &dd7); /* 0x000D7A jsr $d9c */
            }
            return a3;                             /* 0x000D7E movea.l a3,a0 */
        }
        d6 += 0x0300u;                             /* 0x000D82 addi.w #$300,d6 */
        a3 += 6u;                                  /* 0x000D86 lea $6(a3),a3 */
        if (!dbra(&d7))                            /* 0x000D8A dbra d7 */
            return 0xFFFFFFFFu;                    /* 0x000D8E suba.l a0,a0 ; subq.l */
    }
}

/* ROM 0x000E0E: call 0x000D54 with the five long arguments at 8..0x18(A6) and
 * return the slot pointer in D0. D1/D2/A0/A1 survive. */
static uint32_t s_000e0e(const f3mem_t *m, uint32_t arg0, uint32_t arg1,
                         uint32_t a0v, uint32_t a1v, uint32_t a2v)
{
    return s_000d54(m, arg0, arg1, a0v, a1v, a2v);
}

/* ROM 0x1364A6: queue the per-player cyan band polygons of the list at
 * 0x136506 (a long per slot), two words per vertex, offset by the scroll
 * origin; the band word comes from 0x136526 and the tile is the fixed 0x3A312.
 * The list ends at the first negative long. */
static int s_1364a6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    /* 0x1364A6 move.w -$6104(a5),d0 ; 0x1364AA andi.w #$7,d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
    /* 0x1364AE tst.l $136506(pc,d0.w*4) ; 0x1364B6 beq.w $136504 */
    if (rd32(m, 0x00136506u + (uint32_t)(uint16_t)d0 * 4u) == 0u)
        goto L_136504;
    a0 = rd32(m, 0x00136506u + (uint32_t)(uint16_t)d0 * 4u); /* 0x1364BA */
    d1 = 0x0003A312u;                              /* 0x1364C2 move.l #$3a312,d1 */

    for (;;) {
        if ((int32_t)rd32(m, a0) < 0)              /* 0x1364C8 tst.l ; 0x1364CA bmi */
            break;
        d2 = set_word(d2, rd16(m, a0)); a0 += 2u;  /* 0x1364CE move.w (a0)+,d2 */
        d3 = set_word(d3, rd16(m, a0)); a0 += 2u;  /* 0x1364D0 move.w (a0)+,d3 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a5 + 0x36E0u)));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x36E4u)));
        if (rd16(m, a5 + 0x1CFAu) != 0u) {          /* 0x1364DA tst.w ; beq */
            push18(m, a5, 0x1CFAu, 0x1D14u,
                   rd16(m, 0x00136526u + (uint32_t)(uint16_t)d0 * 2u), /* 0x1364E8 */
                   (uint16_t)d3, (uint16_t)d2, d1);
            a1 = rd32(m, a5 + 0x1D14u);
        }
    }

L_136504:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x136504 rts */
    return 0;
}

/* ROM 0x13659A: every 0x20 frames expand one two-colour strip through the
 * palette allocator 0x000E0E. The colour pair comes from the swapped longs at
 * 0x1365FA/0x1365FE picked by A5+0x371E & 1, the step count from the band word
 * table 0x136526 indexed by the player slot, and A5+0x371E is flipped. */
static int s_13659a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];

    /* 0x13659A subq.w #$1,$371c(a5) ; 0x13659E bgt.w $1365f8 */
    wr16(m, a5 + 0x371Cu, (uint16_t)(rd16(m, a5 + 0x371Cu) - 1u));
    if ((int16_t)rd16(m, a5 + 0x371Cu) > 0) {
        r->a[7] += 4u;                             /* 0x1365F8 rts */
        return 0;
    }

    wr16(m, a5 + 0x371Cu, 0x0020u);                /* 0x1365A2 move.w #$20 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a5 + 0x371Eu) & 1u)); /* 0x1365A8/0x1365AC */
    d0 = rd32(m, 0x001365FAu + (uint32_t)(uint16_t)d2 * 4u); /* 0x1365B0 */
    d1 = rd32(m, 0x001365FEu + (uint32_t)(uint16_t)d2 * 4u); /* 0x1365B8 */
    d2 = set_word(d2, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u)); /* 0x1365C0/0x1365C4 */
    d2 = set_word(d2, rd16(m, 0x00136526u + (uint32_t)(uint16_t)d2 * 2u)); /* 0x1365C8 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 6));   /* 0x1365CE lsl.w #$6 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 0x4000u)); /* 0x1365D0 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + 8u));      /* 0x1365D4 addq.w #8 */

    /* 0x1365D6 push 1 ; 0x1365DC push 5 ; 0x1365E2 push d2 ; 0x1365E4 push d1 ;
     * 0x1365E6 push d0 ; 0x1365E8 jsr $e0e ; 0x1365EE lea $14(a7),a7 */
    d0 = s_000e0e(m, d0, d1, d2, 5u, 1u);

    wr16(m, a5 + 0x371Eu,                          /* 0x1365F2 eori.w #$1 */
         (uint16_t)(rd16(m, a5 + 0x371Eu) ^ 1u));

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                 /* 0x1365F8 rts */
    return 0;
}

/* ROM 0x13660E: queue the per-player cyan polygon pairs of the list at
 * 0x136668 -- a long tile per record followed by two words per vertex, offset
 * by the scroll origin -- on the A5+0x1D18 ring with the band word from
 * 0x136688. The list ends at the first zero long. */
static int s_13660e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    /* 0x13660E move.w -$6104(a5),d0 ; 0x136612 andi.w #$7,d0 */
    d0 = set_word(d0, (uint16_t)(rd16(m, a5 - 0x6104u) & 7u));
    /* 0x136616 tst.l $136668(pc,d0.w*4) ; 0x13661E beq.w $136666 */
    if (rd32(m, 0x00136668u + (uint32_t)(uint16_t)d0 * 4u) == 0u)
        goto L_136666;
    a0 = rd32(m, 0x00136668u + (uint32_t)(uint16_t)d0 * 4u); /* 0x136622 */

    for (;;) {
        d1 = rd32(m, a0);                          /* 0x13662A move.l (a0)+,d1 */
        a0 += 4u;
        if (d1 == 0u)                              /* 0x13662C beq.w $136666 */
            break;
        d2 = set_word(d2, rd16(m, a0)); a0 += 2u;  /* 0x136630 move.w (a0)+,d2 */
        d3 = set_word(d3, rd16(m, a0)); a0 += 2u;  /* 0x136632 move.w (a0)+,d3 */
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a5 + 0x36E0u)));
        d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a5 + 0x36E4u)));
        if (rd16(m, a5 + 0x1CFCu) != 0u) {          /* 0x13663C tst.w ; beq */
            push18(m, a5, 0x1CFCu, 0x1D18u,
                   rd16(m, 0x00136688u + (uint32_t)(uint16_t)d0 * 2u), /* 0x13664A */
                   (uint16_t)d3, (uint16_t)d2, d1);
            a1 = rd32(m, a5 + 0x1D18u);
        }
    }

L_136666:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                 /* 0x136666 rts */
    return 0;
}

int Ea_135A3C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x135A40u);                    /* 0x135A3C bsr $1357fc */
    if (Ea_1357FC(m, r) != 0) return -1;
    push_long(m, r, 0x135A44u);                    /* 0x135A40 bsr $1358d6 */
    (void)s_1358d6(m, r);
    push_long(m, r, 0x135A48u);                    /* 0x135A44 bsr $135a72 */
    (void)s_135a72(m, r);
    push_long(m, r, 0x135A4Cu);                    /* 0x135A48 bsr $135b46 */
    (void)s_135b46(m, r);
    push_long(m, r, 0x135A50u);                    /* 0x135A4C bsr $135bfc */
    if (Ea_135BFC(m, r) != 0) return -1;
    push_long(m, r, 0x135A54u);                    /* 0x135A50 bsr $135ce6 */
    (void)s_135ce6(m, r);
    push_long(m, r, 0x135A58u);                    /* 0x135A54 bsr $135dd4 */
    (void)s_135dd4(m, r);
    push_long(m, r, 0x135A5Cu);                    /* 0x135A58 bsr $135e6e */
    if (Ea_135E6E(m, r) != 0) return -1;
    push_long(m, r, 0x135A60u);                    /* 0x135A5C bsr $136108 */
    (void)Ea_136108(m, r);
    push_long(m, r, 0x135A64u);                    /* 0x135A60 bsr $13622a */
    (void)s_13622a(m, r);
    push_long(m, r, 0x135A68u);                    /* 0x135A64 bsr $1364a6 */
    (void)s_1364a6(m, r);
    push_long(m, r, 0x135A6Cu);                    /* 0x135A68 bsr $13659a */
    (void)s_13659a(m, r);
    push_long(m, r, 0x135A70u);                    /* 0x135A6C bsr $13660e */
    (void)s_13660e(m, r);

    r->a[7] += 4u;                                 /* 0x135A70 rts */
    return 0;
}
