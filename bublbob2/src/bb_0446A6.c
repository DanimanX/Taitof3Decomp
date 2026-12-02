/* ROM 0x0446A6: loop over all 44 effect slots (A5-0x60B8), clear collision bits 2..4 of +3,
 * and dispatch active player-hit (0x0446E4) and enemy-hit (0x0448D0) checks. */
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

static int play_p_snd(const f3mem_t *m, f3regs_t *r, uint16_t s0, uint16_t s1, uint32_t ret)
{
    uint32_t a5 = r->a[5], a4 = r->a[4];

    if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) {
        push_word(m, r, rd16(m, a4 + 0x7Au) == 0u ? s0 : s1);
        push_long(m, r, ret);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return 0;
}

static int set_player_mode(const f3mem_t *m, f3regs_t *r, uint16_t mode, uint32_t ret)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x58u, mode);
    push_long(m, r, a4);
    push_word(m, r, 0u);
    push_long(m, r, ret);
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;
    return 0;
}

/* ROM 0x0446E4: test effect A6 against both players and dispatch hit action D0. */
static int h_0446E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a4 = a5 - 0x36B8u;               /* 0x0446E4 */
    uint16_t d4w = 1u;                                                   /* 0x0446E8 */
    uint32_t d3 = 0u;                                                    /* 0x0446EC */

    r->a[4] = a4;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[3] = d3;
    for (;;) {
        if ((rd8(m, a4) & 0x80u)) {
            uint8_t inv = rd8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3);
            if (inv != 0u) {
                wr8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3, (uint8_t)(inv - 1u));
            } else if (!(rd8(m, a4 + 1u) & 0x80u)) {
                uint16_t d1w;
                wr16(m, a4 + 0x18u, 0x2E00u);
                push_long(m, r, a6);
                push_long(m, r, a4);
                push_word(m, r, 0u);
                push_long(m, r, 0x044726u);
                if (Bb_016ADE(m, r) < 0)
                    return -1;
                wr16(m, a4 + 0x18u, 0x191Fu);
                d1w = rd16(m, r->a[7]);
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                r->a[7] += 10u;
                if (d1w != 0u) {
                    uint32_t tgt;
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 8u);
                    wr8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3, 0x2Du);
                    tgt = rd32(m, 0x044746u + (int32_t)(int16_t)r->d[0] * 4);
                    switch (tgt) {
                    case 0x044766u:
                        if (set_player_mode(m, r, 2u, 0x044778u) < 0)
                            return -1;
                        if (play_p_snd(m, r, 0x0Cu, 0x2Cu, 0x0447A0u) < 0)
                            return -1;
                        break;
                    case 0x0447A6u:
                        wr32(m, a4 + 0x68u, a6);
                        if (set_player_mode(m, r, 3u, 0x0447BCu) < 0)
                            return -1;
                        break;
                    case 0x0447C4u:
                        if (set_player_mode(m, r, 6u, 0x0447D6u) < 0)
                            return -1;
                        if (play_p_snd(m, r, 0x0Eu, 0x2Eu, 0x0447FEu) < 0)
                            return -1;
                        break;
                    case 0x044804u:
                        if (set_player_mode(m, r, 7u, 0x044816u) < 0)
                            return -1;
                        if (play_p_snd(m, r, 0x0Cu, 0x2Cu, 0x04483Eu) < 0)
                            return -1;
                        break;
                    case 0x044844u:
                        if (set_player_mode(m, r, 8u, 0x044856u) < 0)
                            return -1;
                        if (play_p_snd(m, r, 0x0Fu, 0x2Fu, 0x04487Eu) < 0)
                            return -1;
                        break;
                    case 0x044882u:
                        if (rd16(m, a5 + 0x1B0u) == 0u) {
                            if (set_player_mode(m, r, 1u, 0x04489Au) < 0)
                                return -1;
                            if (play_p_snd(m, r, 0x10u, 0x30u, 0x0448C2u) < 0)
                                return -1;
                        }
                        break;
                    default:
                        return -1;
                    }
                }
            }
        }
        d3 += 1u;
        r->d[3] = d3;
        a4 += 0x80u;
        r->a[4] = a4;
        d4w = (uint16_t)(d4w - 1u);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        if (d4w == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;
    return 0;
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

/* ROM 0x0448D0: test effect A6 against all 16 enemies and dispatch hit action D0. */
static int h_0448D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a3 = a5 - 0x3EB8u;               /* 0x0448D0 */
    uint16_t d4w = 0x0Fu, d5w = 0u;
    uint32_t d6 = 0u;

    r->a[3] = a3;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[5] = d5w;
    r->d[6] = d6;
    for (;;) {
        uint32_t enemy = a3 + (int32_t)(int16_t)d5w;
        if ((rd8(m, enemy) & 0x80u) && !(rd8(m, enemy + 1u) & 0x80u)) {
            uint16_t d1w;
            push_long(m, r, a6);
            push_long(m, r, enemy);
            push_word(m, r, 0u);
            push_long(m, r, 0x044900u);
            if (Bb_016ADE(m, r) < 0)
                return -1;
            d1w = rd16(m, r->a[7]);
            r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
            r->a[7] += 10u;
            if (d1w != 0u) {
                if (rd8(m, enemy + 3u) & 0x80u) {
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 0x10u);
                    wr8(m, enemy + 3u, rd8(m, enemy + 3u) | 0x10u);
                } else {
                    uint32_t tgt;
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 4u);
                    tgt = rd32(m, 0x04491Au + (int32_t)(int16_t)r->d[0] * 4);
                    switch (tgt) {
                    case 0x0449B8u:
                        if (!(rd8(m, enemy + 1u) & 0x40u)) {
                            uint16_t st = rd16(m, enemy + 0x58u);
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                            if (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u) {
                                if (hit_enemy_award(m, r, enemy, 2u, 0x0449FAu, 0x044A12u) < 0)
                                    return -1;
                                if (play_e_snd(m, r, 0x044A3Au) < 0)
                                    return -1;
                            }
                        }
                        break;
                    case 0x04494Au:
                        if (!(rd8(m, enemy + 1u) & 0x40u)) {
                            int ok = (rd16(m, enemy + 0x3Eu) != 0u);
                            if (!ok) {
                                uint16_t st = rd16(m, enemy + 0x58u);
                                r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                                ok = (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u);
                            }
                            if (ok) {
                                if (hit_enemy_award(m, r, enemy, 3u, 0x044994u, 0x0449ACu) < 0)
                                    return -1;
                                wr32(m, enemy + 0x44u, a6);
                            }
                        }
                        break;
                    case 0x044AE6u:
                        break;
                    case 0x044A40u: {
                        int ok = (rd16(m, enemy + 0x3Eu) != 0u);
                        if (!ok) {
                            uint16_t st = rd16(m, enemy + 0x58u);
                            r->d[1] = (r->d[1] & 0xFFFF0000u) | st;
                            ok = (rd8(m, 0x01BA88u + (int32_t)(int16_t)st) != 0u);
                        }
                        if (ok) {
                            if (hit_enemy_award(m, r, enemy, 2u, 0x044A80u, 0x044A98u) < 0)
                                return -1;
                            if (play_e_snd(m, r, 0x044AC0u) < 0)
                                return -1;
                            if (rd8(m, enemy + 1u) & 0x40u) {
                                uint32_t a0 = rd32(m, a5 + 0x2A4u + (int32_t)(int16_t)d6 * 4);
                                r->a[0] = a0;
                                if (a0 != 0u) {
                                    wr8(m, a0 + 0x2Bu, 2u);
                                    wr32(m, a0 + 0x22u, 0u);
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
        d5w = (uint16_t)(d5w + 0x80u);
        r->d[5] = (r->d[5] & 0xFFFF0000u) | d5w;
        d6 += 1u;
        r->d[6] = d6;
        d4w = (uint16_t)(d4w - 1u);
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        if (d4w == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;
    return 0;
}

int Bb_0446A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[5] - 0x60B8u;                                      /* 0x0446A6 */
    uint16_t d7w = 0x2Bu;                                                /* 0x0446AA */

    r->a[6] = a6;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
    for (;;) {
        if (rd8(m, a6) & 0x80u) {                                        /* 0x0446AE-0x0446B2 */
            wr8(m, a6 + 3u, rd8(m, a6 + 3u) & (uint8_t)~0x1Cu);          /* 0x0446B4 bfclr $3(a6){3:3} */
            if (!(rd8(m, a6 + 1u) & 0x80u)) {                            /* 0x0446BA-0x0446C0 */
                uint32_t d6 = (r->d[6] & 0xFFFFFF00u) | rd8(m, a6 + 0x22u); /* 0x0446C2 */
                uint32_t d0 = d6 & 7u;                                   /* 0x0446C6 */
                r->d[6] = d6;
                r->d[0] = d0;
                if (d0 != 0u) {                                          /* 0x0446CA */
                    push_long(m, r, 0x0446D0u);                          /* 0x0446CC */
                    if (h_0446E4(m, r) < 0)
                        return -1;
                }
                d0 = (d6 >> 3) & 7u;                                     /* 0x0446D0 */
                r->d[0] = d0;
                if (d0 != 0u) {                                          /* 0x0446D4 */
                    push_long(m, r, 0x0446DAu);                          /* 0x0446D6 */
                    if (h_0448D0(m, r) < 0)
                        return -1;
                }
            }
        }
        a6 += 0x40u;                                                     /* 0x0446DA */
        r->a[6] = a6;
        d7w = (uint16_t)(d7w - 1u);                                      /* 0x0446DE */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7w;
        if (d7w == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x0446E2 rts */
    return 0;
}
