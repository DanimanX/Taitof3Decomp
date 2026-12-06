/* ROM 0x159CE2: an enemy "test the floor ahead" state. Once per tick (only
 * while the global A5+0x4DC8 latch is clear) it probes the map cell at
 * (x = 0x46(a4), y = 0x4A(a4) - 4) with 0x0BD642 and expects a tile inside the
 * CMP2 range {0, 0xE8} read from 0x159E40 (the specifier word precedes the
 * PC-relative displacement word, so capstone's printed 0x159E3E is 2 low).
 * In range, the tile + 3 is saved to 0xDA(a4) and a second probe (0x0BD5D8,
 * layer A5+0x984) must also land in range and within 0x38 of the first; then
 * 0xD8(a4) = tile2 - 1 and the line-RAM word at 0x626200 + A5-0x7EC0 +
 * (tile2-1+0x10)*2 selects the outcome:
 *   0xB0B            -> 0x159DFE (script 0x159808, timer 0x56 = 0x3C)
 *   0xBBBB / 0xCBFB  -> 0x159DC2: copy the run [tile2-1 .. tile2+3] of the
 *                       word table 0x41DB64+off into 0x626200+off (0x150F1C)
 *                       and fill it with 0xB0B (0x150DF0), set A5+0x4DC8 =
 *                       0xFFFF and 0x56(a4) = 0x3C
 *   anything else    -> 0x159DFE
 * Every failing branch reloads the script 0x159808 (0x20(a4) = 0x34(a4),
 * 0x44(a4) = 0). The shared tail 0x159E18 sets 0xD6(a4) = A5+0x1BC6, clears
 * 0x64/0x68(a4), 0x90(a4) = 0x3100 and calls 0x14F550 (which fills 0xBC..0xC6
 * from 0x0BD9F2 and 0x0BD546).
 */
#include "ea_auto.h"

/* asr.w #n on a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~s) >> n);
}

/* cmp2.w (ea),Dn: true (C set) when Dn is outside the signed word pair at ea. */
static int cmp2_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea);
    int16_t hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return s < lo || s > hi;
}

/* 0x0BD642: strip lookup on layer A5+0x988. D0.w = x, D1.w = y -> D0.w = tile,
 * A0 = record. Off the map D0.w = 0x7FFF, A0 = 0x0BD5AE. D2 is preserved.
 * Brief extension words are 0x0200 (D0.w, scale 2, disp 0) and 0x02FE
 * (D0.w, scale 2, disp -2); the row walk compares before it advances. */
static void Sub_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;
    int16_t t;

    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));    /* 0x0BD644 */
    d0 = (d0 & 0xFFFF0000u) | asr_w((uint16_t)d0, 2);              /* 0x0BD648 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))                     /* 0x0BD64A bcc */
        goto offmap;

    d1 = (r->d[1] & 0xFFFF0000u) |
         (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));    /* 0x0BD650 */
    d1 = (d1 & 0xFFFF0000u) | asr_w((uint16_t)d1, 1);              /* 0x0BD656 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))                     /* 0x0BD658 bcc */
        goto offmap;

    a0 = rd32(m, a5 + 0x0988u);                                    /* 0x0BD65E */
    t = (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u); /* 0x0BD662 */
    t = (int16_t)(0u - (uint16_t)t);                               /* 0x0BD666 neg.w */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)                         /* 0x0BD668 */
         rd16(m, a0 + (uint32_t)(int32_t)t * 2u - 2u);
    while ((int16_t)(uint16_t)r->d[1] > (int16_t)rd16(m, a0))      /* 0x0BD670 cmp ; bgt */
        a0 += 4u;                                                  /* 0x0BD66E */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);                         /* 0x0BD674 */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);             /* 0x0BD676 */
    r->d[0] = d0;
    r->a[0] = a0;
    return;

offmap:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x7FFFu;                   /* 0x0BD67C */
    r->a[0] = 0x000BD5AEu;                                         /* 0x0BD680 */
}

/* 0x0BD5D8: strip lookup on layer A5+0x984. Same arguments as 0x0BD642 but
 * the row walk stops on the first entry with D1.w >= word (blt loops), and
 * off the map the result is 0x8000. */
