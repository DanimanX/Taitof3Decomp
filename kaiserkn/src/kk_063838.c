/* ROM 0x063838: advance four motion slots (0x05DE70) and twelve UI sprite animation slots (0x05FB8A via 0x0638E2..0x06397C). */
#include "kk_auto.h"

/* ROM 0x05E04C: compute velocity step (A5+0x67B2, A5+0x67B6) = (cos(D0)*4, sin(D0)*4). */
static void sKk_05E04C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 44u;                                   /* 0x05E04C movem.l d0-d5/a0-a4,-(a7) */
    r->a[7] = sp;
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

    uint16_t d0w = (uint16_t)(r->d[0] & 0x00FFu);                  /* 0x05E050 andi.w #$ff,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d0w);                              /* 0x05E054 move.w d0,d1 */
    push_long(m, r, 0x0005E05Cu);                                  /* 0x05E056 jsr $6fc8e.l */
    Kk_06FC8E(m, r);
    int32_t sv = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);            /* 0x05E05C ext.l d0 */
    sv = (int32_t)((uint32_t)sv << 2);                             /* 0x05E05E lsl.l #$2,d0 */
    wr32(m, a5 + 0x67B6u, (uint32_t)sv);                           /* 0x05E060 move.l d0,$67b6(a5) */

    r->d[0] = r->d[1];                                             /* 0x05E064 move.l d1,d0 */
    push_long(m, r, 0x0005E06Cu);                                  /* 0x05E066 jsr $6fc8a.l */
    Kk_06FC8A(m, r);
    int32_t cv = (int32_t)(int16_t)(r->d[0] & 0xFFFFu);            /* 0x05E06C ext.l d0 */
    cv = (int32_t)((uint32_t)cv << 2);                             /* 0x05E06E lsl.l #$2,d0 */
    wr32(m, a5 + 0x67B2u, (uint32_t)cv);                           /* 0x05E070 move.l d0,$67b2(a5) */

    sp = r->a[7];                                                  /* 0x05E074 movem.l (a7)+,d0-d5/a0-a4 */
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
}

/* ROM 0x05DE70 / 0x05DF26: step motion slot D0&7 from table 0x05E07A; returns position in D1. */
static int sKk_05DE70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7] - 40u;                                   /* 0x05DE70 movem.l d2-d6/a0-a4,-(a7) */
    r->a[7] = sp;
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

    if ((int32_t)r->d[0] < 0) {                                    /* 0x05DE74..0x05DE76 */
        /* 0x05DE84 (no capture reaches it yet, not counted) */
        return -1;
    }

    uint16_t slot = (uint16_t)((r->d[0] & 7u) << 2);               /* 0x05DF26..0x05DF2C */
    uint32_t a0 = rd32(m, 0x0005E07Au + slot);                     /* 0x05DF2E..0x05DF32 */
    r->a[0] = a0;
    uint32_t a1 = rd32(m, a0);                                     /* 0x05DF36 */
    r->a[1] = a1;
    uint32_t a2 = rd32(m, a1);                                     /* 0x05DF38 */
    r->a[2] = a2;

    if ((int32_t)rd32(m, a0) < 0) {                                /* 0x05DF3A..0x05DF3C */
        /* 0x05E03E (no capture reaches it yet, not counted) */
        return -1;
    }

    r->d[0] = 0u;                                                  /* 0x05DF40 moveq #$0,d0 */
    uint8_t cnt = rd8(m, a0 + 4u);                                 /* 0x05DF42 move.b $4(a0),d0 */
    if (cnt != rd8(m, a2 + 6u)) {                                  /* 0x05DF46..0x05DF4A */
        /* 0x05DF4E (no capture reaches it yet, not counted) */
        wr8(m, a0 + 4u, (uint8_t)(cnt + 1u));
        r->d[0] = 0u;
    } else if (rd8(m, a2) == 0u) {                                 /* 0x05DF62..0x05DF64 */
        /* 0x05DF6C */
        wr8(m, a0 + 4u, 0u);                                       /* 0x05DF6C */
        r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0Eu));          /* 0x05DF72 */
        push_long(m, r, 0x0005DF7Cu);                              /* 0x05DF76 jsr $5e04c.l */
        sKk_05E04C(m, r);
        uint32_t d1 = rd32(m, a0 + 6u);                            /* 0x05DF7C */
        uint32_t d2 = rd32(m, a0 + 0x0Au);                         /* 0x05DF80 */
        uint16_t d0w = rd16(m, a2 + 8u);                           /* 0x05DF84 */
        uint32_t vx = rd32(m, a5 + 0x67B2u);
        uint32_t vy = rd32(m, a5 + 0x67B6u);
        do {                                                       /* 0x05DF88..0x05DF90 */
            d1 += vx;
            d2 += vy;
            d0w = (uint16_t)(d0w - 1u);
        } while (d0w != 0xFFFFu);
        wr32(m, a0 + 6u, d1);                                      /* 0x05DF94 */
        wr32(m, a0 + 0x0Au, d2);                                   /* 0x05DF98 */

        int16_t ang = (int16_t)rd16(m, a0 + 0x0Eu);                /* 0x05DF9C */
        int16_t step = (int16_t)rd16(m, a2 + 0x0Au);               /* 0x05DFA0 */
        int16_t next = (int16_t)(ang + step);
        int16_t lim = (int16_t)rd16(m, a2 + 4u);
        int hit = (step >= 0) ? (next >= lim) : (next <= lim);     /* 0x05DFA4..0x05DFC0 */
        if (hit) {
            /* 0x05E018 */
            uint8_t rep = (uint8_t)(rd8(m, a0 + 5u) - 1u);         /* 0x05E018 */
            wr8(m, a0 + 5u, rep);
            if (rep == 0u) {                                       /* 0x05E01C..0x05E020 */
                /* 0x05E030 (no capture reaches it yet, not counted) */
                return -1;
            }
            wr16(m, a0 + 0x0Eu, rd16(m, a2 + 2u));                 /* 0x05E024 */
        } else {
            wr16(m, a0 + 0x0Eu, (uint16_t)next);                   /* 0x05DFC8 */
        }
        r->d[0] = 0u;                                              /* 0x05DFCC/0x05E02A */
    } else {
        /* 0x05DFDC (no capture reaches it yet, not counted) */
        return -1;
    }

    /* 0x05DFCE */
    uint32_t res = ((uint32_t)rd16(m, a0 + 0x0Au) << 16) | rd16(m, a0 + 6u);
    r->d[1] = res;

    sp = r->a[7];                                                  /* 0x05DE7E movem.l (a7)+,d2-d6/a0-a4 */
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
                    wr32(m, a0 + 6u, rd32(m, a0 + 0x0Au));         /* 0x05FBFA */
                    wr8(m, a0 + 0x0Fu, 0u);                        /* 0x05FC00 */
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

