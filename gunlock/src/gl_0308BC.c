/* ROM 0x0308BC: for the two queued request bytes at (A0) and (A0+2) -- a
 * "do X for player 1" / "player 2" pair -- run the 0x0308E4 award scan over
 * the 0x1C0-byte entry block at A5+0x4600 (D1 = 0x4000) and A5+0x5400
 * (D1 = 0x8000), clearing each consumed request word. */
#include "gl_auto.h"

/* 0x0308E4 (called by 0x0308BC): scan the 8 0x1C0-byte entries at A1 for a slot whose
 * word at +0x48 has the D1 bits, mark it busy (byte +0x4A = 0xFF) and award
 * the score in D0 (optionally doubled in packed BCD, word at +0x32 times)
 * through 0x1F24; entries whose bit is clear in (A0) are only marked. */
#include "gl_auto.h"

/* 0x28988: entry variant of 0x028990 (D7 seeded with 0xFF, overwritten by
 * the move.w #$17 below): allocate/seed a 0x18-byte record from 0x405458. */
static int h28988(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d7 = r->d[7];
    uint32_t a0 = r->a[0];
    uint16_t w;
    int i;
    unsigned n;

    r->a[7] = sp - 24u;                            /* 0x028988 movem.l d0-d3/d7/a0,-(a7) */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, d7);
    wr32(m, r->a[7] + 20u, a0);

    d7 = 0xFFFFFFFFu;                              /* 0x028988 moveq #$FF,d7 (sign-extended) */
    a0 = a5 - 0x2BA8u;                             /* 0x028996 lea -0x2BA8(a5),a0 (moveq #$FF above => D7 = 0xFFFFFFFF) */
    d7 = (d7 & 0xFFFF0000u) | 0x0017u;             /* 0x02899A move.w #$17,d7 */
    for (;;) {                                     /* 0x02899E tst.w (a0) */
        w = rd16(m, a0);
        if ((w & 0x8000u) != 0u) break;            /* 0x0289A0 bmi */
        a0 += 0x18u;                               /* 0x0289A2 lea 0x18(a0),a0 */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 & 0xFFFFu) - 1u);
        if ((d7 & 0xFFFFu) == 0xFFFFu) goto done;  /* 0x0289A6 dbra */
    }

    d2 = (uint32_t)((int32_t)d2 >> 8);             /* 0x0289B0 asr.l #8,d2 */
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x0100u);
    if ((d2 & 0xFFFFu) == 0u) goto done;           /* 0x0289B6 beq */
    if ((uint16_t)(d2 & 0xFFFFu) >= 0x0900u) goto done; /* 0x0289BC bcc */

    wr16(m, a0 + 0u, 0x0066u);                     /* 0x0289BE */
    wr32(m, a0 + 4u, d0);                          /* 0x0289C2 */
    wr32(m, a0 + 8u, d1);                          /* 0x0289C6 */
    wr16(m, a0 + 12u, d2 & 0xFFFFu);               /* 0x0289CA */
    d7 = (d7 << 16) | (d7 >> 16);                  /* 0x0289CE swap d7 */
    wr8(m, a0 + 2u, (uint8_t)(d7 & 0xFFu));        /* 0x0289D0 */
    if ((d7 & 0x80u) == 0u)                        /* 0x0289D4 bmi */
        wr16(m, a0 + 0u, 0x004Eu);                 /* 0x0289D6 */
    wr32(m, a0 + 14u, 0xFFF30000u);                /* 0x0289DA */
    wr8(m, a0 + 3u, 0u);                           /* 0x0289E2 */
    if ((d4 & 0x8000u) != 0u)                      /* 0x0289E8 tst.w d4 ; bpl */
        wr8(m, a0 + 3u, 0x1Au);                    /* 0x0289EC */
    d7 = 0u;                                       /* 0x0289F2 moveq #0,d7 */
    d1 = (d1 & 0xFFFF0000u) | 0x000Fu;             /* 0x0289F4 move.w #$f,d1 */
    d2 = (d2 & 0xFFFF0000u) | rd16(m, 0xC71CEu);   /* 0x0289F8 move.w $c71ce.l,d2 */
    if (rd8(m, a0 + 2u) != 0u)                     /* 0x0289FE tst.b 2(a0) ; beq */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((d2 & 0xFFFFu) + 0x000Bu);

    n = 12u;                                       /* 0x028A08 moveq #$c,d0 */
    n &= 31u;
    d3 = (d3 << n) | (d3 >> (32u - n));            /* 0x028A0A rol.l d0,d3 */
    for (i = 0; i < 3; i++) {
        d3 = (d3 << 4) | (d3 >> 28);               /* 0x028A0C rol.l #4,d3 */
        d0 = (d3 & 0xFFFFu) & (d1 & 0xFFFFu);      /* 0x028A0E */
        if (d0 != 0u || d7 != 0u) {                /* 0x028A12 ; 0x028A14 */
            d0 = (uint16_t)(d0 + (d2 & 0xFFFFu));  /* 0x028A18 */
            d7 = 1u;                               /* 0x028A1A */
        }
        wr16(m, a0 + 0x12u + (uint32_t)i * 2u, d0 & 0xFFFFu);
    }

