/* ROM 0x0C8BDC: Create a projectile with velocity determined by the shared angle. */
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

int Bb_0C8BDC(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C8BDC */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C8BE0 */
    r->a[6] = allocate_effect(m, r, 0x0C8BFCu); /* 0x0C8BE4–0x0C8BFE */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C8C02–0x0C8C08 */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8C0A */
        goto out; /* 0x0C8C10 */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C8C14 */
    wr8(m, effect + 1u, 0u); /* 0x0C8C18 */
    wr8(m, effect + 2u, 0u); /* 0x0C8C1E */
    wr16(m, effect + 4u, 0u); /* 0x0C8C24 */
    wr16(m, effect + 0x10u, 0xFFFFu); /* 0x0C8C2A */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8C30 */
    wr16(m, effect + 0x16u, 6u); /* 0x0C8C36 */
    wr8(m, effect + 0xEu, 0x68u); /* 0x0C8C3C */
    wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8C42 */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C8C48 */
    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C8C4C */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C8C52 */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C8C56 */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C8C5C */
    wr8(m, effect + 0x22u, 4u); /* 0x0C8C62 */
    wr32(m, effect + 0x38u, 0xC386Cu); /* 0x0C8C68 */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8C70 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C8C76 */
    push_long(m, r, effect); /* 0x0C8C7A */
    push_long(m, r, 0x0C8C82u); /* 0x0C8C7C */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8C82 */
    wr32(m, effect + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C8C86 */
    wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C8C8C */
    r->d[0] = 0u; /* 0x0C8C92 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (uint8_t)(rd8(m, r->a[5] + 0x6EA3u)); /* 0x0C8C94 */
    push_word(m, r, (uint16_t)r->d[0]); /* 0x0C8C98 */
    push_word(m, r, 0x30u); /* 0x0C8C9A */
    push_long(m, r, 0u); /* 0x0C8C9E */
    push_long(m, r, 0u); /* 0x0C8CA4 */
    push_long(m, r, 0x0C8CB0u); /* 0x0C8CAA */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    wr32(m, effect + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0C8CB0 */
    wr32(m, effect + 0x28u, rd32(m, r->a[7])); /* 0x0C8CB6 */
    r->a[7] += 0xCu; /* 0x0C8CBA */
    if (rd8(m, r->a[5] - 0x7E62u) == 0u && /* 0x0C8CBE–0x0C8CC2 */
        rd8(m, r->a[5] + 0x21Cu) != 0u && /* 0x0C8CC4–0x0C8CC8 */
        rd8(m, r->a[5] - 0x326Bu) != 2u) { /* 0x0C8CCA–0x0C8CD0 */
        push_word(m, r, 0x64u); /* 0x0C8CD2 */
        r->a[7] += 2u; /* 0x0C8CDA */
        goto out; /* 0x0C8CD6–0x0C8CDE: 0x64 differs from 0x8B */
    }
    wr16(m, r->a[5] - 0x32B4u, 0x64u); /* 0x0C8CE0 */
    push_word(m, r, 0x64u); /* 0x0C8CE6 */
    push_long(m, r, 0x0C8CF0u); /* 0x0C8CEA */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x0C8CF0 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C8CF2 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C8CF6 */
    return 0;
}