static int sKk_wrap_5fb8a(const f3mem_t *m, f3regs_t *r, uint32_t ret_caller,
                          uint32_t val_d0, uint32_t ret_5fb8a)
{
    push_long(m, r, ret_caller);
    r->d[0] = val_d0;
    push_long(m, r, ret_5fb8a);
    if (sKk_05FB8A(m, r) < 0) {
        return -1;
    }
    r->a[7] += 4u;
    return 0;
}

static int sKk_step_slot(const f3mem_t *m, f3regs_t *r, uint32_t slot_d0, uint32_t ret_pc)
{
    uint32_t a5 = r->a[5];
    r->d[0] = slot_d0;
    push_long(m, r, ret_pc);
    if (sKk_05DE70(m, r) < 0) {
        return -1;
    }
    uint32_t d1 = r->d[1];
    wr16(m, a5 + 0x677Eu, (uint16_t)(d1 & 0xFFFFu));               /* move.w d1,$677e(a5) */
    d1 = (d1 >> 16) | (d1 << 16);                                  /* swap d1 */
    r->d[1] = d1;
    wr16(m, a5 + 0x6782u, (uint16_t)(d1 & 0xFFFFu));               /* move.w d1,$6782(a5) */
    r->d[4] = 0u;                                                  /* moveq #$0,d4 */
    return 0;
}

int Kk_063838(const f3mem_t *m, f3regs_t *r)
{
    /* Group 0: 0x063838..0x06385C */
    if (sKk_step_slot(m, r, 0x00030000u, 0x00063844u) < 0) return -1; /* 0x063838..0x06384E */
    if (sKk_wrap_5fb8a(m, r, 0x00063856u, 0x8003001Eu, 0x000638EEu) < 0) return -1; /* 0x063850 -> 0x0638E2 */
    if (sKk_wrap_5fb8a(m, r, 0x0006385Cu, 0x80050020u, 0x0006390Au) < 0) return -1; /* 0x063856 -> 0x0638FE */
    if (sKk_wrap_5fb8a(m, r, 0x00063862u, 0x80080025u, 0x00063934u) < 0) return -1; /* 0x06385C -> 0x063928 */

    /* Group 1: 0x063862..0x063886 */
    if (sKk_step_slot(m, r, 0x00040001u, 0x0006386Eu) < 0) return -1; /* 0x063862..0x063878 */
    if (sKk_wrap_5fb8a(m, r, 0x00063880u, 0x8004001Fu, 0x000638FCu) < 0) return -1; /* 0x06387A -> 0x0638F0 */
    if (sKk_wrap_5fb8a(m, r, 0x00063886u, 0x80070024u, 0x00063926u) < 0) return -1; /* 0x063880 -> 0x06391A */
    if (sKk_wrap_5fb8a(m, r, 0x0006388Cu, 0x800E002Du, 0x00063988u) < 0) return -1; /* 0x063886 -> 0x06397C */

    /* Group 2: 0x06388C..0x0638B0 */
    if (sKk_step_slot(m, r, 0x00050002u, 0x00063898u) < 0) return -1; /* 0x06388C..0x0638A2 */
    if (sKk_wrap_5fb8a(m, r, 0x000638AAu, 0x80060021u, 0x00063918u) < 0) return -1; /* 0x0638A4 -> 0x06390C */
    if (sKk_wrap_5fb8a(m, r, 0x000638B0u, 0x80090026u, 0x00063942u) < 0) return -1; /* 0x0638AA -> 0x063936 */
    if (sKk_wrap_5fb8a(m, r, 0x000638B6u, 0x800D002Cu, 0x0006397Au) < 0) return -1; /* 0x0638B0 -> 0x06396E */

    /* Group 3: 0x0638B6..0x0638DA */
    if (sKk_step_slot(m, r, 0x00060003u, 0x000638C2u) < 0) return -1; /* 0x0638B6..0x0638CC */
    if (sKk_wrap_5fb8a(m, r, 0x000638D4u, 0x800A0027u, 0x00063950u) < 0) return -1; /* 0x0638CE -> 0x063944 */
    if (sKk_wrap_5fb8a(m, r, 0x000638DAu, 0x800B002Au, 0x0006395Eu) < 0) return -1; /* 0x0638D4 -> 0x063952 */
    if (sKk_wrap_5fb8a(m, r, 0x000638E0u, 0x800C002Bu, 0x0006396Cu) < 0) return -1; /* 0x0638DA -> 0x063960 */

    r->a[7] += 4u;                                                 /* 0x0638E0 rts */
    return 0;
}