done:
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x028A48 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[7] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[7] = sp + 4u;
    return 0;
}

/* one packed-BCD byte addition (abcd): a += b + x, returns the new X */
static uint8_t bcd_add(uint8_t a, uint8_t b, uint8_t *x)
{
    unsigned lo = (unsigned)(a & 0x0Fu) + (unsigned)(b & 0x0Fu) + (unsigned)*x;
    unsigned hi;

    if (lo > 9u) lo += 6u;
    hi = (unsigned)(a >> 4) + (unsigned)(b >> 4) + (lo > 0x0Fu ? 1u : 0u);
    if (hi > 9u) hi += 6u;
    *x = (hi > 0x0Fu) ? 1u : 0u;
    return (uint8_t)(((hi & 0x0Fu) << 4) | (lo & 0x0Fu));
}

static int h308E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t frame, lo4, hi4;
    uint16_t v;
    uint8_t x, b0, b1, b2, b3;

    r->d[7] = 0u;                                 /* 0x0308E4 moveq #0,d7 (whole long) */
again:
    if (((rd8(m, r->a[0]) >> (r->d[7] & 7u)) & 1u) == 0u)
        goto next;                                 /* 0x0308E6 btst d7,(a0) ; 0x0308E8 beq */
    wr8(m, r->a[1] + 0x4Au, 0xFFu);                /* 0x0308EC st.b $4a(a1) */
    v = rd16(m, r->a[1] + 0x48u) & 0xC000u;        /* 0x0308F0..0x0308F4 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | v;
    if ((uint16_t)(v - (r->d[1] & 0xFFFFu)) != 0u)
        goto next;                                 /* 0x0308F8 bne.w 0x30984 */

    r->a[7] = sp - 16u;                            /* 0x0308FE movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    frame = r->a[7];

    if (rd16(m, r->a[1] + 0x4Cu) <= 1u) {          /* 0x030902 cmpi.w #$1,$4c(a1) ; bls */
        if (r->d[0] > 0x00099900u)                 /* 0x030916 cmpi.l #$99900,d0 ; bls */
            r->d[0] = 0x00099900u;                 /* 0x03091E */
        push_long(m, r, 0x03092Au);                /* 0x030924 jsr $1f24.l */
        Gl_001F24(m, r);
        goto restore;                              /* 0x03092A bra 0x3097E */
    }
    v = rd16(m, r->a[1] + 0x32u);                  /* 0x03090A move.w $32(a1),d3 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | v;
    if (v > 7u) goto restore;                      /* 0x03090E cmpi.w #$7 ; bls ; 0x030914 bra */

    /* 0x03092C: D0 = D0 * 2^d3 in packed BCD */
    wr16(m, a5 - 0x473Cu, (uint16_t)(rd16(m, a5 - 0x473Cu) + v));
    push_long(m, r, r->d[0]);                      /* 0x030930 move.l d0,-(a7) */
    push_long(m, r, r->d[0]);                      /* 0x030932 move.l d0,-(a7) */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(v - 1u); /* 0x030934 subq.w #1,d3 */
    if ((r->d[3] & 0x8000u) != 0u) goto pop4;      /* 0x030936 bmi */
    for (;;) {
        lo4 = r->a[7];                             /* 0x030938 lea 4(a7),a0 */
        hi4 = r->a[7] + 4u;                        /* 0x03093C lea 8(a7),a1 */
        x = 0u;                                    /* 0x030940 sub.l d0,d0 (X=0) */
        b0 = bcd_add(rd8(m, lo4 + 3u), rd8(m, hi4 + 3u), &x); /* 0x030942 abcd -(a1),-(a0) */
        b1 = bcd_add(rd8(m, lo4 + 2u), rd8(m, hi4 + 2u), &x); /* 0x030944 */
        b2 = bcd_add(rd8(m, lo4 + 1u), rd8(m, hi4 + 1u), &x); /* 0x030946 */
        b3 = bcd_add(rd8(m, lo4 + 0u), rd8(m, hi4 + 0u), &x); /* 0x030948 */
        wr8(m, lo4 + 0u, b3);
        wr8(m, lo4 + 1u, b2);
        wr8(m, lo4 + 2u, b1);
        wr8(m, lo4 + 3u, b0);
        wr32(m, hi4, rd32(m, lo4));                /* 0x03094A move.l (a7),$4(a7) */
        r->d[3] = (r->d[3] & 0xFFFF0000u) |
                  (uint16_t)((r->d[3] & 0xFFFFu) - 1u);
        if ((r->d[3] & 0xFFFFu) == 0xFFFFu) break; /* 0x03094E dbra */
    }
    /* the four abcd -(a1),-(a0) walked both pointers down by 4 */
    r->a[0] = r->a[7];                             /* 0x030938/0x030942..: a0 = 4(a7) - 4 = a7 */
    r->a[1] = r->a[7] + 4u;                        /* 0x03093C a1 = 8(a7) - 4 (reloaded below) */
