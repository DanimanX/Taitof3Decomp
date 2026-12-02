/* ROM 0x0C87FE: Create a stationary effect at the supplied position. */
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

int Bb_0C87FE(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C87FE */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C8802 */
    r->a[6] = allocate_effect(m, r, 0x0C881Eu); /* 0x0C8806–0x0C8820 */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C8824–0x0C882A */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C882C */
        goto out; /* 0x0C8832 */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C8836 */
    wr8(m, effect + 1u, 0u); /* 0x0C883A */
    wr8(m, effect + 2u, 0u); /* 0x0C8840 */
    wr16(m, effect + 4u, 0u); /* 0x0C8846 */
    wr16(m, effect + 0x10u, 0u); /* 0x0C884C */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8852 */
    wr16(m, effect + 0x16u, 0u); /* 0x0C8858 */
    wr8(m, effect + 0xEu, 0u); /* 0x0C885E */
    wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8864 */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C886A */
    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C886E */
    wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C8874 */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C887A */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C887E */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C8884 */
    wr8(m, effect + 0x22u, 0u); /* 0x0C888A */
    wr32(m, effect + 0x38u, 0xC3810u); /* 0x0C8890 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8898 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C889E */
    push_long(m, r, effect); /* 0x0C88A2 */
    push_long(m, r, 0x0C88AAu); /* 0x0C88A4 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C88AA */
    wr32(m, effect + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C88AE */
    wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C88B4 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C88BA */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C88BE */
    return 0;
}
