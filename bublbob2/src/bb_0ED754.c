/* ROM 0x0ED754: per-frame input/pattern update. While A5-0x7FFC is set the
 * Fixed: D2 - the local sEDC68 now stores every move.b $6/$5/$b(a0),d2 into r->d[2].
 * 0x4403BC palette latch is held at 0xFFFFFF; then run the two deferred-job
 * runners (0xED7EA, 0xED8F6) and the four input pattern blocks (0xEDC4A),
 * releasing 0x4403BC afterwards. */
#include "bb_auto.h"

static int sEDD46(const f3mem_t *m, f3regs_t *r)
{
    uint8_t d1, d2;

    d1 = rd8(m, 0x4A0001u);                    /* 0x0EDD46 move.b $4a0001.l,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    d2 = rd8(m, 0x4A0000u);                    /* 0x0EDD4C move.b $4a0000.l,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d2 = (uint8_t)((d2 >> 2) | (d2 << 6));     /* 0x0EDD52 ror.b #$2,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d2 = (uint8_t)(d2 | 0xFDu);                /* 0x0EDD54 ori.b #$fd,d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d1 = (uint8_t)(d1 & d2);                   /* 0x0EDD58 and.b d2,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    wr8(m, r->a[5] - 0x78CCu, d1);             /* 0x0EDD5A move.b d1,-$78cc(a5) */
    r->a[7] += 4u;                             /* 0x0EDD5E rts */
    return 0;
}

static uint8_t ror8(uint8_t v, uint8_t n)     /* ror.b Dn,Dd */
{
    n = (uint8_t)(n & 7u);
    return n ? (uint8_t)((v >> n) | (v << (8u - n))) : v;
}

