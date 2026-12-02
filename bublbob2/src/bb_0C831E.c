/* ROM 0x0C831E: Create four timed effects at per-slot offsets from the parent. */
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

int Bb_0C831E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x433Fu); /* 0x0C831E */
    r->a[0] = rd32(m, r->a[7] + 0x36u); /* 0x0C8322 */
    r->d[5] = 3u; /* 0x0C8326 */
    do {
        r->a[6] = allocate_effect(m, r, 0x0C8340u); /* 0x0C8328–0x0C8342 */
        uint32_t effect = r->a[6];
        if (r->a[6] == 0u) { /* 0x0C8346–0x0C834C */
            wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C834E */
            goto out; /* 0x0C8354 */
        }
        wr8(m, effect, 0x8Cu); /* 0x0C8358 */
        wr8(m, effect + 1u, 0u); /* 0x0C835C */
        wr8(m, effect + 2u, 0u); /* 0x0C8362 */
        wr16(m, effect + 4u, 0u); /* 0x0C8368 */
        wr16(m, effect + 0x10u, 0u); /* 0x0C836E */
        wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8374 */
        wr16(m, effect + 0x16u, 0u); /* 0x0C837A */
        wr8(m, effect + 0xEu, 0u); /* 0x0C8380 */
        wr8(m, effect + 2u, rd8(m, effect + 2u) | 0x40u); /* 0x0C8386 */
        wr8(m, effect + 1u, rd8(m, effect + 1u) | 0x80u); /* 0x0C838C */
        wr8(m, effect + 3u, rd8(m, effect + 3u) | 0x40u); /* 0x0C8392 */
        wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8398 */
        wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) + 2u); /* 0x0C839E */
        wr32(m, effect + 0x38u, 0xC3708u); /* 0x0C83A2 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C83AA */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C83B0 */
        wr32(m, effect + 0x30u, r->a[0]); /* 0x0C83B4 */
        wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x32u)); /* 0x0C83B8 */
        wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x29u)); /* 0x0C83BE */
        wr8(m, effect + 0x22u, 0u); /* 0x0C83C4 */
        push_long(m, r, effect); /* 0x0C83CA */
        push_long(m, r, 0x0C83D2u); /* 0x0C83CC */
        if (Bb_0431AE(m, r) < 0)
            return -1;
        r->a[7] += 4u; /* 0x0C83D2 */
        wr32(m, effect + 6u, rd32(m, r->a[7] + 0x2Eu)); /* 0x0C83D6 */
        wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x2Au)); /* 0x0C83DC */
        wr16(m, effect + 0x24u, 0x78u); /* 0x0C83E2 */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[0] + 4u)); /* 0x0C83E8 */
        if ((uint16_t)r->d[0] != 0x1195u) { /* 0x0C83EC–0x0C83F0 */
            r->d[0] = set_word(r->d[0], 0x1195u); /* 0x0C83F2 */
        }
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] - 0x1195u); /* 0x0C83F6 */
        r->a[1] = rd32(m, 0xC847Eu + (uint32_t)(int32_t)(int16_t)r->d[0] * 4u); /* 0x0C83FA */
        /* 0x0C8400 nop */
        r->d[0] = set_word(r->d[0], rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u)); /* 0x0C8402 */
        r->a[1] += 2u; /* 0x0C8406 */
        r->d[1] = set_word(r->d[1], rd16(m, r->a[1] + (uint32_t)(int32_t)(int16_t)r->d[5] * 4u)); /* 0x0C840A */
        if ((rd8(m, r->a[0]) & 2u) != 0u) { /* 0x0C840E–0x0C8412 */
            r->d[0] = set_word(r->d[0], 0u - (uint16_t)r->d[0]); /* 0x0C8414 */
        }
        wr16(m, effect + 6u, rd16(m, effect + 6u) + (uint16_t)r->d[0]); /* 0x0C8416 */
        wr16(m, effect + 0xAu, rd16(m, effect + 0xAu) + (uint16_t)r->d[1]); /* 0x0C841A */
        wr32(m, effect + 0x2Cu, 0u); /* 0x0C841E */
        wr16(m, effect + 0x2Cu, rd16(m, 0xC848Eu + (uint32_t)(int32_t)(int16_t)r->d[5] * 2u)); /* 0x0C8422 */
        /* 0x0C8428 nop */
        /* 0x0C842A nop */
        wr32(m, effect + 0x28u, 0x50000u); /* 0x0C842C */
        r->d[5] = set_word(r->d[5], (uint16_t)r->d[5] - 1u); /* 0x0C8434 */
    } while ((uint16_t)r->d[5] != 0xFFFFu);
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C8438 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->d[3] = rd32(m, r->a[7] + 0xCu);
    r->d[4] = rd32(m, r->a[7] + 0x10u);
    r->d[5] = rd32(m, r->a[7] + 0x14u);
    r->a[0] = rd32(m, r->a[7] + 0x18u);
    r->a[1] = rd32(m, r->a[7] + 0x1Cu);
    r->a[6] = rd32(m, r->a[7] + 0x20u);
    r->a[7] += 0x24u;
    r->a[7] += 4u; /* 0x0C843C */
    return 0;
}
