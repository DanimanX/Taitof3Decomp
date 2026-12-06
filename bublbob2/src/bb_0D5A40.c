/* ROM 0x0D5A40: initialize the walking enemy's palette, direction,
 * movement timers and initial mode.
 * Fixed (stack compare): palette helper (ROM 0x01BC70) never pushed its movem.l d0-d2/a0 frame; now pushed/popped
 */
/* Stack fix: cached_palette (ROM 0x01BC70) now pushes its movem.l d0-d2/a0 frame. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette or zero when the pool is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp;
    uint16_t index;
    uint8_t cached;

    push_movem(m, r, 0x0107);                 /* 0x01BC70 movem.l d0-d2/a0,-(a7) */
    sp = r->a[7];
    r->d[1] = set_word(r->d[1], rd16(m, sp + 0x14u)); /* 0x01BC74 */
    index = (uint16_t)r->d[1];
    cached = rd8(m, r->a[5] + 0x32Bu + (uint32_t)(int32_t)(int16_t)index); /* 0x01BC78 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | cached; /* 0x01BC78 */
    if (cached != 0u) {                       /* 0x01BC7E, 0x01BCCA-0x01BCCE */
        wr16(m, sp + 0x14u, (uint16_t)(r->d[2] & 0xFFFFu)); /* 0x01BCCA */
    } else if ((uint8_t)(rd8(m, r->a[5] + 0x32Au) - 8u) & 0x80u) { /* 0x01BC80-0x01BC8A */
        /* 0x01BC8C-0x01BCC8 (no capture reaches it yet, not counted): Line-A palette upload. */
        return -1;
    } else {
        wr16(m, sp + 0x14u, 0u);             /* 0x01BCD0 */
    }
    r->d[0] = rd32(m, sp);                    /* 0x01BCD6 movem.l (a7)+,d0-d2/a0 */
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->a[0] = rd32(m, sp + 12u);
    r->a[7] = sp + 16u;
    r->a[7] += 4u;                            /* 0x01BCDA rts */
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

int Bb_0D5A40(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], saved_d0 = r->d[0], enemy = r->a[6];
    uint32_t counter = r->a[5] + 0x6E7Au;
    uint16_t palette, sequence, timing;

    push_long(m, r, saved_d0);                /* 0x0D5A40 */
    push_long(m, r, 0x000D5B52u);             /* 0x0D5A44 */
    push_word(m, r, 0u);                     /* 0x0D5A48 */
    push_long(m, r, 0x000D5A52u);             /* 0x0D5A4C */
    if (cached_palette(m, r) < 0)
        return -1;
    palette = rd16(m, r->a[7]);               /* 0x0D5A52 */
    r->a[7] += 6u;                            /* 0x0D5A54 */
    if (palette == 0u) {                      /* 0x0D5A58-0x0D5A5A */
        wr32(m, enemy, 0u);                   /* 0x0D5A5E-0x0D5A60 */
    } else {
        wr8(m, enemy + 0x5Eu, (uint8_t)palette); /* 0x0D5A64-0x0D5A68, 0x0D5A7E overwrites +0xE */
        wr16(m, enemy + 4u, 0x14u);          /* 0x0D5A6C */
        wr16(m, enemy + 0x10u, 0u);           /* 0x0D5A72 */
        wr8(m, enemy + 0x0Eu, 0u);           /* 0x0D5A7E */
        wr16(m, enemy + 0x18u, 0x7F81u);      /* 0x0D5A84 */
        sequence = rd16(m, counter);         /* 0x0D5A8A */
        r->d[0] = set_word(r->d[0], (uint16_t)(sequence & 0x3Fu)); /* 0x0D5A8E */
        wr16(m, enemy + 0x12u, (uint16_t)(0x100u + (sequence & 0x3Fu))); /* 0x0D5A78, 0x0D5A92 */
        wr16(m, counter, (uint16_t)(sequence + 2u)); /* 0x0D5A96 */
        push_long(m, r, 0x000D5AA0u);         /* 0x0D5A9A */
        load_parameters(m, r);
        wr16(m, enemy + 0x76u, 0u);           /* 0x0D5AA0 */
        wr16(m, enemy + 0x64u, 0u);           /* 0x0D5AAC, 0x0D5AE2 */
        wr8(m, enemy + 0x66u, 0u);           /* 0x0D5AB0, 0x0D5AE6-0x0D5AEC */
        wr8(m, enemy + 0x69u, 0u);           /* 0x0D5ABC, 0x0D5ADC */
        wr8(m, enemy + 0x6Du, 0u);           /* 0x0D5ACC */
        wr8(m, enemy + 0x6Eu, 0u);           /* 0x0D5AD0 */
        wr8(m, enemy + 0x68u, (rd8(m, enemy) & 2u) != 0u); /* 0x0D5AB8, 0x0D5AF0-0x0D5AFA */
        wr8(m, enemy + 0x67u, 0x40u);        /* 0x0D5AB4, 0x0D5B00 */
        wr8(m, enemy + 0x6Au, 0x10u);        /* 0x0D5AC0, 0x0D5B06 */
        wr8(m, enemy + 0x6Bu, 0u);           /* 0x0D5AC4, 0x0D5B0C */
        wr8(m, enemy + 0x6Cu, 0u);           /* 0x0D5AC8, 0x0D5B10 */
        wr8(m, enemy + 0x6Fu, 0u);           /* 0x0D5AD4, 0x0D5B14 */
        wr8(m, enemy + 0x70u, 0u);           /* 0x0D5AD8, 0x0D5B18 */
        wr16(m, enemy + 0x62u, rd16(m, enemy + 0x78u)); /* 0x0D5AA8, 0x0D5B1C */
        timing = rd16(m, enemy + 0x7Au);     /* 0x0D5B22 */
        wr16(m, enemy + 0x60u, (uint16_t)(timing << 2)); /* 0x0D5AA4, 0x0D5B26-0x0D5B28 */
        wr16(m, enemy + 0x72u, timing);      /* 0x0D5B2C */
        r->d[0] = set_word(r->d[0], timing >> 1); /* 0x0D5B32-0x0D5B36 */
        wr16(m, enemy + 0x74u, (uint16_t)r->d[0]); /* 0x0D5B38 */
        push_long(m, r, enemy);               /* 0x0D5B3C */
        push_word(m, r, 1u);                     /* 0x0D5B3E */
        push_long(m, r, 0x000D5B48u);         /* 0x0D5B42 */
        if (Bb_01BE54(m, r) < 0)
            return -1;
        r->a[7] += 6u;                        /* 0x0D5B48 */
    }
    r->d[0] = saved_d0;                       /* 0x0D5B4C */
    r->a[7] = sp + 4u;                        /* 0x0D5B50 */
    return 0;
}
