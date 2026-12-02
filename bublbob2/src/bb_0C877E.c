/* ROM 0x0C877E: Advance the impact animation and create a follow-up effect on completion. */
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

/* ROM 0x0C8120: Create an effect behind its parent in drawing order. */
static int spawn_followup(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C8120 */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C8124 */
    r->a[6] = allocate_effect(m, r, 0x0C8140u); /* 0x0C8128–0x0C8142 */
    if (r->a[6] == 0u) { /* 0x0C8146–0x0C814C */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C814E */
        goto out; /* 0x0C8154 */
    }
    wr8(m, r->a[6], 0x8Cu); /* 0x0C8158 */
    wr8(m, r->a[6] + 1u, 0u); /* 0x0C815C */
    wr8(m, r->a[6] + 2u, 0u); /* 0x0C8162 */
    wr16(m, r->a[6] + 4u, 0u); /* 0x0C8168 */
    wr16(m, r->a[6] + 0x10u, 0u); /* 0x0C816E */
    wr16(m, r->a[6] + 0x18u, 0x2828u); /* 0x0C8174 */
    wr16(m, r->a[6] + 0x16u, 6u); /* 0x0C817A */
    wr8(m, r->a[6] + 0xEu, 0u); /* 0x0C8180 */
    wr8(m, r->a[6] + 2u, rd8(m, r->a[6] + 2u) & ~0x40u); /* 0x0C8186 */
    wr16(m, r->a[6] + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C818C */
    wr16(m, r->a[6] + 0x12u, rd16(m, r->a[6] + 0x12u) - 2u); /* 0x0C8192 */
    if (rd8(m, r->a[5] + 0x6EA1u) != 0u) { /* 0x0C8196–0x0C819A */
        wr8(m, r->a[6] + 0xEu, 0xD4u); /* 0x0C819C */
    }
    wr32(m, r->a[6] + 0x38u, 0xC36FCu); /* 0x0C81A2 */
    wr16(m, r->a[6] + 0x3Eu, 0xFFFFu); /* 0x0C81AA */
    wr16(m, r->a[6] + 0x3Cu, 0u); /* 0x0C81B0 */
    wr32(m, r->a[6] + 0x30u, r->a[0]); /* 0x0C81B4 */
    wr32(m, r->a[6] + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C81B8 */
    wr8(m, r->a[6] + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C81BE */
    wr8(m, r->a[6] + 0x22u, 4u); /* 0x0C81C4 */
    push_long(m, r, r->a[6]); /* 0x0C81CA */
    push_long(m, r, 0x0C81D2u); /* 0x0C81CC */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C81D2 */
    wr32(m, r->a[6] + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C81D6 */
    wr32(m, r->a[6] + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C81DC */
    wr8(m, r->a[6] + 0x23u, 6u); /* 0x0C81E2 */
    wr8(m, r->a[6] + 0x24u, 0u); /* 0x0C81E8 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C81EC */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C81F0 */
    return 0;
}

/* ROM 0x042694: dispatch an effect initializer from its type descriptor. */
static int dispatch_effect(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    push_movem(m, r, 0x471Fu); /* 0x042694 */
    uint32_t saved = r->a[7];
    r->a[6] = rd32(m, sp + 6u); /* 0x042698 */
    uint16_t type = rd16(m, sp + 4u); /* 0x04269C */
    r->d[0] = set_word(r->d[0], type);
    uint32_t descriptor = 0x0426DEu + (uint32_t)(int32_t)(int16_t)type * 8u; /* 0x0426A0 */
    r->a[0] = descriptor + 4u;
    r->a[1] = rd32(m, descriptor); /* 0x0426A4 */
    r->d[1] = rd32(m, sp + 14u); /* 0x0426A6 */
    r->d[2] = rd32(m, sp + 10u); /* 0x0426AA */
    r->a[2] = sp + 20u; /* 0x0426AE, 0x0426B6 */
    uint16_t count = rd16(m, sp + 18u); /* 0x0426B6 */
    r->d[3] = set_word(r->d[3], (uint16_t)(count - 1u)); /* 0x0426B8 */
    r->d[4] = set_word(r->d[4], 18u); /* 0x0426B2 */
    if (count != 0u) /* 0x0426BA–0x0426C4 */
        return -1;
    push_long(m, r, r->a[6]); /* 0x0426C8 */
    push_long(m, r, r->a[1]); /* 0x0426CA */
    push_long(m, r, r->d[1]); /* 0x0426CC */
    push_long(m, r, r->d[2]); /* 0x0426CE */
    push_word(m, r, type); /* 0x0426D0 */
    push_long(m, r, 0x0426D6u); /* 0x0426D2 */
    if (rd32(m, descriptor + 4u) != 0x0C8120u || spawn_followup(m, r) < 0)
        return -1;
    r->a[7] += 18u; /* 0x0426D6 */
    r->d[0] = rd32(m, saved); /* 0x0426D8 */
    r->d[1] = rd32(m, saved + 4u);
    r->d[2] = rd32(m, saved + 8u);
    r->d[3] = rd32(m, saved + 12u);
    r->d[4] = rd32(m, saved + 16u);
    r->a[0] = rd32(m, saved + 20u);
    r->a[1] = rd32(m, saved + 24u);
    r->a[2] = rd32(m, saved + 28u);
    r->a[6] = rd32(m, saved + 32u);
    r->a[7] = sp + 4u; /* 0x0426DC */
    return 0;
}

int Bb_0C877E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];

    push_movem(m, r, 0x0700u); /* 0x0C877E */
    if ((rd8(m, effect + 2u) & 0x80u) == 0u) /* 0x0C8782–0x0C8788 */
        goto animate;
    wr32(m, effect, 0u); /* 0x0C878A */
    if (rd8(m, r->a[5] + 0x6EA0u) != 0u) /* 0x0C878C–0x0C8790 */
        goto out;
    wr8(m, r->a[5] + 0x6EA0u, 1u); /* 0x0C8792 */
    wr8(m, r->a[5] + 0x6EA1u, 1u); /* 0x0C8798 */
    r->a[0] = rd32(m, effect + 0x30u); /* 0x0C879E */
    r->a[1] = rd32(m, r->a[0] + 0x7Cu); /* 0x0C87A2 */
    r->d[0] = set_word(r->d[0], rd16(m, effect + 6u)); /* 0x0C87A6 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - rd16(m, r->a[1] + 6u)); /* 0x0C87AA */
    int left_of_target = (r->d[0] & 0x8000u) != 0u; /* 0x0C87AE */
    push_word(m, r, 0u); /* 0x0C87B0 / 0x0C87CE */
    push_long(m, r, rd32(m, effect + 6u)); /* 0x0C87B4 / 0x0C87D2 */
    push_long(m, r, rd32(m, effect + 0xAu)); /* 0x0C87B8 / 0x0C87D6 */
    push_long(m, r, effect); /* 0x0C87BC / 0x0C87DA */
    push_word(m, r, left_of_target ? 0x66u : 0x5Cu); /* 0x0C87BE / 0x0C87DC */
    push_long(m, r, left_of_target ? 0x0C87C8u : 0x0C87E6u); /* 0x0C87C2 / 0x0C87E0 */
    if (dispatch_effect(m, r) < 0)
        return -1;
    r->a[7] += 0x10u; /* 0x0C87C8 / 0x0C87E6 */
    goto out; /* 0x0C87CC / 0x0C87EA */
animate:
    push_long(m, r, effect); /* 0x0C87EC */
    push_long(m, r, 0x0C87F4u); /* 0x0C87EE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C87F4 */
out:
    r->a[0] = rd32(m, r->a[7]); /* 0x0C87F8 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 0xCu;
    r->a[7] += 4u; /* 0x0C87FC */
    return 0;
}
