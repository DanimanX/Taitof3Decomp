/* ROM 0x0D8330: initialize the enemy with palette group 14, mode 4
 * and timers from the shared enemy tables.
 * Fixed (stack compare): 0x01BC70 and 0x0C95AA movem frames added (palette d0-d2/a0, timers d0-d2)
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

int Bb_0D8330(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t saved_d0 = r->d[0], saved_a0 = r->a[0];
    uint16_t slot, sequence;

    push_movem(m, r, 0x0101u);                       /* 0x0D8330 */
    push_long(m, r, 0x0D83C4u);                     /* 0x0D8334 */
    push_word(m, r, 14u);                            /* 0x0D8338 */
    push_long(m, r, 0x0D8342u);                     /* 0x0D833C */
    if (cached_palette(m, r) < 0)
        return -1;
    slot = rd16(m, r->a[7]);                          /* 0x0D8342 */
    r->a[7] += 6u;                                    /* 0x0D8344 */
    if (slot == 0u) {                                 /* 0x0D8348-0x0D834A */
        wr32(m, enemy, 0u);                           /* 0x0D834E-0x0D8350 */
        goto out;
    }
    wr8(m, enemy + 0xEu, (uint8_t)slot);              /* 0x0D8352 */
    wr8(m, enemy + 0x5Eu, (uint8_t)slot);             /* 0x0D8356 */
    wr16(m, enemy + 4u, 0x14u);                      /* 0x0D835A */
    wr16(m, enemy + 0x10u, 0u);                      /* 0x0D8360 */
    wr16(m, enemy + 0x12u, 0x100u);                  /* 0x0D8366 */
    wr8(m, enemy + 0xEu, 0u);                        /* 0x0D836C */
    wr16(m, enemy + 0x18u, 0x8588u);               /* 0x0D8372 */
    sequence = rd16(m, a5 + 0x6E7Au);                /* 0x0D8378 */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);   /* 0x0D837C */
    wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0D8380 */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);             /* 0x0D8384 */
    push_long(m, r, enemy);                          /* 0x0D8388 */
    push_word(m, r, 4u);                             /* 0x0D838A */
    push_long(m, r, 0x0D8394u);                     /* 0x0D838E */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                    /* 0x0D8394 */
    push_long(m, r, 0x0D839Eu);                     /* 0x0D8398 */
    select_timers(m, r);
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 4u);     /* 0x0D839E */
    wr16(m, enemy + 0x76u, 0u);                      /* 0x0D83A4 */
    wr8(m, enemy + 0x66u, 0u);                       /* 0x0D83A8 */
    wr8(m, enemy + 0x60u, 0u);                       /* 0x0D83AC */
    wr8(m, enemy + 0x61u, 0u);                       /* 0x0D83B0 */
    wr8(m, enemy + 0x67u, 0u);                       /* 0x0D83B4 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u));    /* 0x0D83B8 */

out:
    r->d[0] = saved_d0;                               /* 0x0D83BE movem.l */
    r->a[0] = saved_a0;
    r->a[7] = sp + 4u;                               /* 0x0D83C2 rts */
    return 0;
}
