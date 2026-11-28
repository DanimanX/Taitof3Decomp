/* ROM 0x135300: advance the rotating-drum effect. It integrates the per-frame
 * deltas at A5+0x36E8/0x36EC into the two 32-bit positions A5+0x36E0/0x36E4,
 * retracts A5+0x36F8/0x36FC by the same amounts, and while the A5+0x36DA
 * budget lasts it steps the A5+0x3700 scroll byte by 8. When the budget runs
 * out it snaps A5+0x3700 to 0x80, reloads the deltas from A5+0x36F0/0x36F4 and
 * the limits 0x6E0000/0x688000. The shadow pair A5+0x3706/0x370A then follows
 * the position and three writers (0x13691C, 0x13695C, 0x1369B4) push the
 * scroll/skew words into the sprite gfx bands at 0x628xxx / 0x62Axxx / 0x6244xx. */
#include "ea_auto.h"

static inline uint16_t w16(const f3mem_t *m, uint32_t a) { return rd16(m, a); }
static inline uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}
static inline uint32_t swapped(uint32_t v)
{
    return (v << 16) | (v >> 16);
}

/* ---- callee 0x13691C: one gfx word per frame from the scroll byte --------- */
static void h_13691C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint32_t a0;

    /* 13691C move.w $3700(a5),d0 ; 136920 lsl.w #8,d0 ;
     * 136922 andi.w #$ff00,d0 ; 136926 ori.w #$80,d0 */
    d0 = wset(r->d[0], w16(m, a5 + 0x3700u));
    d0 = wset(d0, (uint16_t)((uint16_t)d0 << 8));
    d0 = wset(d0, (uint16_t)((uint16_t)d0 & 0xFF00u));
    d0 = wset(d0, (uint16_t)((uint16_t)d0 | 0x0080u));
    r->d[0] = d0;

    /* 13692A tst.w -$7ec2(a5) ; 13692E bne.w $136948 */
    if (w16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x00628430u;                          /* 136932 lea.l $628430.l,a0 */
        d1 = wset(r->d[1], 0u);                    /* 136938 move.w #$0,d1 */
        d2 = wset(r->d[2], (uint16_t)d0);          /* 13693C move.w d0,d2 */
        do {                                       /* 13693E..136940 dbra d1 */
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    } else {
        a0 = 0x006285D0u;                          /* 136948 lea.l $6285d0.l,a0 */
        d1 = wset(r->d[1], 0u);                    /* 13694E */
        d2 = wset(r->d[2], (uint16_t)d0);          /* 136952 */
        do {                                       /* 136954..136956 dbra d1 */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    }
    r->a[0] = a0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                 /* 13695A rts */
}

/* ---- callee 0x13695C: one gfx word per frame from the skewed scroll ------ */
static void h_13695C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2;
    uint32_t a0;

    /* 13695C move.w $3700(a5),d0 */
    d0 = wset(r->d[0], w16(m, a5 + 0x3700u));
    /* 136960 tst.w -$7ec2(a5) ; 136968 move.w #$400,d1 / 136970 move.w #$700,d1 */
    if (w16(m, a5 - 0x7EC2u) == 0u)
        d1 = wset(r->d[1], 0x0400u);
    else
        d1 = wset(r->d[1], 0x0700u);
    /* 136974 muls.w d1,d0 ; 136976 addi.l #$400,d0 ; 13697C asr.l #5,d0 ;
     * 13697E eori.w #$3f,d0 */
    d0 = (uint32_t)((int32_t)(int16_t)d0 * (int32_t)(int16_t)d1);
    d0 += 0x00000400u;
    d0 = (uint32_t)((int32_t)d0 >> 5);
    d0 = wset(d0, (uint16_t)((uint16_t)d0 ^ 0x003Fu));
    r->d[0] = d0;
    r->d[1] = d1;

    /* 136982 tst.w -$7ec2(a5) ; 136986 bne.w $1369a0 */
    if (w16(m, a5 - 0x7EC2u) == 0u) {
        a0 = 0x0062A430u;                          /* 13698A lea.l $62a430.l,a0 */
        d1 = wset(d1, 0u);                         /* 136990 */
        d2 = wset(r->d[2], (uint16_t)d0);           /* 136994 */
        do {                                       /* 136996..136998 dbra d1 */
            wr16(m, a0, (uint16_t)d2);
            a0 += 2u;
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    } else {
        a0 = 0x0062A5D0u;                          /* 1369A0 lea.l $62a5d0.l,a0 */
        d1 = wset(d1, 0u);                         /* 1369A6 */
        d2 = wset(r->d[2], (uint16_t)d0);           /* 1369AA */
        do {                                       /* 1369AC..1369AE dbra d1 */
            a0 -= 2u;
            wr16(m, a0, (uint16_t)d2);
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u));
        } while ((uint16_t)d1 != 0xFFFFu);
    }
    r->a[0] = a0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->a[7] += 4u;                                 /* 1369B2 rts */
}

