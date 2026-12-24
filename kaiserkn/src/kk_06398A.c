/* ROM 0x06398A: update 5 motion slots (0..4) via 0x05DE70 and draw 16 HUD/portrait sprite slots via helpers 0x063A50..0x063B76 (0x05FB8A). */
#include "kk_auto.h"

/* ROM 0x05E04C: compute cos/sin velocity step from angle D0.b via Kk_06FC8E/Kk_06FC8A into $67B6/$67B2(A5). */
static int sKk_05E04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 44u;

    r->a[7] = sp;                                                  /* 0x05E04C movem.l d0-d5/a0-a4, -(a7) */
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);
    wr32(m, sp + 20u, r->d[5]);
    wr32(m, sp + 24u, r->a[0]);
    wr32(m, sp + 28u, r->a[1]);
    wr32(m, sp + 32u, r->a[2]);
    wr32(m, sp + 36u, r->a[3]);
    wr32(m, sp + 40u, r->a[4]);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x00FFu);       /* 0x05E050 andi.w #$ff, d0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (r->d[0] & 0xFFFFu);       /* 0x05E054 move.w d0, d1 */
    push_long(m, r, 0x0005E05Cu);                                  /* 0x05E056 jsr $6fc8e.l */
    if (Kk_06FC8E(m, r) < 0) {
        return -1;
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x05E05C ext.l d0 */
    r->d[0] <<= 2;                                                 /* 0x05E05E lsl.l #$2, d0 */
    wr32(m, r->a[5] + 0x67B6u, r->d[0]);                           /* 0x05E060 move.l d0, $67b6(a5) */
    r->d[0] = r->d[1];                                             /* 0x05E064 move.l d1, d0 */
    push_long(m, r, 0x0005E06Cu);                                  /* 0x05E066 jsr $6fc8a.l */
    if (Kk_06FC8A(m, r) < 0) {
        return -1;
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu);     /* 0x05E06C ext.l d0 */
    r->d[0] <<= 2;                                                 /* 0x05E06E lsl.l #$2, d0 */
    wr32(m, r->a[5] + 0x67B2u, r->d[0]);                           /* 0x05E070 move.l d0, $67b2(a5) */

    sp = r->a[7];                                                  /* 0x05E074 movem.l (a7)+, d0-d5/a0-a4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->d[5] = rd32(m, sp + 20u);
    r->a[0] = rd32(m, sp + 24u);
    r->a[1] = rd32(m, sp + 28u);
    r->a[2] = rd32(m, sp + 32u);
    r->a[3] = rd32(m, sp + 36u);
    r->a[4] = rd32(m, sp + 40u);
    r->a[7] = sp + 44u;
    r->a[7] += 4u;                                                 /* 0x05E078 rts */
    return 0;
}

