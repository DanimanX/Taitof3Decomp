/* ROM 0x0BD5A8: initialize the enemy with its cached palette, timers and behavior. */
/* Fixed: the 0x01BC70 movem.l d0-d2/a0 and 0x0C95AA movem.l d0-d2 save
 * frames are now written, plus the 0x0BD5BA move.w (a7),d0. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot or zero if the cache is full. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group;
    uint8_t slot;

    r->a[7] = sp - 16u;                                  /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    group = rd16(m, r->a[7] + 0x14u);                    /* 0x01BC74 move.w $14(a7),d1 */
    slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)group); /* 0x01BC78 */
    if (slot == 0u) {                                     /* 0x01BC7E */
        if (((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) != 0u) /* 0x01BC80–0x01BC8A */
            return -1; /* 0x01BC8C–0x01BCC8: allocation calls Line-A 0xA01F. */
        wr16(m, r->a[7] + 0x14u, 0u);                      /* 0x01BCD0 */
    } else {
        wr16(m, r->a[7] + 0x14u, slot);                    /* 0x01BCCA–0x01BCCE */
    }
    r->a[7] = sp + 4u;                                    /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle the two enemy timer tables and store their values. */
static void seed_enemy_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);

    push_movem(m, r, 0x0007u);                            /* 0x0C95AA movem.l d0-d2,-(a7) */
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
    r->a[7] += 16u;                                       /* 0x0C9606–0x0C960A movem+ret */
}

int Bb_0BD5A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_movem(m, r, 0x0003u);                            /* 0x0BD5A8 */
    push_long(m, r, 0x0BD69Cu);                           /* 0x0BD5AC */
    push_word(m, r, 0u);                                  /* 0x0BD5B0 */
    push_long(m, r, 0x0BD5BAu);                           /* 0x0BD5B4 */
    if (enemy_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                     /* 0x0BD5BA move.w (a7),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | slot;
    r->a[7] += 6u;                                        /* 0x0BD5BC */
    if (slot == 0u) {                                     /* 0x0BD5C0–0x0BD5C2 */
        wr32(m, a6, 0u);                                  /* 0x0BD5C6–0x0BD5C8 */
        goto restore;
    }

    wr8(m, a6 + 0x0Eu, (uint8_t)slot);                    /* 0x0BD5CC */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);                    /* 0x0BD5D0 */
    wr16(m, a6 + 4u, 0x14u);                              /* 0x0BD5D4 */
    wr16(m, a6 + 0x10u, 0u);                              /* 0x0BD5DA */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);
    wr16(m, a6 + 0x12u, 0x100u + (sequence & 0x3Fu));    /* 0x0BD5E0–0x0BD5EE */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u));     /* 0x0BD5F2 */
    wr8(m, a6 + 0x0Eu, 0u);                               /* 0x0BD5F6 */
    wr16(m, a6 + 0x18u, 0x7F81u);                         /* 0x0BD5FC */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);         /* 0x0BD5E6–0x0BD5EA */
    push_long(m, r, 0x0BD608u);                           /* 0x0BD602 */
    seed_enemy_timers(m, r);
    wr16(m, a6 + 0x76u, 0u);                              /* 0x0BD608 */
    for (uint32_t offset = 0x62u; offset <= 0x6Du; ++offset)
        wr8(m, a6 + offset, 0u);                          /* 0x0BD610–0x0BD642, 0x0BD646, 0x0BD656–0x0BD65E */
    wr8(m, a6 + 0x65u, 0x40u);                            /* 0x0BD64A */
    wr8(m, a6 + 0x68u, 0x10u);                            /* 0x0BD650 */
    uint16_t timer = rd16(m, a6 + 0x7Au);
    wr16(m, a6 + 0x60u, (uint16_t)(timer << 2));          /* 0x0BD60C, 0x0BD662–0x0BD668 */
    wr16(m, a6 + 0x6Eu, timer >> 1);                       /* 0x0BD66C–0x0BD672 */
    r->d[0] = set_word(r->d[0], timer >> 1);              /* 0x0BD66C–0x0BD670 */
    wr8(m, a6 + 0x66u, (rd8(m, a6) >> 1) & 1u);         /* 0x0BD676–0x0BD680 */
    push_long(m, r, a6);                                  /* 0x0BD686 */
    push_word(m, r, 1u);                                  /* 0x0BD688 */
    push_long(m, r, 0x0BD692u);                           /* 0x0BD68C */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                        /* 0x0BD692 */

restore:
    r->d[0] = rd32(m, r->a[7]);                           /* 0x0BD696 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                       /* 0x0BD696–0x0BD69A */
    return 0;
}
