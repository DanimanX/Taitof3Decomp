/* ROM 0x0AE492: score the pickup, select its sound and dispatch its effect. */
#include "bb_auto.h"

/* ROM 0x0AE516: release the pickup record. */
static void release_pickup(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4], 0u);                             /* 0x0AE516 */
    r->a[7] += 4u;                                   /* 0x0AE518 */
}

/* 0x0AE508: release the pickup and update the collection countdown. */
static void count_pickup(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint8_t left = (uint8_t)(rd8(m, a5 + 0x6D0Bu) - 1u);
    wr8(m, a5 + 0x6D0Bu, left);                       /* 0x0AE508 */
    if (left == 0u) {                                 /* 0x0AE50C */
        wr8(m, a5 + 0x6CEEu, 0xFFu);                  /* 0x0AE50E */
        wr8(m, a5 + 0x6CEFu, 0xFFu);                  /* 0x0AE512 */
    }
    release_pickup(m, r);                            /* 0x0AE516 */
}

/* 0x0AE770: redraw both players' counters after collection. */
static int update_counters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->a[1] = a5 - 0x36B8u;                          /* 0x0AE770 */
    for (uint32_t player = 0; player < 2u; player++) {
        if (player != 0u)
            r->a[1] += 0x80u;                        /* 0x0AE78A */
        r->a[7] -= 2u;
        wr16(m, r->a[7], rd16(m, a5 + 0x6A52u + player * 2u)); /* 0x0AE774 / 0x0AE790 */
        uint16_t index = (uint16_t)(rd16(m, r->a[1] + 0x6Eu) + rd16(m, r->a[1] + 0x66u)); /* 0x0AE778–0x0AE77C / 0x0AE794–0x0AE798 */
        uint8_t color = rd8(m, 0x0AE7B6u + (int32_t)(int16_t)index); /* 0x0AE780 / 0x0AE79C */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (index & 0xFF00u) | color;
        r->a[7] -= 2u;
        wr16(m, r->a[7], (uint16_t)r->d[0]);          /* 0x0AE788 / 0x0AE7A4 */
    }
    r->a[7] -= 2u;
    wr16(m, r->a[7], 7u);                            /* 0x0AE7A6 */
    push_long(m, r, 0x0AE7B0u);                       /* 0x0AE7AA */
    if (Bb_00606A(m, r) < 0)
        return -1;
    r->a[7] += 10u;                                  /* 0x0AE7B0 */
    r->a[7] += 4u;                                   /* 0x0AE7B4 */
    return 0;
}

/* 0x0AE75C: collect an item from the round's shared quota. */
static int collect_quota_item(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->a[3] = a5 + 0x6A52u;                          /* 0x0AE75C */
    uint32_t count = r->a[3] + (int32_t)(int16_t)r->d[1] * 2;
    wr16(m, count, (uint16_t)(rd16(m, count) + 1u));   /* 0x0AE760 */
    wr16(m, a5 + 0x6A5Au, (uint16_t)(rd16(m, a5 + 0x6A5Au) - 1u)); /* 0x0AE764 */
    push_long(m, r, 0x0AE76Cu);                       /* 0x0AE768 */
    if (update_counters(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0u);                            /* 0x0AE76C */
    r->a[7] += 4u;                                   /* 0x0AE76E */
    return 0;
}

int Bb_0AE492(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    wr8(m, a4 + 1u, rd8(m, a4 + 1u) | 0x80u);        /* 0x0AE492 */
    r->a[3] = 0x0AAA60u;                             /* 0x0AE498 */
    uint32_t player = (rd8(m, a4 + 0x25u) >> 1) & 3u;
    uint32_t d1 = (r->d[1] & 0xFFFFFF00u) | rd8(m, a4 + 0x25u); /* 0x0AE49C */
    r->d[1] = ((uint32_t)((int32_t)d1 >> 1) & 0xFFFF0000u) | player; /* 0x0AE4A0–0x0AE4A2 */
    wr8(m, a4 + 0x29u, (uint8_t)player);              /* 0x0AE4A6 */
    uint16_t item = rd16(m, a4 + 0x22u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | item;        /* 0x0AE4AA */
    uint32_t desc = r->a[3] + (int32_t)(int16_t)item * 8;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | rd16(m, desc + 2u); /* 0x0AE4AE */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, desc + 6u); /* 0x0AE4B2 */
    push_long(m, r, 0x0AE4BCu);                       /* 0x0AE4B6 */
    if (Bb_0A9E82(m, r) < 0)
        return -1;

    uint16_t sound_index = (uint16_t)((uint16_t)r->d[3] * 2u + (uint16_t)r->d[1]); /* 0x0AE4BC–0x0AE4C0 */
    uint16_t sound = rd8(m, 0x0AE69Au + (int32_t)(int16_t)sound_index); /* 0x0AE4C2–0x0AE4CA */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | sound;
    if (rd8(m, a5 - 0x7E62u) != 0u || rd8(m, a5 + 0x21Cu) == 0u ||
        rd8(m, a5 - 0x326Bu) == 2u || sound == 0x8Bu) { /* 0x0AE4CE–0x0AE4EC */
        wr16(m, a5 - 0x32B4u, sound);                 /* 0x0AE4EE */
        r->a[7] -= 2u;
        wr16(m, r->a[7], sound);                      /* 0x0AE4F2 */
        push_long(m, r, 0x0AE4FAu);                   /* 0x0AE4F4 */
        if (Bb_0F42E6(m, r) < 0)
            return -1;
        r->a[7] += 2u;                               /* 0x0AE4FA */
    }
    push_long(m, r, r->d[3]);                         /* 0x0AE4FC */
    push_long(m, r, 0x0AE504u);                       /* 0x0AE4FE */
    switch (rd32(m, 0x0AE51Au + (int32_t)(int16_t)r->d[3] * 4)) {
    case 0x0AE516u:
        release_pickup(m, r);
        break;
    case 0x0AE508u:
        count_pickup(m, r);
        break;
    case 0x0AE75Cu:
        if (collect_quota_item(m, r) < 0)
            return -1;
        break;
    default:
        return -1;                                   /* Uncaptured pickup effects. */
    }
    r->d[3] = rd32(m, r->a[7]);                       /* 0x0AE504 */
    r->a[7] += 8u;                                   /* 0x0AE504–0x0AE506 */
    return 0;
}
