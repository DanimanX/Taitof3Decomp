/* ROM 0x15FB1A: refresh the staged box words at A5-0xAE4.. from the object at
 * A4 (0x1503F8), set the "entered" flag bit 1 at A5-0xAD8, then run the
 * object/collision walk at A5-0x1568 (0x0A66FE) and tail-jump into the object
 * step at 0x003AAC, which re-arms the object and returns to the caller. */
#include "ea_auto.h"

/* 0x0A6870: hit test of one 0x18-byte record at A0 against the box
 * (D2,D0)-(D3,D1).  Two boxes are tested (+0x0..+0x6 and +0x8..+0xE); on a
 * hit the state byte at +0x10 is replaced by D5.b, plus bit 3 when the flag
 * byte at A5-0xAD8 has bit 2 set.  Entered by bsr from 0x0A6862. */
static void s0A6870(const f3mem_t *m, uint32_t a5, uint32_t a0,
                    uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                    uint16_t d5)
{
    uint8_t f;

    /* 0x0A6870..0x0A6884: D0 <= +2, D1 <= +6, D2 >= +0, D3 >= +4 */
    if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x02u) &&
        (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x06u) &&
        (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x00u) &&
        (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x04u)) {
        f = rd8(m, a0 + 0x10u);
        f |= 0x04u;                                /* 0x0A6886 bset.b #2 */
        f &= (uint8_t)~0x01u;                      /* 0x0A688C bclr.b #0 */
        f &= (uint8_t)~0x02u;                      /* 0x0A6892 bclr.b #1 */
        wr8(m, a0 + 0x10u, f);
        wr8(m, a0 + 0x10u, (uint8_t)d5);           /* 0x0A6898 move.b d5,$10(a0) */
        if (rd8(m, a5 - 0x0AD8u) & 0x04u)          /* 0x0A689C btst.b #2 */
            wr8(m, a0 + 0x10u,
                (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A68A4 bset.b #3 */
        return;                                    /* 0x0A68AA rts */
    }

    /* 0x0A68AC..0x0A68C2: same test against the second box at +0x8..+0xE */
    if ((int16_t)d0 <= (int16_t)rd16(m, a0 + 0x0Au) &&
        (int16_t)d1 <= (int16_t)rd16(m, a0 + 0x0Eu) &&
        (int16_t)d2 >= (int16_t)rd16(m, a0 + 0x08u) &&
        (int16_t)d3 >= (int16_t)rd16(m, a0 + 0x0Cu)) {
        f = rd8(m, a0 + 0x10u);
        f |= 0x04u;                                /* 0x0A68C4 bset.b #2 */
        f |= 0x01u;                                /* 0x0A68CA bset.b #0 */
        f &= (uint8_t)~0x02u;                      /* 0x0A68D0 bclr.b #1 */
        wr8(m, a0 + 0x10u, f);
        wr8(m, a0 + 0x10u, (uint8_t)d5);           /* 0x0A68D6 move.b d5,$10(a0) */
        if (rd8(m, a5 - 0x0AD8u) & 0x04u)          /* 0x0A68DA btst.b #2 */
            wr8(m, a0 + 0x10u,
                (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A68E2 bset.b #3 */
    }
    /* 0x0A68E8 rts */
}

/* 0x0A6854: walk the 96 records of 0x18 bytes at A5-0x1568; for every record
 * whose +0x13 byte is non-zero run the hit test.  A0 ends one record past the
 * table (A5-0xC68).  Entered by bsr, so it pops its own return address. */
static void s0A6854(const f3mem_t *m, f3regs_t *r,
                    uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                    uint16_t d5)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;                    /* 0x0A6854 lea -$1568(a5),a0 */
    uint32_t d7 = 0x0000005Fu;                     /* 0x0A6858 moveq #$5f,d7 */

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u)              /* 0x0A685A tst.b $13(a0) */
            s0A6870(m, a5, a0, d0, d1, d2, d3, d5);/* 0x0A6862 bsr.w $a6870 */
        a0 += 0x18u;                               /* 0x0A6866 lea $18(a0),a0 */
        d7 = (uint16_t)(d7 - 1u);                  /* 0x0A686A dbra d7 */
        if (d7 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;                                  /* table end = A5-0xC68 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                 /* 0x0A686E rts */
}

/* 0x0A66FE: load the staged box words into D0..D4 and build the state byte
 * D5 from the flag bits (bit0 -> 0x10, bit1 -> 0x40), run the record walk,
 * then, when flag bit0 is set, the second record sweep at 0x0A6ACE.  Saves
 * D2-D5/D7.  Entered by bsr, so it pops its own return address. */
static void s0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5], d7 = r->d[7];
    uint32_t base;

    /* 0x0A66FE movem.l d2-d5/d7,-(a7) */
    push_long(m, r, d7);
    push_long(m, r, d5);
    push_long(m, r, d4);
    push_long(m, r, d3);
    push_long(m, r, d2);

    d0 = set_word(d0, rd16(m, a5 - 0x0AE4u));      /* 0x0A6702 */
    d1 = set_word(d1, rd16(m, a5 - 0x0AE0u));      /* 0x0A6706 */
    d2 = set_word(d2, rd16(m, a5 - 0x0AE2u));      /* 0x0A670A */
    d3 = set_word(d3, rd16(m, a5 - 0x0ADEu));      /* 0x0A670E */
    d4 = set_word(d4, rd16(m, a5 - 0x0ADCu));      /* 0x0A6712 */
    d5 = set_word(d5, 0u);                         /* 0x0A6716 clr.w d5 */

    if (rd8(m, a5 - 0x0AD8u) & 0x01u)              /* 0x0A6718 btst.b #0 */
        d5 |= 0x0010u;                             /* 0x0A6720 ori.w #$10,d5 */
    if (rd8(m, a5 - 0x0AD8u) & 0x02u)              /* 0x0A6724 btst.b #1 */
        d5 |= 0x0040u;                             /* 0x0A672C ori.w #$40,d5 */

    push_long(m, r, 0x000A6734u);                  /* 0x0A6730 bsr.w $a6854 */
    s0A6854(m, r, (uint16_t)d0, (uint16_t)d1, (uint16_t)d2, (uint16_t)d3,
            (uint16_t)d5);

    if (rd8(m, a5 - 0x0AD8u) & 0x01u) {            /* 0x0A6734 btst.b #0 */
        push_long(m, r, 0x000A6740u);              /* 0x0A673C bsr.w $a6ace */
        Ea_0A6ACE(m, r);
        d0 = set_word(d0, (uint16_t)r->d[0]);
        d1 = set_word(d1, (uint16_t)r->d[1]);
    }

    /* 0x0A6740 movem.l (a7)+,d2-d5/d7 */
    base = r->a[7];
    r->d[2] = rd32(m, base + 0u);
    r->d[3] = rd32(m, base + 4u);
    r->d[4] = rd32(m, base + 8u);
    r->d[5] = rd32(m, base + 12u);
    r->d[7] = rd32(m, base + 16u);
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                             /* 0x0A6744 rts */
}

