/* ROM 0x0DAF18: initialize the enemy in mode 4 with a cached palette,
 * a cycling animation offset and the shared enemy timers.
 * Fixed: 0x01BC70's 16-byte and 0x0C95AA's 12-byte movem.l saves. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot or zero when the pool is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];
    push_movem(m, r, 0x0107u);                 /* 0x01BC70 movem.l {D0,D1,D2,A0},-(a7) */
    int32_t group = (int16_t)rd16(m, sp + 4u); /* 0x01BC74 */
    uint8_t slot = rd8(m, a5 + 0x32Bu + (uint32_t)group); /* 0x01BC78 */

    if (slot != 0u) {                         /* 0x01BC7E */
        wr16(m, sp + 4u, (uint16_t)((r->d[2] & 0xFF00u) | slot)); /* 0x01BCCA-0x01BCCE */
    } else if ((uint8_t)(rd8(m, a5 + 0x32Au) - 8u) & 0x80u) { /* 0x01BC80-0x01BC8A */
        /* 0x01BC8C-0x01BCC8 (no capture reaches it yet, not counted): Line-A palette upload. */
        return -1;
    } else {
        wr16(m, sp + 4u, 0u);                 /* 0x01BCD0 */
    }
    r->d[0] = rd32(m, r->a[7]);                /* 0x01BCD6 movem.l (a7)+,{D0,D1,D2,A0} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[7] += 16u;
    r->a[7] += 4u;                             /* 0x01BCDA rts */
    return 0;
}

/* ROM 0x0C95AA: select timing and speed from the cyclic ROM tables. */
static void load_parameters(const f3mem_t *m, f3regs_t *r)
{
    uint32_t counters = r->a[5] + 0x6EC8u;
    push_movem(m, r, 0x0007u);                 /* 0x0C95AA movem.l {D0,D1,D2},-(a7) */
    uint8_t timing = rd8(m, counters);
    uint8_t speed = rd8(m, counters + 1u);

    if ((int8_t)timing > 0x14) timing = 0u;    /* 0x0C95AA-0x0C95BA */
    if ((int8_t)speed > 0x14) speed = 0u;      /* 0x0C95BE-0x0C95C6 */
    uint16_t value = rd16(m, 0x0C94F4u + 2u * timing); /* 0x0C95CA-0x0C95CE */
    if (value & 0x80u) {                       /* 0x0C95D4-0x0C95DC */
        timing = 0u;
        value = rd16(m, 0x0C94F4u);
    }
    wr16(m, r->a[6] + 0x7Au, value);          /* 0x0C95E0 */
    uint16_t index = (uint16_t)((value & 0xFF00u) | speed); /* 0x0C95E4 */
    value = rd16(m, 0x0C951Eu + (uint32_t)((int16_t)index * 2)); /* 0x0C95E8 */
    if (value & 0x80u) {                       /* 0x0C95EE-0x0C95F6 */
        speed = 0u;
        value = rd16(m, 0x0C951Eu);
    }
    wr16(m, r->a[6] + 0x78u, value);          /* 0x0C95FA */
    wr8(m, counters, (uint8_t)(timing + 1u));  /* 0x0C95FE */
    wr8(m, counters + 1u, (uint8_t)(speed + 1u)); /* 0x0C9602 */
    r->d[0] = rd32(m, r->a[7]);                /* 0x0C9606 movem.l (a7)+,{D0,D1,D2} */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                             /* 0x0C960A rts */
}


int Bb_0DAF18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6], counter = r->a[5] + 0x6E7Au;
    uint32_t sp = r->a[7], saved_d0 = r->d[0];

    push_movem(m, r, 0x0001u); /* 0x0DAF18 */
    push_long(m, r, 0x0DAFC4u); /* 0x0DAF1C */
    push_word(m, r, 0x15u); /* 0x0DAF20 */
    push_long(m, r, 0x0DAF2Au); /* 0x0DAF24 */
    if (cached_palette(m, r) < 0)
        return -1;
    uint16_t palette = rd16(m, r->a[7]); /* 0x0DAF2A */
    r->a[7] += 6u; /* 0x0DAF2C */
    if (palette == 0u) { /* 0x0DAF30-0x0DAF32 */
        wr32(m, obj, 0u); /* 0x0DAF36 */
        goto restore; /* 0x0DAF38 */
    }

    wr8(m, obj + 0xEu, (uint8_t)palette); /* 0x0DAF3C */
    wr8(m, obj + 0x5Eu, (uint8_t)palette); /* 0x0DAF40 */
    wr16(m, obj + 4u, 0x14u); /* 0x0DAF44 */
    wr16(m, obj + 0x10u, 0u); /* 0x0DAF4A */
    wr16(m, obj + 0x12u, 0x100u); /* 0x0DAF50 */
    wr8(m, obj + 0xEu, 0u); /* 0x0DAF56 */
    wr16(m, obj + 0x18u, 0x8388u); /* 0x0DAF5C */
    uint16_t sequence = rd16(m, counter); /* 0x0DAF62 */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu); /* 0x0DAF66 */
    wr16(m, obj + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0DAF6A */
    wr16(m, counter, (uint16_t)(sequence + 2u)); /* 0x0DAF6E */

    push_long(m, r, obj); /* 0x0DAF72 */
    push_word(m, r, 4u); /* 0x0DAF74 */
    push_long(m, r, 0x0DAF7Eu); /* 0x0DAF78 */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u; /* 0x0DAF7E */
    push_long(m, r, 0x0DAF88u); /* 0x0DAF82 */
    load_parameters(m, r);

    wr16(m, obj + 0x76u, 0u); /* 0x0DAF88 */
    wr8(m, obj + 2u, rd8(m, obj + 2u) | 4u); /* 0x0DAF8C */
    wr8(m, obj + 0x60u, 2u); /* 0x0DAF92 */
    if (rd8(m, obj) & 2u) /* 0x0DAF98-0x0DAF9C */
        wr8(m, obj + 0x60u, 1u); /* 0x0DAF9E */
    wr8(m, obj + 0x61u, 0u); /* 0x0DAFA4 */
    wr16(m, obj + 0x62u, 0u); /* 0x0DAFA8 */
    wr8(m, obj + 0x64u, 0u); /* 0x0DAFAC */
    wr8(m, obj + 0x65u, 0u); /* 0x0DAFB0 */
    wr16(m, obj + 0x66u, 0u); /* 0x0DAFB4 */
    wr16(m, obj + 0x66u, rd16(m, obj + 0x78u)); /* 0x0DAFB8 */

restore:
    r->d[0] = saved_d0; /* 0x0DAFBE */
    r->a[7] = sp + 4u; /* 0x0DAFC2 */
    return 0;
}