static int sEDC68(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a1;
    uint8_t d0, d1, d2;

    wr8(m, a0 + 1u, rd8(m, a0));               /* 0x0EDC68 move.b (a0),$1(a0) */
    a1 = rd32(m, a0 + 0x10u);                  /* 0x0EDC6C movea.l $10(a0),a1 */
    d0 = rd8(m, a1);                           /* 0x0EDC70 move.b (a1),d0 */
    d0 = (uint8_t)~d0;                         /* 0x0EDC72 not.b d0 */
    d2 = rd8(m, a0 + 6u);                      /* 0x0EDC74 move.b $6(a0),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d0 = ror8(d0, d2);                         /* 0x0EDC78 ror.b d2,d0 */
    d0 = (uint8_t)(d0 & 7u);                   /* 0x0EDC7A andi.b #$7,d0 */
    d0 = (uint8_t)(d0 << 4);                   /* 0x0EDC7E lsl.b #$4,d0 */
    a1 = rd32(m, a0 + 0x0Cu);                  /* 0x0EDC80 movea.l $c(a0),a1 */
    d1 = rd8(m, a1);                           /* 0x0EDC84 move.b (a1),d1 */
    d1 = (uint8_t)~d1;                         /* 0x0EDC86 not.b d1 */
    d2 = rd8(m, a0 + 5u);                      /* 0x0EDC88 move.b $5(a0),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d1 = ror8(d1, d2);                         /* 0x0EDC8C ror.b d2,d1 */
    d1 = (uint8_t)(d1 & 0x0Fu);                /* 0x0EDC8E andi.b #$f,d1 */
    d0 = (uint8_t)(d0 | d1);                   /* 0x0EDC92 or.b d1,d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    d1 = rd8(m, 0x4A0002u);                    /* 0x0EDC94 move.b $4a0002.l,d1 */
    d1 = (uint8_t)~d1;                         /* 0x0EDC9A not.b d1 */
    d2 = rd8(m, a0 + 0x0Bu);                   /* 0x0EDC9C move.b $b(a0),d2 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
    d1 = ror8(d1, d2);                         /* 0x0EDCA0 ror.b d2,d1 */
    d1 = (uint8_t)(d1 << 7);                   /* 0x0EDCA2 lsl.b #$7,d1 */
    d0 = (uint8_t)(d0 | d1);                   /* 0x0EDCA4 or.b d1,d0 */
    wr8(m, a0, d0);                            /* 0x0EDCA6 move.b d0,(a0) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;

    d0 = rd8(m, a0 + 1u);                      /* 0x0EDCA8 move.b $1(a0),d0 */
    d1 = rd8(m, a0);                           /* 0x0EDCAC move.b (a0),d1 */
    d1 = (uint8_t)(d1 ^ d0);                   /* 0x0EDCAE eor.b d0,d1 */
    d1 = (uint8_t)(d1 & d0);                   /* 0x0EDCB0 and.b d0,d1 */
    wr8(m, a0 + 3u, d1);                       /* 0x0EDCB2 move.b d1,$3(a0) */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;

    d1 = rd8(m, a0 + 1u);                      /* 0x0EDCB6 move.b $1(a0),d1 */
    d0 = rd8(m, a0);                           /* 0x0EDCBA move.b (a0),d0 */
    d1 = (uint8_t)(d1 ^ d0);                   /* 0x0EDCBC eor.b d0,d1 */
    d1 = (uint8_t)(d1 & d0);                   /* 0x0EDCBE and.b d0,d1 */
    wr8(m, a0 + 2u, d1);                       /* 0x0EDCC0 move.b d1,$2(a0) */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;

    wr8(m, a0 + 4u, 0u);                       /* 0x0EDCC4 clr.b $4(a0) */
    d0 = rd8(m, a0);                           /* 0x0EDCC8 move.b (a0),d0 */
    d1 = rd8(m, a0 + 1u);                      /* 0x0EDCCA move.b $1(a0),d1 */
    d0 = (uint8_t)(d0 & 0x0Fu);                /* 0x0EDCCE andi.b #$f,d0 */
    d1 = (uint8_t)(d1 & 0x0Fu);                /* 0x0EDCD2 andi.b #$f,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    if (d0 != d1) {                            /* 0x0EDCD6 cmp.b d1,d0 ; 0x0EDCD8 bne */
        wr8(m, a0 + 9u, rd8(m, a0 + 7u));      /* 0x0EDCFC move.b $7(a0),$9(a0) */
    } else {
        uint8_t t = (uint8_t)(rd8(m, a0 + 9u) - 1u); /* 0x0EDCDA subq.b #1,$9(a0) */
        wr8(m, a0 + 9u, t);
        if (t != 0u)                           /* 0x0EDCDE bne 0x0EDD02 */
            goto hi_nibble;
        wr8(m, a0 + 9u, rd8(m, a0 + 8u));      /* 0x0EDCE0 move.b $8(a0),$9(a0) */
        {
            uint8_t lo = (uint8_t)(rd8(m, a0) & 0x0Fu);      /* 0x0EDCE6 / 0x0EDCE8 */
            uint8_t hi = (uint8_t)(rd8(m, a0 + 2u) & 0x0Fu); /* 0x0EDCEC / 0x0EDCF0 */
            wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | (uint8_t)(lo | hi))); /* 0x0EDCF4 / 0x0EDCF6 */
        }
        /* 0x0EDCFA bra 0x0EDD02 */
    }