/* ---- callee 0x1369B4: blit the two rotated bands at 0x624432/0x624402 ----
 * D0.l holds $3700 << 8 and is added (or subtracted) per step; each gfx word
 * keeps its low 9 attribute bits in the high word of the swapped sum. */
static void h_1369B4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1, d2, d3, d4;
    uint32_t a0;

    /* 1369B4 clr.l d0 ; 1369B6 move.w $3700(a5),d0 ; 1369BA lsl.l #8,d0 */
    d0 = 0u;
    d0 = wset(d0, w16(m, a5 + 0x3700u));
    d0 <<= 8;
    r->d[0] = d0;
    d1 = r->d[1];
    d2 = r->d[2];
    d3 = r->d[3];
    d4 = r->d[4];

    /* 1369BC tst.w -$7ec2(a5) ; 1369C0 bne.w $136a28 */
    if (w16(m, a5 - 0x7EC2u) == 0u) {
        /* 1369C4 move.w $36fc(a5),d1 ; 1369C8 lea.l $624432(d1.w*2),a0 */
        d1 = wset(d1, w16(m, a5 + 0x36FCu));
        a0 = 0x00624432u + (uint32_t)(int32_t)(int16_t)d1 * 2u;
        /* 1369D0 subi.w #$23,d1 ; 1369D4 bmi.w $1369f2 */
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x0023u));
        if ((int16_t)d1 < 0)
            goto second;
        d2 = 0u;                                   /* 1369D8 moveq #$0,d2 (outside) */
        do {                                       /* 1369DA..1369EE */
            d2 += d0;                              /* 1369DA add.l d0,d2 */
            d3 = swapped(d2);                      /* 1369DC/1369DE swap d3 */
            d3 = wset(d3, (uint16_t)((uint16_t)d3 & 0x01FFu));
            a0 -= 2u;                              /* 1369E4 move.w -(a0),d4 */
            d4 = wset(d4, w16(m, a0));
            d4 = wset(d4, (uint16_t)((uint16_t)d4 & 0xFE00u));
            d3 = wset(d3, (uint16_t)((uint16_t)d3 | (uint16_t)d4));
            wr16(m, a0, (uint16_t)d3);             /* 1369EC move.w d3,(a0) */
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 1369EE dbra */
        } while ((uint16_t)d1 != 0xFFFFu);

    second:
        /* 1369F2 move.w $36fc(a5),d1 ; 1369F6 lea.l $624432(d1.w*2),a0 ;
         * 1369FE subi.w #$ac,d1 ; 136A02 neg.w d1 ; 136A04 bmi.w $136a26 */
        d1 = wset(d1, w16(m, a5 + 0x36FCu));
        a0 = 0x00624432u + (uint32_t)(int32_t)(int16_t)d1 * 2u;
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x00ACu));
        d1 = wset(d1, (uint16_t)(0u - (uint16_t)d1));
        if ((int16_t)d1 < 0)
            goto done;
        d2 = 0xFFFF8000u;                          /* 136A08 move.l #$ffff8000,d2 */
        do {                                       /* 136A0E..136A22 */
            d2 -= d0;                              /* 136A0E sub.l d0,d2 */
            d3 = swapped(d2);                      /* 136A10/136A12 */
            d3 = wset(d3, (uint16_t)((uint16_t)d3 & 0x01FFu));
            d4 = wset(d4, w16(m, a0));             /* 136A18 move.w (a0),d4 */
            d4 = wset(d4, (uint16_t)((uint16_t)d4 & 0xFE00u));
            d3 = wset(d3, (uint16_t)((uint16_t)d3 | (uint16_t)d4));
            wr16(m, a0, (uint16_t)d3);             /* 136A20 move.w d3,(a0)+ */
            a0 += 2u;
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 136A22 dbra */
        } while ((uint16_t)d1 != 0xFFFFu);
    } else {
        /* 136A28 move.w $36fc(a5),d1 ; 136A2C lea.l $624402(d1.w*2),a0 ;
         * 136A34 subi.w #$ac,d1 ; 136A38 bgt.w $136a5c */
        d1 = wset(d1, w16(m, a5 + 0x36FCu));
        a0 = 0x00624402u + (uint32_t)(int32_t)(int16_t)d1 * 2u;
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x00ACu));
        if ((int16_t)d1 <= 0)
            goto mirrored;
        goto lower;

    mirrored:
        /* 136A3C neg.w d1 ; 136A3E move.l #$8000,d2 ; the +D0 upward band */
        d1 = wset(d1, (uint16_t)(0u - (uint16_t)d1));
        d2 = 0x00008000u;                          /* 136A3E move.l #$8000,d2 */
        do {                                       /* 136A44..136A58 */
            d2 += d0;                              /* 136A44 add.l d0,d2 */
            d3 = swapped(d2);                      /* 136A46/136A48 */
            d3 = wset(d3, (uint16_t)((uint16_t)d3 & 0x01FFu));
            d4 = wset(d4, w16(m, a0));             /* 136A4E move.w (a0),d4 */
            d4 = wset(d4, (uint16_t)((uint16_t)d4 & 0xFE00u));
            d3 = wset(d3, (uint16_t)((uint16_t)d3 | (uint16_t)d4));
            wr16(m, a0, (uint16_t)d3);             /* 136A56 move.w d3,(a0)+ */
            a0 += 2u;
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 136A58 dbra */
        } while ((uint16_t)d1 != 0xFFFFu);

    lower:
        /* 136A5C move.w $36fc(a5),d1 ; 136A60 lea.l $624402(d1.w*2),a0 ;
         * 136A68 subi.w #$23,d1 ; 136A6C bmi.w $136a8a */
        d1 = wset(d1, w16(m, a5 + 0x36FCu));
        a0 = 0x00624402u + (uint32_t)(int32_t)(int16_t)d1 * 2u;
        d1 = wset(d1, (uint16_t)((uint16_t)d1 - 0x0023u));
        if ((int16_t)d1 < 0)
            goto done;
        d2 = 0u;                                   /* 136A70 moveq #$0,d2 (outside) */
        do {                                       /* 136A72..136A86 */
            d2 -= d0;                              /* 136A72 sub.l d0,d2 */
            d3 = swapped(d2);                      /* 136A74/136A76 */
            d3 = wset(d3, (uint16_t)((uint16_t)d3 & 0x01FFu));
            a0 -= 2u;                              /* 136A7C move.w -(a0),d4 */
            d4 = wset(d4, w16(m, a0));
            d4 = wset(d4, (uint16_t)((uint16_t)d4 & 0xFE00u));
            d3 = wset(d3, (uint16_t)((uint16_t)d3 | (uint16_t)d4));
            wr16(m, a0, (uint16_t)d3);             /* 136A84 move.w d3,(a0) */
            d1 = wset(d1, (uint16_t)((uint16_t)d1 - 1u)); /* 136A86 dbra */
        } while ((uint16_t)d1 != 0xFFFFu);
    }

