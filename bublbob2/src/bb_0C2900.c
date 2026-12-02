/* ROM 0x0C2900: initialize the enemy's palette, timers and movement mode. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot or zero if the cache is full. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    push_movem(m, r, 0x0107u);                           /* 0x01BC70 */
    uint16_t group = rd16(m, sp + 4u);                    /* 0x01BC70–0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */
    if (slot == 0u) {                                     /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) /* 0x01BC80–0x01BC8A */
            return -1; /* 0x01BC8C (no capture reaches it yet, not counted): allocation calls Line-A 0xA01F. */
        wr16(m, sp + 4u, 0u);                              /* 0x01BCD0 */
    } else {
        wr16(m, sp + 4u, (r->d[2] & 0xFF00u) | slot);                            /* 0x01BCCA–0x01BCCE */
    }
    r->a[7] = sp + 4u;                                     /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle the two enemy timer tables and store their values. */
static void seed_enemy_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp = r->a[7];
    push_movem(m, r, 0x0007u);                            /* 0x0C95AA */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
    if ((int8_t)first > 0x14) first = 0u;                 /* 0x0C95B2–0x0C95BA */
    if ((int8_t)second > 0x14) second = 0u;               /* 0x0C95BE–0x0C95C6 */
    uint16_t timer = rd16(m, 0x0C94F4u + 2u * first);    /* 0x0C95CA–0x0C95CE */
    if (timer & 0x80u) {                                  /* 0x0C95D4–0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, a6 + 0x7Au, timer);                            /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + 2u * second);              /* 0x0C95E4–0x0C95E8 */
    if (timer & 0x80u) {                                  /* 0x0C95EE–0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, a6 + 0x78u, timer);                            /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));           /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));          /* 0x0C9602 */
    r->a[7] = sp + 4u;                                     /* 0x0C9606–0x0C960A */
}

int Bb_0C2900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_d1 = r->d[1];

    push_movem(m, r, 0x0003u);                              /* 0x0C2900 */
    push_long(m, r, 0x0C29F6u);                             /* 0x0C2904 */
    push_word(m, r, 8u);                                    /* 0x0C2908 */
    push_long(m, r, 0x0C2912u);                             /* 0x0C290C */
    if (enemy_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                       /* 0x0C2912 */
    r->a[7] += 6u;                                          /* 0x0C2914 */
    if (slot == 0u) {                                       /* 0x0C2918-0x0C291A */
        wr32(m, enemy, 0u);                                 /* 0x0C291E-0x0C2920 */
        goto out;
    }

    wr8(m, enemy + 0x0Eu, slot);                           /* 0x0C2924 */
    wr8(m, enemy + 0x5Eu, slot);                           /* 0x0C2928 */
    wr16(m, enemy + 4u, 0x14u);                            /* 0x0C292C */
    wr16(m, enemy + 0x10u, 0u);                            /* 0x0C2932 */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);             /* 0x0C2938-0x0C2942 */
    wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu));    /* 0x0C2946 */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);                  /* 0x0C294A */
    wr8(m, enemy + 0x0Eu, 0u);                             /* 0x0C294E */
    wr16(m, enemy + 0x18u, 0x7F81u);                       /* 0x0C2954 */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);
    push_long(m, r, 0x0C2960u);                             /* 0x0C295A */
    seed_enemy_timers(m, r);

    wr16(m, enemy + 0x76u, 0u);                            /* 0x0C2960 */
    wr16(m, enemy + 0x60u, 0u);                            /* 0x0C2964 */
    wr16(m, enemy + 0x62u, 0u);                            /* 0x0C2968, 0x0C299E */
    for (unsigned offset = 0x64u; offset <= 0x6Eu; ++offset)
        wr8(m, enemy + offset, 0u);                         /* 0x0C296C-0x0C2998, 0x0C29A2, 0x0C29B2-0x0C29B6 */
    wr8(m, enemy + 0x65u, 0x40u);                          /* 0x0C29A6 */
    wr8(m, enemy + 0x68u, 0x10u);                          /* 0x0C29AC */
    uint16_t period = rd16(m, enemy + 0x7Au);               /* 0x0C29BA */
    uint16_t timer = (uint16_t)(period << 2);                /* 0x0C29BE */
    wr16(m, enemy + 0x60u, timer);                         /* 0x0C29C0 */
    wr16(m, enemy + 0x70u, period);                        /* 0x0C29C4 */
    r->d[0] = set_word(r->d[0], timer >> 3);                /* 0x0C29CA */
    wr16(m, enemy + 0x72u, timer >> 3);                     /* 0x0C29CC */
    wr8(m, enemy + 0x66u, (rd8(m, enemy) >> 1) & 1u);       /* 0x0C29D0-0x0C29DA */
    push_long(m, r, enemy);                                  /* 0x0C29E0 */
    push_word(m, r, 1u);                                     /* 0x0C29E2 */
    push_long(m, r, 0x0C29ECu);                              /* 0x0C29E6 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                           /* 0x0C29EC */

out:
    r->d[0] = saved_d0;                                      /* 0x0C29F0 */
    r->d[1] = saved_d1;
    r->a[7] = sp + 4u;                                       /* 0x0C29F4 */
    return 0;
}
