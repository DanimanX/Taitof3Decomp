/* ROM 0x0AEF70: claim the colored pickup and set its departure velocity.
 * Fixed (stack check): write missing move.l d0,-(a7) save in clear_pending (0x0AA27C). */
#include "bb_auto.h"

/* ROM 0x0AA27C: clear the pending pickup bit for the selected side. */
static void clear_pending(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                        /* 0x0AA27C move.l d0,-(a7) */
    uint32_t flags = r->a[5] + 0x6A61u;
    uint32_t bit = 4u + (rd16(m, r->a[7] + 8u) & 1u); /* 0x0AA27E–0x0AA286 */
    wr8(m, flags, (uint8_t)(rd8(m, flags) & ~(1u << bit))); /* 0x0AA288 */
    r->a[7] += 4u;                                    /* 0x0AA28C move.l (a7)+,d0 */
    r->a[7] += 4u;                                    /* 0x0AA28E rts */
}

/* ROM 0x0B05E2: count this pickup in play, saturating at 255. */
static void count_pickup(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] - 0x326Bu) == 2u) {            /* 0x0B05E2–0x0B05E8 */
        uint8_t count = (uint8_t)(rd8(m, r->a[0]) + 1u);
        wr8(m, r->a[0], count);                       /* 0x0B05EA */
        if (count == 0u)                              /* 0x0B05EC */
            wr8(m, r->a[0], 0xFFu);                   /* 0x0B05EE */
    }
    r->a[7] += 4u;                                    /* 0x0B05F0 */
}

/* ROM 0x0AE7D8: update the counter and duration selected by D3. */
static int extend_pickup(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t kind = rd32(m, 0x0AE82Cu + (int32_t)(int16_t)r->d[3] * 4);
    uint32_t counter, timer, ret;
    uint16_t limit;
    switch (kind) {
    case 0x0AE7F0u:                                   /* ROM 0x0AE7F0: type 0 */
        counter = a5 + 0x6A7Au;                       /* 0x0AE7F0 */
        timer = a5 + 0x25Au;                          /* 0x0AE7FA */
        ret = 0x0AE7FAu;                              /* 0x0AE7F4 */
        limit = 3u;                                   /* 0x0AE7FE */
        break;
    case 0x0AE804u:                                   /* ROM 0x0AE804: type 1 */
        counter = a5 + 0x6A78u;                       /* 0x0AE804 */
        timer = a5 + 0x252u;                          /* 0x0AE80E */
        ret = 0x0AE80Eu;                              /* 0x0AE808 */
        limit = 3u;                                   /* 0x0AE812 */
        break;
    case 0x0AE818u:                                   /* ROM 0x0AE818: type 2 */
        counter = a5 + 0x6A79u;                       /* 0x0AE818 */
        timer = a5 + 0x24Au;                          /* 0x0AE822 */
        ret = 0x0AE822u;                              /* 0x0AE81C */
        limit = 1u;                                   /* 0x0AE826 */
        break;
    default:
        return -1;
    }

    push_long(m, r, 0x0AE7DEu);                        /* 0x0AE7D8 */
    r->a[0] = counter;
    push_long(m, r, ret);
    count_pickup(m, r);
    r->a[3] = timer;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | limit;
    r->a[7] += 4u;                                    /* 0x0AE802 / 0x0AE816 / 0x0AE82A */
    uint32_t dest = timer + (int32_t)(int16_t)r->d[1];
    uint8_t duration = (uint8_t)(rd8(m, dest) + 7u);   /* 0x0AE7DE–0x0AE7E2 */
    if ((int8_t)limit < (int8_t)duration)               /* 0x0AE7E4–0x0AE7E6 */
        duration = (uint8_t)limit;                    /* 0x0AE7E8 */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | duration;
    wr8(m, dest, duration);                           /* 0x0AE7EA */
    r->a[7] += 4u;                                    /* 0x0AE7EE */
    return 0;
}

/* ROM 0x0AE84C: increase the pickup level, capped at three. */
static void raise_level(const f3mem_t *m, f3regs_t *r)
{
    uint16_t amount = (uint16_t)(r->d[5] + 1u);         /* 0x0AE84C */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | amount;
    uint32_t dest = r->a[5] + 0x262u + (int32_t)(int16_t)r->d[1];
    uint8_t level = (uint8_t)(rd8(m, dest) + amount);   /* 0x0AE84E–0x0AE854 */
    if ((int8_t)level > 3)                             /* 0x0AE856–0x0AE85A */
        level = 3u;                                   /* 0x0AE85C */
    r->d[4] = (r->d[4] & 0xFFFFFF00u) | level;
    wr8(m, dest, level);                               /* 0x0AE860 */
    r->a[7] += 4u;                                     /* 0x0AE866 */
}

int Bb_0AEF70(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t side = (int16_t)rd16(m, a4 + 6u) >= 0xA0; /* 0x0AEF70–0x0AEF7A */
    r->d[5] = (r->d[5] & 0xFFFF0000u) | side;
    r->a[7] -= 2u;
    wr16(m, r->a[7], side);                           /* 0x0AEF7E */
    push_long(m, r, 0x0AEF86u);                        /* 0x0AEF80 */
    clear_pending(m, r);
    r->a[7] += 2u;                                    /* 0x0AEF86 */
    push_long(m, r, 0x0AEF8Cu);                        /* 0x0AEF88 */
    if (Bb_0AF058(m, r) < 0)
        return -1;

    push_long(m, r, 0x0AEF92u);                        /* 0x0AEF8C */
    uint32_t color_handler = rd32(m, 0x0AF1C4u + (int32_t)(int16_t)r->d[5] * 4);
    uint16_t kind;
    switch (color_handler) {
    case 0x0AEFD2u:                                   /* ROM 0x0AEFD2: color 0 */
        kind = 0u;                                   /* 0x0AEFD2 / 0x0AEFD6 */
        break;
    case 0x0AEFCAu:                                   /* ROM 0x0AEFCA: color 1 */
        kind = 1u;                                   /* 0x0AEFCA / 0x0AEFCE */
        break;
    case 0x0AEFBCu:                                   /* ROM 0x0AEFBC: color 2 */
        kind = 2u;                                   /* 0x0AEFBC / 0x0AEFC0 */
        break;
    case 0x0AEFC4u:                                   /* ROM 0x0AEFC4: color 3 */
        r->d[5] &= 0xFFFF0000u;                       /* 0x0AEFC4 */
        raise_level(m, r);                            /* 0x0AEFC6 */
        goto launch;
    default:
        return -1;
    }
    r->d[3] = (r->d[3] & 0xFFFF0000u) | kind;
    if (extend_pickup(m, r) < 0)
        return -1;

launch:
    wr8(m, a4 + 3u, rd8(m, a4 + 3u) | 0x40u);        /* 0x0AEF92 */
    wr8(m, a4 + 0x24u, 0x50u);                        /* 0x0AEF98 */
    wr32(m, a4 + 0x2Cu, 0xFFFF8001u);                 /* 0x0AEF9E */
    wr32(m, a4 + 0x28u, 0xFFFE0002u);                 /* 0x0AEFA6 */
    if ((int16_t)rd16(m, a4 + 6u) > 0xA0)             /* 0x0AEFAE–0x0AEFB4 */
        wr32(m, a4 + 0x2Cu, 0x00007FFFu);             /* 0x0AEFB6 */
    r->a[7] += 4u;                                    /* 0x0AEFBA */
    return 0;
}
