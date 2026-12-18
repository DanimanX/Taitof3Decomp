/* ROM 0x03D0BC: render debug hitboxes (A5+0x4300 if A5+0x4486 bit 1) and hurtboxes (A5+0x40FC if bit 0). */
#include "kk_auto.h"

/* ROM 0x03D534: emit horizontal box edge sprites (D0=(x,w-1), D1.w=y, D4.b=attr) advancing A0; restores D0 from D5. */
static int sKk_03D534(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d5 = r->d[0];                                         /* 0x03D534 move.l d0,d5 */
    uint32_t d0 = d5;
    uint32_t d1 = r->d[1];
    uint16_t d4w = (uint16_t)(r->d[4] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint16_t rem;

    r->d[5] = d5;
    for (;;) {
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x03D536 swap d0 */
        rem = (uint16_t)(d0 & 0xFFFFu);
        if (rem < 0x0010u) {                                       /* 0x03D538..0x03D53C subi.w #$10,d0 ; bcs.b $3d562 */
            break;
        }
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(rem - 0x0010u);
        wr16(m, a0, rd16(m, a5 + 0x4544u));                        /* 0x03D53E move.w $4544(a5),(a0) */
        wr16(m, a0 + 8u, d4w);                                     /* 0x03D542 move.w d4,$8(a0) */
        d0 = (d0 << 16) | (d0 >> 16);                              /* 0x03D546 swap d0 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x0FFFu);        /* 0x03D548 andi.w #$fff,d0 */
        wr16(m, a0 + 4u, (uint16_t)(d0 & 0xFFFFu));                /* 0x03D54C move.w d0,$4(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & 0x0FFFu);        /* 0x03D550 andi.w #$fff,d1 */
        wr16(m, a0 + 6u, (uint16_t)(d1 & 0xFFFFu));                /* 0x03D554 move.w d1,$6(a0) */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) + 0x0010u); /* 0x03D558 addi.w #$10,d0 */
        a0 += 0x10u;                                               /* 0x03D55C lea.l $10(a0),a0 */
    }

    /* 0x03D562 addi.w #$10,d0 (rem is restored) */
    wr16(m, a0, rd16(m, a5 + 0x4508u + (uint32_t)((int32_t)(int16_t)rem * 4))); /* 0x03D566 move.w $4508(a5,d0.w*4),(a0) */
    wr16(m, a0 + 8u, d4w);                                         /* 0x03D56C move.w d4,$8(a0) */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & 0x0FFFu);            /* 0x03D57A andi.w #$fff,d1 */
    wr16(m, a0 + 4u, (uint16_t)((d0 >> 16) & 0x0FFFu));            /* 0x03D570..0x03D576 swap d0 ; andi.w #$fff,d0 ; move.w d0,$4(a0) */
    wr16(m, a0 + 6u, (uint16_t)(d1 & 0xFFFFu));                    /* 0x03D57E move.w d1,$6(a0) */
    a0 += 0x10u;                                                   /* 0x03D582 lea.l $10(a0),a0 */

    r->d[0] = d5;                                                  /* 0x03D586 move.l d5,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x03D588 rts */
    return 0;
}

