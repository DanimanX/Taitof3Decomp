/* ROM 0x04EE2E: countdown/transition tick for slot A2; on A5+0x5EA2 transition to 0x04EE62, on timer expiry initialize target at 0x04ECF2, and draw via 0x04F0A0 / Kk_003E3C. ; 0x04EE46 bra.w $4ecf2 */
#include "kk_auto.h"

int Kk_04EE2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w, d2w, d3w, d5w;

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04EE2E..0x04EE32 tst.b $5ea2(a5) ; bne.w $4ee4a */
        /* 0x04EE4A */
        wr16(m, a2, 0u);                                           /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3,$2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000,$8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62,-$c(a2) */
        return Kk_04EE62(m, r);                                    /* fall through to 0x04EE62 */
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04EE36..0x04EE3C btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        int16_t cnt = (int16_t)(rd16(m, a2) - 1u);                 /* 0x04EE40..0x04EE42 subq.w #$1,(a2) ; bpl.w $4f0a0 */
        wr16(m, a2, (uint16_t)cnt);
        if (cnt < 0) {
            /* 0x04ECF2 */
            uint16_t shift = rd16(m, a2 + 6u) & 7u;                /* 0x04EE46 bra.w $4ecf2 ; 0x04ECF2..0x04ECF6 move.w $6(a2),d1 ; andi.w #$7,d1 */
            uint8_t b0 = (uint8_t)rd16(m, a2 + 0x0Au);             /* 0x04ECFA move.w $a(a2),d0 */
            uint32_t d0, d1;

            if (shift != 0u) {                                     /* 0x04ECFE ror.b d1,d0 */
                b0 = (uint8_t)((b0 >> shift) | (b0 << (8u - shift)));
            }
            d0w = (uint16_t)((b0 & 0x0Fu) + 0x000Cu);              /* 0x04ED00..0x04ED04 andi.w #$f,d0 ; addi.w #$c,d0 */
            if ((int16_t)rd16(m, a2 + 4u) > 0x0210) {              /* 0x04ED08..0x04ED0E cmpi.w #$210,$4(a2) ; ble.b $4ed12 */
                d0w = (uint16_t)(-(int16_t)d0w);                   /* 0x04ED10 neg.w d0 */
            }
            d0w = (uint16_t)(d0w + 0x0210u);                       /* 0x04ED12 addi.w #$210,d0 */
            wr16(m, a2 + 0x0Cu, d0w);                              /* 0x04ED16 move.w d0,$c(a2) */
            wr16(m, a2 + 0x0Eu, 0x8000u);                          /* 0x04ED1A move.w #$8000,$e(a2) */
            wr16(m, a2 + 2u, 0x02E0u);                             /* 0x04ED20 move.w #$2e0,$2(a2) */
            wr32(m, a2 + 0x10u, 0u);                               /* 0x04ED26 clr.l $10(a2) */
            wr32(m, a2 + 0x14u, 0x006D0000u);                      /* 0x04ED2A move.l #$6d0000,$14(a2) */
            wr32(m, a2 + 0x18u, 0xFFFF8000u);                      /* 0x04ED32 move.l #$ffff8000,$18(a2) */
            wr16(m, a2, 0x003Bu);                                  /* 0x04ED3A move.w #$3b,(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004ED46u);                      /* 0x04ED3E move.l #$4ed46,-$c(a2) */

            /* 0x04ED46: $5ea2(a5) == 0, $13a9(a5)&1 == 0, (a2) = 0x3b -> 0x3a >= 0 */
            wr16(m, a2, 0x003Au);                                  /* 0x04ED58 subq.w #$1,(a2) */
            d0 = (uint32_t)((int32_t)(rd32(m, a2 + 0x0Cu) - rd32(m, a2 + 4u)) >> 5); /* 0x04ED5E..0x04ED66 */
            d1 = rd32(m, a2 + 0x10u);                              /* 0x04ED68 move.l $10(a2),d1 */
            d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);              /* 0x04ED6C..0x04ED6E sub.l d1,d0 ; asr.l #$4,d0 */
            d1 += d0;                                              /* 0x04ED70 add.l d0,d1 */
            wr32(m, a2 + 0x10u, d1);                               /* 0x04ED72 move.l d1,$10(a2) */
            wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);               /* 0x04ED76 add.l d1,$4(a2) */

            d0 = (uint32_t)((int32_t)(rd32(m, a2 + 0x14u) - rd32(m, a2 + 8u)) >> 4); /* 0x04ED7A..0x04ED82 */
            d1 = rd32(m, a2 + 0x18u);                              /* 0x04ED84 move.l $18(a2),d1 */
            d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);              /* 0x04ED88..0x04ED8A sub.l d1,d0 ; asr.l #$4,d0 */
            d1 += d0;                                              /* 0x04ED8C add.l d0,d1 */
            wr32(m, a2 + 0x18u, d1);                               /* 0x04ED8E move.l d1,$18(a2) */
            wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d1);               /* 0x04ED92 add.l d1,$8(a2) */
            r->d[0] = d0;
            r->d[1] = d1;
        }
    }

    /* 0x04F0A0 */
    a3 = rd32(m, a2 - 8u);                                         /* 0x04F0A0 movea.l -$8(a2),a3 */
    r->a[3] = a3;
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04F0A4..0x04F0A8 move.w $4(a2),d2 ; sub.w -$7ec4(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04F0AC..0x04F0AE move.w d2,d0 ; addi.w #$30,d0 */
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
