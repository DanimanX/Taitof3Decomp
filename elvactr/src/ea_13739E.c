/* ROM 0x13739E: (re)start the scroll engine for the object at A4 with the five
 * staged words 0x7F/0x10/0x7F/0xF0/0x66 handed to 0x132BDA (scroll pitch,
 * 0x132BDA only arms them the first time: while A5+0x3612 is zero). The code
 * then has no rts of its own: 0x1373BC bumps the A5+0x1C0C / A5-0x7F06 /
 * A4+0x0C counters and runs the per-frame chain 0x1373CE -> 0x138376 (frame
 * timer), 0x1383A0 (scroll records), 0x137368 (velocity integration) and
 * 0x138176 (explosion sprite); 0x1373CE's rts pops our return address.
 *
 *   13739E  move.w #$7f,-(a7) ; move.w #$10,-(a7) ; move.w #$7f,-(a7)
 *   1373AA  move.w #$f0,-(a7) ; move.w #$66,-(a7)
 *   1373B2  jsr $132bda.l ; 1373B8 lea.l $a(a7),a7
 *   1373BC  addq.w #$1,$1c0c(a5) ; addq.w #$1,-$7f06(a5) ;
 *           addq.w #$1,$c(a4) ; bsr $1373ce ; rts */
#include "ea_auto.h"

/* 0x132BDA: scroll-engine init, (A6+8..A6+0x10) = the five staged words.
 * Skipped entirely while A5+0x3612 is already non-zero. D0-D7/A0-A4 are saved,
 * so only the A5 words and the 0x00342E side effects survive. */
static void s_132bda(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp0 = r->a[7];                      /* the jsr return address slot */
    uint32_t d0, d1, d2, d3, d4;

    /* 0x132BDA link.w a6,#$0 : push a6, a6 = SP */
    push_long(m, r, r->a[6]);
    r->a[6] = r->a[7];

    push_movem(m, r, 0x1FFFu);                   /* 0x132BDE movem.l d0-d7/a0-a4 */

    if (rd16(m, a5 + 0x3612u) != 0u)             /* 0x132BE2 tst.w $3612(a5) ; bne */
        goto L_132C40;

    /* 0x132BEA..0x132BF6: 8(a6)..0x10(a6) = SP+4 .. SP+12 of the entry frame */
    d0 = set_word(r->d[0], rd16(m, sp0 + 4u));
    d1 = set_word(r->d[1], rd16(m, sp0 + 6u));
    d2 = set_word(r->d[2], rd16(m, sp0 + 8u));
    d3 = set_word(r->d[3], rd16(m, sp0 + 10u));
    d4 = set_word(r->d[4], rd16(m, sp0 + 12u));
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    wr16(m, a5 + 0x3612u, (uint16_t)d0);         /* 0x132BFE move.w d0,$3612(a5) */
    wr16(m, a5 + 0x3614u, (uint16_t)d0);         /* 0x132C02 move.w d0,$3614(a5) */

    push_movem(m, r, 0x001Eu);                   /* 0x132C06 movem.l d1-d4,-(a7) */
    push_word(m, r, (uint16_t)d2);               /* 0x132C0A move.w d2,-(a7) */
    push_word(m, r, (uint16_t)d0);               /* 0x132C0C move.w d0,-(a7) */
    push_long(m, r, 0x00132C14u);                /* 0x132C0E jsr $342e.l */
    (void)Ea_00342E(m, r);
    r->a[7] += 4u;                               /* 0x132C14 addq.l #$4,a7 */

    d1 = rd32(m, r->a[7] + 0u);                  /* 0x132C16 movem.l (a7)+,d1-d4 */
    d2 = rd32(m, r->a[7] + 4u);
    d3 = rd32(m, r->a[7] + 8u);
    d4 = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;

    wr16(m, a5 + 0x3616u, (uint16_t)d1);         /* 0x132C1A move.w d1,$3616(a5) */
    if ((uint16_t)d1 == 0u)                      /* 0x132C1E bne.w $132c24 */
        d1 = 1u;                                 /* 0x132C22 moveq #$1,d1 */
    r->d[1] = d1;
    wr16(m, a5 + 0x361Au, (uint16_t)d2);         /* 0x132C24 move.w d2,$361a(a5) */
    wr16(m, a5 + 0x3618u, (uint16_t)d3);         /* 0x132C28 move.w d3,$3618(a5) */
    wr16(m, a5 + 0x3622u, (uint16_t)d4);         /* 0x132C2C move.w d4,$3622(a5) */

    /* 0x132C30 sub.w d2,d3 ; 0x132C32 swap d3 ; 0x132C34 clr.w d3 ;
     * 0x132C36 ext.l d1 ; 0x132C38 divs.l d1,d3 (32/32, quotient in D3) */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 - (uint16_t)d2));
    d3 = (d3 >> 16) | (d3 << 16);
    d3 = d3 & 0xFFFF0000u;
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)d1;
    r->d[1] = d1;
    if (d1 != 0u) {
        int64_t q = (int64_t)(int32_t)d3 / (int64_t)(int32_t)d1;
        if (q > -2147483648LL && q < 2147483647LL)  /* 68020: overflow leaves Dn */
            d3 = (uint32_t)(int32_t)q;
    }
    r->d[3] = d3;
    wr32(m, a5 + 0x361Eu, d3);                   /* 0x132C3C move.l d3,$361e(a5) */

