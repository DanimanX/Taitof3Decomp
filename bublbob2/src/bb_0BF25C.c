/* ROM 0x0BF25C: initialize the enemy with its cached palette, movement state and timers. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot or zero if the cache is full. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);                    /* 0x01BC70–0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */
    if (slot == 0u) {                                     /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) /* 0x01BC80–0x01BC8A */
            return -1; /* 0x01BC8C–0x01BCC8: allocation calls Line-A 0xA01F. */
        wr16(m, sp + 4u, 0u);                              /* 0x01BCD0 */
    } else {
        wr16(m, sp + 4u, slot);                            /* 0x01BCCA–0x01BCCE */
    }
    r->a[7] += 4u;                                        /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle the two enemy timer tables and store their values. */
static void seed_enemy_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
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
    r->a[7] += 4u;                                        /* 0x0C9606–0x0C960A */
}

int Bb_0BF25C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_long(m, r, r->d[0]);                             /* 0x0BF25C */
    push_long(m, r, 0x0BF368u);                           /* 0x0BF260 */
    push_word(m, r, 1u);                                  /* 0x0BF264 */
    push_long(m, r, 0x0BF26Eu);                           /* 0x0BF268 */
    if (enemy_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                     /* 0x0BF26E */
    r->a[7] += 6u;                                        /* 0x0BF270 */
    if (slot == 0u) {                                     /* 0x0BF274–0x0BF276 */
        wr32(m, a6, 0u);                                  /* 0x0BF27A–0x0BF27C */
        goto restore;
    }

    wr8(m, a6 + 0x0Eu, (uint8_t)slot);                    /* 0x0BF280 */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);                    /* 0x0BF284 */
    wr16(m, a6 + 4u, 0x14u);                              /* 0x0BF288 */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0BF28E */
    wr8(m, a6 + 0x0Eu, 0u);                               /* 0x0BF29A */
    wr16(m, a6 + 0x18u, 0x7F81u);                         /* 0x0BF2A0 */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);         /* 0x0BF2A6–0x0BF2AE */
    wr16(m, a6 + 0x12u, 0x100u + (sequence & 0x3Fu));    /* 0x0BF294, 0x0BF2AE */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u));     /* 0x0BF2B2 */
    push_long(m, r, 0x0BF2BCu);                           /* 0x0BF2B6 */
    seed_enemy_timers(m, r);
    wr16(m, a6 + 0x76u, 0u);                              /* 0x0BF2BC */
    for (uint32_t offset = 0x60u; offset <= 0x70u; ++offset)
        wr8(m, a6 + offset, 0u);                          /* 0x0BF2C0–0x0BF2FE, 0x0BF302–0x0BF30C, 0x0BF328–0x0BF334 */
    wr8(m, a6 + 0x68u, (rd8(m, a6) >> 1) & 1u);         /* 0x0BF310–0x0BF316 */
    wr8(m, a6 + 0x67u, 0x40u);                            /* 0x0BF31C */
    wr8(m, a6 + 0x6Au, 0x10u);                            /* 0x0BF322 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x78u));            /* 0x0BF338 */
    uint16_t timer = rd16(m, a6 + 0x7Au);
    wr16(m, a6 + 0x60u, (uint16_t)(timer << 2));          /* 0x0BF33E–0x0BF344 */
    wr16(m, a6 + 0x72u, timer >> 1);                       /* 0x0BF348–0x0BF34E */
    r->d[0] = set_word(r->d[0], timer >> 1);              /* 0x0BF348–0x0BF34C */
    push_long(m, r, a6);                                  /* 0x0BF352 */
    push_word(m, r, 1u);                                  /* 0x0BF354 */
    push_long(m, r, 0x0BF35Eu);                           /* 0x0BF358 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0BF35E */

restore:
    r->d[0] = rd32(m, r->a[7]);                           /* 0x0BF362 */
    r->a[7] += 8u;                                        /* 0x0BF362–0x0BF366 */
    return 0;
}