hi_nibble:
    d0 = rd8(m, a0);                           /* 0x0EDD02 move.b (a0),d0 */
    d1 = rd8(m, a0 + 1u);                      /* 0x0EDD04 move.b $1(a0),d1 */
    d0 = (uint8_t)(d0 & 0xF0u);                /* 0x0EDD08 andi.b #$f0,d0 */
    d1 = (uint8_t)(d1 & 0xF0u);                /* 0x0EDD0C andi.b #$f0,d1 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1;
    if (d0 != d1) {                            /* 0x0EDD10 cmp.b d1,d0 ; 0x0EDD12 bne */
        wr8(m, a0 + 0x0Au, rd8(m, a0 + 7u));   /* 0x0EDD36 move.b $7(a0),$a(a0) */
    } else {
        uint8_t t = (uint8_t)(rd8(m, a0 + 0x0Au) - 1u); /* 0x0EDD14 subq.b #1,$a(a0) */
        wr8(m, a0 + 0x0Au, t);
        if (t != 0u)
            goto tail;                         /* 0x0EDD18 bne */
        wr8(m, a0 + 0x0Au, rd8(m, a0 + 8u));   /* 0x0EDD1A move.b $8(a0),$a(a0) */
        {
            uint8_t hi = (uint8_t)(rd8(m, a0) & 0xF0u);      /* 0x0EDD20 / 0x0EDD22 */
            uint8_t s  = (uint8_t)(rd8(m, a0 + 2u) & 0xF0u); /* 0x0EDD26 / 0x0EDD2A */
            wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | (uint8_t)(hi | s))); /* 0x0EDD2E / 0x0EDD30 */
        }
        /* 0x0EDD34 bra 0x0EDD3C */
    }
tail:
    d0 = rd8(m, a0 + 2u);                      /* 0x0EDD3C move.b $2(a0),d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0;
    wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) | d0)); /* 0x0EDD40 or.b d0,$4(a0) */
    r->a[1] = a1;                              /* movea.l $c(a0),a1 */
    r->a[7] += 4u;                             /* 0x0EDD44 rts */
    return 0;
}


static int sEDC4A(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0EDC4Eu);                /* 0x0EDC4A bsr.w $edd46 */
    sEDD46(m, r);
    r->a[0] = r->a[5] - 0x791Cu;               /* 0x0EDC4E lea -$791c(a5),a0 */
    push_long(m, r, 0x0EDC54u);                /* 0x0EDC52 bsr.b $edc68 */
    sEDC68(m, r);
    r->a[0] = r->a[5] - 0x7908u;               /* 0x0EDC54 lea -$7908(a5),a0 */
    push_long(m, r, 0x0EDC5Au);                /* 0x0EDC58 bsr.b $edc68 */
    sEDC68(m, r);
    r->a[0] = r->a[5] - 0x78F4u;               /* 0x0EDC5A lea -$78f4(a5),a0 */
    push_long(m, r, 0x0EDC60u);                /* 0x0EDC5E bsr.b $edc68 */
    sEDC68(m, r);
    r->a[0] = r->a[5] - 0x78E0u;               /* 0x0EDC60 lea -$78e0(a5),a0 */
    push_long(m, r, 0x0EDC66u);                /* 0x0EDC64 bsr.b $edc68 */
    sEDC68(m, r);
    r->a[7] += 4u;                             /* 0x0EDC66 rts */
    return 0;
}

int Bb_0ED754(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7FFCu) != 0u)            /* 0x0ED754 tst.b -$7ffc(a5) ; beq */
        wr32(m, 0x4403BCu, 0x00FFFFFFu);       /* 0x0ED75A move.l #$ffffff,$4403bc.l */
    push_long(m, r, 0x0ED768u);                /* 0x0ED764 bsr.w $ed7ea */
    Bb_0ED7EA(m, r);
    push_long(m, r, 0x0ED76Cu);                /* 0x0ED768 bsr.w $ed8f6 */
    Bb_0ED8F6(m, r);
    push_long(m, r, 0x0ED770u);                /* 0x0ED76C bsr.w $edc4a */
    sEDC4A(m, r);
    if (rd8(m, a5 - 0x7FFCu) != 0u)            /* 0x0ED770 tst.b -$7ffc(a5) ; beq */
        wr32(m, 0x4403BCu, 0u);                /* 0x0ED776 move.l #$0,$4403bc.l */
    r->a[7] += 4u;                             /* 0x0ED780 rts */
    return 0;
}