static void Sub_BD5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;
    int16_t t;

    d0 = (r->d[0] & 0xFFFF0000u) |
         (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));    /* 0x0BD5DA */
    d0 = (d0 & 0xFFFF0000u) | asr_w((uint16_t)d0, 2);              /* 0x0BD5DE */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))                     /* 0x0BD5E0 bcc */
        goto offmap;

    d1 = (r->d[1] & 0xFFFF0000u) |
         (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));    /* 0x0BD5E6 */
    d1 = (d1 & 0xFFFF0000u) | asr_w((uint16_t)d1, 1);              /* 0x0BD5EC */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))                     /* 0x0BD5EE bcc */
        goto offmap;

    a0 = rd32(m, a5 + 0x0984u);                                    /* 0x0BD5F4 */
    t = (int16_t)rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 2u); /* 0x0BD5F8 */
    t = (int16_t)(0u - (uint16_t)t);                               /* 0x0BD5FC */
    a0 = a0 + (uint32_t)(int32_t)(int16_t)                         /* 0x0BD5FE */
         rd16(m, a0 + (uint32_t)(int32_t)t * 2u - 2u);
    while ((int16_t)(uint16_t)r->d[1] < (int16_t)rd16(m, a0))      /* 0x0BD606 cmp ; blt */
        a0 += 4u;                                                  /* 0x0BD604 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);                         /* 0x0BD60A */
    a0 += 2u;
    a0 = a0 + (uint32_t)(int32_t)(int16_t)rd16(m, a0);             /* 0x0BD60C */
    r->d[0] = d0;
    r->a[0] = a0;
    return;

offmap:
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x8000u;                   /* 0x0BD612 */
    r->a[0] = 0x000BD5AEu;                                         /* 0x0BD616 */
}

/* 0x0BD546: walk the object list at 0x41B818/0x41B81C and classify the probe
 * (D0.w, D1.w) against each record's two CMP2 boxes. Returns 1 when the
 * caller's "ble" after the call is NOT taken (the record is stored), i.e. D0 =
 * 1 or 2; D0 = 0 (and, on the 0x0BD516 early exit, the value 0x0BD516 left)
 * otherwise. A0 is the record on the hit paths, the last record walked when
 * the list runs out, and the 0x0BD516 table pointer on the early exit. */
static int Sub_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint32_t d2, a0, a1;
    int nz;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr 0x0BD516 */
    push_long(m, r, 0x0000BD54Cu);
    Ea_0BD516(m, r);
    /* the "bne $bd59c" at 0x0BD550 reads the flags the callee left: its last
     * flag-setting instruction is ext.w d0, so Z/N are D0.w == 0 / negative */
    nz = ((uint16_t)r->d[0]) != 0u;

    /* movem.w to a data register loads the word SIGN-EXTENDED to 32 bits */
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0w;    /* 0x0BD54C movem.w (a7)+,d0-d1 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)d1w;
    if (nz) {                                      /* 0x0BD550 bne $bd59c */
        r->a[7] = sp + 4u;
        return 0;
    }

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {       /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        r->d[0] = 0u;                              /* 0x0BD59A moveq #0,d0 */
        r->a[7] = sp + 4u;
        return 0;
    }

    d2 = rd16(m, 0x0041B818u);                     /* 0x0BD55E move.w $41b818.l,d2 */
    a1 = 0x0041B81Cu;                              /* 0x0BD564 lea.l $41b81c.l,a1 */
    a0 = r->a[0];
    for (;;) {
        a0 = rd32(m, a1);                          /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;

        if (!cmp2_outside(m, a0 + 0x0034u, d0w) &&  /* 0x0BD56C bcs */
            !cmp2_outside(m, a0 + 0x003Cu, d1w)) { /* 0x0BD574 bcc $bd5a6 */
            r->d[0] = 1u;                          /* 0x0BD5AA moveq #1,d0 */
            r->a[0] = a0;
            r->a[7] = sp + 4u;
            return 1;
        }

        if (rd32(m, a0 + 0x0024u) != 0u &&           /* 0x0BD57C tst.l ; 0x0BD580 beq */
            !cmp2_outside(m, a0 + 0x0024u, d0w) &&   /* 0x0BD582 bcs */
            !cmp2_outside(m, a0 + 0x002Cu, d1w)) {  /* 0x0BD58A bcc $bd59e */
            r->d[0] = 2u;                          /* 0x0BD5A2 moveq #2,d0 */
            r->a[0] = a0;
            r->a[7] = sp + 4u;
            return 1;
        }

        d2 = (d2 - 1u) & 0xFFFFu;                  /* 0x0BD592 dbra d2,$bd56a */
        if (d2 == 0xFFFFu)
            break;
    }

    r->d[0] = 0u;                                  /* 0x0BD59A moveq #0,d0 */
    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* 0x0BD59C rts */
    return 0;
}

