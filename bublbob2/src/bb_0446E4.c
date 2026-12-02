/* ROM 0x0446E4: test effect/bubble A6 against both players (A5-0x36B8) and dispatch hit action D0. */
#include "bb_auto.h"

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

int Bb_0446E4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a4 = a5 - 0x36B8u;               /* 0x0446E4 */
    uint16_t d4w = 1u;                                                   /* 0x0446E8 */
    uint32_t d3 = 0u;                                                    /* 0x0446EC */

    r->a[4] = a4;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
    r->d[3] = d3;
    for (;;) {
        if ((rd8(m, a4) & 0x80u)) {                                      /* 0x0446EE-0x0446F2 */
            uint8_t inv = rd8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3);    /* 0x0446F6 */
            if (inv != 0u) {                                             /* 0x0446FC */
                wr8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3, (uint8_t)(inv - 1u)); /* 0x0446FE */
            } else if (!(rd8(m, a4 + 1u) & 0x80u)) {                     /* 0x044708-0x04470E */
                uint16_t d1w;
                wr16(m, a4 + 0x18u, 0x2E00u);                            /* 0x044712 */
                push_long(m, r, a6);                                     /* 0x044718 */
                push_long(m, r, a4);                                     /* 0x04471A */
                push_word(m, r, 0u);                                     /* 0x04471C */
                push_long(m, r, 0x044726u);                              /* 0x044720 jsr 0x016ADE */
                if (Bb_016ADE(m, r) < 0)
                    return -1;
                wr16(m, a4 + 0x18u, 0x191Fu);                            /* 0x044726 */
                d1w = rd16(m, r->a[7]);                                  /* 0x04472C */
                r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
                r->a[7] += 10u;                                          /* 0x04472E */
                if (d1w != 0u) {                                         /* 0x044732 */
                    uint32_t tgt;
                    wr8(m, a6 + 3u, rd8(m, a6 + 3u) | 8u);               /* 0x044736 */
                    wr8(m, a5 + 0x29Eu + (int32_t)(int16_t)d3, 0x2Du);   /* 0x04473C */
                    tgt = rd32(m, 0x044746u + (int32_t)(int16_t)r->d[0] * 4); /* 0x044744 */
                    switch (tgt) {
                    case 0x044766u:
                        if (set_player_mode(m, r, 2u, 0x044778u) < 0)    /* 0x044766-0x044778 */
                            return -1;
                        if (play_p_snd(m, r, 0x0Cu, 0x2Cu, 0x0447A0u) < 0) /* 0x04477C-0x0447A0 */
                            return -1;
                        break;
                    case 0x0447A6u:
                        wr32(m, a4 + 0x68u, a6);                         /* 0x0447A6 */
                        if (set_player_mode(m, r, 3u, 0x0447BCu) < 0)    /* 0x0447AA-0x0447BC */
                            return -1;
                        break;
                    case 0x0447C4u:
                        if (set_player_mode(m, r, 6u, 0x0447D6u) < 0)    /* 0x0447C4-0x0447D6 */
                            return -1;
                        if (play_p_snd(m, r, 0x0Eu, 0x2Eu, 0x0447FEu) < 0) /* 0x0447DA-0x0447FE */
                            return -1;
                        break;
                    case 0x044804u:
                        if (set_player_mode(m, r, 7u, 0x044816u) < 0)    /* 0x044804-0x044816 */
                            return -1;
                        if (play_p_snd(m, r, 0x0Cu, 0x2Cu, 0x04483Eu) < 0) /* 0x04481A-0x04483E */
                            return -1;
                        break;
                    case 0x044844u:
                        if (set_player_mode(m, r, 8u, 0x044856u) < 0)    /* 0x044844-0x044856 */
                            return -1;
                        if (play_p_snd(m, r, 0x0Fu, 0x2Fu, 0x04487Eu) < 0) /* 0x04485A-0x04487E */
                            return -1;
                        break;
                    case 0x044882u:
                        if (rd16(m, a5 + 0x1B0u) == 0u) {                /* 0x044882-0x044886 */
                            if (set_player_mode(m, r, 1u, 0x04489Au) < 0) /* 0x044888-0x04489A */
                                return -1;
                            if (play_p_snd(m, r, 0x10u, 0x30u, 0x0448C2u) < 0) /* 0x04489E-0x0448C2 */
                                return -1;
                        }
                        break;
                    default:
                        return -1;
                    }
                }
            }
        }
        d3 += 1u;                                                        /* 0x0448C4 */
        r->d[3] = d3;
        a4 += 0x80u;                                                     /* 0x0448C6 */
        r->a[4] = a4;
        d4w = (uint16_t)(d4w - 1u);                                      /* 0x0448CA */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | d4w;
        if (d4w == 0xFFFFu)
            break;
    }
    r->a[7] += 4u;                                                       /* 0x0448CE rts */
    return 0;
}
