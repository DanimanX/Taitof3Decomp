/* ROM 0x0ACBFA: item state 0x14: count down timer +0x26; at 0x12C run 0x0ACC18,
 * at 0xF0 spawn an item from table 0x0ACE30 and play sound 0x7C, every 4th
 * frame while +0x2C > 0 spawn an item from 0x0ACDF0 and play sound 0x7C, and
 * at 1 dispatch 0x0AFED8 (unreached/undecompiled). */
#include "bb_auto.h"

static int play_snd(const f3mem_t *m, f3regs_t *r, uint16_t id, uint32_t ret)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u) {                    /* (id != 0x8B) */
        wr16(m, a5 - 0x32B4u, id);
        push_word(m, r, id);
        push_long(m, r, ret);
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;
    }
    return 0;
}

int Bb_0ACBFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t t = rd16(m, a4 + 0x26u);

    wr16(m, a4 + 0x26u, (uint16_t)(t - 1u));             /* 0x0ACBFA subq.w #1,$26(a4) */
    if (t == 0u) {                                       /* 0x0ACBFE bcs */
        wr16(m, a4 + 0x26u, 0u);                         /* 0x0ACC0E */
        r->a[7] += 4u;                                   /* 0x0ACC12 rts */
        return 0;
    }
    t = (uint16_t)(t - 1u);
    if (t == 0x012Cu) {                                  /* 0x0ACC00..0x0ACC06 */
        /* 0x0ACC18..0x0ACC9C */
        if (play_snd(m, r, 0x007Bu, 0x000ACC4Au) < 0)
            return -1;
        if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0ACC4C..0x0ACC58 */
            wr16(m, a5 + 0x20C8u, 0x009Cu);              /* 0x0ACC5A */
            push_long(m, r, 0x000ACC66u);                /* 0x0ACC60 jsr 0x045B5C */
            if (Bb_045B5C(m, r) < 0)
                return -1;
        }
        wr16(m, a4 + 4u, 0x0641u);                       /* 0x0ACC66 */
        wr32(m, a4 + 0x28u, 0u);                         /* 0x0ACC6C */
        push_word(m, r, 0x0108u);                        /* 0x0ACC70 */
        push_word(m, r, rd16(m, a4 + 6u));               /* 0x0ACC74 */
        push_word(m, r, rd16(m, a4 + 0x0Au));            /* 0x0ACC78 */
        push_long(m, r, 0x000ACC82u);                    /* 0x0ACC7C jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0ACC82 */
        if ((r->sr & 1u) == 0u) {                        /* 0x0ACC86 bcs */
            uint32_t a3 = r->a[3];

            wr16(m, a3 + 0x2Cu, 0u);                     /* 0x0ACC88 */
            wr16(m, a3 + 6u, (uint16_t)(rd16(m, a3 + 6u) - 0x10u)); /* 0x0ACC8C */
            wr16(m, a3 + 0x0Au, (uint16_t)(rd16(m, a3 + 0x0Au) - 0x20u)); /* 0x0ACC92 */
            wr32(m, a4 + 0x28u, a3);                     /* 0x0ACC98 */
        }
        r->a[7] += 4u;                                   /* 0x0ACC9C rts */
        return 0;
    }
    if ((int16_t)t > 0x012C) {                           /* 0x0ACC08 blt */
        r->a[7] += 4u;                                   /* 0x0ACC0C rts */
        return 0;
    }
    if (t == 0x00F0u) {                                  /* 0x0ACC9E */
        uint16_t d1 = (uint16_t)(rd16(m, a5 + 0x00F6u) & 0x1Fu); /* 0x0ACD48..0x0ACD52 */

        r->d[3] = set_word(r->d[3], 0u);                 /* 0x0ACD48 clr.w d3 */
        d1 = rd16(m, 0x000ACE30u + (uint32_t)d1 * 2u);   /* 0x0ACD54 */
        r->d[1] = set_word(r->d[1], d1);
        push_word(m, r, d1);                             /* 0x0ACD5A */
        push_word(m, r, rd16(m, a4 + 6u));               /* 0x0ACD5C */
        push_word(m, r, rd16(m, a4 + 0x0Au));            /* 0x0ACD60 */
        push_long(m, r, 0x000ACD6Au);                    /* 0x0ACD64 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0ACD6A */
        if ((r->sr & 1u) == 0u) {                        /* 0x0ACD6E bcs */
            uint32_t a3 = r->a[3];

            wr32(m, a3 + 0x2Cu, 0u);                     /* 0x0ACD70 */
            wr32(m, a3 + 0x28u, 0xFFF80000u);            /* 0x0ACD74 */
            if (play_snd(m, r, 0x007Cu, 0x000ACDAEu) < 0) /* 0x0ACD7C..0x0ACDAE */
                return -1;
        }
        r->a[7] += 4u;                                   /* 0x0ACDB0 rts */
        return 0;
    }
    if (t == 1u)                                         /* 0x0ACCA8 */
        return -1;                                       /* 0x0ACDB2 jsr 0x0AFED8 (no capture reaches it yet, not counted) */
    r->d[0] = set_word(r->d[0], t);                      /* 0x0ACCB2 */
    if ((t & 3u) == 0u && (int16_t)rd16(m, a4 + 0x2Cu) > 0) { /* 0x0ACCB6..0x0ACCC2 */
        uint16_t cnt = (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u); /* 0x0ACCC6 */
        uint16_t d1, d2, d3;

        wr16(m, a4 + 0x2Cu, cnt);
        r->a[1] = 0x000ACDF0u;                           /* 0x0ACCCE */
        d1 = rd16(m, 0x000ACDF0u + (uint32_t)(int16_t)cnt * 4u); /* 0x0ACCD2 */
        d2 = rd16(m, 0x000ACDF0u + (uint32_t)(int16_t)cnt * 4u + 2u); /* 0x0ACCD6 */
        d3 = (uint16_t)(rd16(m, a4 + 6u) - 8u + cnt);    /* 0x0ACCDA..0x0ACCE0 */
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->d[0] = set_word(r->d[0], (uint16_t)(cnt & 3u)); /* 0x0ACCE2 */
        if ((cnt & 3u) == 0u)                            /* 0x0ACCE6 */
            wr16(m, a4 + 0x2Eu, (uint16_t)(rd16(m, a4 + 0x2Eu) + 1u)); /* 0x0ACCE8 */
        push_word(m, r, d1);                             /* 0x0ACCEC */
        push_word(m, r, d3);                             /* 0x0ACCEE */
        push_word(m, r, rd16(m, a4 + 0x0Au));            /* 0x0ACCF0 */
        push_long(m, r, 0x000ACCFAu);                    /* 0x0ACCF4 jsr 0x0AFC24 */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                   /* 0x0ACCFA */
        if ((r->sr & 1u) == 0u) {                        /* 0x0ACCFE bcs */
            uint32_t a3 = r->a[3];

            wr16(m, a3 + 0x2Cu, d2);                     /* 0x0ACD00 */
            wr16(m, a3 + 0x2Eu, 0u);                     /* 0x0ACD04 */
            wr16(m, a3 + 0x28u, rd16(m, a4 + 0x2Eu));    /* 0x0ACD08 */
            wr16(m, a3 + 0x2Au, 0u);                     /* 0x0ACD0E */
            if (play_snd(m, r, 0x007Cu, 0x000ACD44u) < 0) /* 0x0ACD12..0x0ACD44 */
                return -1;
        }
    }
    r->a[7] += 4u;                                       /* 0x0ACD46 rts */
    return 0;
}