/* 0x14F550: store the map probe record of (0x46(a4),0x4A(a4)) in
 * 0xBC..0xC4(a4) and, when 0x0BD546 finds a matching box (D0 = 1 or 2, so the
 * caller's "ble" is not taken), that box's record in 0xC6(a4). */
static void Sub_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    int store;

    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a4 + 0x004Au); /* 0x14F550 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x14F554 */
    push_long(m, r, 0x0014F55Eu);                              /* 0x14F558 jsr $bd9f2 */
    Ea_0BD9F2(m, r);
    r->a[7] = sp;

    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);                  /* 0x14F55E */
    a0 = r->a[0];
    wr16(m, a4 + 0x00BEu, rd16(m, a0));                        /* 0x14F562 */
    wr16(m, a4 + 0x00C0u, rd16(m, a0 + 2u));                   /* 0x14F566 */
    wr16(m, a4 + 0x00C2u, rd16(m, a0 + 4u));                   /* 0x14F56C */
    wr16(m, a4 + 0x00C4u, rd16(m, a0 + 6u));                   /* 0x14F572 */

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)r->d[0];     /* 0x14F578 move.w d0,d1 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a4 + 0x0046u); /* 0x14F57A */
    push_long(m, r, 0x0014F584u);                              /* 0x14F57E jsr $bd546 */
    store = Sub_BD546(m, r);
    r->a[7] = sp;

    if (store)                                                 /* 0x14F584 ble $14f58e */
        wr32(m, a4 + 0x00C6u, r->a[0]);                        /* 0x14F588 */
    else
        wr32(m, a4 + 0x00C6u, 0u);                             /* 0x14F58E */

    r->a[7] = sp + 4u;                                         /* 0x14F596 rts */
}

int Ea_159CE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0;
    uint16_t w;

    if (rd16(m, a5 + 0x4DC8u) != 0)                    /* 0x159CE2 tst.w ; bne $159dfe */
        goto fail;

    wr16(m, a4 + 0x00DCu, 0x0000u);                    /* 0x159CEA move.w #0,$dc(a4) */
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x0046u));         /* 0x159CF0 move.w $46(a4),d3 */
    r->d[4] = set_word(r->d[4], (uint16_t)(rd16(m, a4 + 0x004Au) - 4u)); /* 0x159CF4/58 subq.w #4 */

    /* 0x159CFA..0x159CFE jsr $bd642 (D1 = y-4, D0 = x) */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);
    Sub_BD642(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x159D04 */

    if (cmp2_outside(m, 0x00159E40u, (uint16_t)r->d[0])) /* 0x159D08 bcc $159d2a */
        goto reset;                                    /* in range -> 0x159D12 */

    /* 0x159D2A: first probe in range */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] + 3u);      /* 0x159D2A addq.w #3,d0 */
    wr16(m, a4 + 0x00DAu, (uint16_t)r->d[0]);          /* 0x159D2C move.w d0,$da(a4) */
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);             /* 0x159D30 move.w d0,d2 */

    r->d[1] = set_word(r->d[1], (uint16_t)r->d[4]);             /* 0x159D32 move.w d4,d1 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);             /* 0x159D34 move.w d3,d0 */
    Sub_BD5D8(m, r);                                   /* 0x159D36 jsr $bd5d8 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x159D3C */

    if (cmp2_outside(m, 0x00159E40u, (uint16_t)r->d[0])) /* 0x159D40 bcc $159d62 */
        goto fail2;                                    /* out of range -> 0x159D4A */

    r->d[5] = set_word(r->d[5], (uint16_t)(r->d[2] - r->d[0])); /* 0x159D62/64 */
    if ((int16_t)(uint16_t)r->d[5] >= 0x38)                           /* 0x159D66 cmpi ; 0x159D6A blt */
        goto fail2;                                    /* -> 0x159D6E */

    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)((uint16_t)r->d[0] - 1u);      /* 0x159D86 subq.w #1,d0 */
    wr16(m, a4 + 0x00D8u, (uint16_t)r->d[0]);          /* 0x159D88 move.w d0,$d8(a4) */

    /* 0x159D8C..0x159D9C: a0 = 0x626200 + A5-0x7EC0 (signed word), d3 = d0+0x10 */
    r->d[1] = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u); /* move.w ; ext.l */
    a0 = 0x00626200u + r->d[1];
    r->a[0] = a0;
    r->d[3] = set_word(r->d[3], (uint16_t)(r->d[0] + 0x10u));
    w = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[3] * 2u); /* 0x159DA0 cmpi.w */

    if (w == 0x0B0Bu)                                  /* 0x159DA0 beq $159dfe */
        goto fail;
    if (w == 0xBBBBu || w == 0xCBFBu)                  /* 0x159DAA/0x159DB4 beq $159dc2 */
        goto draw;
    goto fail;                                         /* 0x159DBE bra $159dfe */

