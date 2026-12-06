/* ROM 0x0BE5D8: execute the overlapping byte operations and initialize the enemy. */
/* Fixed: the 0x01BC70 movem.l d0-d2/a0 and 0x0C95AA movem.l d0-d2 save
 * frames are now written where the ROM writes them. */
#include "bb_auto.h"

static void clear_bits(const f3mem_t *m, uint32_t addr, uint8_t mask)
{
    wr8(m, addr, rd8(m, addr) & mask);
}

/* ROM 0x01BC70: resolve a cached enemy palette or report exhausted slots. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t pool = r->a[5] + 0x32Au;
    uint32_t sp = r->a[7];
    uint8_t cached;

    r->a[7] = sp - 16u;                                              /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->d[2]);
    wr32(m, r->a[7] + 12u, r->a[0]);
    cached = rd8(m, pool + 1u + (int16_t)rd16(m, r->a[7] + 0x14u)); /* 0x01BC74–0x01BC78 */
    if (cached != 0u) {                                              /* 0x01BC7E */
        wr16(m, r->a[7] + 0x14u, (uint16_t)((r->d[2] & 0xFF00u) | cached)); /* 0x01BCCA–0x01BCCE */
    } else if (((uint8_t)(rd8(m, pool) - 8u) & 0x80u) == 0u) {        /* 0x01BC80–0x01BC8A */
        wr16(m, r->a[7] + 0x14u, 0u);                                /* 0x01BCD0 */
    } else {
        return -1;                                                  /* 0x01BC8C–0x01BCC8 Line-A palette load */
    }
    r->a[7] = sp + 4u;                                               /* 0x01BCD6–0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences. */
static void enemy_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];                             /* 0x0C95AA–0x0C95B0 */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);

    push_movem(m, r, 0x0007u);                                       /* 0x0C95AA movem.l d0-d2,-(a7) */
    if ((int8_t)first > 0x14) first = 0u;                            /* 0x0C95B2–0x0C95BA */
    if ((int8_t)second > 0x14) second = 0u;                           /* 0x0C95BE–0x0C95C6 */
    uint16_t a = rd16(m, 0x0C94F4u + 2u * first);                     /* 0x0C95CA–0x0C95CE */
    uint16_t b = rd16(m, 0x0C951Eu + 2u * second);                    /* 0x0C95E4–0x0C95E8 */
    if (a & 0x0080u) {                                               /* 0x0C95D4–0x0C95DC */
        a = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, a6 + 0x7Au, a);                                          /* 0x0C95E0 */
    if (b & 0x0080u) {                                               /* 0x0C95EE–0x0C95F6 */
        b = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, a6 + 0x78u, b);                                          /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, (uint8_t)(first + 1u));                     /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, (uint8_t)(second + 1u));                    /* 0x0C9602 */
    r->a[7] += 12u;                                                  /* 0x0C9606–0x0C960A */
}

int Bb_0BE5D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t index = (uint32_t)(int32_t)(int16_t)r->d[0];
    uint8_t mask = (uint8_t)~(1u << (r->d[0] & 7u));
    clear_bits(m, r->a[4] + index + 10u, mask);                      /* 0x0BE5D8 */
    clear_bits(m, a5 + index + 10u, mask);                           /* 0x0BE5DC */
    r->d[0] |= 0xFFu;                                                /* 0x0BE5E0 */
    clear_bits(m, r->a[3] + 3u, 0x7Fu);                             /* 0x0BE5E4 */
    clear_bits(m, r->a[4] + 3u, 0x7Fu);                             /* 0x0BE5E8 */
    clear_bits(m, a5 + 3u, 0x7Fu);                                  /* 0x0BE5EC */
    clear_bits(m, a6 + 3u, 0x7Fu);                                  /* 0x0BE5F0 */
    index = (uint32_t)(int32_t)(int16_t)r->d[0];                     /* 0x0BE5F4 */
    clear_bits(m, r->a[1] + index + 8u, 0x7Fu);                     /* 0x0BE5F8 */
    clear_bits(m, r->a[2] + index + 8u, 0x7Fu);                     /* 0x0BE5FC */
    clear_bits(m, r->a[3] + index + 8u, 0x7Fu);                     /* 0x0BE600 */
    clear_bits(m, r->a[2] + index + 8u, 0x7Fu);                     /* 0x0BE604 */
    /* 0x0BE608 leaves the already-set low byte of D0 unchanged. */
    clear_bits(m, sp + 10u, 0x7Fu);                                 /* 0x0BE60C */
    clear_bits(m, r->a[0] + index + 10u, 0x7Fu);                     /* 0x0BE610 */
    uint32_t saved = r->d[0];                                       /* 0x0BE614–0x0BE618 */
    push_long(m, r, saved);
    push_long(m, r, 0x0BE6B0u);                                     /* 0x0BE61C */
    push_word(m, r, 1u);                                            /* 0x0BE620 */
    push_long(m, r, 0x0BE62Au);                                     /* 0x0BE624 */
    if (palette(m, r) < 0)
        return -1;
    uint16_t color = rd16(m, r->a[7]);                               /* 0x0BE62A */
    r->a[7] += 6u;                                                  /* 0x0BE62C */
    r->d[0] = set_word(r->d[0], color);
    if (!color) {                                                   /* 0x0BE630–0x0BE638 */
        wr32(m, a6, 0u);
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)color);                          /* 0x0BE63A */
        wr8(m, a6 + 0x5Eu, (uint8_t)color);                          /* 0x0BE63E */
        wr16(m, a6 + 4u, 0x14u);                                    /* 0x0BE642 */
        wr16(m, a6 + 0x10u, 0u);                                    /* 0x0BE648 */
        wr16(m, a6 + 0x12u, 0x100u);                                /* 0x0BE64E */
        wr8(m, a6 + 0x0Eu, 0u);                                     /* 0x0BE654 */
        wr16(m, a6 + 0x18u, 0x8687u);                               /* 0x0BE65A */
        uint16_t seed = rd16(m, a5 + 0x6E7Au);                      /* 0x0BE660 */
        r->d[0] = set_word(r->d[0], seed & 0x3Fu);                  /* 0x0BE664 */
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0BE668 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u));                /* 0x0BE66C */
        push_long(m, r, a6);                                        /* 0x0BE670 */
        push_word(m, r, 4u);                                        /* 0x0BE672 */
        push_long(m, r, 0x0BE67Cu);                                 /* 0x0BE676 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                              /* 0x0BE67C */
        push_long(m, r, 0x0BE686u);                                 /* 0x0BE680 */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                                    /* 0x0BE686 */
        wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 4u);                      /* 0x0BE68A */
        wr8(m, a6 + 0x60u, 2u);                                     /* 0x0BE690 */
        if (rd8(m, a6) & 2u)                                       /* 0x0BE696–0x0BE69A */
            wr8(m, a6 + 0x60u, 1u);                                 /* 0x0BE69C */
        wr8(m, a6 + 0x61u, 0u);                                     /* 0x0BE6A2 */
        wr16(m, a6 + 0x62u, 0u);                                    /* 0x0BE6A6 */
    }
    r->d[0] = saved;                                                /* 0x0BE6AA */
    r->a[7] = sp + 4u;                                              /* 0x0BE6AE */
    return 0;
}