L_132C40:
    /* 0x132C40 movem.l (a7)+,d0-d7/a0-a4 ; 0x132C44 unlk a6 ; 0x132C46 rts */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->d[6] = rd32(m, r->a[7] + 24u);
    r->d[7] = rd32(m, r->a[7] + 28u);
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[3] = rd32(m, r->a[7] + 44u);
    r->a[4] = rd32(m, r->a[7] + 48u);
    r->a[7] += 52u;
    r->a[6] = rd32(m, r->a[7]);                  /* 0x132C44 unlk a6 */
    r->a[7] += 4u;
    r->a[7] += 4u;                               /* 0x132C46 rts */
}

/* 0x1383A0: advance the two scroll records of A4 - the first while bit 0 of
 * the byte at A5-0x6105 is set and A5-0x842 is negative, the second while
 * bit 1 is set and A5+0x9A is negative. Each record counts its wait word down
 * and, on expiry, reloads the three words from the 0x13840E lookup. */
static void s_1383a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    /* 0x1383A0 btst.b #$0,-$6105(a5) ; 0x1383A6 beq.w $1383d6 */
    if ((rd8(m, a5 - 0x6105u) & 0x01u) != 0u &&
        (int16_t)rd16(m, a5 - 0x0842u) < 0) {     /* 0x1383AA tst.w ; bge */
        wr16(m, a4 + 0x0038u, (uint16_t)(rd16(m, a4 + 0x0038u) - 1u)); /* 0x1383B2 */
        if ((int16_t)rd16(m, a4 + 0x0038u) <= 0) { /* 0x1383B6 bgt.w $1383d6 */
            r->d[1] = set_word(r->d[1], rd16(m, a5 - 0x07F4u)); /* 0x1383BA */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0034u)); /* 0x1383BE */
            push_long(m, r, 0x001383C6u);         /* 0x1383C2 bsr.w $13840e */
            (void)Ea_13840E(m, r);
            wr16(m, a4 + 0x0034u,
                 (uint16_t)(rd16(m, a4 + 0x0034u) + 1u)); /* 0x1383C6 addq.w */
            wr16(m, a4 + 0x0036u, (uint16_t)r->d[1]); /* 0x1383CA move.w d1,$36(a4) */
            wr16(m, a4 + 0x0038u, (uint16_t)r->d[2]); /* 0x1383CE move.w d2,$38(a4) */
            wr16(m, a4 + 0x0032u,
                 (uint16_t)(rd16(m, a4 + 0x0032u) + (uint16_t)r->d[3])); /* 0x1383D2 */
        }
    }

    /* 0x1383D6 btst.b #$1,-$6105(a5) ; 0x1383DC beq.w $13840c */
    if ((rd8(m, a5 - 0x6105u) & 0x02u) != 0u &&
        (int16_t)rd16(m, a5 + 0x009Au) < 0) {     /* 0x1383E0 tst.w ; bge */
        wr16(m, a4 + 0x0042u, (uint16_t)(rd16(m, a4 + 0x0042u) - 1u)); /* 0x1383E8 */
        if ((int16_t)rd16(m, a4 + 0x0042u) <= 0) { /* 0x1383EC bgt.w $13840c */
            r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x00E8u)); /* 0x1383F0 */
            r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x003Eu)); /* 0x1383F4 */
            push_long(m, r, 0x001383FCu);         /* 0x1383F8 bsr.w $13840e */
            (void)Ea_13840E(m, r);
            wr16(m, a4 + 0x003Eu,
                 (uint16_t)(rd16(m, a4 + 0x003Eu) + 1u)); /* 0x1383FC addq.w */
            wr16(m, a4 + 0x0040u, (uint16_t)r->d[1]); /* 0x138400 move.w d1,$40(a4) */
            wr16(m, a4 + 0x0042u, (uint16_t)r->d[2]); /* 0x138404 move.w d2,$42(a4) */
            wr16(m, a4 + 0x003Cu,
                 (uint16_t)(rd16(m, a4 + 0x003Cu) + (uint16_t)r->d[3])); /* 0x138408 */
        }
    }
    r->a[7] += 4u;                               /* 0x13840C rts */
}