/* ROM 0x05DE70: step motion path slot D0&7 (non-negative D0 path). */
static int sKk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 40u;
    uint32_t a0, a1, a2;
    uint16_t d0_w;
    uint32_t d1, d2;
    int16_t ang_delta, new_ang;

    r->a[7] = sp;                                                  /* 0x05DE70 movem.l d2-d6/a0-a4, -(a7) */
    wr32(m, sp + 0u, r->d[2]);
    wr32(m, sp + 4u, r->d[3]);
    wr32(m, sp + 8u, r->d[4]);
    wr32(m, sp + 12u, r->d[5]);
    wr32(m, sp + 16u, r->d[6]);
    wr32(m, sp + 20u, r->a[0]);
    wr32(m, sp + 24u, r->a[1]);
    wr32(m, sp + 28u, r->a[2]);
    wr32(m, sp + 32u, r->a[3]);
    wr32(m, sp + 36u, r->a[4]);

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DE74..0x05DE76 tst.l d0 ; bmi.w $5de84 */
        /* 0x05DE84 (not counted: impossible, D0 is a constant whose sign does not lead here) */
        return -1;
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[0] & 0x0007u);       /* 0x05DF26 andi.w #$7, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (((r->d[0] & 0xFFFFu) << 2) & 0xFFFFu); /* 0x05DF2A..0x05DF2C */
    a0 = rd32(m, 0x05E07Au + (uint32_t)(int32_t)(int16_t)(r->d[0] & 0xFFFFu)); /* 0x05DF2E..0x05DF32 */
    r->a[0] = a0;
    a1 = rd32(m, a0);                                              /* 0x05DF36 movea.l (a0), a1 */
    r->a[1] = a1;
    a2 = rd32(m, a1);                                              /* 0x05DF38 movea.l (a1), a2 */
    r->a[2] = a2;
    if ((int32_t)a1 < 0) {                                         /* 0x05DF3A..0x05DF3C tst.l (a0) ; bmi.w $5e03e */
        /* 0x05E03E (not run in this copy, not counted here: validated in another file) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        wr32(m, a0, rd32(m, a0) + 4u);
        goto L_05DFCE;
    }

    r->d[0] = rd8(m, a0 + 4u);                                     /* 0x05DF40..0x05DF42 */
    if ((uint8_t)r->d[0] != rd8(m, a2 + 6u)) {                     /* 0x05DF46..0x05DF4A cmp.b $6(a2), d0 ; beq.w $5df62 */
        wr8(m, a0 + 4u, (uint8_t)(rd8(m, a0 + 4u) + 1u));          /* 0x05DF4E addq.b #$1, $4(a0) */
        r->d[1] = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 0x06u); /* 0x05DF52..0x05DF58 */
        r->d[0] = 0u;                                              /* 0x05DF5C moveq #$0, d0 */
        goto L_05DE7E;
    }

    if (rd8(m, a2) == 0u) {                                        /* 0x05DF62..0x05DF64 tst.b (a2) ; beq.w $5df6c */
        wr8(m, a0 + 4u, 0u);                                       /* 0x05DF6C move.b #$0, $4(a0) */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x0Eu);   /* 0x05DF72 move.w $e(a0), d0 */
        push_long(m, r, 0x0005DF7Cu);                              /* 0x05DF76 jsr $5e04c.l */
        if (sKk_05E04C(m, r) < 0) {
            return -1;
        }
        d1 = rd32(m, a0 + 6u);                                     /* 0x05DF7C move.l $6(a0), d1 */
        d2 = rd32(m, a0 + 0x0Au);                                  /* 0x05DF80 move.l $a(a0), d2 */
        d0_w = rd16(m, a2 + 8u);                                   /* 0x05DF84 move.w $8(a2), d0 */
        for (;;) {                                                 /* 0x05DF88..0x05DF90 dbra d0, $5df88 */
            d1 += rd32(m, r->a[5] + 0x67B2u);
            d2 += rd32(m, r->a[5] + 0x67B6u);
            if (d0_w == 0u) {
                break;
            }
            d0_w--;
        }
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        r->d[1] = d1;
        r->d[2] = d2;
        wr32(m, a0 + 6u, d1);                                      /* 0x05DF94 move.l d1, $6(a0) */
        wr32(m, a0 + 0x0Au, d2);                                   /* 0x05DF98 move.l d2, $a(a0) */
        ang_delta = (int16_t)rd16(m, a2 + 0x0Au);                  /* 0x05DF9C..0x05DFA0 */
        new_ang = (int16_t)(rd16(m, a0 + 0x0Eu) + ang_delta);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)new_ang;
        if (ang_delta >= 0) {                                      /* 0x05DFA4..0x05DFC4 */
            if (new_ang >= (int16_t)rd16(m, a2 + 4u)) {
                goto L_05E018;
            }
        } else {
            if (new_ang <= (int16_t)rd16(m, a2 + 4u)) {
                goto L_05E018;
            }
        }
        wr16(m, a0 + 0x0Eu, (uint16_t)new_ang);                    /* 0x05DFC8 move.w d0, $e(a0) */
        r->d[0] = 0u;                                              /* 0x05DFCC moveq #$0, d0 */
        goto L_05DFCE;
    }

    /* 0x05DFDC..0x05E014 (not run in this copy, not counted here: validated in another file) */
    wr8(m, a0 + 4u, 0u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a0 + 0x0Eu);
    push_long(m, r, 0x0005DFECu);
    if (sKk_05E04C(m, r) < 0) {
        return -1;
    }
    d1 = rd32(m, a0 + 6u) + rd32(m, r->a[5] + 0x67B2u);
    d2 = rd32(m, a0 + 0x0Au) + rd32(m, r->a[5] + 0x67B6u);
    d0_w = rd16(m, a2 + 8u);
    for (;;) {
        d1 += rd32(m, r->a[5] + 0x67B2u);
        d2 += rd32(m, r->a[5] + 0x67B6u);
        if (d0_w == 0u) {
            break;
        }
        d0_w--;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
    r->d[1] = d1;
    r->d[2] = d2;
    wr32(m, a0 + 6u, d1);
    wr32(m, a0 + 0x0Au, d2);

L_05E018:
    /* 0x05E018..0x05DF20 */
    wr8(m, a0 + 5u, (uint8_t)(rd8(m, a0 + 5u) - 1u));
    if (rd8(m, a0 + 5u) != 0u) {
        wr16(m, a0 + 0x0Eu, rd16(m, a2 + 2u));
        r->d[0] = 0u;
        goto L_05DFCE;
    }
    a1 = rd32(m, a0) + 4u;
    wr32(m, a0, a1);
    r->a[1] = a1;
    if (rd32(m, a1) == 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;
        wr32(m, a0, rd32(m, a0) + 4u);
        goto L_05DFCE;
    }
    a1 = rd32(m, a1);
    r->a[1] = a1;
    wr8(m, a0 + 4u, rd8(m, a1 + 6u));
    wr8(m, a0 + 5u, rd8(m, a1 + 0x0Cu));
    wr16(m, a0 + 0x0Eu, rd16(m, a1 + 2u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, a1 + 2u);
    push_long(m, r, 0x0005DF04u);
    if (sKk_05E04C(m, r) < 0) {
        return -1;
    }
    d1 = rd32(m, a0 + 6u) + rd32(m, r->a[5] + 0x67B2u);
    d2 = rd32(m, a0 + 0x0Au) + rd32(m, r->a[5] + 0x67B6u);
    wr32(m, a0 + 6u, d1);
    wr32(m, a0 + 0x0Au, d2);
    r->d[1] = (d2 & 0xFFFF0000u) | ((d1 >> 16) & 0xFFFFu);
    r->d[0] = 1u;
    goto L_05DE7E;

L_05DFCE:
    r->d[1] = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 0x06u); /* 0x05DFCE..0x05DFD4 */

L_05DE7E:
    sp = r->a[7];                                                  /* 0x05DE7E movem.l (a7)+, d2-d6/a0-a4 */
    r->d[2] = rd32(m, sp + 0u);
    r->d[3] = rd32(m, sp + 4u);
    r->d[4] = rd32(m, sp + 8u);
    r->d[5] = rd32(m, sp + 12u);
    r->d[6] = rd32(m, sp + 16u);
    r->a[0] = rd32(m, sp + 20u);
    r->a[1] = rd32(m, sp + 24u);
    r->a[2] = rd32(m, sp + 28u);
    r->a[3] = rd32(m, sp + 32u);
    r->a[4] = rd32(m, sp + 36u);
    r->a[7] = sp + 40u;
    r->a[7] += 4u;                                                 /* 0x05DE82 rts */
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
        /* 0x05FC46 (not run in this copy, not counted here: validated in another file) */
        r->a[7] += 4u;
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
        if ((int8_t)rd8(m, a0 + 0x0Eu) < 0 ||                      /* 0x05FBC0..0x05FBD2 */
            rd8(m, a0 + 0x0Fu) != rd8(m, a0 + 0x0Eu)) {
            uint32_t cur = rd32(m, a0 + 6u) + 2u;                  /* 0x05FBD6 addq.l #$2,$6(a0) */
            uint8_t step = (uint8_t)(rd8(m, a0 + 0x0Fu) + 1u);     /* 0x05FBDA addq.b #$1,$f(a0) */
            wr32(m, a0 + 6u, cur);
            wr8(m, a0 + 0x0Fu, step);
            a2 = cur;                                              /* 0x05FBDE movea.l $6(a0),a2 */
            if ((int16_t)rd16(m, a2) < 0) {                        /* 0x05FBE2..0x05FBE4 */
                if ((int32_t)r->d[0] < 0) {                        /* 0x05FBE8..0x05FBEA */
                    wr32(m, a0 + 6u, cur - 2u);                    /* 0x05FBEE subq.l #$2,$6(a0) */
                    wr8(m, a0 + 0x0Fu, (uint8_t)(step - 1u));      /* 0x05FBF2 subq.b #$1,$f(a0) */
                } else {
                    /* 0x05FBFA..0x05FC06 (not run in this copy, not counted here: validated in another file) */
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));
                    wr8(m, a0 + 0x0Fu, 0u);
                }
            }
            wr16(m, a0 + 4u, 0u);                                  /* 0x05FC0A move.w #$0,$4(a0) */
        }
    }

    a2 = rd32(m, a0 + 6u);                                         /* 0x05FC10 movea.l $6(a0),a2 */
    w = (int16_t)rd16(m, a2);
    if (w != 0) {                                                  /* 0x05FC14..0x05FC16 */
        r->d[0] = set_word(r->d[0], (uint16_t)w);                  /* 0x05FC1A move.w (a2),d0 */
        r->d[2] = set_word(r->d[2], (uint16_t)(rd16(m, a1 + 2u) + rd16(m, a5 + 0x677Eu))); /* 0x05FC1C..0x05FC24 */
        r->d[3] = set_word(r->d[3], (uint16_t)(rd16(m, a1 + 4u) + rd16(m, a5 + 0x6782u))); /* 0x05FC20..0x05FC28 */
        r->d[5] = set_word(r->d[5], rd16(m, a1 + 6u));             /* 0x05FC2C move.w $6(a1),d5 */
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

static int sKk_slot(const f3mem_t *m, f3regs_t *r, uint32_t d4, uint32_t d0, uint32_t ret_addr)
{
    r->d[4] = d4;                                                  /* move.l #d4, d4 */
    r->d[0] = d0;                                                  /* move.l #d0, d0 */
    push_long(m, r, ret_addr);                                     /* jsr $5fb8a.l */
    if (sKk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;                                                 /* rts */
    return 0;
}

int Kk_06398A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0x00030000u;                                         /* 0x06398A move.l #$30000, d0 */
    push_long(m, r, 0x00063996u);                                  /* 0x063990 jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063996 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x06399A swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x06399C move.w d1, $6782(a5) */
    push_long(m, r, 0x000639A6u);                                  /* 0x0639A0 jsr $63a64.l */
    if (sKk_slot(m, r, 0x68680000u, 0x80040038u, 0x00063A76u) < 0) return -1; /* 0x063A64 */
    push_long(m, r, 0x000639ACu);                                  /* 0x0639A6 jsr $63b26.l */
    if (sKk_slot(m, r, 0x80800000u, 0x800E0049u, 0x00063B38u) < 0) return -1; /* 0x063B26 */
    push_long(m, r, 0x000639B2u);                                  /* 0x0639AC jsr $63b3a.l */
    if (sKk_slot(m, r, 0x80800000u, 0x800F004Au, 0x00063B4Cu) < 0) return -1; /* 0x063B3A */

    r->d[0] = 0x00040001u;                                         /* 0x0639B2 move.l #$40001, d0 */
    push_long(m, r, 0x000639BEu);                                  /* 0x0639B8 jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0639BE move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0639C2 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0639C4 move.w d1, $6782(a5) */
    push_long(m, r, 0x000639CEu);                                  /* 0x0639C8 jsr $63a78.l */
    if (sKk_slot(m, r, 0x68680000u, 0x80050039u, 0x00063A8Au) < 0) return -1; /* 0x063A78 */
    push_long(m, r, 0x000639D4u);                                  /* 0x0639CE jsr $63b4e.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8000004Bu, 0x00063B60u) < 0) return -1; /* 0x063B4E */
    push_long(m, r, 0x000639DAu);                                  /* 0x0639D4 jsr $63b62.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8001004Cu, 0x00063B74u) < 0) return -1; /* 0x063B62 */

    r->d[0] = 0x00050002u;                                         /* 0x0639DA move.l #$50002, d0 */
    push_long(m, r, 0x000639E6u);                                  /* 0x0639E0 jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x0639E6 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x0639EA swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x0639EC move.w d1, $6782(a5) */
    push_long(m, r, 0x000639F6u);                                  /* 0x0639F0 jsr $63ac2.l */
    if (sKk_slot(m, r, 0x50500000u, 0x80080044u, 0x00063AD4u) < 0) return -1; /* 0x063AC2 */
    push_long(m, r, 0x000639FCu);                                  /* 0x0639F6 jsr $63ad6.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800A0045u, 0x00063AE8u) < 0) return -1; /* 0x063AD6 */
    push_long(m, r, 0x00063A02u);                                  /* 0x0639FC jsr $63aa0.l */
    if (sKk_slot(m, r, 0x68680000u, 0x8007003Bu, 0x00063AB2u) < 0) return -1; /* 0x063AA0 */
    push_long(m, r, 0x00063A08u);                                  /* 0x063A02 jsr $63b76.l */
    if (sKk_slot(m, r, 0x80800000u, 0x8002004Du, 0x00063B88u) < 0) return -1; /* 0x063B76 */

    r->d[0] = 0x00060003u;                                         /* 0x063A08 move.l #$60003, d0 */
    push_long(m, r, 0x00063A14u);                                  /* 0x063A0E jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063A14 move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x063A18 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x063A1A move.w d1, $6782(a5) */
    push_long(m, r, 0x00063A24u);                                  /* 0x063A1E jsr $63aea.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800B0046u, 0x00063AFCu) < 0) return -1; /* 0x063AEA */
    push_long(m, r, 0x00063A2Au);                                  /* 0x063A24 jsr $63afe.l */
    if (sKk_slot(m, r, 0x50500000u, 0x800C0047u, 0x00063B10u) < 0) return -1; /* 0x063AFE */
    push_long(m, r, 0x00063A30u);                                  /* 0x063A2A jsr $63a8c.l */
    if (sKk_slot(m, r, 0x68680000u, 0x8006003Au, 0x00063A9Eu) < 0) return -1; /* 0x063A8C */

    r->d[0] = 0x000A0004u;                                         /* 0x063A30 move.l #$a0004, d0 */
    push_long(m, r, 0x00063A3Cu);                                  /* 0x063A36 jsr $5de70.l */
    if (sKk_05DE70(m, r) < 0) return -1;
    wr16(m, a5 + 0x677Eu, (uint16_t)r->d[1]);                      /* 0x063A3C move.w d1, $677e(a5) */
    r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16);                   /* 0x063A40 swap d1 */
    wr16(m, a5 + 0x6782u, (uint16_t)r->d[1]);                      /* 0x063A42 move.w d1, $6782(a5) */
    push_long(m, r, 0x00063A4Au);                                  /* 0x063A46 jsr $63a50(pc) */
    if (sKk_slot(m, r, 0x68680000u, 0x80030037u, 0x00063A62u) < 0) return -1; /* 0x063A50 */
    push_long(m, r, 0x00063A4Eu);                                  /* 0x063A4A jsr $63b12(pc) */
    if (sKk_slot(m, r, 0x50500000u, 0x800D0048u, 0x00063B24u) < 0) return -1; /* 0x063B12 */

    r->a[7] += 4u;                                                 /* 0x063A4E rts */
    return 0;
}
