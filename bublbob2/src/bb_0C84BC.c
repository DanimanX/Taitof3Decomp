/* ROM 0x0C84BC: Launch four effects toward the target with staggered timers.
 * Stack fix: 0x0BDC16 opens with movem.l d0-d4/a0-a2,-(a7); its translation in
 * src/bb_0BDC16.c does not store the save, so the 32 bytes are written here. */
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

int Bb_0C84BC(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x437Fu); /* 0x0C84BC */
    r->a[0] = rd32(m, r->a[7] + 0x3Au); /* 0x0C84C0 */
    r->d[0] = rd32(m, r->a[7] + 0x32u); /* 0x0C84C4 */
    r->d[1] = rd32(m, r->a[7] + 0x2Eu); /* 0x0C84C8 */
    r->a[1] = rd32(m, r->a[0] + 0x7Cu); /* 0x0C84CC */
    wr32(m, r->a[5] + 0x6E92u, r->a[1]); /* 0x0C84D0 */
    push_long(m, r, rd32(m, r->a[1] + 6u)); /* 0x0C84D4 */
    push_long(m, r, rd32(m, r->a[1] + 0xAu)); /* 0x0C84D8 */
    push_long(m, r, r->d[0]); /* 0x0C84DC */
    push_long(m, r, r->d[1]); /* 0x0C84DE */
    push_word(m, r, 0u); /* 0x0C84E0 */
    push_long(m, r, 0u); /* 0x0C84E4 */
    push_long(m, r, 0x0C84F0u); /* 0x0C84EA */
    /* 0x0BDC16 movem.l d0-d4/a0-a2,-(a7) (omitted by the translated callee) */
    wr32(m, r->a[7] - 32u, r->d[0]);
    wr32(m, r->a[7] - 28u, r->d[1]);
    wr32(m, r->a[7] - 24u, r->d[2]);
    wr32(m, r->a[7] - 20u, r->d[3]);
    wr32(m, r->a[7] - 16u, r->d[4]);
    wr32(m, r->a[7] - 12u, r->a[0]);
    wr32(m, r->a[7] -  8u, r->a[1]);
    wr32(m, r->a[7] -  4u, r->a[2]);
    if (Bb_0BDC16(m, r) < 0)
        return -1;
    r->d[6] = set_word(r->d[6], rd16(m, r->a[7] + 4u)); /* 0x0C84F0 */
    r->a[7] += 0x16u; /* 0x0C84F4 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] >> 8u); /* 0x0C84F8 */
    r->d[6] = set_word(r->d[6], (uint16_t)r->d[6] & 0xF8u); /* 0x0C84FA */
    r->d[4] = 0u; /* 0x0C84FE */
    r->d[3] = 0u; /* 0x0C8500 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[5] + 0x6D3Cu)); /* 0x0C8502 */
    r->d[3] = set_word(r->d[3], rd16(m, 0xC8642u + (uint32_t)(int32_t)(int16_t)r->d[1] * 2u)); /* 0x0C8506 */
    /* 0x0C850C nop */
    r->d[0] = 0u; /* 0x0C850E */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]); /* 0x0C8510 */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 5u); /* 0x0C8512 */
    r->d[4] = 0x10u; /* 0x0C8514 */
    if (r->d[0] == 0u) /* 0x0C8516 */
        return -1;
    r->d[4] /= r->d[0];
    push_word(m, r, (uint16_t)r->d[6]); /* 0x0C851A */
    push_word(m, r, (uint16_t)r->d[3]); /* 0x0C851C */
    push_long(m, r, 0u); /* 0x0C851E */
    push_long(m, r, 0u); /* 0x0C8524 */
    push_long(m, r, 0x0C8530u); /* 0x0C852A */
    if (Bb_0BDD3E(m, r) < 0)
        return -1;
    r->d[2] = rd32(m, r->a[7] + 4u); /* 0x0C8530 */
    r->d[3] = rd32(m, r->a[7]); /* 0x0C8534 */
    r->a[7] += 0xCu; /* 0x0C8536 */
    r->d[1] = 0u; /* 0x0C853A */
    r->d[5] = 3u; /* 0x0C853C */
    do {
        r->a[6] = allocate_effect(m, r, 0x0C8556u); /* 0x0C853E–0x0C8558 */
        uint32_t effect = r->a[6];
        if (r->a[6] == 0u) { /* 0x0C855C–0x0C8562 */
            wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8564 */
            goto out; /* 0x0C856A */
        }
        wr8(m, effect, 0x8Cu); /* 0x0C856E */
        wr8(m, effect + 1u, 0u); /* 0x0C8572 */
        wr8(m, effect + 2u, 0u); /* 0x0C8578 */
        wr16(m, effect + 4u, 0u); /* 0x0C857E */
        wr16(m, effect + 0x10u, 0u); /* 0x0C8584 */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C858A */
        wr16(m, effect + 0x16u, 0u); /* 0x0C8590 */
        wr8(m, effect + 0xEu, 0x78u); /* 0x0C8596 */
        wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C859C */
        wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C85A2 */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C85A6 */
        wr32(m, effect + 0x30u, r->a[0]); /* 0x0C85AC */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x36u)); /* 0x0C85B0 */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x2Du)); /* 0x0C85B6 */
        wr8(m, effect + 0x22u, 5u); /* 0x0C85BC */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]); /* 0x0C85C2 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 3u); /* 0x0C85C4 */
        wr32(m, effect + 0x38u, rd32(m, 0xC8682u + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u)); /* 0x0C85C6 */
        /* 0x0C85CE nop */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C85D0 */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C85D6 */
        push_long(m, r, effect); /* 0x0C85DA */
        push_long(m, r, 0x0C85E2u); /* 0x0C85DC */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C85E2 */
        wr32(m, effect + 6u, rd32(m, r->a[7] + 0x32u)); /* 0x0C85E6 */
        wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C85EC */
        wr32(m, effect + 0x2Cu, r->d[2]); /* 0x0C85F2 */
        wr32(m, effect + 0x28u, r->d[3]); /* 0x0C85F6 */
        wr16(m, effect + 0x24u, (uint16_t)r->d[1]); /* 0x0C85FA */
        wr8(m, r->a[5] + 0x6EA0u, 0u); /* 0x0C85FE */
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] + (uint16_t)r->d[4]); /* 0x0C8602 */
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] - 1u); /* 0x0C8604 */
    } while ((uint16_t)r->d[5] != 0xFFFFu);
    if (rd8(m, r->a[5] - 0x7E62u) == 0u && /* 0x0C8608–0x0C860C */
        rd8(m, r->a[5] + 0x21Cu) != 0u && /* 0x0C860E–0x0C8612 */
        rd8(m, r->a[5] - 0x326Bu) != 2u) { /* 0x0C8614–0x0C861A */
        push_word(m, r, 0x6Bu); /* 0x0C861C */
        r->a[7] += 2u; /* 0x0C8624 */
        goto out; /* 0x0C8620–0x0C8628: 0x6B differs from 0x8B */
    }
    wr16(m, r->a[5] - 0x32B4u, 0x6Bu); /* 0x0C862A */
    push_word(m, r, 0x6Bu); /* 0x0C8630 */
    push_long(m, r, 0x0C863Au); /* 0x0C8634 */
    if (Bb_0F42E6(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x0C863A */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C863C */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->d[6] = rd32(m, r->a[7] + 0x18u);
    r->a[0] = rd32(m, r->a[7] + 0x1Cu);
    r->a[1] = rd32(m, r->a[7] + 0x20u);
    r->a[6] = rd32(m, r->a[7] + 0x24u);
    r->a[7] += 0x28u;
    r->a[7] += 4u; /* 0x0C8640 */
    return 0;
}
