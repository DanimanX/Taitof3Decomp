/* ROM 0x04EDA8: initialize dive/glide phase of bird/creature object A2 (target threshold 0xCE0/0x10E0 from D0&1), step 0x04EDCE, and draw sprite via Kk_003E3C. */
#include "kk_auto.h"

/* ROM 0x04F0A0: draw object A2 sprite using frame table at 0x04ECB6 and tail-call Kk_003E3C. */
static int sKk_04F0A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0A0 movea.l -$8(a2),a3 */
    uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u)); /* 0x04F0A4..0x04F0A8 */
    uint16_t d0w = (uint16_t)(d2w + 0x0030u);                      /* 0x04F0AC..0x04F0AE */
    uint16_t d3w, d5w;

    r->a[3] = a3;
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F0B2..0x04F0B6 cmpi.w #$1a0,d0 ; bhi.b $4f0f6 */
        r->a[7] += 4u;                                             /* 0x04F0F6 rts */
        return 0;
    }

    d3w = rd16(m, a2 + 8u);                                        /* 0x04F0B8 move.w $8(a2),d3 */
    if ((int16_t)d3w < 0x0060) {                                   /* 0x04F0BC..0x04F0C0 cmpi.w #$60,d3 ; bge.b $4f0c6 */
        /* 0x04F0C2 (not run in this copy, not counted here: validated in another file) */
        d3w = 0x0060u;
    }
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04F0C6 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #$0,d4 ; move.w $2(a3),d4 */
    d5w = rd16(m, a3 + 4u);                                        /* 0x04F0D0 move.w $4(a3),d5 */
    if (rd8(m, a2 + 0x1Du) != 0u) {                                /* 0x04F0D4..0x04F0D8 tst.b $1d(a2) ; beq.b $4f0de */
        /* 0x04F0DA (not run in this copy, not counted here: validated in another file) */
        d5w ^= 0x0100u;                                            /* 0x04F0DA bchg.b #$8,d5 */
    }
    r->d[5] = set_word(r->d[5], d5w);
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

/* ROM 0x04F0F8: draw falling/flapping object A2 sprite variant via Kk_003E3C. */
static int sKk_04F0F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0F8 movea.l -$8(a2),a3 */
    uint16_t d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u)); /* 0x04F110..0x04F114 */
    uint16_t d0w = (uint16_t)(d2w + 0x0030u);                      /* 0x04F118..0x04F11A */
    uint16_t d3w;

    r->a[3] = a3;
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0FC..0x04F0FE */
    r->d[2] = set_word(r->d[2], d2w);
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F11E..0x04F122 cmpi.w #$1a0,d0 ; bhi.b $4f13c */
        r->a[7] += 4u;                                             /* 0x04F13C rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F124..0x04F128 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));                 /* 0x04F12C move.w $4(a3),d5 */
    d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));              /* 0x04F130..0x04F134 */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F136 jmp $3e3c.l */
}

int Kk_04EDA8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t d0w;

    d0w = (uint16_t)(r->d[0] & 1u);                                /* 0x04EDA8 andi.w #$1,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x04EDAC beq.b $4edb6 */
        wr16(m, a2 + 0x1Eu, 0x0CE0u);                              /* 0x04EDAE move.w #$ce0,$1e(a2) ; 0x04EDB4 bra.b $4edbc */
    } else {
        wr16(m, a2 + 0x1Eu, 0x10E0u);                              /* 0x04EDB6 move.w #$10e0,$1e(a2) */
    }

    wr16(m, a2 + 2u, 0x02E0u);                                     /* 0x04EDBC move.w #$2e0,$2(a2) */
    wr16(m, a2 + 0u, 0x0033u);                                     /* 0x04EDC2 move.w #$33,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EDCEu);                              /* 0x04EDC6 move.l #$4edce,-$c(a2) */

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04EDCE..0x04EDD2 tst.b $5ea2(a5) ; bne.w $4ee4a */
        wr16(m, a2 + 0u, 0u);                                      /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3,$2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000,$8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62,-$c(a2) */
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04EE62..0x04EE68 btst.b #$0,$13a9(a5) ; bne.w $4f0f8 */
            d0w = (uint16_t)(rd16(m, a2) + 1u);                    /* 0x04EE6C..0x04EE6E move.w (a2),d0 ; addq.w #$1,d0 */
            wr16(m, a2, d0w);                                      /* 0x04EE78 move.w d0,(a2) */
            d0w >>= 3;                                             /* 0x04EE7A lsr.w #$3,d0 */
            r->d[0] = set_word(r->d[0], d0w);
            wr16(m, a2 + 2u, rd16(m, 0x0004EE8Au + (uint32_t)d0w * 2u)); /* 0x04EE7C move.w $4ee8a(pc,d0.w*2),$2(a2) */
        }
        return sKk_04F0F8(m, r);                                   /* 0x04EE86 bra.w $4f0f8 */
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EDD6..0x04EDDC btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        return sKk_04F0A0(m, r);
    }

    wr16(m, a2 + 0u, 0x0032u);                                     /* 0x04EDE0 subq.w #$1,(a2) (0x33 -> 0x32 >= 0) */
    d1 = rd32(m, a2 + 0x10u);                                      /* 0x04EDE4 move.l $10(a2),d1 */
    d0 = (uint32_t)(((int32_t)d1) >> 4);                           /* 0x04EDE8..0x04EDEA move.l d1,d0 ; asr.l #$4,d0 */
    d1 -= d0;                                                      /* 0x04EDEC sub.l d0,d1 */
    wr32(m, a2 + 0x10u, d1);                                       /* 0x04EDEE move.l d1,$10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x04EDF2 add.l d1,$4(a2) */

    d0 = 0xFFFFC000u;                                              /* 0x04EDF6 move.l #$ffffc000,d0 */
    d1 = rd32(m, a2 + 0x18u);                                      /* 0x04EDFC move.l $18(a2),d1 */
    d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 6);                    /* 0x04EE00..0x04EE02 sub.l d1,d0 ; asr.l #$6,d0 */
    d1 += d0;                                                      /* 0x04EE04 add.l d0,d1 */
    wr32(m, a2 + 0x18u, d1);                                       /* 0x04EE06 move.l d1,$18(a2) */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d1);                       /* 0x04EE0A add.l d1,$8(a2) */

    d0w = (uint16_t)(rd16(m, a2 + 2u) + 0x0020u);                  /* 0x04EE0E..0x04EE12 move.w $2(a2),d0 ; addi.w #$20,d0 */
    wr16(m, a2 + 2u, d0w);                                         /* 0x04EE16 move.w d0,$2(a2) */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[1] = d1;
    /* 0x04EE1A..0x04EE1E cmp.w $1e(a2),d0 ; bcs.w $4f0a0 (0x0300 < 0xCE0/0x10E0, always taken) */
    return sKk_04F0A0(m, r);
}
