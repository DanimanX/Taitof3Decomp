/* ROM 0x0673E4: spawn and step one of three random foreground effects via PRNG 0x001FF4, motion helper 0x05DE70, and sprite anim 0x05FB48/0x05FB8A. */
#include "kk_auto.h"

/* ROM 0x001FF4: advance 16-bit PRNG state at A5-0x1E40 twice (high and low words of D0). */
static void sKk_001FF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00001FF8u);                                  /* 0x001FF4 jsr $1ffa(pc) */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);                   /* 0x001FF8 swap d0 */
    d0w = rd16(m, a5 - 0x1E40u);                                   /* 0x001FFA move.w -$1e40(a5), d0 */
    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2, d0 */
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->d[0] = set_word(r->d[0], d0w);
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

/* ROM 0x05DE70: initialize or step scripted motion slot using Kk_05E04C. */
static int sKk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t save_sp = r->a[7];
    uint32_t d2_s = r->d[2], d3_s = r->d[3], d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6];
    uint32_t a0_s = r->a[0], a1_s = r->a[1], a2_s = r->a[2], a3_s = r->a[3], a4_s = r->a[4];
    uint32_t a0, a1, a2;

    /* 0x05DE70 movem.l d2-d6/a0-a4, -(a7) */
    push_long(m, r, a4_s);
    push_long(m, r, a3_s);
    push_long(m, r, a2_s);
    push_long(m, r, a1_s);
    push_long(m, r, a0_s);
    push_long(m, r, d6_s);
    push_long(m, r, d5_s);
    push_long(m, r, d4_s);
    push_long(m, r, d3_s);
    push_long(m, r, d2_s);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DE74..0x05DE76 tst.l d0 ; bmi.w $5de84 */
        uint16_t slot = (uint16_t)((r->d[0] & 0x000Fu) << 2);      /* 0x05DE84..0x05DE8A */
        a0 = rd32(m, 0x0005E07Au + slot);                          /* 0x05DE8C..0x05DE90 */
        r->d[0] = (r->d[0] >> 16) | (r->d[0] << 16);               /* 0x05DE94 swap d0 */
        uint16_t scr = (uint16_t)((r->d[0] & 0x00FFu) << 2);       /* 0x05DE96..0x05DE9C */
        a1 = rd32(m, 0x0005E0BAu + scr);                           /* 0x05DE9E..0x05DEA2 */
        wr32(m, a0, a1);                                           /* 0x05DEA6 move.l a1, (a0) */
        wr32(m, a0 + 6u, 0u);                                      /* 0x05DEA8 move.l #$0, $6(a0) */
        wr32(m, a0 + 0x0Au, 0u);                                   /* 0x05DEB0 move.l #$0, $a(a0) */
        a1 = rd32(m, a1);                                          /* 0x05DEB8 movea.l (a1), a1 */
        wr8(m, a0 + 4u, rd8(m, a1 + 6u));                          /* 0x05DEBA move.b $6(a1), $4(a0) */
        wr8(m, a0 + 5u, rd8(m, a1 + 0x0Cu));                       /* 0x05DEC0 move.b $c(a1), $5(a0) */
        wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u));                     /* 0x05DEC6 move.w $2(a1), $e(a0) */
        r->d[0] = set_word(r->d[0], rd16(m, a1 + 2u));             /* 0x05DECC move.w $2(a1), d0 */
        r->a[0] = a0;
        r->a[1] = a1;
        push_long(m, r, 0x0005DED6u);                              /* 0x05DED0 jsr $5e04c.l */
        if (Kk_05E04C(m, r) < 0) {
            return -1;
        }
        wr32(m, a0 + 6u, rd32(m, a5 + 0x67B2u));                   /* 0x05DED6 move.l $67b2(a5), $6(a0) */
        wr32(m, a0 + 0x0Au, rd32(m, a5 + 0x67B6u));                /* 0x05DEDC move.l $67b6(a5), $a(a0) */
        goto L_05DE7E;
    }

    {
        uint16_t slot = (uint16_t)((r->d[0] & 0x0007u) << 2);      /* 0x05DF26..0x05DF2C */
        a0 = rd32(m, 0x0005E07Au + slot);                          /* 0x05DF2E..0x05DF32 */
        a1 = rd32(m, a0);                                          /* 0x05DF36 movea.l (a0), a1 */
        a2 = rd32(m, a1);                                          /* 0x05DF38 movea.l (a1), a2 */
        r->a[0] = a0;
        r->a[1] = a1;
        r->a[2] = a2;
        if ((int32_t)rd32(m, a0) < 0) {                            /* 0x05DF3A..0x05DF3C tst.l (a0) ; bmi.w $5e03e */
            goto L_05E03E;
        }
        r->d[0] = 0u;                                              /* 0x05DF40 moveq #$0, d0 */
        if (rd8(m, a0 + 4u) != rd8(m, a2 + 6u)) {                  /* 0x05DF42..0x05DF4A */
            wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) + 1u));      /* 0x05DF4E addq.b #$1, $4(a0) */
            r->d[1] = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 6u); /* 0x05DF52..0x05DF58 */
            goto L_05DE7E;                                         /* 0x05DF5C..0x05DF5E moveq #$0, d0 ; bra.w $5de7e */
        }
        if (rd8(m, a2) == 0u) {                                    /* 0x05DF62..0x05DF64 */
            wr8(m, a0 + 4u, 0u);                                   /* 0x05DF6C */
            r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Eu));      /* 0x05DF72 */
            push_long(m, r, 0x0005DF7Cu);                          /* 0x05DF76 jsr $5e04c.l */
            if (Kk_05E04C(m, r) < 0) {
                return -1;
            }
            uint32_t d1 = rd32(m, a0 + 6u);                        /* 0x05DF7C */
            uint32_t d2 = rd32(m, a0 + 0x0Au);                     /* 0x05DF80 */
            uint16_t cnt = rd16(m, a2 + 8u);                       /* 0x05DF84 */
            do {
                d1 += rd32(m, a5 + 0x67B2u);                       /* 0x05DF88 */
                d2 += rd32(m, a5 + 0x67B6u);                       /* 0x05DF8C */
            } while (cnt-- != 0u);                                 /* 0x05DF90 dbra d0, $5df88 */
            wr32(m, a0 + 6u, d1);                                  /* 0x05DF94 */
            wr32(m, a0 + 0x0Au, d2);                               /* 0x05DF98 */
            int16_t step = (int16_t)rd16(m, a2 + 0x0Au);           /* 0x05DF9C..0x05DFA4 */
            int16_t next = (int16_t)(rd16(m, a0 + 0x0Eu) + (uint16_t)step);
            if (step >= 0 ? next >= (int16_t)rd16(m, a2 + 4u)
                          : next <= (int16_t)rd16(m, a2 + 4u)) {
                goto L_05E018;
            }
            wr16(m, a0 + 0x0Eu, (uint16_t)next);                   /* 0x05DFC8 */
            r->d[0] = 0u;                                          /* 0x05DFCC */
            goto L_05DFCE;
        }
        wr8(m, a0 + 4u, 0u);                                       /* 0x05DFDC */
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Eu));          /* 0x05DFE2 */
        push_long(m, r, 0x0005DFECu);                              /* 0x05DFE6 jsr $5e04c.l */
        if (Kk_05E04C(m, r) < 0) {
            return -1;
        }
        uint32_t d1 = rd32(m, a0 + 6u) + rd32(m, a5 + 0x67B2u);    /* 0x05DFEC..0x05DFF4 */
        uint32_t d2 = rd32(m, a0 + 0x0Au) + rd32(m, a5 + 0x67B6u); /* 0x05DFF0..0x05DFF8 */
        uint16_t cnt = rd16(m, a2 + 8u);                           /* 0x05DFFC */
        do {
            d1 += rd32(m, a5 + 0x67B2u);                           /* 0x05E000 */
            d2 += rd32(m, a5 + 0x67B6u);                           /* 0x05E004 */
        } while (cnt-- != 0u);                                     /* 0x05E008 dbra d0, $5e000 */
        wr32(m, a0 + 6u, d1);                                      /* 0x05E00C */
        wr32(m, a0 + 0x0Au, d2);                                   /* 0x05E010 */
    }

