/* ROM 0x068366: animated sprite slide-in and orbit task; sweeps X from -0x80 to +0x18 by +5.5 pixels/frame while drawing Kk_0687B4, then loops calling 0x05DE70 (slot 1, path 0x10) and Kk_0687B4 each frame. */
#include "kk_auto.h"

/* ROM 0x05E04C: compute scaled cos/sin step for angle D0.b into A5+0x67B2 (cos*4) and A5+0x67B6 (sin*4). */
static int sKk_05E04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t v;

    r->a[7] = sp - 44u;                                            /* 0x05E04C movem.l d0-d5/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->d[3]);
    wr32(m, r->a[7] + 16u, r->d[4]);
    wr32(m, r->a[7] + 20u, r->d[5]);
    wr32(m, r->a[7] + 24u, r->a[0]);
    wr32(m, r->a[7] + 28u, r->a[1]);
    wr32(m, r->a[7] + 32u, r->a[2]);
    wr32(m, r->a[7] + 36u, r->a[3]);
    wr32(m, r->a[7] + 40u, r->a[4]);

    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] & 0x00FFu));    /* 0x05E050 andi.w #$ff, d0 */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                /* 0x05E054 move.w d0, d1 */
    push_long(m, r, 0x0005E05Cu);                                  /* 0x05E056 jsr $6fc8e.l */
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    v = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];             /* 0x05E05C ext.l d0 */
    v <<= 2;                                                       /* 0x05E05E lsl.l #$2, d0 */
    wr32(m, a5 + 0x67B6u, v);                                      /* 0x05E060 move.l d0, $67b6(a5) */

    r->d[0] = r->d[1];                                             /* 0x05E064 move.l d1, d0 */
    push_long(m, r, 0x0005E06Cu);                                  /* 0x05E066 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    v = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];             /* 0x05E06C ext.l d0 */
    v <<= 2;                                                       /* 0x05E06E lsl.l #$2, d0 */
    wr32(m, a5 + 0x67B2u, v);                                      /* 0x05E070 move.l d0, $67b2(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x05E074 movem.l (a7)+, d0-d5/a0-a4 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 12u);
    r->d[4] = rd32(m, r->a[7] + 16u);
    r->d[5] = rd32(m, r->a[7] + 20u);
    r->a[0] = rd32(m, r->a[7] + 24u);
    r->a[1] = rd32(m, r->a[7] + 28u);
    r->a[2] = rd32(m, r->a[7] + 32u);
    r->a[3] = rd32(m, r->a[7] + 36u);
    r->a[4] = rd32(m, r->a[7] + 40u);
    r->a[7] = sp + 4u;                                             /* 0x05E078 rts */
    return 0;
}

/* ROM 0x05DE70: advance/init sprite path follower slot (D0 >= 0 advances slot D0&7, returns X.w in D1 lo and Y.w in D1 hi). */
static int sKk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0, a1, a2, d0, d1, d2;
    uint16_t off;

    r->a[7] = sp - 40u;                                            /* 0x05DE70 movem.l d2-d6/a0-a4, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->d[5]);
    wr32(m, r->a[7] + 16u, r->d[6]);
    wr32(m, r->a[7] + 20u, r->a[0]);
    wr32(m, r->a[7] + 24u, r->a[1]);
    wr32(m, r->a[7] + 28u, r->a[2]);
    wr32(m, r->a[7] + 32u, r->a[3]);
    wr32(m, r->a[7] + 36u, r->a[4]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DE74..0x05DE76 tst.l d0 ; bmi.w $5de84 */
        /* 0x05DE84 (no capture reaches it yet, not counted) */
        return -1;
    }

    off = (uint16_t)((r->d[0] & 0x0007u) << 2);                    /* 0x05DF26..0x05DF2C */
    r->d[0] = set_word(r->d[0], off);
    a0 = rd32(m, 0x0005E07Au + (uint32_t)(int16_t)off);            /* 0x05DF2E..0x05DF32 */
    a1 = rd32(m, a0);                                              /* 0x05DF36 movea.l (a0), a1 */
    a2 = rd32(m, a1);                                              /* 0x05DF38 movea.l (a1), a2 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x05DF3A..0x05DF3C tst.l (a0) ; bmi.w $5e03e */
        /* 0x05E03E (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 = (uint32_t)rd8(m, a0 + 4u);                                /* 0x05DF40..0x05DF42 moveq #$0, d0 ; move.b $4(a0), d0 */
    if ((uint8_t)d0 != rd8(m, a2 + 6u)) {                          /* 0x05DF46..0x05DF4A cmp.b $6(a2), d0 ; beq.w $5df62 */
        wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) + 1u));          /* 0x05DF4E addq.b #$1, $4(a0) */
        d1 = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 6u); /* 0x05DF52..0x05DF58 */
        r->d[1] = d1;
        r->d[0] = 0u;                                              /* 0x05DF5C moveq #$0, d0 */
        goto done;
    }

    if (rd8(m, a2) == 0u) {                                        /* 0x05DF62..0x05DF64 tst.b (a2) ; beq.w $5df6c */
        /* 0x05DF6C (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05DFDC: step along path segment */
    wr8(m, a0 + 4u, 0u);                                           /* 0x05DFDC move.b #$0, $4(a0) */
    r->d[0] = set_word(d0, rd16(m, a0 + 0x0Eu));                   /* 0x05DFE2 move.w $e(a0), d0 */
    push_long(m, r, 0x0005DFECu);                                  /* 0x05DFE6 jsr $5e04c.l */
    if (sKk_05E04C(m, r) < 0) {
        return -1;
    }
    d1 = rd32(m, a0 + 6u);                                         /* 0x05DFEC move.l $6(a0), d1 */
    d2 = rd32(m, a0 + 0x0Au);                                      /* 0x05DFF0 move.l $a(a0), d2 */
    d1 += rd32(m, a5 + 0x67B2u);                                   /* 0x05DFF4 add.l $67b2(a5), d1 */
    d2 += rd32(m, a5 + 0x67B6u);                                   /* 0x05DFF8 add.l $67b6(a5), d2 */
    {
        uint16_t cnt = rd16(m, a2 + 8u);                           /* 0x05DFFC move.w $8(a2), d0 */
        for (;;) {
            d1 += rd32(m, a5 + 0x67B2u);                           /* 0x05E000 add.l $67b2(a5), d1 */
            d2 += rd32(m, a5 + 0x67B6u);                           /* 0x05E004 add.l $67b6(a5), d2 */
            cnt = (uint16_t)(cnt - 1u);                            /* 0x05E008 dbra d0, $5e000 */
            if (cnt == 0xFFFFu) {
                break;
            }
        }
        r->d[0] = set_word(r->d[0], cnt);
    }
    wr32(m, a0 + 6u, d1);                                          /* 0x05E00C move.l d1, $6(a0) */
    wr32(m, a0 + 0x0Au, d2);                                       /* 0x05E010 move.l d2, $a(a0) */
    r->d[1] = d1;
    r->d[2] = d2;

    /* 0x05E018 */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));              /* 0x05E018 subq.b #$1, $5(a0) */
    if (rd8(m, a0 + 5u) != 0u) {                                   /* 0x05E01C..0x05E020 tst.b $5(a0) ; beq.w $5e030 */
        wr16(m, a0 + 0x0Eu, rd16(m, a2 + 2u));                     /* 0x05E024 move.w $2(a2), $e(a0) */
        r->d[0] = 0u;                                              /* 0x05E02A moveq #$0, d0 */
        r->d[1] = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 6u); /* 0x05DFCE..0x05DFD4 */
        goto done;
    }

    /* 0x05E030 (no capture reaches it yet, not counted) */
    return -1;