done:
    r->a[0] = a0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[7] += 4u;                                 /* 136A26 / 136A8A rts */
}

int Ea_135300(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t w;
    int borrow;

    wr16(m, a5 + 0x3628u, 1u);                     /* 135300 */
    /* 135306 addq.w #$8,$3700(a5) */
    wr16(m, a5 + 0x3700u, (uint16_t)(w16(m, a5 + 0x3700u) + 8u));

    /* 13530A move.l $36e8(a5),d0 ; 13530E move.l $36ec(a5),d1 */
    d0 = rd32(m, a5 + 0x36E8u);
    d1 = rd32(m, a5 + 0x36ECu);
    r->d[0] = d0;
    r->d[1] = d1;
    /* 135312 add.l d0,$36e0(a5) ; 135316 add.l d1,$36e4(a5) ;
     * 13531A sub.l d0,$36f8(a5) ; 13531E sub.l d1,$36fc(a5) */
    wr32(m, a5 + 0x36E0u, rd32(m, a5 + 0x36E0u) + d0);
    wr32(m, a5 + 0x36E4u, rd32(m, a5 + 0x36E4u) + d1);
    wr32(m, a5 + 0x36F8u, rd32(m, a5 + 0x36F8u) - d0);
    wr32(m, a5 + 0x36FCu, rd32(m, a5 + 0x36FCu) - d1);

    /* 135322 subq.w #8,$36da(a5) ; 135326 bcc.w $13535c */
    w = w16(m, a5 + 0x36DAu);
    borrow = w < 8u;
    wr16(m, a5 + 0x36DAu, (uint16_t)(w - 8u));
    if (!borrow)
        goto L_13535C;

    /* 13532A..135354: the pass ended, re-arm the sweep */
    wr16(m, a5 + 0x36DAu, 0u);
    wr16(m, a5 + 0x3700u, 0x0080u);
    wr16(m, a5 + 0x3626u, 0x0007u);
    wr16(m, a5 + 0x3628u, 0x0078u);
    wr32(m, a5 + 0x36E0u, rd32(m, a5 + 0x36F0u));
    wr32(m, a5 + 0x36E4u, rd32(m, a5 + 0x36F4u));
    wr32(m, a5 + 0x36F8u, 0x006E0000u);
    wr32(m, a5 + 0x36FCu, 0x00688000u);

L_13535C:
    /* 13535C move.l $36e0(a5),$3706(a5) ; 135362 move.l $36e4(a5),$370a(a5) */
    wr32(m, a5 + 0x3706u, rd32(m, a5 + 0x36E0u));
    wr32(m, a5 + 0x370Au, rd32(m, a5 + 0x36E4u));

    push_long(m, r, 0x0013536Cu);                   /* 135368 bsr.w $13691c */
    h_13691C(m, r);
    push_long(m, r, 0x00135370u);                   /* 13536C bsr.w $13695c */
    h_13695C(m, r);
    push_long(m, r, 0x00135374u);                   /* 135370 bsr.w $1369b4 */
    h_1369B4(m, r);

    r->a[7] += 4u;                                  /* 135374 rts */
    return 0;
}
