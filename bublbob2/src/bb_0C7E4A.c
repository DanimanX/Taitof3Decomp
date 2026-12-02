/* ROM 0x0C7E4A: Create the following effect beneath its parent. */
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

int Bb_0C7E4A(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C7E4A */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C7E4E */
    r->a[6] = allocate_effect(m, r, 0x0C7E6Au); /* 0x0C7E52–0x0C7E6C */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C7E70–0x0C7E76 */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C7E78 */
        goto out; /* 0x0C7E7E */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C7E82 */
    wr8(m, effect + 1u, 0u); /* 0x0C7E86 */
    wr8(m, effect + 2u, 0u); /* 0x0C7E8C */
    wr16(m, effect + 4u, 0u); /* 0x0C7E92 */
    wr16(m, effect + 0x10u, 0u); /* 0x0C7E98 */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C7E9E */
    wr16(m, effect + 0x16u, 0u); /* 0x0C7EA4 */
    wr8(m, effect + 0xEu, 0u); /* 0x0C7EAA */
    wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C7EB0 */
    wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C7EB6 */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) + 2u); /* 0x0C7EBC */
    wr32(m, effect + 0x38u, 0xC3688u); /* 0x0C7EC0 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C7EC8 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C7ECE */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C7ED2 */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C7ED6 */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C7EDC */
    wr8(m, effect + 0x22u, 0u); /* 0x0C7EE2 */
    push_long(m, r, effect); /* 0x0C7EE8 */
    push_long(m, r, 0x0C7EF0u); /* 0x0C7EEA */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C7EF0 */
    wr32(m, effect + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C7EF4 */
    wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C7EFA */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + 0x10u); /* 0x0C7F00 */
    wr8(m, effect + 0x23u, 0xFFu); /* 0x0C7F06 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C7F0C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C7F10 */
    return 0;
}
