/* ROM 0x0448D0: test effect/bubble A6 against all 16 enemies (A5-0x3EB8) and dispatch hit action D0. */
#include "bb_auto.h"

/* ROM 0x005FE6: add long SP+4 to player SP+8 score A5+0x230+4p during play. */
static void h_005FE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t p, d1;
    uint16_t d2;

    if (rd8(m, a5 - 0x326Bu) != 2u)                                      /* 0x005FEA */
        goto out;
    p = (uint32_t)(int32_t)(int16_t)rd16(m, sp + 8u);                    /* 0x005FF2 */
    d1 = rd32(m, a5 + 0x230u + p * 4u) + rd32(m, sp + 4u);               /* 0x005FF6-0x005FFC */
    if (!((d1 - 0x05F5E0FFu) & 0x80000000u))                             /* 0x006000 */
        d1 = 0x05F5E0FFu;
    wr32(m, a5 + 0x230u + p * 4u, d1);                                   /* 0x00600E */
    if ((d1 - rd32(m, a5 + 0x220u)) & 0x80000000u)                       /* 0x006014 */
        goto out;
    if (d1 == rd32(m, a5 + 0x220u)) {                                    /* 0x00601A */
        d2 = rd16(m, a5 + 0x242u + p * 2u);                              /* 0x00601C */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        if ((uint16_t)(d2 - rd16(m, a5 + 0x240u)) & 0x8000u)             /* 0x006022 */
            goto out;
    }
    wr32(m, a5 + 0x220u, d1);                                            /* 0x006028 */
    wr16(m, a5 + 0x240u, rd16(m, a5 + 0x242u + p * 2u));                 /* 0x00602C */
out:
    r->a[7] += 4u;                                                       /* 0x006034 */
}

static int hit_enemy_award(const f3mem_t *m, f3regs_t *r, uint32_t enemy,
                           uint16_t mode, uint32_t ret_score, uint32_t ret_mode)
{
    uint32_t a6 = r->a[6];
    uint32_t d2 = rd8(m, a6 + 0x14u);
    uint32_t d1 = rd8(m, a6 + 0x15u);

    wr16(m, enemy + 0x5Cu, rd16(m, 0x0AB634u + (int32_t)(int16_t)d2 * 4));
    r->d[2] = d2;
    push_word(m, r, (uint16_t)d1);
    d1 = (d1 & 0xFFFF0000u) | rd16(m, 0x0AB636u + (int32_t)(int16_t)d2 * 4);
    r->d[1] = d1;
    push_long(m, r, d1);
    push_long(m, r, ret_score);
    h_005FE6(m, r);
    r->a[7] += 6u;
    wr16(m, enemy + 0x58u, mode);
    push_long(m, r, enemy);
    push_word(m, r, 0u);
    push_long(m, r, ret_mode);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return 0;
}

static int play_e_snd(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        push_word(m, r, rd16(m, a6 + 0x15u) == 0u ? 3u : 0x23u);
        push_long(m, r, ret);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return 0;
}

int Bb_0448D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a3 = a5 - 0x3EB8u;               /* 0x0448D0 */
    uint16_t d4w = 0x0Fu, d5w = 0u;                                      /* 0x0448D4-0x0448D8 */
    uint32_t d6 = 0u;                                                    /* 0x0448DA */

    r->a[3] = a3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[5] = d5w;
    r->d[6] = d6;
    for (;;) {
        uint32_t enemy = a3 + (int32_t)(int16_t)d5w;
        if ((rd8(m, enemy) & 0x80u) && !(rd8(m, enemy + 1u) & 0x80u)) {  /* 0x0448DC-0x0448EC */
            uint16_t d1w;
            push_long(m, r, a6);                                         /* 0x0448F0 */
            push_long(m, r, enemy);                                      /* 0x0448F2 */
            push_word(m, r, 0u);                                         /* 0x0448F6 */
            push_long(m, r, 0x044900u);                                  /* 0x0448FA jsr 0x016ADE */
            if (Bb_016ADE(m, r) < 0)
                return -1;
            d1w = rd16(m, r->a[7]);                                      /* 0x044900 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
            r->a[7] += 10u;                                              /* 0x044902 */
            if (d1w != 0u) {                                             /* 0x044906 */
                if (rd8(m, enemy + 3u) & 0x80u) {                        /* 0x04490A-0x044910 */
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x10u);            /* 0x04493A */
                    wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 0x10u);      /* 0x044940 */
                } else {
                    uint32_t tgt;
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 4u);               /* 0x044912 */
                    tgt = rd32(m, 0x04491Au + (int32_t)(int16_t)r->d[0] * 4); /* 0x044918 */
                    switch (tgt) {
                    case 0x0449B8u:
                        if (!(rd8(m, enemy + 1u) & 0x40u)) {             /* 0x0449B8 */
                            uint16_t st = rd16(m, enemy + 0x58u);        /* 0x0449C2 */
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                            if (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u) { /* 0x0449C6 */
                                if (hit_enemy_award(m, r, enemy, 2u, 0x0449FAu, 0x044A12u) < 0)
                                    return -1;
                                if (play_e_snd(m, r, 0x044A3Au) < 0)     /* 0x044A16-0x044A3A */
                                    return -1;
                            }
                        }
                        break;
                    case 0x04494Au:
                        if (!(rd8(m, enemy + 1u) & 0x40u)) {             /* 0x04494A */
                            int ok = (rd16(m, enemy + 0x3Eu) != 0u);     /* 0x044954 */
                            if (!ok) {
                                uint16_t st = rd16(m, enemy + 0x58u);    /* 0x04495C */
                                r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                                ok = (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u); /* 0x044960 */
                            }
                            if (ok) {
                                if (hit_enemy_award(m, r, enemy, 3u, 0x044994u, 0x0449ACu) < 0)
                                    return -1;
                                wr32(m, enemy + 0x44u, a6);              /* 0x0449B0 */
                            }
                        }
                        break;
                    case 0x044AE6u:
                        break;
                    case 0x044A40u: {
                        int ok = (rd16(m, enemy + 0x3Eu) != 0u);         /* 0x044A40 */
                        if (!ok) {
                            uint16_t st = rd16(m, enemy + 0x58u);        /* 0x044A48 */
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                            ok = (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u); /* 0x044A4C */
                        }
                        if (ok) {
                            if (hit_enemy_award(m, r, enemy, 2u, 0x044A80u, 0x044A98u) < 0)
                                return -1;
                            if (play_e_snd(m, r, 0x044AC0u) < 0)         /* 0x044A9C-0x044AC0 */
                                return -1;
                            if (rd8(m, enemy + 1u) & 0x40u) {            /* 0x044AC2 */
                                uint32_t a0 = rd32(m, a5 + 0x2A4u + (int32_t)(int16_t)d6 * 4); /* 0x044ACA */
                                r->a[0] = a0;
                                if (a0 != 0u) {                          /* 0x044AD0 */
                                    wr8(m, a0 + 0x2Bu, 2u);              /* 0x044AD8 */
                                    wr32(m, a0 + 0x22u, 0u);             /* 0x044ADE */
                                }
                            }
                        }
                        break;
                    }
                    default:
                        return -1;
                    }
                }
            }
        }
        d5w = (uint16_t)(d5w + 0x80u);                                   /* 0x044AE6 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        d6 += 1u;                                                        /* 0x044AEA */
        r->d[6] = d6;
        d4w = (uint16_t)(d4w - 1u);                                      /* 0x044AEC */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        if (d4w == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x044AF0 rts */
    return 0;
}
