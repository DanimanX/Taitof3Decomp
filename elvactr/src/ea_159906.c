/* ROM 0x159906: run the stage object whose slot pointer sits at A4+0xDE. If
 * its word +0x5AE is clear, clear its first word and hand it to 0x003B96;
 * otherwise build the box (0x1503F8), flag A5-0xAD8 bit 1, run the box sweep
 * 0x0A66FE and tail-jump into 0x003AAC. */
#include "ea_auto.h"

/* ROM 0x1503F8: build the box/position scratch words in the A5 block from
 * A4+0x70/0x72/0x74 (origin), +0x76/0x78 (size) and +0x46/0x4A/0x52/0x54,
 * then clear the flag byte A5-0xAD8 (bit 2 set when A4+0xCC is non-zero). */
static void s_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];
    uint32_t d0, d1;

    if (rd16(m, a4 + 0x00ACu) != 0u)                    /* 0x1503F8 tst.w ; bne */
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0072u));  /* 0x150404 */
    else
        d0 = set_word(r->d[0], rd16(m, a4 + 0x0070u));  /* 0x1503FE */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);                /* 0x150408 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0076u))); /* 0x15040C */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);                /* 0x150410 */

    d0 = set_word(d0, rd16(m, a4 + 0x0074u));           /* 0x150414 */
    r->d[0] = d0;
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);                /* 0x150418 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0078u))); /* 0x15041C */
    r->d[0] = d0;
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);                /* 0x150420 */

    d0 = set_word(r->d[0], rd16(m, a4 + 0x0046u));      /* 0x150424 */
    d1 = set_word(r->d[1], rd16(m, a4 + 0x004Au));      /* 0x150428 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + rd16(m, a4 + 0x0052u))); /* 0x15042C */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);                /* 0x150434 */
    wr16(m, a5 - 0x0AE4u,                               /* 0x150438 add.w d0,-$ae4(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE4u) + (uint16_t)d0));
    wr16(m, a5 - 0x0AE2u,                               /* 0x15043C */
         (uint16_t)(rd16(m, a5 - 0x0AE2u) + (uint16_t)d0));
    wr16(m, a5 - 0x0AE0u,                               /* 0x150440 add.w d1,-$ae0(a5) */
         (uint16_t)(rd16(m, a5 - 0x0AE0u) + (uint16_t)d1));
    wr16(m, a5 - 0x0ADEu,                               /* 0x150444 */
         (uint16_t)(rd16(m, a5 - 0x0ADEu) + (uint16_t)d1));

    wr16(m, a5 - 0x0AD8u, 0u);                          /* 0x150448 move.w #0 */
    if (rd16(m, a4 + 0x00CCu) != 0u)                    /* 0x15044E tst.w ; beq */
        wr8(m, a5 - 0x0AD8u,
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u));   /* 0x150456 bset.b #2 */
    r->a[7] += 4u;                                      /* 0x15045C rts */
}

/* ROM 0x0A6870: test one 0x18-byte record at A0 against the two box pairs
 * (D0.w,D1.w upper-left / D2.w,D3.w lower-right vs A0+0..+6 and +8..+0xE);
 * on a hit set the record flag byte A0+0x10 from D5 (plus bit 3 while the
 * A5-0xAD8 bit 2 is set). */
static void s_0A6870(const f3mem_t *m, uint32_t a0, uint32_t d0, uint32_t d1,
                     uint32_t d2, uint32_t d3, uint32_t d5, uint32_t a5)
{
    /* 0x0A6870: inside the first box pair? */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x02u) ||
        (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x06u) ||
        (int16_t)(uint16_t)d2 < (int16_t)rd16(m, a0 + 0x00u) ||
        (int16_t)(uint16_t)d3 < (int16_t)rd16(m, a0 + 0x04u))
        goto second;

    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));  /* 0x0A6886 bset.b #2 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x01u)); /* 0x0A688C bclr.b #0 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A6892 bclr.b #1 */
    wr8(m, a0 + 0x10u, (uint8_t)d5);                             /* 0x0A6898 move.b d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)                    /* 0x0A689C btst.b #2 */
        wr8(m, a0 + 0x10u,
            (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));              /* 0x0A68A4 bset.b #3 */
    return;                                                      /* 0x0A68AA rts */

second:
    /* 0x0A68AC: inside the second box pair? */
    if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a0 + 0x0Au) ||
        (int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0 + 0x0Eu) ||
        (int16_t)(uint16_t)d2 < (int16_t)rd16(m, a0 + 0x08u) ||
        (int16_t)(uint16_t)d3 < (int16_t)rd16(m, a0 + 0x0Cu))
        return;                                                  /* 0x0A68E8 rts */

    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x04u));  /* 0x0A68C4 bset.b #2 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x01u));  /* 0x0A68CA bset.b #0 */
    wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) & ~0x02u)); /* 0x0A68D0 bclr.b #1 */
    wr8(m, a0 + 0x10u, (uint8_t)d5);                             /* 0x0A68D6 move.b d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)                    /* 0x0A68DA btst.b #2 */
        wr8(m, a0 + 0x10u,
            (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u));              /* 0x0A68E2 bset.b #3 */
}

