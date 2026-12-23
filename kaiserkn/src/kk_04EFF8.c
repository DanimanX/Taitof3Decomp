/* ROM 0x04EFF8: flip direction flag A2+0x1D, draw if A2+8.w >= 0x60, else reset phase A2+2 and step stage object patrol (0x04EECE/0x04EF40). */
#include "kk_auto.h"

static int draw_04F0A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t a3 = rd32(m, a2 - 8u);                                /* 0x04F0A0 movea.l -$8(a2),a3 */
    uint16_t d2w, d0w, d3w;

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
    if ((int16_t)d3w < 0x0060) {                                   /* 0x04F0BC..0x04F0C0 cmpi.w #$60,d3 ; bge.b $4f0c6 */
        /* 0x04F0C2 (not run in this copy, not counted here: validated in another file) */
        d3w = 0x0060u;
    }
    d3w = (uint16_t)(d3w - rd16(m, a5 - 0x7ECCu));                 /* 0x04F0C6 sub.w -$7ecc(a5),d3 */
    r->d[3] = set_word(r->d[3], d3w);
    r->d[4] = (uint32_t)rd16(m, a3 + 2u);                          /* 0x04F0CA..0x04F0CC moveq #$0,d4 ; move.w $2(a3),d4 */
    r->d[5] = set_word(r->d[5], rd16(m, a3 + 4u));                 /* 0x04F0D0 move.w $4(a3),d5 */
    if (rd8(m, a2 + 0x1Du) != 0u) {                                /* 0x04F0D4..0x04F0D8 tst.b $1d(a2) ; beq.b $4f0de */
        r->d[5] ^= 0x0100u;                                        /* 0x04F0DA bchg.b #$8,d5 */
    }
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 8) & 3u);                /* 0x04F0DE..0x04F0E4 */
    d0w = (uint16_t)(rd16(m, 0x0004ECB6u + (uint32_t)d0w * 2u) + rd16(m, a3)); /* 0x04F0E8..0x04F0EE */
    r->d[0] = set_word(r->d[0], d0w);
    return Kk_003E3C(m, r);                                        /* 0x04F0F0 jmp $3e3c.l */
}