/* ROM 0x03D58A: emit vertical box edge sprites (D0.w=x, D1=(y,h-1), D4.b=attr) advancing A0; restores D1 from D5. */
static int sKk_03D58A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d5 = r->d[1];                                         /* 0x03D58A move.l d1,d5 */
    uint32_t d0 = r->d[0];
    uint32_t d1 = d5;
    uint16_t d4w = (uint16_t)(r->d[4] & 0xFFFFu);
    uint32_t a0 = r->a[0];
    uint16_t rem;

    r->d[5] = d5;
    for (;;) {
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03D58C swap d1 */
        rem = (uint16_t)(d1 & 0xFFFFu);
        if (rem < 0x0010u) {                                       /* 0x03D58E..0x03D592 subi.w #$10,d1 ; bcs.b $3d5b8 */
            break;
        }
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(rem - 0x0010u);
        wr16(m, a0, rd16(m, a5 + 0x4546u));                        /* 0x03D594 move.w $4546(a5),(a0) */
        wr16(m, a0 + 8u, d4w);                                     /* 0x03D598 move.w d4,$8(a0) */
        d1 = (d1 << 16) | (d1 >> 16);                              /* 0x03D59C swap d1 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x0FFFu);        /* 0x03D59E andi.w #$fff,d0 */
        wr16(m, a0 + 4u, (uint16_t)(d0 & 0xFFFFu));                /* 0x03D5A2 move.w d0,$4(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 & 0x0FFFu);        /* 0x03D5A6 andi.w #$fff,d1 */
        wr16(m, a0 + 6u, (uint16_t)(d1 & 0xFFFFu));                /* 0x03D5AA move.w d1,$6(a0) */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) + 0x0010u); /* 0x03D5AE addi.w #$10,d1 */
        a0 += 0x10u;                                               /* 0x03D5B2 lea.l $10(a0),a0 */
    }

    /* 0x03D5B8 addi.w #$10,d1 (rem is restored) */
    wr16(m, a0, rd16(m, a5 + 0x450Au + (uint32_t)((int32_t)(int16_t)rem * 4))); /* 0x03D5BC move.w $450a(a5,d1.w*4),(a0) */
    wr16(m, a0 + 8u, d4w);                                         /* 0x03D5C2 move.w d4,$8(a0) */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 & 0x0FFFu);            /* 0x03D5C8 andi.w #$fff,d0 */
    wr16(m, a0 + 4u, (uint16_t)(d0 & 0xFFFFu));                    /* 0x03D5CC move.w d0,$4(a0) */
    wr16(m, a0 + 6u, (uint16_t)((d1 >> 16) & 0x0FFFu));            /* 0x03D5C6..0x03D5D4 swap d1 ; andi.w #$fff,d1 ; move.w d1,$6(a0) */
    a0 += 0x10u;                                                   /* 0x03D5D8 lea.l $10(a0),a0 */

    r->d[0] = d0;
    r->d[1] = d5;                                                  /* 0x03D5DC move.l d5,d1 */
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x03D5DE rts */
    return 0;
}

/* ROM 0x03D502: draw four edges of a w x h box at (D0.hi, D1.hi) with attr D4.b using A0 sprite cursor. */
static int sKk_03D502(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)((r->d[0] & 0xFFFFu) - 1u);           /* 0x03D502 subq.w #$1,d0 */
    uint16_t d1w;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    if ((int16_t)d0w < 0) {                                        /* 0x03D504 bmi.b $3d532 */
        /* 0x03D532 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    d1w = (uint16_t)((r->d[1] & 0xFFFFu) - 1u);                    /* 0x03D506 subq.w #$1,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    if ((int16_t)d1w < 0) {                                        /* 0x03D508 bmi.b $3d532 */
        /* 0x03D532 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    push_long(m, r, r->d[5]);                                      /* 0x03D50A move.l d5,-(a7) */
    push_word(m, r, d0w);                                          /* 0x03D50C move.w d0,-(a7) */
    push_word(m, r, d1w);                                          /* 0x03D50E move.w d1,-(a7) */
    r->d[0] = (r->d[0] << 16) | (r->d[0] >> 16);                   /* 0x03D510 swap d0 */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                   /* 0x03D512 swap d1 */
    r->d[4] &= 0xFFFF00FFu;                                        /* 0x03D514 andi.w #$ff,d4 */

    push_long(m, r, 0x0003D51Cu);                                  /* 0x03D518 jsr $3d534(pc) */
    sKk_03D534(m, r);
    push_long(m, r, 0x0003D520u);                                  /* 0x03D51C jsr $3d58a(pc) */
    sKk_03D58A(m, r);

    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) + rd16(m, r->a[7])); /* 0x03D520 add.w (a7),d1 */
    push_long(m, r, 0x0003D526u);                                  /* 0x03D522 jsr $3d534(pc) */
    sKk_03D534(m, r);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((r->d[1] & 0xFFFFu) - rd16(m, r->a[7])); /* 0x03D526 sub.w (a7)+,d1 */
    r->a[7] += 2u;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) + rd16(m, r->a[7])); /* 0x03D528 add.w (a7),d0 */
    push_long(m, r, 0x0003D52Eu);                                  /* 0x03D52A jsr $3d58a(pc) */
    sKk_03D58A(m, r);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((r->d[0] & 0xFFFFu) - rd16(m, r->a[7])); /* 0x03D52E sub.w (a7)+,d0 */
    r->a[7] += 2u;

    r->d[5] = rd32(m, r->a[7]);                                    /* 0x03D530 move.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                                 /* 0x03D532 rts */
    return 0;
}

