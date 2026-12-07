/* ROM 0x15A08A: step the "screen-enter" slot of the object at A4 - refresh
 * the box at A5-0xAE4.. from A4 (+0x70..+0x78 plus the +0x46/+0x4A origin),
 * flag it at A5-0xAD8, run the cursor-box probe (0x0A66FE) and, when the
 * claimed sub-slot (*(A4+0xDE)) +0x5AE counter is still live, fall into the
 * task tail 0x003AAC (else clear (A4) through 0x003B96). */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x1503F8: copy the A4 box (+0x70..+0x78, +0x72 when +0xAC is set) into
 * A5-0xAE4/A5-0xAE2 (x, x+w) and A5-0xAE0/A5-0xADE (y, y+h), then shift all
 * four by the +0x46/+0x4A origin with the +0x52/+0x54 nudge, which it keeps at
 * A5-0xADC. A5-0xAD8 = 0 with bit 2 set when A4+0xCC is live. */
static void Sub_1503F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0, d1;

    d0 = wset(r->d[0], rd16(m, a4 + 0x00ACu) != 0u    /* 0x1503F8 tst.w $ac(a4) */
                           ? rd16(m, a4 + 0x0072u)    /* 0x150404 move.w $72(a4),d0 */
                           : rd16(m, a4 + 0x0070u));  /* 0x1503FE move.w $70(a4),d0 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)d0);              /* 0x150408 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0076u))); /* 0x15040C */
    wr16(m, a5 - 0x0AE2u, (uint16_t)d0);              /* 0x150410 */
    d0 = wset(d0, rd16(m, a4 + 0x0074u));             /* 0x150414 */
    wr16(m, a5 - 0x0AE0u, (uint16_t)d0);              /* 0x150418 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0078u))); /* 0x15041C */
    wr16(m, a5 - 0x0ADEu, (uint16_t)d0);              /* 0x150420 */

    d0 = wset(d0, rd16(m, a4 + 0x0046u));             /* 0x150424 */
    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));        /* 0x150428 */
    d0 = wset(d0, (uint16_t)(d0 + rd16(m, a4 + 0x0052u))); /* 0x15042C */
    d1 = wset(d1, (uint16_t)(d1 + rd16(m, a4 + 0x0054u))); /* 0x150430 */
    wr16(m, a5 - 0x0ADCu, (uint16_t)d0);              /* 0x150434 */
    wr16(m, a5 - 0x0AE4u, (uint16_t)(rd16(m, a5 - 0x0AE4u) + d0)); /* 0x150438 */
    wr16(m, a5 - 0x0AE2u, (uint16_t)(rd16(m, a5 - 0x0AE2u) + d0)); /* 0x15043C */
    wr16(m, a5 - 0x0AE0u, (uint16_t)(rd16(m, a5 - 0x0AE0u) + d1)); /* 0x150440 */
    wr16(m, a5 - 0x0ADEu, (uint16_t)(rd16(m, a5 - 0x0ADEu) + d1)); /* 0x150444 */

    wr16(m, a5 - 0x0AD8u, 0u);                        /* 0x150448 */
    if (rd16(m, a4 + 0x00CCu) != 0u)                  /* 0x15044E tst.w $cc(a4) */
        wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x04u)); /* 0x150456 bset.b #2 */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                    /* 0x15045C rts */
}

/* 0x0A6870: test the two boxes of the cursor slot at A0 against the quad
 * (d2..d0, d3..d1) and, on a hit, store the d5 flag byte at A0+0x10 (bit 3
 * when A5-0xAD8 says so). */
static void Sub_0A6870(const f3mem_t *m, uint32_t a5, uint32_t a0,
                       uint16_t d0, uint16_t d1, uint16_t d2, uint16_t d3,
                       uint16_t d5)
{
    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x02u))   /* 0x0A6870/0x0A6874 */
        goto box2;
    if ((int16_t)d1 > (int16_t)rd16(m, a0 + 0x06u))   /* 0x0A6876 */
        goto box2;
    if ((int16_t)d2 < (int16_t)rd16(m, a0 + 0x00u))   /* 0x0A687C */
        goto box2;
    if ((int16_t)d3 < (int16_t)rd16(m, a0 + 0x04u))   /* 0x0A6880 */
        goto box2;

    /* 0x0A6886..0x0A6898: the bset/bclr pair is overwritten by move.b d5 */
    wr8(m, a0 + 0x10u, (uint8_t)d5);
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)         /* 0x0A689C btst.b #2 */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A68A4 */
    return;                                           /* 0x0A68AA rts */

box2:
    if ((int16_t)d0 > (int16_t)rd16(m, a0 + 0x0Au))   /* 0x0A68AC */
        return;                                       /* 0x0A68E8 rts */
    if ((int16_t)d1 > (int16_t)rd16(m, a0 + 0x0Eu))   /* 0x0A68B2 */
        return;
    if ((int16_t)d2 < (int16_t)rd16(m, a0 + 0x08u))   /* 0x0A68B8 */
        return;
    if ((int16_t)d3 < (int16_t)rd16(m, a0 + 0x0Cu))   /* 0x0A68BE */
        return;

    wr8(m, a0 + 0x10u, (uint8_t)d5);                  /* 0x0A68C4..0x0A68D6 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x04u) != 0u)         /* 0x0A68DA */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x08u)); /* 0x0A68E2 */
}

