/* ROM 0x0D30A8: initialize the enemy with palette group 5 and mode 4. */
#include "bb_auto.h"

/* ROM 0x01BC70: look up the cached enemy palette or report a full cache. */
static int enemy_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t group = rd16(m, sp + 4u);                   /* 0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (int16_t)group); /* 0x01BC78 */

    push_movem(m, r, 0x0107u);                           /* 0x01BC70 */
    if (slot == 0u && ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u))
        return -1;                                      /* 0x01BC7E-0x01BCC8: allocation uses Line-A */
    wr16(m, sp + 4u, slot);                              /* 0x01BCCA-0x01BCD0 */
    r->a[7] = sp + 4u;                                   /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: assign timers from the two rotating enemy timer tables. */
static void init_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t first = rd8(m, a5 + 0x6EC8u);
    uint8_t second = rd8(m, a5 + 0x6EC9u);

    push_movem(m, r, 0x0007u);                           /* 0x0C95AA */
    if ((int8_t)first > 0x14) first = 0u;                /* 0x0C95B2-0x0C95BA */
    if ((int8_t)second > 0x14) second = 0u;              /* 0x0C95BE-0x0C95C6 */
    uint16_t timer = rd16(m, 0x0C94F4u + 2u * first);    /* 0x0C95CA-0x0C95CE */
    if (timer & 0x80u) {                                 /* 0x0C95D4-0x0C95DC */
        timer = rd16(m, 0x0C94F4u);
        first = 0u;
    }
    wr16(m, a6 + 0x7Au, timer);                          /* 0x0C95E0 */
    timer = rd16(m, 0x0C951Eu + 2u * second);             /* 0x0C95E4-0x0C95E8 */
    if (timer & 0x80u) {                                 /* 0x0C95EE-0x0C95F6 */
        timer = rd16(m, 0x0C951Eu);
        second = 0u;
    }
    wr16(m, a6 + 0x78u, timer);                          /* 0x0C95FA */
    wr8(m, a5 + 0x6EC8u, first + 1u);                    /* 0x0C95FE */
    wr8(m, a5 + 0x6EC9u, second + 1u);                   /* 0x0C9602 */
    r->a[7] += 16u;                                     /* 0x0C9606-0x0C960A */
}

int Bb_0D30A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];

    push_movem(m, r, 0x0101u);                           /* 0x0D30A8 */
    push_long(m, r, 0x0D313Cu);                          /* 0x0D30AC */
    push_word(m, r, 5u);                                 /* 0x0D30B0 */
    push_long(m, r, 0x0D30BAu);                          /* 0x0D30B4 */
    if (enemy_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);                    /* 0x0D30BA */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                      /* 0x0D30BC */
    if (slot == 0u) {                                    /* 0x0D30C0-0x0D30C2 */
        wr32(m, a6, 0u);                                 /* 0x0D30C6 */
        goto restore;
    }
    wr8(m, a6 + 0xEu, (uint8_t)slot);                    /* 0x0D30CA */
    wr8(m, a6 + 0x5Eu, (uint8_t)slot);                   /* 0x0D30CE */
    wr16(m, a6 + 4u, 0x14u);                             /* 0x0D30D2 */
    wr16(m, a6 + 0x10u, 0u);                             /* 0x0D30D8 */
    wr16(m, a6 + 0x12u, 0x100u);                         /* 0x0D30DE */
    wr8(m, a6 + 0xEu, 0u);                               /* 0x0D30E4 */
    wr16(m, a6 + 0x18u, 0x8488u);                        /* 0x0D30EA */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);           /* 0x0D30F0 */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu);        /* 0x0D30F4 */
    wr16(m, a6 + 0x12u, 0x100u + (sequence & 0x3Fu));    /* 0x0D30F8 */
    wr16(m, a5 + 0x6E7Au, (uint16_t)(sequence + 2u));     /* 0x0D30FC */
    push_long(m, r, a6);                                 /* 0x0D3100 */
    push_word(m, r, 4u);                                 /* 0x0D3102 */
    push_long(m, r, 0x0D310Cu);                          /* 0x0D3106 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                      /* 0x0D310C */
    push_long(m, r, 0x0D3116u);                          /* 0x0D3110 */
    init_timers(m, r);
    wr8(m, a6 + 2u, rd8(m, a6 + 2u) | 4u);              /* 0x0D3116 */
    wr16(m, a6 + 0x76u, 0u);                             /* 0x0D311C */
    wr8(m, a6 + 0x66u, 0u);                              /* 0x0D3120 */
    wr8(m, a6 + 0x60u, 0u);                              /* 0x0D3124 */
    wr8(m, a6 + 0x61u, 0u);                              /* 0x0D3128 */
    wr8(m, a6 + 0x67u, 0u);                              /* 0x0D312C */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x78u));            /* 0x0D3130 */

restore:
    r->d[0] = rd32(m, r->a[7]);                          /* 0x0D3136 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 12u;                                     /* 0x0D313A */
    return 0;
}