/* ROM 0x03D630: reserve sprite buffer space at A5+0x4548 for box (D0.w x D1.w) and draw via 0x03D502. */
static int sKk_03D630(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1w = (uint16_t)(r->d[1] & 0xFFFFu);
    uint32_t a0;
    uint16_t bytes;

    if (rd8(m, a5 - 0x1E92u) != 0u || (int16_t)d0w <= 0 || (int16_t)d1w <= 0) { /* 0x03D630..0x03D63C */
        r->a[7] += 4u;                                             /* 0x03D66A rts */
        return 0;
    }

    a0 = rd32(m, a5 + 0x4548u);                                    /* 0x03D63E movea.l $4548(a5),a0 */
    push_word(m, r, d0w);                                          /* 0x03D642 move.w d0,-(a7) */
    push_word(m, r, d1w);                                          /* 0x03D644 move.w d1,-(a7) */
    d0w = (uint16_t)(((uint16_t)(d0w + 0x000Fu) & 0xFFF0u) << 1);  /* 0x03D646..0x03D64E */
    d1w = (uint16_t)(((uint16_t)(d1w + 0x000Fu) & 0xFFF0u) << 1);  /* 0x03D650..0x03D658 */
    bytes = (uint16_t)(d0w + d1w);                                 /* 0x03D65A add.w d1,d0 */
    a0 -= (uint32_t)(int32_t)(int16_t)bytes;                       /* 0x03D65C suba.w d0,a0 */
    wr32(m, a5 + 0x4548u, a0);                                     /* 0x03D65E move.l a0,$4548(a5) */
    r->a[0] = a0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]);          /* 0x03D662 move.w (a7)+,d1 */
    r->a[7] += 2u;
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7]);          /* 0x03D664 move.w (a7)+,d0 */
    r->a[7] += 2u;

    push_long(m, r, 0x0003D66Au);                                  /* 0x03D666 jsr $3d502(pc) */
    sKk_03D502(m, r);
    r->a[7] += 4u;                                                 /* 0x03D66A rts */
    return 0;
}

/* ROM 0x03D0D6: draw hitbox rectangles from A5+0x4300 list using palette/attr 0x3C. */
static int sKk_03D0D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 + 0x4300u;                                    /* 0x03D0D6 lea.l $4300(a5),a1 */

    r->a[1] = a1;
    if ((int16_t)rd16(m, a1) < 0) {                                /* 0x03D0DA..0x03D0DC tst.w (a1) ; bpl.b $3d0e0 */
        /* 0x03D0DE (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }

    do {
        uint32_t a2 = rd32(m, a1 + 4u);                            /* 0x03D0E0 movea.l $4(a1),a2 */
        uint32_t a3 = rd32(m, rd32(m, a1 + 8u) + 0x0Cu);           /* 0x03D0E4..0x03D0E8 */
        uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 + 0x616Au)); /* 0x03D0EC..0x03D0F4 */
        uint16_t d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 + 0x616Eu)); /* 0x03D0F0..0x03D0F8 */
        uint16_t d7w = rd16(m, a3);                                /* 0x03D0FC move.w (a3)+,d7 */
        uint16_t d5w = rd16(m, a2 + 0x0Cu);                        /* 0x03D0FE move.w $c(a2),d5 */

        a3 += 2u;
        r->a[2] = a2;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;

        for (;;) {
            uint16_t d0w = rd16(m, a3);                            /* 0x03D102 move.w (a3)+,d0 */
            uint16_t d4w = rd16(m, a3 + 2u);                       /* 0x03D104 move.w (a3)+,d4 */
            uint16_t d1w = rd16(m, a3 + 4u);                       /* 0x03D11C move.w (a3)+,d1 */
            uint16_t h4 = rd16(m, a3 + 6u);                        /* 0x03D11E move.w (a3)+,d4 */
            a3 += 8u;

            if ((r->d[5] & 0x0100u) == 0u) {                       /* 0x03D106..0x03D10A btst #8,d5 ; bne.b $3d112 */
                /* 0x03D10C..0x03D110 (no capture reaches it yet, not counted) */
                d0w = (uint16_t)(-(int16_t)d0w - 1 + (int16_t)d4w);
            }
            d0w = (uint16_t)(d0w - d4w + d2w);                     /* 0x03D112..0x03D114 sub.w d4,d0 ; add.w d2,d0 */
            r->d[0] = ((uint32_t)d0w << 16) | (uint16_t)(d4w + 1u); /* 0x03D116..0x03D11A */

            d1w = (uint16_t)(d1w - h4 + d3w);                      /* 0x03D120..0x03D122 sub.w d4,d1 ; add.w d3,d1 */
            r->d[1] = ((uint32_t)d1w << 16) | (uint16_t)(h4 + 1u); /* 0x03D124..0x03D128 */
            r->d[4] = 0x0000003Cu;                                 /* 0x03D12A moveq #$3c,d4 */
            r->a[3] = a3;

            push_long(m, r, 0x0003D130u);                          /* 0x03D12C jsr $3d630(pc) */
            sKk_03D630(m, r);
            d7w = (uint16_t)(d7w - 1u);                            /* 0x03D130 dbra d7,$3d102 */
            if (d7w == 0xFFFFu) {
                break;
            }
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
        a1 += 0x0Cu;                                               /* 0x03D134 lea.l $c(a1),a1 */
        r->a[1] = a1;
    } while ((int16_t)rd16(m, a1) >= 0);                           /* 0x03D138..0x03D13A tst.w (a1) ; bpl.b $3d0e0 */

    r->a[7] += 4u;                                                 /* 0x03D13C rts */
    return 0;
}

