/* ROM 0x04ECBE: initialize flying/bobbing background bird/creature object (A2) for type 0x0ED6 or standard sweep, and run first tick. */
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
        /* 0x04F0F6 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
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

/* 0x04F0F8 (not run in this copy, not counted here: validated in another file): draw falling/flapping object variant (flag=0). */
static int sKk_04F0F8(const f3mem_t *m, f3regs_t *r, int add1)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);
    uint16_t d4w = rd16(m, a3 + 2u);
    uint16_t d2w, d0w, d3w;

    if (add1) {
        d4w = (uint16_t)(d4w + 1u);
    }
    r->a[3] = a3;
    r->d[4] = (uint32_t)d4w;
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
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3)));
    return Kk_003E3C(m, r);
}

int Kk_04ECBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t d0w, d1w;
    uint8_t rot;

    wr16(m, a2 - 4u, 0x0020u);                                     /* 0x04ECBE move.w #$20,-$4(a2) */
    wr16(m, a2 + 0u, 0u);                                          /* 0x04ECC4 clr.w (a2) */
    wr16(m, a2 + 2u, 0u);                                          /* 0x04ECC6 clr.w $2(a2) */
    wr8(m, a2 + 0x1Cu, 0u);                                        /* 0x04ECCA sf.b $1c(a2) */
    wr8(m, a2 + 0x1Du, 0u);                                        /* 0x04ECCE sf.b $1d(a2) */

    if (rd16(m, rd32(m, a2 - 8u)) == 0x0ED6u) {                    /* 0x04ECD2..0x04ECDA cmpi.w #$ed6,([$fff8,a2]) ; beq.w $4eeb2 */
        wr16(m, a2 + 4u, 0x01C0u);                                 /* 0x04EEB2 move.w #$1c0,$4(a2) */
        wr16(m, a2 + 6u, 0u);                                      /* 0x04EEB8 clr.w $6(a2) */
        wr16(m, a2 + 8u, 0x0060u);                                 /* 0x04EEBC move.w #$60,$8(a2) */
        wr16(m, a2 + 0x0Au, 0u);                                   /* 0x04EEC2 clr.w $a(a2) */
        wr32(m, a2 + 0x10u, 0x0000E000u);                          /* 0x04EEC6 move.l #$e000,$10(a2) */
        wr8(m, a2 + 0x1Du, 0u);                                    /* 0x04EECE sf.b $1d(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EEDAu);                          /* 0x04EED2 move.l #$4eeda,-$c(a2) */

        if (rd8(m, a5 + 0x5EA2u) != 0u) {                          /* 0x04EEDA..0x04EEDE tst.b $5ea2(a5) ; bne.w $4f026 */
            /* 0x04F026 (not run in this copy, not counted here: validated in another file) */
            wr16(m, a2 + 0u, 4u);
            wr16(m, a2 + 2u, 3u);
            wr32(m, a2 + 8u, 0x004B0000u);
            wr32(m, a2 - 0x0Cu, 0x0004F040u);
            if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
                d0w = (uint16_t)(rd16(m, a2) + 1u);
                if (d0w >= 0x00E0u) {
                    r->d[0] = 0u;
                    d0w = 0u;
                } else {
                    r->d[0] = set_word(r->d[0], d0w);
                }
                wr16(m, a2, d0w);
                wr16(m, a2 + 2u, rd16(m, 0x0004F068u + (uint32_t)(d0w >> 3) * 2u));
            }
            return sKk_04F0F8(m, r, 1);
        }

        if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                   /* 0x04EEE2..0x04EEE8 btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
            /* 0x04F0A0 (not run in this copy, not counted here: validated in another file) */
            return sKk_04F0A0(m, r);
        }

        /* 0x04EEEC..0x04EEF8: $2(a2) == 0 -> ($2(a2) & 0x380) != 0x280, always branches to 0x04EF04 */
        d0 = 0x0000E000u;                                          /* 0x04EF04 move.l #$e000,d0 */
        d1 = rd32(m, a2 + 0x10u);                                  /* 0x04EF0A move.l $10(a2),d1 */
        d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 4);                /* 0x04EF0E..0x04EF10 sub.l d1,d0 ; asr.l #$4,d0 */
        d1 += d0;                                                  /* 0x04EF12 add.l d0,d1 */
        wr32(m, a2 + 0x10u, d1);                                   /* 0x04EF14 move.l d1,$10(a2) */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                   /* 0x04EF18 add.l d1,$4(a2) */
        d0w = (uint16_t)(rd16(m, a2 + 2u) + 0x0020u);              /* 0x04EF1C addi.w #$20,$2(a2) */
        wr16(m, a2 + 2u, d0w);
        d0w = (uint16_t)((d0w >> 7) & 7u);                         /* 0x04EF22..0x04EF28 */
        d0w = (uint16_t)(rd16(m, 0x0004F016u + (uint32_t)d0w * 2u) + 0x0060u); /* 0x04EF2C..0x04EF34 */
        wr16(m, a2 + 8u, d0w);                                     /* 0x04EF38 move.w d0,$8(a2) */
        r->d[0] = (d0 & 0xFFFF0000u) | d0w;
        r->d[1] = d1;
        return sKk_04F0A0(m, r);                                   /* 0x04EF3C bra.w $4f0a0 */
    }

    wr16(m, a2 + 4u, 0x0224u);                                     /* 0x04ECDE move.w #$224,$4(a2) */
    wr16(m, a2 + 6u, 0u);                                          /* 0x04ECE4 clr.w $6(a2) */
    wr16(m, a2 + 8u, 0x006Bu);                                     /* 0x04ECE8 move.w #$6b,$8(a2) */
    wr16(m, a2 + 0x0Au, 0u);                                       /* 0x04ECEE clr.w $a(a2) */

    d1w = rd16(m, a2 + 6u) & 7u;                                   /* 0x04ECF2..0x04ECF6 move.w $6(a2),d1 ; andi.w #$7,d1 */
    d0w = rd16(m, a2 + 0x0Au);                                     /* 0x04ECFA move.w $a(a2),d0 */
    rot = (uint8_t)d0w;                                            /* 0x04ECFE ror.b d1,d0 */
    if (d1w != 0u) {
        rot = (uint8_t)((rot >> d1w) | (rot << (8u - d1w)));
    }
    d0w = (uint16_t)(rot & 0x0Fu);                                 /* 0x04ED00 andi.w #$f,d0 */
    d0w = (uint16_t)(d0w + 0x000Cu);                               /* 0x04ED04 addi.w #$c,d0 */
    if ((int16_t)rd16(m, a2 + 4u) > 0x0210) {                      /* 0x04ED08..0x04ED0E cmpi.w #$210,$4(a2) ; ble.b $4ed12 */
        d0w = (uint16_t)(-(int16_t)d0w);                           /* 0x04ED10 neg.w d0 */
    }
    d0w = (uint16_t)(d0w + 0x0210u);                               /* 0x04ED12 addi.w #$210,d0 */
    wr16(m, a2 + 0x0Cu, d0w);                                      /* 0x04ED16 move.w d0,$c(a2) */
    wr16(m, a2 + 0x0Eu, 0x8000u);                                  /* 0x04ED1A move.w #$8000,$e(a2) */
    wr16(m, a2 + 2u, 0x02E0u);                                     /* 0x04ED20 move.w #$2e0,$2(a2) */
    wr32(m, a2 + 0x10u, 0u);                                       /* 0x04ED26 clr.l $10(a2) */
    wr32(m, a2 + 0x14u, 0x006D0000u);                              /* 0x04ED2A move.l #$6d0000,$14(a2) */
    wr32(m, a2 + 0x18u, 0xFFFF8000u);                              /* 0x04ED32 move.l #$ffff8000,$18(a2) */
    wr16(m, a2 + 0u, 0x003Bu);                                     /* 0x04ED3A move.w #$3b,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004ED46u);                              /* 0x04ED3E move.l #$4ed46,-$c(a2) */

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04ED46..0x04ED4A tst.b $5ea2(a5) ; bne.w $4ee4a */
        /* 0x04EE4A (not run in this copy, not counted here: validated in another file) */
        wr16(m, a2 + 0u, 0u);
        wr16(m, a2 + 2u, 3u);
        wr32(m, a2 + 8u, 0x00660000u);
        wr32(m, a2 - 0x0Cu, 0x0004EE62u);
        if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {
            d0w = (uint16_t)(rd16(m, a2) + 1u);
            if (d0w >= 0x00A0u) {
                r->d[0] = 0u;
                d0w = 0u;
            } else {
                r->d[0] = set_word(r->d[0], d0w);
            }
            wr16(m, a2, d0w);
            wr16(m, a2 + 2u, rd16(m, 0x0004EE8Au + (uint32_t)(d0w >> 3) * 2u));
        }
        r->d[1] = set_word(r->d[1], d1w);
        return sKk_04F0F8(m, r, 0);
    }

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04ED4E..0x04ED54 btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        /* 0x04F0A0 (not run in this copy, not counted here: validated in another file) */
        r->d[0] = set_word(r->d[0], d0w);
        r->d[1] = set_word(r->d[1], d1w);
        return sKk_04F0A0(m, r);
    }

    wr16(m, a2 + 0u, 0x003Au);                                     /* 0x04ED58 subq.w #$1,(a2) (0x3B -> 0x3A >= 0) */
    d0 = (uint32_t)(((int32_t)(rd32(m, a2 + 0x0Cu) - rd32(m, a2 + 4u))) >> 5); /* 0x04ED5E..0x04ED66 */
    d1 = rd32(m, a2 + 0x10u);                                      /* 0x04ED68 move.l $10(a2),d1 */
    d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 4);                    /* 0x04ED6C..0x04ED6E */
    d1 += d0;                                                      /* 0x04ED70 add.l d0,d1 */
    wr32(m, a2 + 0x10u, d1);                                       /* 0x04ED72 move.l d1,$10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x04ED76 add.l d1,$4(a2) */

    d0 = (uint32_t)(((int32_t)(rd32(m, a2 + 0x14u) - rd32(m, a2 + 8u))) >> 4); /* 0x04ED7A..0x04ED82 */
    d1 = rd32(m, a2 + 0x18u);                                      /* 0x04ED84 move.l $18(a2),d1 */
    d0 = (uint32_t)(((int32_t)(d0 - d1)) >> 4);                    /* 0x04ED88..0x04ED8A */
    d1 += d0;                                                      /* 0x04ED8C add.l d0,d1 */
    wr32(m, a2 + 0x18u, d1);                                       /* 0x04ED8E move.l d1,$18(a2) */
    wr32(m, a2 + 8u, rd32(m, a2 + 8u) + d1);                       /* 0x04ED92 add.l d1,$8(a2) */

    r->d[0] = d0;
    r->d[1] = d1;
    return sKk_04F0A0(m, r);                                       /* 0x04ED96 bra.w $4f0a0 */
}