static int patrol_step(const f3mem_t *m, f3regs_t *r, int dir_neg)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;
    uint16_t d0w;

    if (!dir_neg) {
        wr8(m, a2 + 0x1Du, 0u);                                    /* 0x04EECE sf.b $1d(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EEDAu);                          /* 0x04EED2 move.l #$4eeda,-$c(a2) */
        if (rd8(m, a5 + 0x5EA2u) != 0u) {                          /* 0x04EEDA..0x04EEDE tst.b $5ea2(a5) ; bne.w $4f026 */
            wr16(m, a2, 4u);                                       /* 0x04F026 move.w #$4,(a2) */
            wr16(m, a2 + 2u, 3u);                                  /* 0x04F02A move.w #$3,$2(a2) */
            wr32(m, a2 + 8u, 0x004B0000u);                         /* 0x04F030 move.l #$4b0000,$8(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004F040u);                      /* 0x04F038 move.l #$4f040,-$c(a2) */
            return Kk_04F040(m, r);                                /* 0x04F040 */
        }
        if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                   /* 0x04EEE2..0x04EEE8 btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
            /* 0x04EEE2 taken (not run in this copy, not counted here: validated in another file) */
            return draw_04F0A0(m, r);
        }
        d0w = rd16(m, a2 + 2u) & 0x0380u;                          /* 0x04EEEC..0x04EEF0 move.w $2(a2),d0 ; andi.w #$380,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0x0280u && (int16_t)rd16(m, a2 + 4u) >= 0x0260) { /* 0x04EEF4..0x04EF00 */
            return -1;                                             /* impossible: 0x04F006 has just cleared $2(a2) */
        }
        d0 = 0x0000E000u;                                          /* 0x04EF04 move.l #$e000,d0 */
    } else {
        wr8(m, a2 + 0x1Du, 0xFFu);                                 /* 0x04EF40 st.b $1d(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EF4Cu);                          /* 0x04EF44 move.l #$4ef4c,-$c(a2) */
        if (rd8(m, a5 + 0x5EA2u) != 0u) {                          /* 0x04EF4C..0x04EF50 tst.b $5ea2(a5) ; bne.w $4f026 */
            wr16(m, a2, 4u);                                       /* 0x04F026 move.w #$4,(a2) */
            wr16(m, a2 + 2u, 3u);                                  /* 0x04F02A move.w #$3,$2(a2) */
            wr32(m, a2 + 8u, 0x004B0000u);                         /* 0x04F030 move.l #$4b0000,$8(a2) */
            wr32(m, a2 - 0x0Cu, 0x0004F040u);                      /* 0x04F038 move.l #$4f040,-$c(a2) */
            return Kk_04F040(m, r);                                /* 0x04F040 */
        }
        if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                   /* 0x04EF54..0x04EF5A btst.b #$0,$13a9(a5) ; bne.w $4f0a0 */
            /* 0x04EF54 taken (not run in this copy, not counted here: validated in another file) */
            return draw_04F0A0(m, r);
        }
        d0w = rd16(m, a2 + 2u) & 0x0380u;                          /* 0x04EF5E..0x04EF62 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0x0280u && (int16_t)rd16(m, a2 + 4u) <= 0x01C0) { /* 0x04EF66..0x04EF72 */
            return -1;                                             /* impossible: 0x04F006 has just cleared $2(a2) */
        }
        d0 = 0xFFFF2000u;                                          /* 0x04EF76 move.l #$ffff2000,d0 */
    }

    d1 = rd32(m, a2 + 0x10u);                                      /* 0x04EF0A / 0x04EF7C move.l $10(a2),d1 */
    d0 = (uint32_t)((int32_t)(d0 - d1) >> 4);                      /* sub.l d1,d0 ; asr.l #$4,d0 */
    d1 += d0;                                                      /* add.l d0,d1 */
    wr32(m, a2 + 0x10u, d1);                                       /* move.l d1,$10(a2) */
    wr32(m, a2 + 4u, rd32(m, a2 + 4u) + d1);                       /* add.l d1,$4(a2) */
    r->d[1] = d1;

    wr16(m, a2 + 2u, (uint16_t)(rd16(m, a2 + 2u) + 0x0020u));      /* 0x04EF1C / 0x04EF8E addi.w #$20,$2(a2) */
    d0w = (uint16_t)((rd16(m, a2 + 2u) >> 7) & 7u);                /* lsr.w #$7,d0 ; andi.w #$7,d0 */
    d0w = (uint16_t)(rd16(m, 0x0004F016u + (uint32_t)d0w * 2u) + 0x0060u); /* move.w $4f016(pc,d0.w*2),d0 ; addi.w #$60,d0 */
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    wr16(m, a2 + 8u, d0w);                                         /* move.w d0,$8(a2) */
    return draw_04F0A0(m, r);                                      /* bra.w $4f0a0 */
}

/* DATA 0x04F016-0x04F025: table of 8 words read by 0x04EF9E move.w $4f016(pc,d0.w*2),d0, d0 = 0..7 */
int Kk_04EFF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x1Du, (uint8_t)~rd8(m, a2 + 0x1Du));              /* 0x04EFF8 not.b $1d(a2) */
    if ((int16_t)rd16(m, a2 + 8u) >= 0x0060) {                     /* 0x04EFFC..0x04F002 cmpi.w #$60,$8(a2) ; bge.w $4f0a0 */
        return draw_04F0A0(m, r);
    }

    wr16(m, a2 + 2u, 0u);                                          /* 0x04F006 clr.w $2(a2) */
    if (rd8(m, a2 + 0x1Du) == 0u) {                                /* 0x04F00A..0x04F00E tst.b $1d(a2) ; beq.w $4eece */
        return patrol_step(m, r, 0);
    }
    return patrol_step(m, r, 1);                                   /* 0x04F012 bra.w $4ef40 */
}
