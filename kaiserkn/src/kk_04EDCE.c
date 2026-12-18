/* ROM 0x04EDCE: tick flying bird/creature object A2 (velocity damping, phase advance, transition to 0x04EE2E or 0x04EE4A, and sprite draw via 0x04F0A0 / Kk_003E3C). */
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
    if ((int16_t)d3w < 0x0060) {                                   /* 0x04F0BC..0x04F0C2 cmpi.w #$60,d3 ; bge.b $4f0c6 ; move.w #$60,d3 */
        d3w = 0x0060u;
    }
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04F0C6 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #$0,d4 ; move.w $2(a3),d4 */
    d5w = rd16(m, a3 + 4u);                                        /* 0x04F0D0 move.w $4(a3),d5 */
    r->d[5] = set_word(r->d[5], d5w);
    if (rd8(m, a2 + 0x1Du) != 0u) {                                /* 0x04F0D4..0x04F0D8 tst.b $1d(a2) ; beq.b $4f0de */
        r->d[5] ^= 0x0100u;                                        /* 0x04F0DA bchg.b #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

int Kk_04EDCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t d0w;
    int16_t cnt;

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04EDCE..0x04EDD2 tst.b $5ea2(a5) ; bne.w $4ee4a */
        wr16(m, a2 + 0u, 0u);                                      /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3,$2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000,$8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62,-$c(a2) */
        return Kk_04EE62(m, r);                                    /* fall through to 0x04EE62 */
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EDD6..0x04EDDC btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        return sKk_04F0A0(m, r);
    }

    cnt = (int16_t)(rd16(m, a2) - 1u);                             /* 0x04EDE0 subq.w #$1,(a2) */
    wr16(m, a2, (uint16_t)cnt);
    if (cnt >= 0) {                                                /* 0x04EDE2 bmi.b $4ee0e */
        d1 = rd32(m, a2 + 0x10u);                                  /* 0x04EDE4 move.l $10(a2),d1 */
        d0 = (uint32_t)(((int32_t)d1) >> 4);                       /* 0x04EDE8..0x04EDEA move.l d1,d0 ; asr.l #$4,d0 */
        d1 -= d0;                                                  /* 0x04EDEC sub.l d0,d1 */
        wr32(m, a2 + 0x10u, d1);                                   /* 0x04EDEE move.l d1,$10(a2) */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                   /* 0x04EDF2 add.l d1,$4(a2) */

        d0 = 0xFFFFC000u;                                          /* 0x04EDF6 move.l #$ffffc000,d0 */
        d1 = rd32(m, a2 + 0x18u);                                  /* 0x04EDFC move.l $18(a2),d1 */
        d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 6);                /* 0x04EE00..0x04EE02 sub.l d1,d0 ; asr.l #$6,d0 */
        d1 += d0;                                                  /* 0x04EE04 add.l d0,d1 */
        wr32(m, a2 + 0x18u, d1);                                   /* 0x04EE06 move.l d1,$18(a2) */
        wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d1);                   /* 0x04EE0A add.l d1,$8(a2) */
        r->d[0] = d0;
        r->d[1] = d1;
    }

    d0w = (uint16_t)(rd16(m, a2 + 2u) + 0x0020u);                  /* 0x04EE0E..0x04EE12 move.w $2(a2),d0 ; addi.w #$20,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 2u, d0w);                                         /* 0x04EE16 move.w d0,$2(a2) */
    if (d0w < rd16(m, a2 + 0x1Eu)) {                               /* 0x04EE1A..0x04EE1E cmp.w $1e(a2),d0 ; bcs.w $4f0a0 */
        return sKk_04F0A0(m, r);
    }

    wr16(m, a2, 0x000Fu);                                          /* 0x04EE22 move.w #$f,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EE2Eu);                              /* 0x04EE26 move.l #$4ee2e,-$c(a2) */
    return Kk_04EE2E(m, r);                                        /* fall through to 0x04EE2E */
}
