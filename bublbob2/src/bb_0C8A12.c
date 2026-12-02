/* ROM 0x0C8A12: Create a difficulty-dependent set of effects spaced by angle. */
#include "bb_auto.h"

/* ROM 0x0174B2: find the first inactive slot and return its address and index. */
static void find_free_slot(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x0107u); /* 0x0174B2 */
    uint32_t slot = rd32(m, sp + 12u); /* 0x0174B6 */
    uint16_t remaining = rd16(m, sp + 8u); /* 0x0174BA */
    int16_t stride = (int16_t)rd16(m, sp + 10u); /* 0x0174BE */
    uint16_t index = 0; /* 0x0174C2 */

    do {
        if (!(rd8(m, slot) & 0x80u)) { /* 0x0174C4–0x0174C8 */
            wr8(m, slot, 0u); /* 0x0174CA */
            wr8(m, slot + 1u, 0u); /* 0x0174CE */
            wr8(m, slot + 2u, 0u); /* 0x0174D4 */
            wr8(m, slot + 3u, 0u); /* 0x0174DA */
            wr8(m, slot + 0xFu, 0u); /* 0x0174E0 */
            wr32(m, sp + 4u, slot); /* 0x0174E6 */
            wr16(m, sp + 8u, index); /* 0x0174EA–0x0174EE */
            break;
        }
        slot += (uint32_t)(int32_t)stride; /* 0x0174F0 */
        ++index; /* 0x0174F2 */
    } while (remaining-- != 0u); /* 0x0174F4 */
    r->a[7] = sp + 4u; /* 0x0174F8–0x0174FC */
}

static uint32_t allocate_effect(const f3mem_t *m, f3regs_t *r, uint32_t return_pc)
{
    push_long(m, r, r->a[5] - 0x60B8u);
    push_word(m, r, 0x40u);
    push_word(m, r, 0x2Bu);
    push_long(m, r, 0u);
    push_long(m, r, return_pc);
    find_free_slot(m, r);
    uint32_t slot = rd32(m, r->a[7]);
    r->a[7] += 12u;
    return slot;
}

int Bb_0C8A12(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x413Fu); /* 0x0C8A12 */
    r->a[0] = rd32(m, r->a[7] + 0x32u); /* 0x0C8A16 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x6D3Cu)); /* 0x0C8A1A */
    r->d[5] = 0u; /* 0x0C8A1E */
    r->d[5] = (r->d[5] & 0xFFFFFF00u) | (uint8_t)(rd8(m, 0xC8B46u + (uint32_t)(int32_t)(int16_t)r->d[1])); /* 0x0C8A20 */
    r->d[1] = r->d[5]; /* 0x0C8A28 */
    r->d[4] = 0xFFu; /* 0x0C8A2A */
    if (r->d[1] == 0u) /* 0x0C8A30 */
        return -1;
    r->d[4] /= r->d[1];
    r->d[3] = 0u; /* 0x0C8A34 */
    r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] - 1u); /* 0x0C8A36 */
    do {
        r->a[6] = allocate_effect(m, r, 0x0C8A50u); /* 0x0C8A38–0x0C8A52 */
        uint32_t effect = r->a[6];
        if (r->a[6] == 0u) { /* 0x0C8A56–0x0C8A5C */
            wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8A5E */
            goto out; /* 0x0C8A64 */
        }
        wr8(m, effect, 0x8Cu); /* 0x0C8A68 */
        wr8(m, effect + 1u, 0u); /* 0x0C8A6C */
        wr8(m, effect + 2u, 0u); /* 0x0C8A72 */
        wr16(m, effect + 4u, 0u); /* 0x0C8A78 */
        wr16(m, effect + 0x10u, 0u); /* 0x0C8A7E */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8A84 */
        wr16(m, effect + 0x16u, 6u); /* 0x0C8A8A */
        wr8(m, effect + 0xEu, 0xD4u); /* 0x0C8A90 */
        wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8A96 */
        wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C8A9C */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C8AA0 */
        wr32(m, effect + 0x30u, r->a[0]); /* 0x0C8AA6 */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C8AAA */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x25u)); /* 0x0C8AB0 */
        wr8(m, effect + 0x22u, 6u); /* 0x0C8AB6 */
        wr32(m, effect + 0x38u, 0xC3850u); /* 0x0C8ABC */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8AC4 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C8ACA */
        push_long(m, r, effect); /* 0x0C8ACE */
        push_long(m, r, 0x0C8AD6u); /* 0x0C8AD0 */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C8AD6 */
        wr32(m, effect + 6u, rd32(m, r->a[7] + 0x2Au)); /* 0x0C8ADA */
        wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x26u)); /* 0x0C8AE0 */
        wr8(m, effect + 0x23u, (uint8_t)r->d[3]); /* 0x0C8AE6 */
        wr8(m, effect + 0x26u, 0x10u); /* 0x0C8AEA */
        wr8(m, effect + 0x27u, 4u); /* 0x0C8AF0 */
        wr8(m, effect + 0x24u, 0u); /* 0x0C8AF6 */
        if (rd8(m, r->a[5] + 0x6EA2u) != 0u) { /* 0x0C8AFA–0x0C8AFE */
            wr8(m, effect + 0x24u, 1u); /* 0x0C8B00 */
        }
        r->d[3] = (r->d[3] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[3] + (uint8_t)r->d[4]); /* 0x0C8B06 */
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] - 1u); /* 0x0C8B08 */
    } while ((uint16_t)r->d[5] != 0xFFFFu);
    if (rd8(m, r->a[5] - 0x7E62u) == 0u && /* 0x0C8B0C–0x0C8B10 */
        rd8(m, r->a[5] + 0x21Cu) != 0u && /* 0x0C8B12–0x0C8B16 */
        rd8(m, r->a[5] - 0x326Bu) != 2u) { /* 0x0C8B18–0x0C8B1E */
        push_word(m, r, 0x77u); /* 0x0C8B20 */
        r->a[7] += 2u; /* 0x0C8B28 */
        goto out; /* 0x0C8B24–0x0C8B2C: 0x77 differs from 0x8B */
    }
    wr16(m, r->a[5] - 0x32B4u, 0x77u); /* 0x0C8B2E */
    push_word(m, r, 0x77u); /* 0x0C8B34 */
    push_long(m, r, 0x0C8B3Eu); /* 0x0C8B38 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x0C8B3E */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C8B40 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[6] = rd32(m, r->a[7] + 0x1Cu);
    r->a[7] += 0x20u;
    r->a[7] += 4u; /* 0x0C8B44 */
    return 0;
}
