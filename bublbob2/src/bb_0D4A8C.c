/* ROM 0x0D4A8C: initialize the enemy with palette group 15, mode 4 and a starting angle. */
#include "bb_auto.h"

/* ROM 0x01BC70: return a cached palette slot, or zero if the cache is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t result = r->a[7] + 4u;              /* 0x01BC70-0x01BC74 */
    const uint32_t a5 = r->a[5];
    const int16_t group = (int16_t)rd16(m, result);
    const uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)group); /* 0x01BC78 */

    if (slot != 0u) {                                 /* 0x01BC7E */
        wr16(m, result, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA-0x01BCCE */
    } else {
        if ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) /* 0x01BC80-0x01BC8A */
            return -1;                               /* 0x01BCC0: uncached upload uses Line-A A01F. */
        wr16(m, result, 0u);                          /* 0x01BCD0 */
    }
    r->a[7] += 4u;                                    /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle the two enemy timer tables. */
static void select_timers(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], object = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);

    if ((int8_t)first > 0x14)                         /* 0x0C95B2-0x0C95BA */
        first = 0u;
    if ((int8_t)second > 0x14)                        /* 0x0C95BE-0x0C95C6 */
        second = 0u;
    uint16_t timer = rd16(m, 0x0C94F4u + first * 2u); /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) {                              /* 0x0C95D4-0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, object + 0x7Au, timer);                   /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + second * 2u);          /* 0x0C95E4-0x0C95E8 */
    if (timer & 0x80u) {                              /* 0x0C95EE-0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, object + 0x78u, timer);                   /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));       /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));      /* 0x0C9602 */
    r->a[7] += 4u;                                    /* 0x0C9606-0x0C960A */
}

int Bb_0D4A8C(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t object = r->a[6], a5 = r->a[5];
    const uint32_t sp = r->a[7], saved_d0 = r->d[0];

    push_long(m, r, saved_d0);                        /* 0x0D4A8C */
    push_long(m, r, 0x0D4B50u);                       /* 0x0D4A90 */
    push_word(m, r, 0x0Fu);                           /* 0x0D4A94 */
    push_long(m, r, 0x0D4A9Eu);                       /* 0x0D4A98 */
    if (cached_palette(m, r) < 0)
        return -1;
    const uint16_t slot = rd16(m, r->a[7]);           /* 0x0D4A9E */
    r->a[7] += 6u;                                    /* 0x0D4AA0 */
    if (slot == 0u) {                                 /* 0x0D4AA4-0x0D4AA6 */
        wr32(m, object, 0u);                          /* 0x0D4AAA-0x0D4AAC */
        goto out;
    }
    wr8(m, object + 0x0Eu, (uint8_t)slot);            /* 0x0D4AB0 */
    wr8(m, object + 0x5Eu, (uint8_t)slot);            /* 0x0D4AB4 */
    wr16(m, object + 4u, 0x14u);                      /* 0x0D4AB8 */
    wr16(m, object + 0x10u, 0u);                      /* 0x0D4ABE */
    wr16(m, object + 0x12u, 0x100u);                  /* 0x0D4AC4 */
    wr8(m, object + 0x0Eu, 0u);                       /* 0x0D4ACA */
    wr16(m, object + 0x18u, 0x8387u);                 /* 0x0D4AD0 */
    const uint16_t sequence = rd16(m, a5 + 0x6E7Au); /* 0x0D4AD6 */
    wr16(m, object + 0x12u, (uint16_t)(0x100u + (sequence & 0x3Fu))); /* 0x0D4ADA-0x0D4ADE */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u)); /* 0x0D4AE2 */
    r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu);
    push_long(m, r, 0x0D4AECu);                       /* 0x0D4AE6 */
    select_timers(m, r);
    wr16(m, object + 0x76u, 0u);                      /* 0x0D4AEC */
    for (uint32_t offset = 0x60u; offset <= 0x66u; ++offset)
        wr8(m, object + offset, 0u);                 /* 0x0D4AF0-0x0D4B08 */
    push_long(m, r, object);                         /* 0x0D4B0C */
    push_word(m, r, 4u);                              /* 0x0D4B0E */
    push_long(m, r, 0x0D4B18u);                       /* 0x0D4B12 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0D4B18 */
    wr8(m, object + 2u, (uint8_t)(rd8(m, object + 2u) | 4u)); /* 0x0D4B1C */
    const uint8_t angle = (rd8(m, object) & 2u) ? 0xE2u : 0x9Eu; /* 0x0D4B22-0x0D4B2E */
    wr8(m, object + 0x60u, angle);
    wr8(m, object + 0x66u, 0xFFu);                    /* 0x0D4B34 */
    wr8(m, object + 0x62u, angle);                    /* 0x0D4B3A */
    wr8(m, object + 0x65u, angle);                    /* 0x0D4B40 */
    wr8(m, object + 0x61u, 0u);                       /* 0x0D4B46 */

out:
    r->d[0] = saved_d0;                               /* 0x0D4B4A */
    r->a[7] = sp + 4u;                               /* 0x0D4B4E */
    return 0;
}