/* ROM 0x03D13E: draw hurtbox rectangles from A5+0x40FC list using palette/attr 0x64. */
static int sKk_03D13E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 + 0x40FCu;                                    /* 0x03D13E lea.l $40fc(a5),a1 */

    while ((int16_t)rd16(m, a1) >= 0) {                            /* 0x03D142..0x03D16E tst.w (a1) ; bpl.b $3d144 */
        uint16_t d7w;
        uint16_t d2w = rd16(m, a5 + 0x616Au);                      /* 0x03D14A move.w $616a(a5),d2 */
        uint16_t d3w = rd16(m, a5 + 0x616Eu);                      /* 0x03D14E move.w $616e(a5),d3 */

        a1 += 6u;                                                  /* 0x03D144 lea.l $6(a1),a1 */
        d7w = rd16(m, a1);                                         /* 0x03D148 move.w (a1)+,d7 */
        a1 += 2u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3w;

        for (;;) {
            uint32_t d0 = rd32(m, a1);                             /* 0x03D152 move.l (a1)+,d0 */
            uint32_t d1 = rd32(m, a1 + 4u);                        /* 0x03D154 move.l (a1)+,d1 */
            uint16_t xw = (uint16_t)((d0 >> 16) - d2w);            /* 0x03D156..0x03D15A swap d0 ; sub.w d2,d0 */
            uint16_t yw = (uint16_t)((d1 >> 16) - d3w);            /* 0x03D158..0x03D15C swap d1 ; sub.w d3,d1 */
            a1 += 8u;

            r->d[0] = ((uint32_t)xw << 16) | (d0 & 0xFFFFu);       /* 0x03D15E swap d0 */
            r->d[1] = ((uint32_t)yw << 16) | (d1 & 0xFFFFu);       /* 0x03D160 swap d1 */
            r->d[4] = 0x00000064u;                                 /* 0x03D162 moveq #$64,d4 */
            r->a[1] = a1;

            push_long(m, r, 0x0003D168u);                          /* 0x03D164 jsr $3d630(pc) */
            sKk_03D630(m, r);
            d7w = (uint16_t)(d7w - 1u);                            /* 0x03D168 dbra d7,$3d152 */
            if (d7w == 0xFFFFu) {
                break;
            }
        }
        r->d[7] = (r->d[7] & 0xFFFF0000u) | 0xFFFFu;
    }

    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x03D170 rts */
    return 0;
}

int Kk_03D0BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 + 0x4486u) & 0x02u) != 0u) {                    /* 0x03D0BC..0x03D0C2 btst.b #$1,$4486(a5) ; beq.b $3d0c8 */
        push_long(m, r, 0x0003D0C8u);                              /* 0x03D0C4 jsr $3d0d6(pc) */
        sKk_03D0D6(m, r);
    }
    if ((rd8(m, a5 + 0x4486u) & 0x01u) != 0u) {                    /* 0x03D0C8..0x03D0CE btst.b #$0,$4486(a5) ; beq.b $3d0d4 */
        push_long(m, r, 0x0003D0D4u);                              /* 0x03D0D0 jsr $3d13e(pc) */
        sKk_03D13E(m, r);
    }
    r->a[7] += 4u;                                                 /* 0x03D0D4 rts */
    return 0;
}
