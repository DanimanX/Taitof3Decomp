/* ROM 0x0C8DEA: Create the indicator and clear its completion flag. */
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

int Bb_0C8DEA(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C8DEA */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C8DEE */
    r->a[6] = allocate_effect(m, r, 0x0C8E0Au); /* 0x0C8DF2–0x0C8E0C */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C8E10–0x0C8E16 */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8E18 */
        wr8(m, r->a[5] + 0x6F17u, 1u); /* 0x0C8E1E */
        goto out; /* 0x0C8E24 */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C8E28 */
    wr8(m, effect + 1u, 0u); /* 0x0C8E2C */
    wr8(m, effect + 2u, 0u); /* 0x0C8E32 */
    wr16(m, effect + 4u, 0u); /* 0x0C8E38 */
    wr16(m, effect + 0x10u, 0u); /* 0x0C8E3E */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8E44 */
    wr16(m, effect + 0x16u, 0u); /* 0x0C8E4A */
    wr8(m, effect + 0xEu, 0xDCu); /* 0x0C8E50 */
    wr16(m, effect + 0x12u, 0x100u); /* 0x0C8E56 */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C8E5C */
    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C8E60 */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C8E66 */
    wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C8E6C */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C8E72 */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C8E76 */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C8E7C */
    wr8(m, effect + 0x22u, 4u); /* 0x0C8E82 */
    wr32(m, effect + 0x38u, 0xC8ED4u); /* 0x0C8E88 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8E90 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C8E96 */
    push_long(m, r, effect); /* 0x0C8E9A */
    push_long(m, r, 0x0C8EA2u); /* 0x0C8E9C */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8EA2 */
    wr32(m, effect + 6u, 0u); /* 0x0C8EA6 */
    wr32(m, effect + 0xAu, 0u); /* 0x0C8EAA */
    wr16(m, effect + 6u, 0x28u); /* 0x0C8EAE */
    wr16(m, effect + 0xAu, 0x20u); /* 0x0C8EB4 */
    wr8(m, effect + 0x23u, 0u); /* 0x0C8EBA */
    wr8(m, effect + 0x25u, 1u); /* 0x0C8EBE */
    wr8(m, effect + 0x26u, 1u); /* 0x0C8EC4 */
    wr8(m, r->a[5] + 0x6F17u, 0u); /* 0x0C8ECA */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C8ECE */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C8ED2 */
    return 0;
}