/* ROM 0x0A6854: run 0x0A6870 over the 0x60 records of A5-0x1568 (stride
 * 0x18) whose byte +0x13 is non-zero, using the D0-D3/D5 box arguments. */
static void s_0A6854(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                         /* 0x0A6854 lea -$1568(a5),a0 */
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3],
             d5 = r->d[5];
    uint16_t d7 = 0x005Fu;                              /* 0x0A6858 moveq #$5f,d7 */

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u) {                 /* 0x0A685A tst.b ; beq */
            push_long(m, r, 0x0A6866u);                 /* 0x0A6862 bsr.w $a6870 */
            s_0A6870(m, a0, d0, d1, d2, d3, d5, a5);
        }
        a0 += 0x18u;                                    /* 0x0A6866 lea $18(a0),a0 */
        d7 = (uint16_t)(d7 - 1u);                       /* 0x0A686A dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->d[7] = set_word(r->d[7], d7);
    r->a[0] = a0;                                       /* the cursor register */
    r->a[7] += 4u;                                      /* 0x0A686E rts */
}

/* ROM 0x0A66FE: collect the A5-0xAE4 block words into D0-D4, build the record
 * flag value D5 from the A5-0xAD8 bits 0/1, run 0x0A6854, then (while bit 0
 * is set) 0x0A6ACE; D2-D5/D7 are saved and restored, D0/D1 are not. */
static void s_0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d5;

    push_movem(m, r, 0x00BCu);                          /* 0x0A66FE movem.l d2-d5/d7 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 - 0x0AE4u)); /* 0x0A6702 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x0AE0u)); /* 0x0A6706 */
    r->d[2] = set_word(r->d[2], rd16(m, a5 - 0x0AE2u)); /* 0x0A670A */
    r->d[3] = set_word(r->d[3], rd16(m, a5 - 0x0ADEu)); /* 0x0A670E */
    r->d[4] = set_word(r->d[4], rd16(m, a5 - 0x0ADCu)); /* 0x0A6712 */
    d5 = set_word(r->d[5], 0u);                         /* 0x0A6716 clr.w d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)           /* 0x0A6718 btst.b #0 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x0010u)); /* 0x0A6720 ori.w */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)           /* 0x0A6724 btst.b #1 */
        d5 = set_word(d5, (uint16_t)((uint16_t)d5 | 0x0040u)); /* 0x0A672C ori.w */
    r->d[5] = d5;

    push_long(m, r, 0x0A6734u);                         /* 0x0A6730 bsr.w $a6854 */
    s_0A6854(m, r);

    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u) {         /* 0x0A6734 btst.b #0 */
        push_long(m, r, 0x0A6740u);                     /* 0x0A673C bsr.w $a6ace */
        Ea_0A6ACE(m, r);
    }

    r->d[2] = rd32(m, r->a[7] + 0x00u);                 /* 0x0A6740 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 0x04u);
    r->d[4] = rd32(m, r->a[7] + 0x08u);
    r->d[5] = rd32(m, r->a[7] + 0x0Cu);
    r->d[7] = rd32(m, r->a[7] + 0x10u);
    r->a[7] += 20u;
    r->a[7] += 4u;                                      /* 0x0A6744 rts */
}

int Ea_159906(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5], a0;

    a0 = rd32(m, a4 + 0x00DEu);                     /* 0x159906 movea.l $de(a4),a0 */
    r->a[0] = a0;
    if ((int16_t)rd16(m, a0 + 0x05AEu) == 0) {      /* 0x15990A tst.w $5ae(a0) ; bne */
        wr16(m, a0, 0u);                            /* 0x159912 clr.w (a0) */
        return Ea_003B96(m, r);                     /* 0x159914 jmp $3b96.l */
    }

    r->a[2] = a5 + 0x3794u;                         /* 0x15991A lea $3794(a5),a2 */
    push_long(m, r, 0x159924u);                     /* 0x15991E jsr $1503f8.l */
    s_1503F8(m, r);
    wr8(m, a5 - 0x0AD8u,                            /* 0x159924 bset.b #1 */
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));

    push_long(m, r, 0x159930u);                     /* 0x15992A jsr $a66fe.l */
    s_0A66FE(m, r);

    return Ea_003AAC(m, r);                         /* 0x159930 jmp $3aac.l */
}
