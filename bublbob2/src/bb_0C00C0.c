/* ROM 0x0C00C0: execute the overlapping byte operations and initialize the enemy. */
/* Fixed: 0x01BC70 palette now writes its movem.l d0-d2/a0,-(a7) frame. */
#include "bb_auto.h"

/* ROM 0x01BC70: resolve a cached enemy palette or report exhausted slots. */
static int palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t arg = sp + 4u;                                          /* 0x01BC74 */
    uint32_t pool = r->a[5] + 0x32Au;
    uint8_t cached;

    /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, sp - 16u, r->d[0]); wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);  wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 16u;
    cached = rd8(m, pool + 1u + (int16_t)rd16(m, arg));                /* 0x01BC78 */
    if (cached != 0u) {                                              /* 0x01BC7E */
        wr16(m, arg, (uint16_t)((r->d[2] & 0xFF00u) | cached));       /* 0x01BCCA–0x01BCCE */
    } else if (((uint8_t)(rd8(m, pool) - 8u) & 0x80u) == 0u) {        /* 0x01BC80–0x01BC8A */
        wr16(m, arg, 0u);                                            /* 0x01BCD0 */
    } else {
        return -1;                                                  /* 0x01BC8C–0x01BCC8 Line-A palette load */
    }
    r->d[0] = rd32(m, r->a[7]);                                      /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] = sp + 4u;                                               /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: advance the two enemy parameter sequences. */
static void enemy_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];                             /* 0x0C95AA–0x0C95B0 */
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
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
    r->a[7] += 4u;                                                   /* 0x0C9606–0x0C960A */
}

int Bb_0C00C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], sp = r->a[7];
    for (unsigned reg = 2; reg <= 5; ++reg) {                       /* 0x0C00C0, 0x0C00C4, 0x0C00C8, 0x0C00CC */
        uint32_t addr = r->a[reg]++;
        wr8(m, addr, rd8(m, addr) & 0x0Au);
    }
    uint32_t a5 = r->a[5];
    r->d[0] |= 0xFFu;                                               /* 0x0C00D0 */
    uint32_t saved = r->d[0];
    push_long(m, r, saved);                                         /* 0x0C00D4 */
    push_long(m, r, 0x0C0192u);                                     /* 0x0C00D8 */
    push_word(m, r, 1u);                                            /* 0x0C00DC */
    push_long(m, r, 0x0C00E6u);                                     /* 0x0C00E0 */
    if (palette(m, r) < 0)
        return -1;
    uint16_t color = rd16(m, r->a[7]);                               /* 0x0C00E6 */
    r->a[7] += 6u;                                                  /* 0x0C00E8 */
    r->d[0] = set_word(r->d[0], color);
    if (!color) {                                                   /* 0x0C00EC–0x0C00EE */
        wr32(m, a6, 0u);                                            /* 0x0C00F2–0x0C00F4 */
    } else {
        wr8(m, a6 + 0x0Eu, (uint8_t)color);                          /* 0x0C00F8 */
        wr8(m, a6 + 0x5Eu, (uint8_t)color);                          /* 0x0C00FC */
        wr16(m, a6 + 4u, 0x14u);                                    /* 0x0C0100 */
        wr16(m, a6 + 0x10u, 0u);                                    /* 0x0C0106 */
        wr16(m, a6 + 0x12u, 0x100u);                                /* 0x0C010C */
        wr8(m, a6 + 0x0Eu, 0u);                                     /* 0x0C0112 */
        wr16(m, a6 + 0x18u, 0x8081u);                               /* 0x0C0118 */
        uint16_t seed = rd16(m, a5 + 0x6E7Au);                      /* 0x0C011E */
        r->d[0] = set_word(r->d[0], seed & 0x3Fu);                  /* 0x0C0122 */
        wr16(m, a6 + 0x12u, (uint16_t)(rd16(m, a6 + 0x12u) + (uint16_t)r->d[0])); /* 0x0C0126 */
        wr16(m, a5 + 0x6E7Au, (uint16_t)(seed + 2u));                /* 0x0C012A */
        push_long(m, r, 0x0C0134u);                                 /* 0x0C012E */
        enemy_parameters(m, r);
        wr16(m, a6 + 0x76u, 0u);                                    /* 0x0C0134 */
        wr16(m, a6 + 0x60u, 0u);                                    /* 0x0C0138 */
        wr8(m, a6 + 0x62u, 0u);                                     /* 0x0C013C */
        wr8(m, a6 + 0x63u, 0u);                                     /* 0x0C0140 */
        wr8(m, a6 + 0x64u, 0u);                                     /* 0x0C0144 */
        wr8(m, a6 + 0x65u, 0u);                                     /* 0x0C0148 */
        wr16(m, a6 + 0x66u, 0u);                                    /* 0x0C014C */
        wr8(m, a6 + 0x68u, 0u);                                     /* 0x0C0150 */
        wr8(m, a6 + 0x69u, 0u);                                     /* 0x0C0154 */
        wr8(m, a6 + 0x6Cu, 0u);                                     /* 0x0C0158 */
        push_long(m, r, a6);                                        /* 0x0C015C */
        push_word(m, r, 1u);                                        /* 0x0C015E */
        push_long(m, r, 0x0C0168u);                                 /* 0x0C0162 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                                              /* 0x0C0168 */
        wr8(m, a6 + 0x62u, (rd8(m, a6) >> 1) & 1u);                 /* 0x0C016C–0x0C0176 */
        wr8(m, a6 + 0x64u, 0u);                                     /* 0x0C017C */
        wr8(m, a6 + 0x65u, 0u);                                     /* 0x0C0180 */
        wr8(m, a6 + 0x63u, 0u);                                     /* 0x0C0184 */
        wr8(m, a6 + 0x69u, 0u);                                     /* 0x0C0188 */
    }
    r->d[0] = saved;                                                /* 0x0C018C */
    r->a[7] = sp + 4u;                                              /* 0x0C0190 */
    return 0;
}
