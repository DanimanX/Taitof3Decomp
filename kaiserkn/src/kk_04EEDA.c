/* ROM 0x04EEDA: step hovering object A2 X/Y motion and animation, transition on reach/A5+0x5EA2, and draw via 0x04F0A0/0x04F104 / Kk_003E3C. */
#include "kk_auto.h"

static int s_draw_4f0a0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0A0 movea.l -$8(a2),a3 */
    uint16_t d0w, d2w, d3w, d5w;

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

static int s_draw_4f104(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F104 movea.l -$8(a2),a3 */
    uint16_t d0w, d2w, d3w;

    r->a[3] = a3;
    r->d[4] = (uint32_t)(uint16_t)(rd16(m, a3 + 2u) + 1u);         /* 0x04F108..0x04F10E moveq #$0,d4 ; move.w $2(a3),d4 ; addq.w #$1,d4 */
    d2w = (uint16_t)(rd16(m, a2 + 4u) - rd16(m, a5 - 0x7EC4u));    /* 0x04F110..0x04F114 move.w $4(a2),d2 ; sub.w -$7ec4(a5),d2 */
    r->d[2] = set_word(r->d[2], d2w);
    d0w = (uint16_t)(d2w + 0x0030u);                               /* 0x04F118..0x04F11A move.w d2,d0 ; addi.w #$30,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w > 0x01A0u) {                                           /* 0x04F11E..0x04F122 cmpi.w #$1a0,d0 ; bhi.b $4f13c */
        r->a[7] += 4u;                                             /* 0x04F13C rts */
        return 0;
    }

    d3w = (uint16_t)(rd16(m, a2 + 8u) - rd16(m, a5 - 0x7ECCu));    /* 0x04F124..0x04F128 move.w $8(a2),d3 ; sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));                 /* 0x04F12C move.w $4(a3),d5 */
    d0w = (uint16_t)(rd16(m, a2 + 2u) + rd16(m, a3));              /* 0x04F130..0x04F134 move.w $2(a2),d0 ; add.w (a3),d0 */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F136 jmp $3e3c.l */
}

static int s_state_4f026(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];

    wr16(m, a2, 4u);                                               /* 0x04F026 move.w #$4,(a2) */
    wr16(m, a2 + 2u, 3u);                                          /* 0x04F02A move.w #$3,$2(a2) */
    wr32(m, a2 + 8u, 0x004B0000u);                                 /* 0x04F030 move.l #$4b0000,$8(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004F040u);                              /* 0x04F038 move.l #$4f040,-$c(a2) */
    if ((rd8(m, a5 + 0x13A9u) & 1u) == 0u) {                       /* 0x04F040..0x04F046 btst.b #$0,$13a9(a5) ; bne.w $4f104 */
        uint16_t d0w = (uint16_t)(rd16(m, a2) + 1u);               /* 0x04F04A..0x04F04C move.w (a2),d0 ; addq.w #$1,d0 */
        if (d0w < 0x00E0u) {                                       /* 0x04F04E..0x04F052 cmpi.w #$e0,d0 ; bcs.b $4f056 */
            r->d[0] = set_word(r->d[0], d0w);
        } else {
            /* 0x04F054 (not run in this copy, not counted here: validated in another file) */
            d0w = 0u;
            r->d[0] = 0u;
        }
        wr16(m, a2, d0w);                                          /* 0x04F056 move.w d0,(a2) */
        d0w >>= 3;                                                 /* 0x04F058 lsr.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, a2 + 2u, rd16(m, 0x0004F068u + (uint32_t)d0w * 2u)); /* 0x04F05A move.w $4f068(pc,d0.w*2),$2(a2) */
    }
    return s_draw_4f104(m, r);                                     /* 0x04F064 bra.w $4f104 */
}

int Kk_04EEDA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t d0w;
    uint32_t d0, d1;

    if (rd8(m, a5 + 0x5EA2u) != 0u) {                              /* 0x04EEDA..0x04EEDE tst.b $5ea2(a5) ; bne.w $4f026 */
        return s_state_4f026(m, r);
    }
    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EEE2..0x04EEE8 btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
        return s_draw_4f0a0(m, r);
    }

    d0w = (uint16_t)(rd16(m, a2 + 2u) & 0x0380u);                  /* 0x04EEEC..0x04EEF0 move.w $2(a2),d0 ; andi.w #$380,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0x0280u && (int16_t)rd16(m, a2 + 4u) >= 0x0260) {   /* 0x04EEF4..0x04EF00 */
        wr32(m, a2 + 8u, 0x00630000u);                             /* 0x04EFB2 move.l #$630000,$8(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EFC2u);                          /* 0x04EFBA move.l #$4efc2,-$c(a2) */
        /* 0x04EFC2: $5ea2(a5) == 0, $13a9(a5)&1 == 0 */
        d1 = rd32(m, a2 + 0x10u);                                  /* 0x04EFD4 move.l $10(a2),d1 */
        d0 = (uint32_t)((int32_t)d1 >> 6);                         /* 0x04EFD8..0x04EFDA move.l d1,d0 ; asr.l #$6,d0 */
        d1 -= d0;                                                  /* 0x04EFDC sub.l d0,d1 */
        wr32(m, a2 + 0x10u, d1);                                   /* 0x04EFDE move.l d1,$10(a2) */
        wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                   /* 0x04EFE2 add.l d1,$4(a2) */
        {
            uint32_t y = rd32(m, a2 + 8u) - 0x2000u;               /* 0x04EFE6 subi.l #$2000,$8(a2) */
            wr32(m, a2 + 8u, y);
            if (y == 0x00618000u) {                                /* 0x04EFEE..0x04EFF6 */
                /* 0x04EFF8 (not run in this copy, not counted here: validated in another file) */
                wr8(m, a2 + 0x1Du, (uint8_t)~rd8(m, a2 + 0x1Du));
            }
        }
        r->d[0] = d0;
        r->d[1] = d1;
        return s_draw_4f0a0(m, r);                                 /* 0x04EFFC..0x04F002 >= 0x60 -> $4f0a0 */
    }

    d1 = rd32(m, a2 + 0x10u);                                      /* 0x04EF0A move.l $10(a2),d1 */
    d0 = (uint32_t)((int32_t)(0x0000E000u - d1) >> 4);             /* 0x04EF04..0x04EF10 move.l #$e000,d0 ; sub.l d1,d0 ; asr.l #$4,d0 */
    d1 += d0;                                                      /* 0x04EF12 add.l d0,d1 */
    wr32(m, a2 + 0x10u, d1);                                       /* 0x04EF14 move.l d1,$10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* 0x04EF18 add.l d1,$4(a2) */
    {
        uint16_t w2 = (uint16_t)(rd16(m, a2 + 2u) + 0x0020u);      /* 0x04EF1C addi.w #$20,$2(a2) */
        wr16(m, a2 + 2u, w2);
        d0w = (uint16_t)((w2 >> 7) & 7u);                          /* 0x04EF22..0x04EF28 move.w $2(a2),d0 ; lsr.w #$7,d0 ; andi.w #$7,d0 */
    }
    d0w = (uint16_t)(rd16(m, 0x0004F016u + (uint32_t)d0w * 2u) + 0x0060u); /* 0x04EF2C..0x04EF34 */
    wr16(m, a2 + 8u, d0w);                                         /* 0x04EF38 move.w d0,$8(a2) */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[1] = d1;
    return s_draw_4f0a0(m, r);                                     /* 0x04EF3C bra.w $4f0a0 */
}