/* 0x1373CE: one frame of the scroll chain. */
static void s_1373ce(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001373D2u);                /* 0x1373CE bsr.w $138376 */
    (void)Ea_138376(m, r);
    push_long(m, r, 0x001373D6u);                /* 0x1373D2 bsr.w $1383a0 */
    s_1383a0(m, r);
    push_long(m, r, 0x001373D8u);                /* 0x1373D6 bsr.b $137368 */
    (void)Ea_137368(m, r);
    push_long(m, r, 0x001373DCu);                /* 0x1373D8 bsr.w $138176 */
    (void)Ea_138176(m, r);
    r->a[7] += 4u;                               /* 0x1373DC rts */
}

/* 0x1373BC: bump the three counters, run the chain, return to the caller. */
static void s_1373bc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    wr16(m, a5 + 0x1C0Cu, (uint16_t)(rd16(m, a5 + 0x1C0Cu) + 1u)); /* 0x1373BC */
    wr16(m, a5 - 0x7F06u, (uint16_t)(rd16(m, a5 - 0x7F06u) + 1u)); /* 0x1373C0 */
    wr16(m, a4 + 0x000Cu, (uint16_t)(rd16(m, a4 + 0x000Cu) + 1u)); /* 0x1373C4 */
    push_long(m, r, 0x001373CCu);                /* 0x1373C8 bsr.w $1373ce */
    s_1373ce(m, r);
    r->a[7] += 4u;                               /* 0x1373CC rts */
}

int Ea_13739E(const f3mem_t *m, f3regs_t *r)
{
    /* 0x13739E..0x1373AE: five staged words, last pushed first in memory */
    push_word(m, r, 0x007Fu);
    push_word(m, r, 0x0010u);
    push_word(m, r, 0x007Fu);
    push_word(m, r, 0x00F0u);
    push_word(m, r, 0x0066u);
    push_long(m, r, 0x001373B8u);                /* 0x1373B2 jsr $132bda.l */
    s_132bda(m, r);
    r->a[7] += 0x000Au;                          /* 0x1373B8 lea.l $a(a7),a7 */

    s_1373bc(m, r);                              /* 0x1373BC.. falls through */
    return 0;
}
