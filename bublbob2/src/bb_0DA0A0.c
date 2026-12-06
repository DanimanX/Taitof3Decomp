/* ROM 0x0DA0A0: initialize the enemy's appearance, timing and mode 1.
 * Fixed: the inlined 0x01BC70 helper now writes its 16-byte movem.l {D0,D1,D2,A0} save. */
#include "bb_auto.h"

/* ROM 0x01BC70: return the cached palette slot or zero when the pool is full. */
static int cached_palette(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a5 = r->a[5];

    push_movem(m, r, 0x0107u);                 /* 0x01BC70 movem.l {D0,D1,D2,A0},-(a7) */
    int32_t group = (int16_t)rd16(m, sp + 4u); /* 0x01BC74 move.w 0x14(a7),d1 */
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
    r->a[7] += 4u;                             /* 0x0C9606-0x0C960A */
}

int Bb_0DA0A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], counter = r->a[5] + 0x6E7Au;

    push_long(m, r, r->d[0]);                 /* 0x0DA0A0 */
    push_long(m, r, 0x000DA1A2u);             /* 0x0DA0A4 */
    push_word(m, r, 1u);                     /* 0x0DA0A8 */
    push_long(m, r, 0x000DA0B2u);             /* 0x0DA0AC */
    if (cached_palette(m, r) < 0)
        return -1;
    uint16_t palette = rd16(m, r->a[7]);      /* 0x0DA0B2 */
    r->a[7] += 6u;                             /* 0x0DA0B4 */
    if (palette == 0u) {                       /* 0x0DA0B8-0x0DA0BA */
        wr32(m, a6, 0u);                      /* 0x0DA0BE-0x0DA0C0 */
        goto restore;
    }

    wr8(m, a6 + 0x0Eu, (uint8_t)palette);     /* 0x0DA0C4 */
    wr8(m, a6 + 0x5Eu, (uint8_t)palette);     /* 0x0DA0C8 */
    wr16(m, a6 + 4u, 0x14u);                 /* 0x0DA0CC */
    wr16(m, a6 + 0x10u, 0u);                  /* 0x0DA0D2 */
    wr16(m, a6 + 0x12u, 0x100u);              /* 0x0DA0D8 */
    wr8(m, a6 + 0x0Eu, 0u);                   /* 0x0DA0DE */
    wr16(m, a6 + 0x18u, 0x7F81u);            /* 0x0DA0E4 */
    uint16_t sequence = rd16(m, counter);     /* 0x0DA0EA */
    r->d[0] = set_word(r->d[0], sequence & 0x3Fu); /* 0x0DA0EE */
    wr16(m, a6 + 0x12u, 0x100u + (sequence & 0x3Fu)); /* 0x0DA0F2 */
    wr16(m, counter, (uint16_t)(sequence + 2u)); /* 0x0DA0F6 */
    push_long(m, r, 0x000DA100u);             /* 0x0DA0FA */
    load_parameters(m, r);

    wr16(m, a6 + 0x76u, 0u);                  /* 0x0DA100 */
    for (uint32_t offset = 0x60u; offset <= 0x6Fu; ++offset)
        wr8(m, a6 + offset, 0u);              /* 0x0DA104-0x0DA14C, 0x0DA168-0x0DA170 */
    if (rd8(m, a6) & 2u)                     /* 0x0DA150-0x0DA154 */
        wr8(m, a6 + 0x68u, 1u);               /* 0x0DA156 */
    wr8(m, a6 + 0x67u, 0x40u);                /* 0x0DA15C */
    wr8(m, a6 + 0x6Au, 0x10u);                /* 0x0DA162 */
    wr16(m, a6 + 0x62u, rd16(m, a6 + 0x78u)); /* 0x0DA174 */
    uint16_t delay = (uint16_t)(rd16(m, a6 + 0x7Au) << 2); /* 0x0DA17A-0x0DA17E */
    r->d[0] = set_word(r->d[0], delay);
    wr16(m, a6 + 0x60u, delay);                /* 0x0DA180 */

    push_long(m, r, a6);                      /* 0x0DA184 */
    push_word(m, r, 1u);                      /* 0x0DA186 */
    push_long(m, r, 0x000DA190u);             /* 0x0DA18A */
    if (Bb_01BE54(m, r) < 0)
        return -1;
    r->a[7] += 6u;                             /* 0x0DA190 */
    wr32(m, a6 + 0x22u, 0x000D9F68u);         /* 0x0DA194 */

restore:
    r->d[0] = rd32(m, r->a[7]);                /* 0x0DA19C */
    r->a[7] += 8u;                             /* 0x0DA1A0 */
    return 0;
}