/* 0x1503F8: copy the object box at A4+0x70.. into the staged words at
 * A5-0xAE4/-0xAE2 (x range) and A5-0xAE0/-0xADE (y range), add the origin at
 * A4+0x46/+0x4A, store the summed origin at A5-0xADC, clear the flag byte at
 * A5-0xAD8 and set its bit 2 from A4+0xCC.  Entered by jsr. */
static void s1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t x, y;

    if ((int16_t)rd16(m, a4 + 0x00ACu) != 0)       /* 0x1503F8 tst.w $ac(a4) */
        x = rd16(m, a4 + 0x0072u);                 /* 0x150404 move.w $72(a4),d0 */
    else
        x = rd16(m, a4 + 0x0070u);                 /* 0x1503FE move.w $70(a4),d0 */
    d0 = set_word(d0, x);
    wr16(m, a5 - 0x0AE4u, x);                      /* 0x150408 move.w d0,-$ae4(a5) */

    x = (uint16_t)(x + rd16(m, a4 + 0x0076u));     /* 0x15040C add.w $76(a4),d0 */
    d0 = set_word(d0, x);
    wr16(m, a5 - 0x0AE2u, x);                      /* 0x150410 move.w d0,-$ae2(a5) */

    x = rd16(m, a4 + 0x0074u);                     /* 0x150414 move.w $74(a4),d0 */
    d0 = set_word(d0, x);
    wr16(m, a5 - 0x0AE0u, x);                      /* 0x150418 move.w d0,-$ae0(a5) */

    x = (uint16_t)(x + rd16(m, a4 + 0x0078u));     /* 0x15041C add.w $78(a4),d0 */
    d0 = set_word(d0, x);
    wr16(m, a5 - 0x0ADEu, x);                      /* 0x150420 move.w d0,-$ade(a5) */

    y = rd16(m, a4 + 0x0046u);                     /* 0x150424 move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x004Au));      /* 0x150428 move.w $4a(a4),d1 */
    y = (uint16_t)(y + rd16(m, a4 + 0x0052u));     /* 0x15042C add.w $52(a4),d0 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 */
    d0 = set_word(d0, y);
    wr16(m, a5 - 0x0ADCu, y);                      /* 0x150434 move.w d0,-$adc(a5) */

    wr16(m, a5 - 0x0AE4u,
         (uint16_t)(rd16(m, a5 - 0x0AE4u) + y));   /* 0x150438 add.w d0,-$ae4(a5) */
    wr16(m, a5 - 0x0AE2u,
         (uint16_t)(rd16(m, a5 - 0x0AE2u) + y));   /* 0x15043C add.w d0,-$ae2(a5) */
    wr16(m, a5 - 0x0AE0u,
         (uint16_t)(rd16(m, a5 - 0x0AE0u) + (uint16_t)d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu,
         (uint16_t)(rd16(m, a5 - 0x0ADEu) + (uint16_t)d1)); /* 0x150444 */

    wr16(m, a5 - 0x0AD8u, 0u);                     /* 0x150448 move.w #$0,-$ad8(a5) */
    if ((int16_t)rd16(m, a4 + 0x00CCu) != 0) {     /* 0x15044E tst.w $cc(a4) */
        wr8(m, a5 - 0x0AD8u,
            (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u)); /* 0x150456 bset.b #2 */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x15045C rts */
}

int Ea_15FB1A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[2] = a5 + 0x3794u;                        /* 0x15FB1A lea $3794(a5),a2 */

    push_long(m, r, 0x0015FB24u);                  /* 0x15FB1E jsr $1503F8 */
    s1503F8(m, r);

    wr8(m, a5 - 0x0AD8u,
        (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x02u));  /* 0x15FB24 bset.b #1,-$ad8(a5) */

    push_long(m, r, 0x0015FB30u);                  /* 0x15FB2A jsr $0A66FE */
    s0A66FE(m, r);

    Ea_003AAC(m, r);                               /* 0x15FB30 jmp $3AAC (tail call) */
    return 0;
}
