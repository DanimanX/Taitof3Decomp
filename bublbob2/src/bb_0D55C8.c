/* ROM 0x0D55C8: initialize the enemy's palette, mode, direction and speed. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette or zero when the pool is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    uint16_t index = rd16(m, sp + 4u);        /* 0x01BC70-0x01BC74 */
    uint8_t cached = rd8(m, a5 + 0x32Bu + (uint32_t)(int32_t)(int16_t)index); /* 0x01BC78 */

    if (cached != 0u) {                       /* 0x01BC7E, 0x01BCCA-0x01BCCE */
        wr16(m, sp + 4u, (uint16_t)((r->d[2] & 0xFF00u) | cached));
    } else if ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) { /* 0x01BC80-0x01BC8A */
        /* 0x01BC8C-0x01BCC8 (no capture reaches it yet, not counted): Line-A palette upload. */
        return -1;
    } else {
        wr16(m, sp + 4u, 0u);                /* 0x01BCD0 */
    }
    r->a[7] = sp + 4u;                        /* 0x01BCD6-0x01BCDA */
    return 0;
}

/* ROM 0x0C95AA: select the enemy's timing and speed from cyclic ROM tables. */
static void load_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t counters = r->a[5] + 0x6EC8u;
    uint8_t timing = rd8(m, counters);
    uint8_t speed = rd8(m, counters + 1u);
    uint16_t value, speed_index;

    if ((int8_t)timing > 0x14) timing = 0u;   /* 0x0C95AA-0x0C95BA */
    if ((int8_t)speed > 0x14) speed = 0u;     /* 0x0C95BE-0x0C95C6 */
    value = rd16(m, 0x0C94F4u + timing * 2u); /* 0x0C95CA-0x0C95CE */
    if (value & 0x80u) {                      /* 0x0C95D4-0x0C95DC */
        timing = 0u;
        value = rd16(m, 0x0C94F4u);
    }
    wr16(m, r->a[6] + 0x7Au, value);          /* 0x0C95E0 */
    speed_index = (uint16_t)((value & 0xFF00u) | speed); /* 0x0C95E4 */
    value = rd16(m, 0x0C951Eu + (uint32_t)((int16_t)speed_index * 2)); /* 0x0C95E8 */
    if (value & 0x80u) {                      /* 0x0C95EE-0x0C95F6 */
        speed = 0u;
        value = rd16(m, 0x0C951Eu);
    }
    wr16(m, r->a[6] + 0x78u, value);          /* 0x0C95FA */
    wr8(m, counters, (uint8_t)(timing + 1u)); /* 0x0C95FE */
    wr8(m, counters + 1u, (uint8_t)(speed + 1u)); /* 0x0C9602 */
    r->a[7] += 4u;                            /* 0x0C9606-0x0C960A */
}

int Bb_0D55C8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], enemy = r->a[6];
    uint32_t counter = r->a[5] + 0x6E7Au;
    uint16_t palette, sequence;

    push_long(m, r, saved_d0);                /* 0x0D55C8 */
    push_long(m, r, 0x000D5660u);             /* 0x0D55CC */
    r->a[7] -= 2u;
    wr16(m, r->a[7], 0xAu);                   /* 0x0D55D0 */
    push_long(m, r, 0x000D55DAu);             /* 0x0D55D4 */
    if (cached_palette(m, r) < 0)
        return -1;
    palette = rd16(m, r->a[7]);               /* 0x0D55DA */
    r->a[7] += 6u;                            /* 0x0D55DC */
    if (palette == 0u) {                      /* 0x0D55E0-0x0D55E2 */
        wr32(m, enemy, 0u);                   /* 0x0D55E6-0x0D55E8 */
    } else {
        wr8(m, enemy + 0x0Eu, (uint8_t)palette); /* 0x0D55EA */
        wr8(m, enemy + 0x5Eu, (uint8_t)palette); /* 0x0D55EE */
        wr16(m, enemy + 4u, 0x14u);          /* 0x0D55F2 */
        wr16(m, enemy + 0x10u, 0u);           /* 0x0D55F8 */
        wr16(m, enemy + 0x12u, 0x100u);       /* 0x0D55FE */
        wr16(m, enemy + 0x18u, 0x8388u);      /* 0x0D5604 */
        sequence = rd16(m, counter);         /* 0x0D560A */
        r->d[0] = (saved_d0 & 0xFFFF0000u) | (sequence & 0x3Fu); /* 0x0D560E */
        wr16(m, enemy + 0x12u, (uint16_t)(0x100u + (sequence & 0x3Fu))); /* 0x0D5612 */
        wr16(m, counter, (uint16_t)(sequence + 2u)); /* 0x0D5616 */
        push_long(m, r, enemy);               /* 0x0D561A */
        r->a[7] -= 2u;
        wr16(m, r->a[7], 4u);                /* 0x0D561C */
        push_long(m, r, 0x000D5626u);         /* 0x0D5620 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                        /* 0x0D5626 */
        push_long(m, r, 0x000D5630u);         /* 0x0D562A */
        load_parameters(m, r);
        wr8(m, enemy + 2u, (uint8_t)(rd8(m, enemy + 2u) | 4u)); /* 0x0D5630 */
        wr16(m, enemy + 0x76u, 0u);           /* 0x0D5636 */
        wr8(m, enemy + 0x60u, (rd8(m, enemy) & 2u) ? 1u : 2u); /* 0x0D563A-0x0D5646 */
        wr16(m, enemy + 0x64u, 0u);           /* 0x0D564C */
        wr8(m, enemy + 0x61u, 0u);            /* 0x0D5650 */
        wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u)); /* 0x0D5654 */
    }
    r->d[0] = saved_d0;                       /* 0x0D565A */
    r->a[7] = sp + 4u;                        /* 0x0D565E */
    return 0;
}
