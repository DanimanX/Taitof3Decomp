/* ROM 0x0D90A0: initialize the enemy with palette group 12, mode 4
 * and timers from the shared enemy tables.
 * Fixed (stack compare): same 0x01BC70 + 0x0C95AA movem frames
 */
#include "bb_auto.h"

/* ROM 0x01BC70: retrieve a cached palette slot, or zero when full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t cache = r->a[5] + 0x32Bu;
    uint32_t result;
    int16_t group;
    uint8_t slot;

    push_movem(m, r, 0x0107u);                        /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    uint32_t sp = r->a[7];
    result = sp + 0x14u;                             /* 0x01BC74 */
    r->d[1] = set_word(r->d[1], rd16(m, result));
    group = (int16_t)rd16(m, result);
    slot = rd8(m, cache + (uint32_t)(int32_t)group);  /* 0x01BC78 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | slot;
    if (slot != 0u) {                                 /* 0x01BC7E */
        wr16(m, result, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x01BCCA-0x01BCCE */
    } else {
        if ((uint8_t)(rd8(m, cache - 1u) - 8u) & 0x80u) /* 0x01BC80-0x01BC8A */
            return -1;                               /* 0x01BCC0: uncaptured Line-A upload */
        wr16(m, result, 0u);                          /* 0x01BCD0 */
    }
    r->d[0] = rd32(m, sp);                            /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;
    r->a[7] += 4u;                                    /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: select timer words and advance the two table indices. */
static void select_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], enemy = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);
    uint16_t timer;

    push_movem(m, r, 0x0007u);                        /* 0x0C95AA movem.l d0-d2,-(a7) */
    uint32_t sp = r->a[7];

    if ((int8_t)first > 0x14)                         /* 0x0C95B2-0x0C95BA */
        first = 0u;
    if ((int8_t)second > 0x14)                        /* 0x0C95BE-0x0C95C6 */
        second = 0u;
    timer = rd16(m, 0x0C94F4u + first * 2u);         /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) {                              /* 0x0C95D4-0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, enemy + 0x7Au, timer);                    /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + second * 2u);         /* 0x0C95E4-0x0C95E8 */
    if (timer & 0x80u) {                              /* 0x0C95EE-0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, enemy + 0x78u, timer);                    /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, first + 1u);                /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, second + 1u);               /* 0x0C9602 */
    r->d[0] = rd32(m, sp);                            /* 0x0C9606 movem.l (a7)+,d0-d2 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[7] = sp + 12u;
    r->a[7] += 4u;                                    /* 0x0C960A rts */
}

int Bb_0D90A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_a0 = r->a[0];
    uint16_t slot, sequence;

    push_movem(m, r, 0x0101u);                       /* 0x0D90A0 */
    push_long(m, r, 0x0D9138u);                     /* 0x0D90A4 */
    push_word(m, r, 12u);                            /* 0x0D90A8 */
    push_long(m, r, 0x0D90B2u);                     /* 0x0D90AC */
    if (cached_palette(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                          /* 0x0D90B2 */
    r->a[7] += 6u;                                    /* 0x0D90B4 */
    if (slot == 0u) {                                 /* 0x0D90B8-0x0D90BA */
        wr32(m, enemy, 0u);                           /* 0x0D90BE-0x0D90C0 */
        goto out;
    }
    wr8(m, enemy + 0xEu, (uint8_t)slot);              /* 0x0D90C2 */
    wr8(m, enemy + 0x5Eu, (uint8_t)slot);             /* 0x0D90C6 */
    wr16(m, enemy + 4u, 0x14u);                      /* 0x0D90CA */
    wr16(m, enemy + 0x10u, 0u);                      /* 0x0D90D0 */
    wr16(m, enemy + 0x12u, 0x100u);                  /* 0x0D90D6 */
    wr8(m, enemy + 0xEu, 0u);                        /* 0x0D90DC */
    wr16(m, enemy + 0x18u, 0x8388u);               /* 0x0D90E2 */
    sequence = rd16(m, a5 + 0x6E7Au);                /* 0x0D90E8 */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);   /* 0x0D90EC */
    wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0D90F0 */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);             /* 0x0D90F4 */
    push_long(m, r, enemy);                          /* 0x0D90F8 */
    push_word(m, r, 4u);                             /* 0x0D90FA */
    push_long(m, r, 0x0D9104u);                     /* 0x0D90FE */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0D9104 */
    push_long(m, r, 0x0D910Eu);                     /* 0x0D9108 */
    select_timers(m, r);
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 4u);     /* 0x0D910E */
    wr16(m, enemy + 0x76u, 0u);                      /* 0x0D9114 */
    wr8(m, enemy + 0x66u, 0u);                       /* 0x0D9118 */
    wr8(m, enemy + 0x60u, 0u);                       /* 0x0D911C */
    wr8(m, enemy + 0x61u, 0u);                       /* 0x0D9120 */
    wr8(m, enemy + 0x69u, 0u);                       /* 0x0D9124 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u));    /* 0x0D9128 */
    wr8(m, enemy + 0x68u, 0u);                       /* 0x0D912E */

out:
    r->d[0] = saved_d0;                               /* 0x0D9132 movem.l */
    r->a[0] = saved_a0;
    r->a[7] = sp + 4u;                                /* 0x0D9136 rts */
    return 0;
}