L_05E018:
    /* 0x05E018 (no capture reaches it yet, not counted) */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));              /* 0x05E018 */
    if (rd8(m, a0 + 5u) != 0u) {                                   /* 0x05E01C..0x05E020 */
        wr16(m, a0 + 0x0Eu, rd16(m, a2 + 2u));                     /* 0x05E024 */
        r->d[0] = 0u;                                              /* 0x05E02A */
        goto L_05DFCE;
    }
    wr32(m, a0, rd32(m, a0) + 4u);                                 /* 0x05E030 */
    a1 = rd32(m, a0);                                              /* 0x05E032 */
    if (rd32(m, a1) == 0u) {                                       /* 0x05E034..0x05E036 */
        goto L_05E03E;
    }
    a1 = rd32(m, a1);                                              /* 0x05DEE6 */
    wr8(m, a0 + 4u, rd8(m, a1 + 6u));                              /* 0x05DEE8 */
    wr8(m, a0 + 5u, rd8(m, a1 + 0x0Cu));                           /* 0x05DEEE */
    wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u));                         /* 0x05DEF4 */
    r->d[0] = set_word(r->d[0], rd16(m, a1 + 2u));                 /* 0x05DEFA */
    r->a[1] = a1;
    push_long(m, r, 0x0005DF04u);                                  /* 0x05DEFE jsr $5e04c.l */
    if (Kk_05E04C(m, r) < 0) {
        return -1;
    }
    {
        uint32_t d0 = rd32(m, a0 + 6u) + rd32(m, a5 + 0x67B2u);    /* 0x05DF04..0x05DF0C */
        uint32_t d1 = rd32(m, a0 + 0x0Au) + rd32(m, a5 + 0x67B6u); /* 0x05DF08..0x05DF10 */
        wr32(m, a0 + 6u, d0);                                      /* 0x05DF14 */
        wr32(m, a0 + 0x0Au, d1);                                   /* 0x05DF18 */
        d0 = (d0 >> 16) | (d0 << 16);                              /* 0x05DF1C */
        r->d[1] = set_word(d1, (uint16_t)d0);                      /* 0x05DF1E */
        r->d[0] = 1u;                                              /* 0x05DF20 */
    }
    goto L_05DE7E;

