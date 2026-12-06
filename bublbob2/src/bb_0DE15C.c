/* ROM 0x0DE15C: initialize the enemy if its palette slot is available. 
 * Fixed: added the 0x01BC70 d0-d2/a0 and 0x0C95AA d0-d2 movem saves.
 */
#include "bb_auto.h"

/* ROM 0x01BC70: return a cached palette slot or report a full cache. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];
    uint32_t result = r->a[7] + 4u;                    /* 0x01BC70-0x01BC74 */
    uint32_t cache = r->a[5] + 0x32Bu;
    int16_t group = (int16_t)rd16(m, result);
    uint8_t slot = rd8(m, cache + (uint32_t)(int32_t)group); /* 0x01BC78 */

    wr32(m, E - 16u, r->d[0]);                         /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    wr32(m, E - 12u, r->d[1]);
    wr32(m, E - 8u, r->d[2]);
    wr32(m, E - 4u, r->a[0]);

    if (slot != 0u) {                                  /* 0x01BC7E */
        wr16(m, result, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA */
    } else {
        if ((uint8_t)(rd8(m, cache - 1u) - 8u) & 0x80u) /* 0x01BC80-0x01BC8A */
            return -1; /* 0x01BCC0 (no capture reaches it yet, not counted): Line-A upload */
        wr16(m, result, 0u);                           /* 0x01BCD0 */
    }
    r->a[7] += 4u;                                     /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: cycle the two timer tables into enemy offsets 0x7A and 0x78. */
static void select_timers(const f3mem_t *m, f3regs_t *r)
{
    uint32_t E = r->a[7];

    wr32(m, E - 12u, r->d[0]);                        /* 0x0C95AA movem.l d0-d2,-(a7) */
    wr32(m, E - 8u, r->d[1]);
    wr32(m, E - 4u, r->d[2]);
    for (unsigned i = 0; i < 2u; ++i) {
        uint32_t counter = r->a[5] + 0x6EC8u + i;
        uint32_t table = 0x0C94F4u + 0x2Au * i;
        uint8_t index = rd8(m, counter);
        if ((int8_t)index > 0x14)                     /* 0x0C95AE-0x0C95C6 */
            index = 0u;
        uint16_t timer = rd16(m, table + index * 2u); /* 0x0C95CA-0x0C95CE, 0x0C95E4-0x0C95E8 */
        if (timer & 0x80u) {                          /* 0x0C95D4-0x0C95DC, 0x0C95EE-0x0C95F6 */
            index = 0u;
            timer = rd16(m, table);
        }
        wr16(m, r->a[6] + 0x7Au - 2u * i, timer);   /* 0x0C95E0, 0x0C95FA */
        wr8(m, counter, index + 1u);                 /* 0x0C95FE, 0x0C9602 */
    }
    r->a[7] = E + 4u;                                 /* 0x0C9606 movem.l (a7)+ ; 0x0C960A rts */
}

int Bb_0DE15C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6], a5 = r->a[5], sp = r->a[7];
    uint32_t d0 = r->d[0];
    push_movem(m, r, 1u);                         /* 0x0DE15C */
    push_long(m, r, 0x0DE1F0u);                   /* 0x0DE160 */
    push_word(m, r, 1u);                          /* 0x0DE164 */
    push_long(m, r, 0x0DE16Eu);                   /* 0x0DE168 */
    if (cached_palette(m, r) < 0)
        return -1;
    uint16_t slot = rd16(m, r->a[7]);             /* 0x0DE16E */
    r->d[0] = set_word(r->d[0], slot);
    r->a[7] += 6u;                                /* 0x0DE170 */
    if (slot == 0u) {                             /* 0x0DE174-0x0DE176 */
        wr32(m, enemy, 0u);                       /* 0x0DE17A-0x0DE17C */
        goto out;
    }
    wr8(m, enemy + 0xEu, (uint8_t)slot);           /* 0x0DE17E */
    wr8(m, enemy + 0x5Eu, (uint8_t)slot);          /* 0x0DE182 */
    wr16(m, enemy + 4u, 0x14u);                   /* 0x0DE186 */
    wr16(m, enemy + 0x10u, 0u);                   /* 0x0DE18C */
    wr16(m, enemy + 0x12u, 0x100u);               /* 0x0DE192 */
    wr16(m, enemy + 0x18u, 0x8387u);              /* 0x0DE198 */
    uint16_t sequence = rd16(m, a5 + 0x6E7Au);    /* 0x0DE19E */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu); /* 0x0DE1A2 */
    wr16(m, enemy + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0DE1A6 */
    wr16(m, a5 + 0x6E7Au, sequence + 2u);         /* 0x0DE1AA */
    push_long(m, r, enemy);                       /* 0x0DE1AE */
    push_word(m, r, 4u);                          /* 0x0DE1B0 */
    push_long(m, r, 0x0DE1BAu);                   /* 0x0DE1B4 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                                /* 0x0DE1BA */
    push_long(m, r, 0x0DE1C4u);                   /* 0x0DE1BE */
    select_timers(m, r);
    wr8(m, enemy + 2u, rd8(m, enemy + 2u) | 4u);  /* 0x0DE1C4 */
    wr8(m, enemy + 0x60u, (rd8(m, enemy) & 2u) ? 1u : 2u); /* 0x0DE1CA-0x0DE1D6 */
    wr16(m, enemy + 0x64u, 0u);                   /* 0x0DE1DC */
    wr8(m, enemy + 0x61u, 0u);                    /* 0x0DE1E0 */
    wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u)); /* 0x0DE1E4 */

out:
    r->d[0] = d0;                                 /* 0x0DE1EA */
    r->a[7] = sp + 4u;                            /* 0x0DE1EE */
    return 0;
}
