/* ROM 0x04ED00: compute target X around 0x210 from D0&0xF, initialize bird/creature glide state at A2, fall through into 0x04ED46 tick (or 0x04EE4A -> Kk_04EE62), and draw via 0x04F0A0 -> Kk_003E3C. */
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
        r->pc = rd32(m, r->a[7]);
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
        r->d[5] ^= 0x0100u;                                        /* 0x04F0DA bchg #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

int Kk_04ED00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)((r->d[0] & 0x000Fu) + 0x000Cu);      /* 0x04ED00..0x04ED04 andi.w #$f,d0 ; addi.w #$c,d0 */
    uint32_t d0, d1;

    if (r->pc == 0x04ED46u) goto L_04ED46;
    if ((int16_t)rd16(m, a2 + 4u) > 0x0210) {                      /* 0x04ED08..0x04ED0E cmpi.w #$210,$4(a2) ; ble.b $4ed12 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04ED10 neg.w d0 */
    }
    d0w = (uint16_t)(d0w + 0x0210u);                               /* 0x04ED12 addi.w #$210,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a2 + 0x0Cu, d0w);                                      /* 0x04ED16 move.w d0,$c(a2) */
    wr16(m, a2 + 0x0Eu, 0x8000u);                                  /* 0x04ED1A move.w #$8000,$e(a2) */
    wr16(m, a2 + 2u, 0x02E0u);                                     /* 0x04ED20 move.w #$2e0,$2(a2) */
    wr32(m, a2 + 0x10u, 0u);                                       /* 0x04ED26 clr.l $10(a2) */
    wr32(m, a2 + 0x14u, 0x006D0000u);                              /* 0x04ED2A move.l #$6d0000,$14(a2) */
    wr32(m, a2 + 0x18u, 0xFFFF8000u);                              /* 0x04ED32 move.l #$ffff8000,$18(a2) */
    wr16(m, a2 + 0u, 0x003Bu);                                     /* 0x04ED3A move.w #$3b,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004ED46u);                              /* 0x04ED3E move.l #$4ed46,-$c(a2) */

    /* ROM 0x04ED46 (fall through): */
L_04ED46:
    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04ED46..0x04ED4A tst.b $5ea2(a5) ; bne.w $4ee4a */
        wr16(m, a2 + 0u, 0u);                                      /* 0x04EE4A clr.w (a2) */
        wr16(m, a2 + 2u, 3u);                                      /* 0x04EE4C move.w #$3,$2(a2) */
        wr32(m, a2 + 8u, 0x00660000u);                             /* 0x04EE52 move.l #$660000,$8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);                          /* 0x04EE5A move.l #$4ee62,-$c(a2) */
        return Kk_04EE62(m, r);                                    /* fall through to 0x04EE62 */
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04ED4E..0x04ED54 btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        return sKk_04F0A0(m, r);
    }

    wr16(m, a2 + 0u, (uint16_t)(rd16(m, a2 + 0u) - 1u));           /* 0x04ED58 subq.w #$1,(a2) */
    if ((int16_t)rd16(m, a2 + 0u) < 0) { r->pc = 0x0004ED9Au; return Kk_04ED9A(m, r); } /* 0x04ED5A bmi.w $4ed9a */
    d0 = (uint32_t)(((int32_t)(rd32(m, a2 + 0x0Cu) - rd32(m, a2 + 4u))) >> 5); /* 0x04ED5E..0x04ED66 */
    d1 = rd32(m, a2 + 0x10u);                                      /* 0x04ED68 move.l $10(a2),d1 */
    d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 4);                    /* 0x04ED6C..0x04ED6E sub.l d1,d0 ; asr.l #$4,d0 */
    d1 += d0;                                                      /* 0x04ED70 add.l d0,d1 */
    wr32(m, a2 + 0x10u, d1);                                       /* 0x04ED72 move.l d1,$10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x04ED76 add.l d1,$4(a2) */

    d0 = (uint32_t)(((int32_t)(rd32(m, a2 + 0x14u) - rd32(m, a2 + 8u))) >> 4); /* 0x04ED7A..0x04ED82 */
    d1 = rd32(m, a2 + 0x18u);                                      /* 0x04ED84 move.l $18(a2),d1 */
    d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 4);                    /* 0x04ED88..0x04ED8A sub.l d1,d0 ; asr.l #$4,d0 */
    d1 += d0;                                                      /* 0x04ED8C add.l d0,d1 */
    wr32(m, a2 + 0x18u, d1);                                       /* 0x04ED8E move.l d1,$18(a2) */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d1);                       /* 0x04ED92 add.l d1,$8(a2) */

    r->d[0] = d0;
    r->d[1] = d1;
    return sKk_04F0A0(m, r);                                       /* 0x04ED96 bra.w $4f0a0 */
}