draw:
    /* 0x159DC2: push D2.w, D0.w, 0x626200 and copy the run with 0x150F1C */
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00626200u);
    push_long(m, r, 0x00159DD2u);                      /* 0x159DCC jsr $150f1c */
    Ea_150F1C(m, r);
    r->a[7] = sp;                                      /* 0x159DD2 lea.l $8(a7),a7 */

    /* 0x159DD6: push 0xB0B, D2.w, D0.w, 0x626200 and fill with 0x150DF0 */
    push_word(m, r, 0x0B0Bu);
    push_word(m, r, (uint16_t)r->d[2]);
    push_word(m, r, (uint16_t)r->d[0]);
    push_long(m, r, 0x00626200u);
    push_long(m, r, 0x00159DEAu);                      /* 0x159DE4 jsr $150df0 */
    Ea_150DF0(m, r);
    r->a[7] = sp;                                      /* 0x159DEA lea.l $a(a7),a7 */

    wr16(m, a5 + 0x4DC8u, 0xFFFFu);                    /* 0x159DEE move.w #$ffff,$4dc8(a5) */
    wr16(m, a4 + 0x0056u, 0x003Cu);                    /* 0x159DF4 move.w #$3c,$56(a4) */
    goto tail;                                         /* 0x159DFA bra $159e18 */

fail:
    wr16(m, a4 + 0x0056u, 0x003Cu);                    /* 0x159DFE move.w #$3c,$56(a4) */
    /* fall through to the script reset at 0x159E04 */
reset:
fail2:
    wr32(m, a4 + 0x001Cu, 0x00159808u);                /* 0x159D12/4A/6E/DFE/E04 */
    r->a[0] = a4 + 0x0034u;
    wr32(m, a4 + 0x0020u, r->a[0]);               /* 0x159D1A/52/76/E0C lea ; move.l */
    wr16(m, a4 + 0x0044u, 0x0000u);                    /* 0x159D22/5A/7E/E14 clr.w */

tail:                                                  /* 0x159E18 */
    wr16(m, a4 + 0x00D6u, rd16(m, a5 + 0x1BC6u));      /* 0x159E18 */
    wr32(m, a4 + 0x0064u, 0u);                         /* 0x159E1E clr.l $64(a4) */
    wr32(m, a4 + 0x0068u, 0u);                         /* 0x159E22 clr.l $68(a4) */
    wr32(m, a4 + 0x0090u, 0x00003100u);                /* 0x159E26 move.l #$3100,$90(a4) */

    /* 0x159E2E..0x159E3C: push D1 = 0x4A(a4), D0 = 0x46(a4); jsr $14f550 */
    push_word(m, r, rd16(m, a4 + 0x004Au));
    push_word(m, r, rd16(m, a4 + 0x0046u));
    push_long(m, r, 0x00159E3Cu);
    Sub_14F550(m, r);
    r->a[7] = sp;                                      /* 0x159E3C addq.w #4,a7 */

    r->a[7] = sp + 4u;                                 /* 0x159E3E rts */
    return 0;
}