done:
    r->d[2] = rd32(m, r->a[7] + 0u);                               /* 0x05DE7E movem.l (a7)+, d2-d6/a0-a4 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->a[0] = rd32(m, r->a[7] + 20u);
    r->a[1] = rd32(m, r->a[7] + 24u);
    r->a[2] = rd32(m, r->a[7] + 28u);
    r->a[3] = rd32(m, r->a[7] + 32u);
    r->a[4] = rd32(m, r->a[7] + 36u);
    r->a[7] = sp + 4u;                                             /* 0x05DE82 rts */
    return 0;
}

int Kk_068366(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    switch (r->pc) {
    case 0x00068366u: goto L_068366;
    case 0x00068392u: goto L_068392;
    case 0x000683E2u: goto L_0683E2;
    default: return -1;
    }

L_068366:
    r->d[0] = 0xFF800000u;                                         /* 0x068366 move.l #$ff800000, d0 */
    goto L_06836C;

L_068392:
    r->a[7] += 2u;                                                 /* 0x068392 addq.l #$2, a7 */
    if ((int32_t)r->d[0] >= 0x00180000) {                          /* 0x068394..0x06839C cmpi.l #$180000, d0 ; bge.b $683a0 ; bra.w $6836c */
        goto L_0683A0;
    }

L_06836C:
    r->d[0] += 0x00058000u;                                        /* 0x06836C addi.l #$58000, d0 */
    push_long(m, r, r->d[0]);                                      /* 0x068372 movem.l d0, -(a7) */
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x068376 swap d0 */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[0]);                      /* 0x068378 move.w d0, $677e(a5) */
    push_long(m, r, 0x00068380u);                                  /* 0x06837C jsr $687b4(pc) */
    if (Kk_0687B4(m, r) < 0) {
        return -1;
    }
    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x068380 move.w #$0, $677e(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x068386 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_word(m, r, 0x0001u);                                      /* 0x06838A move.w #$1, -(a7) */
    push_long(m, r, 0x00068392u);                                  /* 0x06838E jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;

L_0683E2:
    r->a[7] += 2u;                                                 /* 0x0683E2 addq.l #$2, a7 ; 0x0683E4 bra.w $683a0 */

L_0683A0:
    push_long(m, r, r->d[0]);                                      /* 0x0683A0 movem.l d0, -(a7) */
    r->d[0] = 0x00100001u;                                         /* 0x0683A4 move.l #$100001, d0 */
    push_long(m, r, 0x000683B0u);                                  /* 0x0683AA jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) {
        return -1;
    }
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0683B0 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, r->d[0]);                                      /* 0x0683B4 movem.l d0, -(a7) */
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0683B8 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0683BC swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0683BE move.w d1, $6782(a5) */
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x0683C2 movem.l (a7)+, d0 */
    r->a[7] += 4u;
    push_long(m, r, 0x000683CAu);                                  /* 0x0683C6 jsr $687b4(pc) */
    if (Kk_0687B4(m, r) < 0) {
        return -1;
    }
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x0683CA move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                     /* 0x0683D2 move.l #$0, $6782(a5) */
    push_word(m, r, 0x0001u);                                      /* 0x0683DA move.w #$1, -(a7) */
    push_long(m, r, 0x000683E2u);                                  /* 0x0683DE jsr $a86.w */
    r->pc = 0x00000A86u;
    return 0;
}
