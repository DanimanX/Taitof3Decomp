/* ROM 0x0C88DA: Create the effect that follows below its parent. */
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

int Bb_0C88DA(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C88DA */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C88DE */
    r->a[6] = allocate_effect(m, r, 0x0C88FAu); /* 0x0C88E2–0x0C88FC */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C8900–0x0C8906 */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8908 */
        goto out; /* 0x0C890E */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C8912 */
    wr8(m, effect + 1u, 0u); /* 0x0C8916 */
    wr8(m, effect + 2u, 0u); /* 0x0C891C */
    wr16(m, effect + 4u, 0u); /* 0x0C8922 */
    wr16(m, effect + 0x10u, 0u); /* 0x0C8928 */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C892E */
    wr16(m, effect + 0x16u, 0u); /* 0x0C8934 */
    wr8(m, effect + 0xEu, 0xD2u); /* 0x0C893A */
    wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8940 */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) + 2u); /* 0x0C8946 */
    wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C894A */
    wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C8950 */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C8956 */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C895A */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C8960 */
    wr8(m, effect + 0x22u, 0u); /* 0x0C8966 */
    wr32(m, effect + 0x38u, 0xC3844u); /* 0x0C896C */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8974 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C897A */
    push_long(m, r, effect); /* 0x0C897E */
    push_long(m, r, 0x0C8986u); /* 0x0C8980 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C8986 */
    wr32(m, effect + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C898A */
    wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C8990 */
    wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) - 0xFFD8u); /* 0x0C8996 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C899C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C89A0 */
    return 0;
}