/* 0x0A6854: walk the 96 0x18-byte cursor slots at A5-0x1568 and probe the live
 * ones with 0x0A6870. Clobbers d7 (dbra) and a0. */
static uint32_t Sub_0A6854(const f3mem_t *m, uint32_t a5, uint16_t d0,
                           uint16_t d1, uint16_t d2, uint16_t d3, uint16_t d5)
{
    uint32_t a0 = a5 - 0x1568u;                       /* 0x0A6854 lea.l -$1568(a5),a0 */
    uint16_t d7 = 0x005Fu;                            /* 0x0A6858 moveq #$5f,d7 */

    for (;;) {
        if (rd8(m, a0 + 0x13u) != 0u)                 /* 0x0A685A tst.b $13(a0) */
            Sub_0A6870(m, a5, a0, d0, d1, d2, d3, d5); /* 0x0A6862 bsr.w $a6870 */
        a0 += 0x18u;                                  /* 0x0A6866 */
        if (d7 == 0u)                                 /* 0x0A686A dbra d7,$a685a */
            break;
        d7--;
    }
    return a0;
}

/* 0x0A66FE: build the protagonist box from A5-0xAE4.. and the flag word from
 * A5-0xAD8, probe the cursor slots with it and, with bit 0 set, run the
 * record scan 0x0A6ACE. D2-D5/D7 are preserved. */
static void Sub_0A66FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t d5 = r->d[5], d7 = r->d[7];
    const uint32_t s2 = d2, s3 = d3, s4 = d4, s5 = d5;   /* 0x0A66FE movem.l d2-d5/d7,-(a7) */
    uint16_t d0, d1;

    d0 = (uint16_t)rd16(m, a5 - 0x0AE4u);             /* 0x0A6702 move.w -$ae4(a5),d0 */
    d1 = (uint16_t)rd16(m, a5 - 0x0AE0u);             /* 0x0A6706 */
    d2 = wset(d2, rd16(m, a5 - 0x0AE2u));             /* 0x0A670A */
    d3 = wset(d3, rd16(m, a5 - 0x0ADEu));             /* 0x0A670E */
    d4 = wset(d4, rd16(m, a5 - 0x0ADCu));             /* 0x0A6712 */
    d5 = wset(d5, 0u);                                /* 0x0A6716 clr.w d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u)         /* 0x0A6718 btst.b #0 */
        d5 = wset(d5, (uint16_t)(d5 | 0x0010u));      /* 0x0A6720 ori.w #$10,d5 */
    if ((rd8(m, a5 - 0x0AD8u) & 0x02u) != 0u)         /* 0x0A6724 btst.b #1 */
        d5 = wset(d5, (uint16_t)(d5 | 0x0040u));      /* 0x0A672C ori.w #$40,d5 */

    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[0] = Sub_0A6854(m, a5, d0, d1, (uint16_t)d2, (uint16_t)d3, (uint16_t)d5); /* 0x0A6730 */

    r->d[7] = 0xFFFFFFFFu;                            /* dbra d7 ran out */
    if ((rd8(m, a5 - 0x0AD8u) & 0x01u) != 0u) {       /* 0x0A6734 btst.b #0 */
        push_long(m, r, 0x000A6740u);                 /* 0x0A673C bsr.w $a6ace */
        (void)Ea_0A6ACE(m, r);
    }

    r->d[2] = s2;                                     /* 0x0A6740 movem.l (a7)+,d2-d5/d7 */
    r->d[3] = s3;
    r->d[4] = s4;
    r->d[5] = s5;
    r->d[7] = d7;
    r->a[7] += 4u;                                    /* 0x0A6744 rts */
}

int Ea_15A08A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;

    r->a[2] = a5 + 0x3794u;                           /* 0x15A08A lea.l $3794(a5),a2 */
    push_long(m, r, 0x0015A094u);                     /* 0x15A08E jsr $1503f8.l */
    Sub_1503F8(m, r);
    wr8(m, a5 - 0x0AD8u, (uint8_t)(rd8(m, a5 - 0x0AD8u) | 0x01u)); /* 0x15A094 bset.b #0 */
    push_long(m, r, 0x0015A0A0u);                     /* 0x15A09A jsr $a66fe.l */
    Sub_0A66FE(m, r);

    a0 = rd32(m, r->a[4] + 0x00DEu);                  /* 0x15A0A0 movea.l $de(a4),a0 */
    r->a[0] = a0;
    if ((int16_t)rd16(m, a0 + 0x05AEu) != 0) {        /* 0x15A0A4 tst.w $5ae(a0) */
        Ea_003AAC(m, r);                              /* 0x15A0B4 jmp $3aac.l */
        return 0;
    }
    wr16(m, a0, 0u);                                  /* 0x15A0AC clr.w (a0) */
    Ea_003B96(m, r);                                  /* 0x15A0AE jmp $3b96.l */
    return 0;
}
