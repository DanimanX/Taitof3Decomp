/* ROM 0x0907AE: scroll background/overlay and draw backdrop tile grid and foreground layers while timer A5+0x300E >= 0. */
#include "pb_auto.h"

static void fn_090496(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 + 0x2FFEu);           /* 0x090496 move.l $2ffe(a5), d0 */
    uint32_t d1 = rd32(m, a5 + 0x3002u);           /* 0x09049A move.l $3002(a5), d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    wr32(m, a5 + 0x2FF6u, rd32(m, a5 + 0x2FF6u) + d0); /* 0x09049E add.l d0, $2ff6(a5) */
    wr32(m, a5 + 0x2FFAu, rd32(m, a5 + 0x2FFAu) + d1); /* 0x0904A2 add.l d1, $2ffa(a5) */
    wr32(m, a5 + 0x3006u, rd32(m, a5 + 0x3006u) - d0); /* 0x0904A6 sub.l d0, $3006(a5) */
    wr32(m, a5 + 0x300Au, rd32(m, a5 + 0x300Au) - d1); /* 0x0904AA sub.l d1, $300a(a5) */
    r->a[7] += 4u;                                  /* 0x0904AE rts */
}

static void fn_0905CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d2, d3;

    r->a[7] -= 12u;                                 /* 0x0905CA movem.l d2-d3/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    r->a[0] = rd32(m, a5 + 0x3016u);                /* 0x0905CE movea.l $3016(a5), a0 */
    r->a[0] = rd32(m, r->a[0] + 4u);                /* 0x0905D2 movea.l $4(a0), a0 */
    d2 = (uint16_t)((uint16_t)r->d[2] + rd16(m, r->a[0] + 4u)); /* 0x0905D6 add.w $4(a0), d2 */
    r->d[2] = set_word(r->d[2], d2);
    d3 = (uint16_t)((uint16_t)r->d[3] + rd16(m, r->a[0] + 6u)); /* 0x0905DA add.w $6(a0), d3 */
    r->d[3] = set_word(r->d[3], d3);

    push_word(m, r, rd16(m, r->a[0] + 8u));        /* 0x0905DE move.w $8(a0), -(a7) */
    push_word(m, r, 0x01A2u);                       /* 0x0905E2 move.w #$1a2, -(a7) */
    push_word(m, r, d3);                            /* 0x0905E6 move.w d3, -(a7) */
    push_word(m, r, d2);                            /* 0x0905E8 move.w d2, -(a7) */
    push_word(m, r, 0u);                            /* 0x0905EA move.w #$0, -(a7) */
    push_long(m, r, rd32(m, r->a[0]));              /* 0x0905EE move.l (a0), -(a7) */
    push_long(m, r, 0x000905F6u);                   /* 0x0905F0 jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x0905F6 lea.l $e(a7), a7 */

    r->d[2] = rd32(m, r->a[7] + 0u);                /* 0x0905FA movem.l (a7)+, d2-d3/a0 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                  /* 0x0905FE rts */
}

