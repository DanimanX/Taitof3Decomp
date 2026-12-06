/* ROM 0x0C8F16: Create an effect with motion selected by the parent state.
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

int Bb_0C8F16(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x4103u); /* 0x0C8F16 */
    r->a[0] = rd32(m, r->a[7] + 0x22u); /* 0x0C8F1A */
    r->a[6] = allocate_effect(m, r, 0x0C8F36u); /* 0x0C8F1E–0x0C8F38 */
    uint32_t effect = r->a[6];
    if (r->a[6] == 0u) { /* 0x0C8F3C–0x0C8F42 */
        wr8(m, r->a[0] + 2u, rd8(m, r->a[0] + 2u) | 0x20u); /* 0x0C8F44 */
        goto out; /* 0x0C8F4A */
    }
    wr8(m, effect, 0x8Cu); /* 0x0C8F4E */
    wr8(m, effect + 1u, 0u); /* 0x0C8F52 */
    wr8(m, effect + 2u, 0u); /* 0x0C8F58 */
    wr16(m, effect + 4u, 0u); /* 0x0C8F5E */
    wr16(m, effect + 0x10u, 0u); /* 0x0C8F64 */
    wr16(m, effect + 0x18u, 0x2828u); /* 0x0C8F6A */
    wr16(m, effect + 0x16u, 6u); /* 0x0C8F70 */
    wr8(m, effect + 0xEu, 0x68u); /* 0x0C8F76 */
    wr16(m, effect + 0x12u, rd16(m, r->a[0] + 0x12u)); /* 0x0C8F7C */
    wr16(m, effect + 0x12u, rd16(m, effect + 0x12u) - 2u); /* 0x0C8F82 */
    wr32(m, effect + 0x30u, r->a[0]); /* 0x0C8F86 */
    wr32(m, effect + 0x34u, rd32(m, r->a[7] + 0x1Eu)); /* 0x0C8F8A */
    wr8(m, effect + 0x14u, rd8(m, r->a[7] + 0x15u)); /* 0x0C8F90 */
    wr8(m, effect + 0x22u, 4u); /* 0x0C8F96 */
    wr32(m, effect + 0x38u, 0xC36FCu); /* 0x0C8F9C */
    wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8FA4 */
    wr16(m, effect + 0x3Cu, 0u); /* 0x0C8FAA */
    wr32(m, effect + 0x28u, 0x18000u); /* 0x0C8FAE */
    wr32(m, effect + 6u, rd32(m, r->a[7] + 0x1Au)); /* 0x0C8FB6 */
    wr32(m, effect + 0xAu, rd32(m, r->a[7] + 0x16u)); /* 0x0C8FBC */
    if (rd8(m, r->a[0] + 0x73u) == 2u) { /* 0x0C8FC2–0x0C8FC8 */
        wr8(m, effect + 0xEu, 0x60u); /* 0x0C8FCA */
        wr8(m, effect + 0x22u, 6u); /* 0x0C8FD0 */
        wr32(m, effect + 0x38u, 0xC3850u); /* 0x0C8FD6 */
        wr16(m, effect + 0x3Eu, 0xFFFFu); /* 0x0C8FDE */
        wr16(m, effect + 0x3Cu, 0u); /* 0x0C8FE4 */
        r->a[1] = r->a[5] - 0x3EB8u; /* 0x0C8FE8 */
        r->a[1] = rd32(m, r->a[1] + 0x7Cu); /* 0x0C8FEC */
        push_long(m, r, rd32(m, r->a[1] + 6u)); /* 0x0C8FF0 */
        push_long(m, r, rd32(m, r->a[1] + 0xAu)); /* 0x0C8FF4 */
        push_long(m, r, rd32(m, effect + 6u)); /* 0x0C8FF8 */
        push_long(m, r, rd32(m, effect + 0xAu)); /* 0x0C8FFC */
        push_word(m, r, 0u); /* 0x0C9000 */
        push_long(m, r, 0u); /* 0x0C9004 */
        push_long(m, r, 0x0C9010u); /* 0x0C900A */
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
        r->d[0] = set_word(r->d[0], rd16(m, r->a[7] + 4u)); /* 0x0C9010 */
        r->a[7] += 0x16u; /* 0x0C9014 */
        r->d[0] = set_word(r->d[0], (uint16_t)r->d[0] >> 8u); /* 0x0C9018 */
        push_word(m, r, (uint16_t)r->d[0]); /* 0x0C901A */
        push_word(m, r, 0x30u); /* 0x0C901C */
        push_long(m, r, 0u); /* 0x0C9020 */
        push_long(m, r, 0u); /* 0x0C9026 */
        push_long(m, r, 0x0C9032u); /* 0x0C902C */
        if (Bb_0BDD3E(m, r) < 0)
            return -1;
        wr32(m, effect + 0x2Cu, rd32(m, r->a[7] + 4u)); /* 0x0C9032 */
        wr32(m, effect + 0x28u, rd32(m, r->a[7])); /* 0x0C9038 */
        r->a[7] += 0xCu; /* 0x0C903C */
    }
    push_long(m, r, effect); /* 0x0C9040 */
    push_long(m, r, 0x0C9048u); /* 0x0C9042 */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u; /* 0x0C9048 */
    wr8(m, effect + 0x23u, rd8(m, r->a[0] + 0x73u)); /* 0x0C904C */
    wr8(m, effect + 0x24u, 0x20u); /* 0x0C9052 */
out:
    r->d[0] = rd32(m, r->a[7]); /* 0x0C9058 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[6] = rd32(m, r->a[7] + 0xCu);
    r->a[7] += 0x10u;
    r->a[7] += 4u; /* 0x0C905C */
    return 0;
}