L_05E03E:
    /* 0x05E03E (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], 0xFFFFu);                          /* 0x05E03E */
    wr32(m, a0, rd32(m, a0) - 0xFFFFFFFCu);                        /* 0x05E042 subi.l #$fffffffc, (a0) */
L_05DFCE:
    r->d[1] = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 6u); /* 0x05DFCE..0x05DFD4 */
L_05DE7E:
    /* 0x05DE7E movem.l (a7)+, d2-d6/a0-a4 */
    r->d[2] = d2_s;
    r->d[3] = d3_s;
    r->d[4] = d4_s;
    r->d[5] = d5_s;
    r->d[6] = d6_s;
    r->a[0] = a0_s;
    r->a[1] = a1_s;
    r->a[2] = a2_s;
    r->a[3] = a3_s;
    r->a[4] = a4_s;
    r->a[7] = save_sp + 4u;                                        /* 0x05DE82 rts */
    return 0;
}

/* ROM 0x05FB8A: advance and draw animated UI/HUD sprite slot indexed by D0[23:16]. */
static int sKk_05FB8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp, a0, a1, a2;
    uint16_t d1w, d2w;
    int16_t w;

    if (rd8(m, a5 + 0x67C2u) == 0x44u) {                           /* 0x05FB8A..0x05FB90 cmpi.b #$44,$67c2(a5) ; beq.w $5fc46 */
        r->a[7] += 4u;                                             /* 0x05FC46 rts */
        return 0;
    }

    sp = r->a[7] - 52u;                                            /* 0x05FB94 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->d[6]);
    wr32(m, sp + 28u, r->d[7]);
    wr32(m, sp + 32u, r->a[0]);
    wr32(m, sp + 36u, r->a[1]);
    wr32(m, sp + 40u, r->a[2]);
    wr32(m, sp + 44u, r->a[3]);
    wr32(m, sp + 48u, r->a[4]);

    d2w = (uint16_t)(((r->d[0] >> 16) & 0xFFu) * 4u);              /* 0x05FB98..0x05FBA2 */
    a0 = rd32(m, 0x0005F884u + (uint32_t)(int32_t)(int16_t)d2w);   /* 0x05FBA4..0x05FBAA */
    r->a[0] = a0;
    wr8(m, a0 + 0x0Eu, (uint8_t)r->d[1]);                          /* 0x05FBAC move.b d1,$e(a0) */
    d1w = rd16(m, a0 + 4u);                                        /* 0x05FBB0 move.w $4(a0),d1 */
    a1 = rd32(m, a0);                                              /* 0x05FBB4 movea.l (a0),a1 */
    r->a[1] = a1;

    if ((int16_t)d1w >= (int16_t)rd16(m, a1)) {                    /* 0x05FBB6..0x05FBBC */
        /* 0x05FBC0 (no capture reaches it yet, not counted) */
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;
            if ((int16_t)rd16(m, a2) < 0) {
                if ((int32_t)r->d[0] < 0) {
                    wr32(m, a0 + 6u, cur - 2u);
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));
                } else {
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C */
        push_long(m, r, r->a[0]);                                  /* 0x05FC30 movem.l a0,-(a7) */
        push_long(m, r, 0x0005FC3Au);                              /* 0x05FC34 jsr $3e3c.l */
        if (Kk_003E3C(m, r) < 0) {
            return -1;
        }
        a0 = rd32(m, r->a[7]);                                     /* 0x05FC3A movem.l (a7)+,a0 */
        r->a[7] += 4u;
    }

    wr16(m, a0 + 4u, (uint16_t)(rd16(m, a0 + 4u) + 1u));           /* 0x05FC3E addq.w #$1,$4(a0) */

    sp = r->a[7];                                                  /* 0x05FC42 movem.l (a7)+,d0-d7/a0-a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->d[6] = rd32(m, sp + 24u);
    r->d[7] = rd32(m, sp + 28u);
    r->a[0] = rd32(m, sp + 32u);
    r->a[1] = rd32(m, sp + 36u);
    r->a[2] = rd32(m, sp + 40u);
    r->a[3] = rd32(m, sp + 44u);
    r->a[4] = rd32(m, sp + 48u);
    r->a[7] = sp + 52u;
    r->a[7] += 4u;                                                 /* 0x05FC46 rts */
    return 0;
}