static void fn_090568(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t d2, d3, d4, d5, d6, d7;

    d5 = 0xFF40u;                                   /* 0x090568 move.w #$ff40, d5 */
    r->d[5] = set_word(r->d[5], d5);
    d7 = 5u;                                        /* 0x09056C move.w #$5, d7 */
    r->d[7] = set_word(r->d[7], d7);

    do {
        d3 = (uint16_t)(d5 + rd16(m, a4 + 0x5Au) + rd16(m, a5 + 0x300Au)); /* 0x090570..0x090576 */
        if ((int16_t)d3 < (int16_t)0xFFB4) {        /* 0x09057A..0x09057E */
            /* 0x090580 (no capture reaches it yet, not counted) */
            d3 = (uint16_t)(d3 + 0x0180u);
        }
        if ((int16_t)d3 > (int16_t)0x0134) {        /* 0x090584..0x090588 */
            /* 0x09058A (no capture reaches it yet, not counted) */
            d3 = (uint16_t)(d3 - 0x0180u);
        }
        r->d[3] = set_word(r->d[3], d3);

        d4 = 0xFF20u;                               /* 0x09058E move.w #$ff20, d4 */
        r->d[4] = set_word(r->d[4], d4);
        d6 = 6u;                                    /* 0x090592 move.w #$6, d6 */
        r->d[6] = set_word(r->d[6], d6);

        do {
            d2 = (uint16_t)(d4 + rd16(m, a4 + 0x58u) + rd16(m, a5 + 0x3006u)); /* 0x090596..0x09059C */
            if ((int16_t)d2 < (int16_t)0xFFC0) {    /* 0x0905A0..0x0905A4 */
                /* 0x0905A6 (no capture reaches it yet, not counted) */
                d2 = (uint16_t)(d2 + 0x01C0u);
            }
            if ((int16_t)d2 > (int16_t)0x0180) {    /* 0x0905AA..0x0905AE */
                /* 0x0905B0 (no capture reaches it yet, not counted) */
                d2 = (uint16_t)(d2 - 0x01C0u);
            }
            r->d[2] = set_word(r->d[2], d2);

            push_long(m, r, 0x000905B8u);           /* 0x0905B4 bsr.w $905ca */
            fn_0905CA(m, r);

            d4 = (uint16_t)(d4 + 0x0040u);          /* 0x0905B8 addi.w #$40, d4 */
            r->d[4] = set_word(r->d[4], d4);
            d6 = (uint16_t)(d6 - 1u);               /* 0x0905BC dbra d6, $90596 */
            r->d[6] = set_word(r->d[6], d6);
        } while (d6 != 0xFFFFu);

        d5 = (uint16_t)(d5 + 0x0040u);              /* 0x0905C0 addi.w #$40, d5 */
        r->d[5] = set_word(r->d[5], d5);
        d7 = (uint16_t)(d7 - 1u);                   /* 0x0905C4 dbra d7, $90570 */
        r->d[7] = set_word(r->d[7], d7);
    } while (d7 != 0xFFFFu);

    r->a[7] += 4u;                                  /* 0x0905C8 rts */
}

static void fn_0904C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];
    uint16_t d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a3)); /* 0x0904C2 sub.w (a3), d0 */
    uint16_t d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a3 + 2u)); /* 0x0904C4 sub.w $2(a3), d1 */

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);

    push_word(m, r, 0u);                            /* 0x0904C8 move.w #$0, -(a7) */
    push_word(m, r, 0x01A0u);                       /* 0x0904CC move.w #$1a0, -(a7) */
    push_word(m, r, d1);                            /* 0x0904D0 move.w d1, -(a7) */
    push_word(m, r, d0);                            /* 0x0904D2 move.w d0, -(a7) */
    push_word(m, r, 0u);                            /* 0x0904D4 move.w #$0, -(a7) */
    push_long(m, r, rd32(m, a3 + 4u));              /* 0x0904D8 move.l $4(a3), -(a7) */
    push_long(m, r, 0x000904E2u);                   /* 0x0904DC jsr $2a70.l */
    Pb_002A70(m, r);
    r->a[7] += 0x0Eu;                               /* 0x0904E2 lea.l $e(a7), a7 */

    r->a[0] = a3 + 0x0Cu;                           /* 0x0904E6 lea.l $c(a3), a0 */
    if (rd32(m, r->a[0]) != 0u) {                   /* 0x0904EA..0x0904EC tst.l (a0) ; beq.b $9052a */
        /* 0x0904EE..0x090526 (no capture reaches it yet, not counted) */
        uint16_t d2w;
        uint32_t spr;

        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->d[1]);

        d0 = (uint16_t)(d0 + rd16(m, a3 + 8u));
        r->d[0] = set_word(r->d[0], d0);
        d1 = (uint16_t)(d1 + rd16(m, a3 + 0x0Au));
        r->d[1] = set_word(r->d[1], d1);

        d2w = (uint16_t)((rd16(m, a5 + 0x3010u) & 8u) >> 1);
        spr = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2w);
        r->d[2] = spr;
        if (spr != 0u) {
            push_word(m, r, 0u);
            push_word(m, r, 0x01A1u);
            push_word(m, r, d1);
            push_word(m, r, d0);
            push_word(m, r, 0u);
            push_long(m, r, spr);
            push_long(m, r, 0x00090522u);
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;
        }

        r->d[0] = rd32(m, r->a[7] + 0u);
        r->d[1] = rd32(m, r->a[7] + 4u);
        r->a[7] += 8u;
        d0 = (uint16_t)r->d[0];
        d1 = (uint16_t)r->d[1];
    }

    r->a[0] = a3 + 0x18u;                           /* 0x09052A lea.l $18(a3), a0 */
    if (rd32(m, r->a[0]) != 0u) {                   /* 0x09052E..0x090530 tst.l (a0) ; beq.b $90566 */
        /* 0x090532..0x090562 (no capture reaches it yet, not counted) */
        uint16_t d2w;
        uint32_t spr;

        d0 = (uint16_t)(d0 + rd16(m, a3 + 0x14u));
        r->d[0] = set_word(r->d[0], d0);
        d1 = (uint16_t)(d1 + rd16(m, a3 + 0x16u));
        r->d[1] = set_word(r->d[1], d1);

        d2w = (uint16_t)((rd16(m, a5 + 0x3010u) & 8u) >> 1);
        spr = rd32(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d2w);
        r->d[2] = spr;
        if (spr != 0u) {
            push_word(m, r, 0u);
            push_word(m, r, 0x01A1u);
            push_word(m, r, d1);
            push_word(m, r, d0);
            push_word(m, r, 0u);
            push_long(m, r, spr);
            push_long(m, r, 0x00090562u);
            Pb_002A70(m, r);
            r->a[7] += 0x0Eu;
        }
    }

    r->a[7] += 4u;                                  /* 0x090566 rts */
}