pop4:
    r->d[0] = rd32(m, r->a[7]);                    /* 0x030952 move.l (a7)+,d0 */
    r->a[7] += 8u;                                 /* 0x030954 addq.l #4,a7 */
    if (r->d[0] > 0x00099900u)                     /* 0x030956 cmpi.l #$99900 ; bls */
        r->d[0] = 0x00099900u;                     /* 0x03095E */
    push_long(m, r, 0x03096Au);                    /* 0x030964 jsr $1f24.l */
    Gl_001F24(m, r);
    r->a[1] = rd32(m, frame + 12u);                /* 0x03096A movea.l $c(a7),a1 */
    r->d[3] = r->d[0];                             /* 0x03096E move.l d0,d3 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) | (r->d[1] & 0xFFFFu); /* 0x030970 move.w d1,d4 */
    r->d[0] = rd32(m, r->a[1] + 0x3Cu);            /* 0x030972 movem.l $3c(a1),d0-d2 */
    r->d[1] = rd32(m, r->a[1] + 0x40u);
    r->d[2] = rd32(m, r->a[1] + 0x44u);
    push_long(m, r, 0x03097Eu);                    /* 0x030978 jsr $28988 */
    h28988(m, r);

restore:
    r->d[0] = rd32(m, frame + 0u);                 /* 0x03097E movem.l (a7)+,d0-d1/a0-a1 */
    r->d[1] = rd32(m, frame + 4u);
    r->a[0] = rd32(m, frame + 8u);
    r->a[1] = rd32(m, frame + 12u);
    r->a[1] += 0x1C0u;                             /* 0x030982 bra 0x3099C */
    r->d[7] = (r->d[7] & 0xFFFF0000u) |
              (uint16_t)((r->d[7] & 0xFFFFu) + 1u); /* 0x030988 addq.w #1,d7 */
    if ((r->d[7] & 0xFFFFu) < 8u) {                /* 0x03098A cmpi.w #$8,d7 ; bcs */
        for (;;) {                                 /* 0x030994 tail scan */
            if (((rd8(m, r->a[0]) >> (r->d[7] & 7u)) & 1u) != 0u)
                wr8(m, r->a[1] + 0x4Au, 0xFFu);    /* 0x030994 btst ; 0x030998 st.b */
            r->a[1] += 0x1C0u;                     /* 0x03099C */
            r->d[7] = (r->d[7] & 0xFFFF0000u) |
                      (uint16_t)((r->d[7] & 0xFFFFu) + 1u);
            if ((r->d[7] & 0xFFFFu) >= 8u) break;  /* 0x0309A2 ; 0x0309A6 bcs */
        }
    }
    r->a[7] = sp + 4u;                             /* 0x0309A8 rts */
    return 0;

next:
    r->a[1] += 0x1C0u;                             /* 0x030984 lea $1c0(a1),a1 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) |
              (uint16_t)((r->d[7] & 0xFFFFu) + 1u); /* 0x030988 addq.w #1,d7 */
    if ((r->d[7] & 0xFFFFu) < 8u) goto again;      /* 0x03098A ; 0x03098E bcs */
    r->a[7] = sp + 4u;                             /* 0x030992 rts */
    return 0;
}

int Gl_0308BC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[0];

    if (rd8(m, a0) != 0u) {                        /* 0x0308BC tst.b (a0) ; 0x0308BE beq */
        r->a[1] = r->a[5] + 0x4600u;               /* 0x0308C0 lea $4600(a5),a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x4000u; /* 0x0308C4 move.w #$4000,d1 */
        push_long(m, r, 0x0308CCu);                /* 0x0308C8 jsr $308e4(pc) */
        h308E4(m, r);
        wr16(m, a0, 0u);                           /* 0x0308CC clr.w (a0) */
    }
    a0 += 2u;                                      /* 0x0308CE addq.l #$2,a0 */
    if (rd8(m, a0) != 0u) {                        /* 0x0308D0 tst.b (a0) ; 0x0308D2 beq */
        r->a[1] = r->a[5] + 0x5400u;               /* 0x0308D4 lea $5400(a5),a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x8000u; /* 0x0308D8 move.w #$8000,d1 */
        push_long(m, r, 0x0308E0u);                /* 0x0308DC jsr $308e4(pc) */
        h308E4(m, r);
        wr16(m, a0, 0u);                           /* 0x0308E0 clr.w (a0) */
    }
    r->a[0] = a0;                                  /* 0x0308E2 rts */
    r->a[7] = sp + 4u;
    return 0;
}
