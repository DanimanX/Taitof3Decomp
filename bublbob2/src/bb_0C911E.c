/* ROM 0x0C911E: Create an alternating series of effects with angles based on difficulty. */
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

int Bb_0C911E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x413Fu); /* 0x0C911E */
    r->a[0] = rd32(m, r->a[7] + 0x32u); /* 0x0C9122 */
    r->d[0] = 0u; /* 0x0C9126 */
    r->d[1] = 0u; /* 0x0C9128 */
    r->d[2] = 0u; /* 0x0C912A */
    r->d[3] = 0u; /* 0x0C912C */
    r->d[4] = 0u; /* 0x0C912E */
    r->d[5] = 0u; /* 0x0C9130 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[5] + 0x6D3Cu)); /* 0x0C9132 */
    r->d[5] = set_word(r->d[5], rd16(m, 0xC9238u + (uint32_t)(int32_t)(int16_t)r->d[0] * 2u)); /* 0x0C9136 */
    /* 0x0C913C nop */
    r->d[0] = r->d[5]; /* 0x0C913E */
    r->d[1] = set_word(r->d[1], 0x80u); /* 0x0C9140 */
    if (r->d[0] == 0u) /* 0x0C9144 */
        return -1;
    r->d[1] /= r->d[0];
    do {
        r->a[6] = allocate_effect(m, r, 0x0C9160u); /* 0x0C9148–0x0C9162 */
        uint32_t effect = r->a[6];
        if (r->a[6] == 0u) { /* 0x0C9166–0x0C916C */
            wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C916E */
            goto out; /* 0x0C9174 */
        }
        wr8(m, effect, 0x8Cu); /* 0x0C9178 */
        wr8(m, effect + 1u, 0u); /* 0x0C917C */
        wr8(m, effect + 2u, 0u); /* 0x0C9182 */
        wr16(m, effect + 4u, 0u); /* 0x0C9188 */
        wr16(m, effect + 0x10u, 0u); /* 0x0C918E */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C9194 */
        wr16(m, effect + 0x16u, 6u); /* 0x0C919A */
        wr8(m, effect + 0xEu, 0u); /* 0x0C91A0 */
        wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C91A6 */
        wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C91AC */
        wr32(m, effect + 0x30u, r->a[0]); /* 0x0C91B0 */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C91B4 */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x25u)); /* 0x0C91BA */
        wr8(m, effect + 0x22u, 4u); /* 0x0C91C0 */
        r->a[1] = rd32(m, 0xC9278u + (uint32_t)(int32_t)(int16_t)r->d[3] * 4u); /* 0x0C91C6 */
        /* 0x0C91CC nop */
        wr32(m, effect + 0x38u, r->a[1]); /* 0x0C91CE */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C91D2 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C91D8 */
        wr32(m, effect + 6u, rd32(m, r->a[7] + 0x2Au)); /* 0x0C91DC */
        wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x26u)); /* 0x0C91E2 */
        push_long(m, r, effect); /* 0x0C91E8 */
        push_long(m, r, 0x0C91F0u); /* 0x0C91EA */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C91F0 */
        if ((uint16_t)r->d[5] == 0u) { /* 0x0C91F4–0x0C91F6 */
            r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)(0x7Fu); /* 0x0C91F8 */
        }
        push_word(m, r, (uint16_t)r->d[4]); /* 0x0C91FC */
        push_word(m, r, 0x50u); /* 0x0C91FE */
        push_long(m, r, 0u); /* 0x0C9202 */
        push_long(m, r, 0u); /* 0x0C9208 */
        push_long(m, r, 0x0C9214u); /* 0x0C920E */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, effect + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0C9214 */
        wr32(m, effect + 0x28u, rd32(m, r->a[7])); /* 0x0C921A */
        r->a[7] += 0xCu; /* 0x0C921E */
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[3] + 1u); /* 0x0C9222 */
        if ((uint16_t)r->d[3] == 2u) { /* 0x0C9224–0x0C9228 */
            r->d[3] = 0u; /* 0x0C922A */
        }
        r->d[4] = (r->d[4] & 0xFFFFFF00u) | (uint8_t)((uint8_t)r->d[4] + (uint8_t)r->d[1]); /* 0x0C922C */
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] - 1u); /* 0x0C922E */
    } while ((uint16_t)r->d[5] != 0xFFFFu);
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C9232 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[6] = rd32(m, r->a[7] + 0x1Cu);
    r->a[7] += 0x20u;
    r->a[7] += 4u; /* 0x0C9236 */
    return 0;
}
