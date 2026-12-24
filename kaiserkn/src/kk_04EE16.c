/* ROM 0x04EE16: store phase D0.w to A2+2, transition to 0x04EE2E when D0.w >= A2+0x1E, and draw sprite at 0x04F0A0 via Kk_003E3C. */
#include "kk_auto.h"

int Kk_04EE16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3;
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d2w, d3w, d5w;

    wr16(m, a2 + 2u, d0w);                                         /* 0x04EE16 move.w d0,$2(a2) */
    if (d0w >= rd16(m, a2 + 0x1Eu)) {                              /* 0x04EE1A..0x04EE1E cmp.w $1e(a2),d0 ; bcs.w $4f0a0 */
        wr16(m, a2, 0x000Fu);                                      /* 0x04EE22 move.w #$f,(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE2Eu);                          /* 0x04EE26 move.l #$4ee2e,-$c(a2) */
        if (rd8(m, a5 + 0x5EA2u) != 0u) {                          /* 0x04EE2E..0x04EE32 tst.b $5ea2(a5) ; bne.w $4ee4a */
            /* 0x04EE4A (not run in this copy, not counted here: validated in another file) */
            wr16(m, a2, 0u);
            wr16(m, a2 + 2u, 3u);
            wr32(m, a2 + 8u, 0x00660000u);
            wr32(m, a2 - 0x0Cu, 0x0004EE62u);
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
                d0w = (uint16_t)(rd16(m, a2) + 1u);
                if (d0w >= 0x00A0u) {
                    /* 0x04EE76 not counted: impossible, (A2) was just cleared (0x04EE4A), so D0 = 1; run in kk_04EE62.c */
                    d0w = 0u;
                }
                wr16(m, a2, d0w);
                d0w >>= 3;
                r->d[0] = set_word(r->d[0], d0w);
                wr16(m, a2 + 2u, rd16(m, 0x0004EE8Au + (uint32_t)d0w * 2u));
            }
            a3 = rd32(m, a2 - 8u);
            r->a[3] = a3;
            r->d[4] = (uint32_t)rd16(m, a3 + 2u);
            d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));
            r->d[2] = set_word(r->d[2], d2w);
            d0w = (uint16_t)(d2w + 0x0030u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w > 0x01A0u) {
                r->a[7] += 4u;
                return 0;
            }
            d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));
            r->d[3] = set_word(r->d[3], d3w);
            r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));
            d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));
            r->d[0] = set_word(r->d[0], d0w);
            return Kk_003E3C(m, r);
        }
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                   /* 0x04EE36..0x04EE3C btst.b #0,$13a9(a5) ; bne.w $4f0a0 */
            wr16(m, a2, (uint16_t)(rd16(m, a2) - 1u));              /* 0x04EE40 subq.w #1,(a2) ; 0x04EE42 bpl.w $4f0a0 (always >= 0) */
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
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #0,d4 ; move.w $2(a3),d4 */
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
