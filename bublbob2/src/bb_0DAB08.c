/* ROM 0x0DAB08: update the tracked height, reverse at a wall, or scan
 * up to five map cells above the enemy for an opening. */
#include "bb_auto.h"

/* ROM 0x002160: return the indexed map byte in the caller's result word. */
static void read_map_cell(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t map = rd32(m, sp + 4u); /* 0x002164 */
    uint16_t index = (uint16_t)(36u * rd16(m, sp + 10u) + rd16(m, sp + 12u)); /* 0x002168-0x002170 */

    wr32(m, sp - 8u, r->d[0]); /* 0x002160 */
    wr32(m, sp - 4u, r->a[0]);
    wr16(m, sp + 8u, rd8(m, map + (uint32_t)(int32_t)(int16_t)index)); /* 0x002174-0x00217C */
    r->a[7] += 4u; /* 0x002180-0x002184 */
}

int Bb_0DAB08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[6];
    uint16_t y = rd16(m, obj + 0xAu);

    if (rd8(m, obj + 0x64u) == 1u) { /* 0x0DAB08-0x0DAB0E */
        uint16_t target = rd16(m, obj + 0x62u);
        r->d[0] = set_word(r->d[0], target); /* 0x0DAB10 */
        if ((int16_t)target <= (int16_t)y) { /* 0x0DAB14-0x0DAB18 */
            wr8(m, obj + 0x64u, 2u); /* 0x0DAB1A */
            goto out;
        }
        wr8(m, obj + 0x64u, 0u); /* 0x0DAB22 */
    }

    uint8_t direction = rd8(m, obj + 0x66u); /* 0x0DAB26-0x0DAB2A */
    if (rd8(m, obj + 1u) & (direction ? 8u : 4u)) { /* 0x0DAB2C-0x0DAB32 / 0x0DAB88-0x0DAB8E */
        uint32_t x = rd32(m, obj + 6u);
        wr32(m, obj + 6u, direction ? x + r->d[5] : x - r->d[5]); /* 0x0DAB34 / 0x0DAB90 */
        wr8(m, obj + 0x66u, direction ^ 1u); /* 0x0DAB38 / 0x0DAB94 */
        wr8(m, obj + 0x6Au, (uint8_t)(rd8(m, obj + 0x6Au) + 1u)); /* 0x0DAB3E / 0x0DAB9A */
        goto out;
    }
    if ((int16_t)y <= 0x38) /* 0x0DAB44-0x0DAB4A / 0x0DABA0-0x0DABA6 */
        goto out;

    uint16_t x = rd16(m, obj + 6u); /* 0x0DAB4C / 0x0DABA8 */
    uint16_t col = direction ? ((uint16_t)(x - 0x10u) >> 3) : (uint16_t)((x >> 3) - 2u); /* 0x0DAB50-0x0DAB52 / 0x0DABAC-0x0DABB0 */
    r->d[1] = set_word(r->d[1], col);
    uint16_t count = 4u; /* 0x0DAB54 / 0x0DABB2 */
    for (;;) {
        r->d[2] = set_word(r->d[2], count);
        push_word(m, r, col); /* 0x0DAB58 / 0x0DABB6 */
        uint16_t row = (uint16_t)((y >> 3) - count - 2u); /* 0x0DAB5A-0x0DAB62 / 0x0DABB8-0x0DABC0 */
        r->d[0] = set_word(r->d[0], row);
        push_word(m, r, row); /* 0x0DAB64 / 0x0DABC2 */
        push_word(m, r, 0u); /* 0x0DAB66 / 0x0DABC4 */
        push_long(m, r, r->a[5] - 0xAD8u); /* 0x0DAB6A / 0x0DABC8 */
        push_long(m, r, direction ? 0x0DABD2u : 0x0DAB74u); /* 0x0DAB6E / 0x0DABCC */
        read_map_cell(m, r);
        uint16_t tile = rd16(m, r->a[7] + 4u); /* 0x0DAB74 / 0x0DABD2 */
        r->d[0] = set_word(r->d[0], tile);
        r->a[7] += 10u; /* 0x0DAB78 / 0x0DABD6 */
        if (tile == 0u) { /* 0x0DAB7C-0x0DAB7E / 0x0DABDA-0x0DABDC */
            wr8(m, obj + 0x64u, 1u); /* 0x0DABE4 */
            break;
        }
        if (count-- == 0u) { /* 0x0DAB82 / 0x0DABDE */
            r->d[2] = set_word(r->d[2], count);
            break;
        }
    }

out:
    r->a[7] += 4u; /* 0x0DAB20 / 0x0DAB42 / 0x0DAB86 / 0x0DAB9E / 0x0DABE2 / 0x0DABEA */
    return 0;
}