int Kk_0673E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x0674F6u) {
        goto L_0674F6;
    }

L_0673E4:
    push_long(m, r, 0x000673EAu);                                  /* 0x0673E4 jsr $1ff4.l */
    sKk_001FF4(m, r);
    {
        uint16_t d0w = (uint16_t)(r->d[0] & 0x0003u);              /* 0x0673EA andi.w #$3, d0 */
        d0w = (uint16_t)(d0w << 2);                                /* 0x0673EE..0x0673F0 add.w d0, d0 ; add.w d0, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        r->a[0] = rd32(m, 0x000673D4u + d0w);                      /* 0x0673F2 movea.l $673d4(pc, d0.w), a0 */
    }
    switch (r->a[0]) {                                             /* 0x0673F6 jmp (a0) */
    case 0x000673F8u:
        r->d[0] = 0xFF0D0001u;                                     /* 0x0673F8 */
        push_long(m, r, 0x00067404u);                              /* 0x0673FE jsr $5de70.l */
        if (sKk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0001005Eu;                                     /* 0x067404 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x06740A */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06740E */
        push_long(m, r, 0x00067418u);                              /* 0x067412 jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000D0001u;                                     /* 0x067418..0x06741E */
        r->d[7] = 0x0001005Eu;                                     /* 0x067424 */
        r->d[4] = 0x40400001u;                                     /* 0x06742A */
        goto L_0674A8;                                             /* 0x067430 */

    case 0x00067434u:
        r->d[0] = 0xFF0E0002u;                                     /* 0x067434 */
        push_long(m, r, 0x00067440u);                              /* 0x06743A jsr $5de70.l */
        if (sKk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x0002005Fu;                                     /* 0x067440 */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067446 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x06744A */
        push_long(m, r, 0x00067454u);                              /* 0x06744E jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000E0002u;                                     /* 0x067454..0x06745A */
        r->d[7] = 0x0002005Fu;                                     /* 0x067460 */
        r->d[4] = 0x06000001u;                                     /* 0x067466 */
        goto L_0674A8;                                             /* 0x06746C */

    case 0x00067470u:
        r->d[0] = 0xFF0F0003u;                                     /* 0x067470 */
        push_long(m, r, 0x0006747Cu);                              /* 0x067476 jsr $5de70.l */
        if (sKk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[0] = 0x00030060u;                                     /* 0x06747C */
        r->d[4] = set_word(r->d[4], 0x0000u);                      /* 0x067482 */
        r->d[1] = set_word(r->d[1], 0xFFFFu);                      /* 0x067486 */
        push_long(m, r, 0x00067490u);                              /* 0x06748A jsr $5fb48.l */
        if (Kk_05FB48(m, r) < 0) {
            return -1;
        }
        r->d[6] = 0x000F0003u;                                     /* 0x067490..0x067496 */
        r->d[7] = 0x00030060u;                                     /* 0x06749C */
        r->d[4] = 0x80800001u;                                     /* 0x0674A2 */
        goto L_0674A8;

    default:
        return -1;
    }

L_0674F6:
    /* 0x0674F6 (no capture reaches it yet, not counted) */
    r->a[7] += 2u;                                                 /* 0x0674F6 addq.l #$2, a7 */
L_0674A8:
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674A8 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        r->d[0] = r->d[6];                                         /* 0x0674AC move.l d6, d0 */
        push_long(m, r, 0x000674B4u);                              /* 0x0674AE jsr $5de70.l */
        if (sKk_05DE70(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674B4 movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    if ((int32_t)r->d[1] > 0x00D00000) {                           /* 0x0674B8..0x0674BE cmpi.l #$d00000, d1 ; bgt.b $674fc */
        goto L_0673E4;                                             /* 0x0674FC bra.w $673e4 */
    }
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0674C0 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0674C4 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0674C6 move.w d1, $6782(a5) */
    r->d[0] = r->d[7];                                             /* 0x0674CA move.l d7, d0 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0674CC move.b #$ff, d1 */
    {
        uint32_t d4_s = r->d[4], d5_s = r->d[5], d6_s = r->d[6], d7_s = r->d[7];
        push_long(m, r, d7_s);                                     /* 0x0674D0 movem.l d4-d7, -(a7) */
        push_long(m, r, d6_s);
        push_long(m, r, d5_s);
        push_long(m, r, d4_s);
        push_long(m, r, 0x000674DAu);                              /* 0x0674D4 jsr $5fb8a.l */
        if (sKk_05FB8A(m, r) < 0) {
            return -1;
        }
        r->d[4] = d4_s;                                            /* 0x0674DA movem.l (a7)+, d4-d7 */
        r->d[5] = d5_s;
        r->d[6] = d6_s;
        r->d[7] = d7_s;
        r->a[7] += 16u;
    }
    wr32(m, a5 + 0x677Eu, 0u);                                     /* 0x0674DE move.l #$0, $677e(a5) */
    wr32(m, a5 + 0x6782u, 0u);                                     /* 0x0674E6 move.l #$0, $6782(a5) */
    push_word(m, r, 1u);                                           /* 0x0674EE move.w #$1, -(a7) */
    push_long(m, r, 0x000674F6u);                                  /* 0x0674F2 jsr $a86.w */
    r->pc = 0x000A86u;
    return 0;
}