static void fn_0904B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[3] = r->a[4] + 0x38u;                      /* 0x0904B0 lea.l $38(a4), a3 */
    r->d[0] = set_word(r->d[0], rd16(m, a5 + 0x2FF6u)); /* 0x0904B4 move.w $2ff6(a5), d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x2FFAu)); /* 0x0904B8 move.w $2ffa(a5), d1 */
    push_long(m, r, 0x000904C0u);                   /* 0x0904BC bsr.w $904c2 */
    fn_0904C2(m, r);
    r->a[7] += 4u;                                  /* 0x0904C0 rts */
}

int Pb_0907AE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t cnt;

    push_long(m, r, 0x000907B2u);                   /* 0x0907AE bsr.w $90496 */
    fn_090496(m, r);

    r->a[4] = rd32(m, a5 + 0x2FF2u);                /* 0x0907B2 movea.l $2ff2(a5), a4 */
    r->a[4] = rd32(m, r->a[4]);                     /* 0x0907B6 movea.l (a4), a4 */

    push_long(m, r, 0x0040B012u);                   /* 0x0907B8 move.l #$40b012, -(a7) */
    push_long(m, r, 0x000907C4u);                   /* 0x0907BE jsr $8a436.l */
    Pb_08A436(m, r);
    r->a[7] += 4u;                                  /* 0x0907C4 addq.w #$4, a7 */

    push_long(m, r, 0x000907CAu);                   /* 0x0907C6 bsr.w $90568 */
    fn_090568(m, r);

    push_long(m, r, 0x000907CEu);                   /* 0x0907CA bsr.w $904b0 */
    fn_0904B0(m, r);

    cnt = (uint16_t)(rd16(m, a5 + 0x300Eu) - 1u);   /* 0x0907CE subq.w #$1, $300e(a5) */
    wr16(m, a5 + 0x300Eu, cnt);
    if ((cnt & 0x8000u) == 0u) {                    /* 0x0907D2 bpl.b $907a4 */
        wr32(m, a5 + 0x2FEEu, 0x000907AEu);         /* 0x0907A4 move.l #$907ae, $2fee(a5) */
        r->a[7] += 4u;                              /* 0x0907AC rts */
        return 0;
    }

    /* 0x0907D4..0x0907DC (no capture reaches it yet, not counted) */
    wr32(m, a5 + 0x2FEEu, 0x000907DEu);
    r->a[7] += 4u;
    return 0;
}
