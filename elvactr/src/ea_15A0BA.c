/* ROM 0x15A0BA: claim a particle buffer, initialize its records and queue its graphics. */
#include "ea_auto.h"

static void next_random(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    push_long(m, r, ret);
    Ea_001338(m, r);
}

static void random_long(const f3mem_t *m, f3regs_t *r)
{
    /* 0x15A260 */
    push_long(m, r, r->d[1]);
    next_random(m, r, 0x15A26Au);
    r->d[1] = r->d[0] << 16;
    next_random(m, r, 0x15A276u);
    r->d[0] = r->d[1] | (uint16_t)r->d[0];
    r->d[1] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

static void seed_velocity(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = r->a[1];

    /* 0x15A214 */
    push_long(m, r, 0x15A218u);
    random_long(m, r);
    r->d[0] = (r->d[0] & 0x7F000u) | 0x10000u;
    wr32(m, a1 + 0x18u, r->d[0]);
    next_random(m, r, 0x15A22Eu);
    if ((int32_t)r->d[0] >= 0)
        wr32(m, a1 + 0x18u, 0u - rd32(m, a1 + 0x18u));

    /* 0x15A238 */
    push_long(m, r, 0x15A23Cu);
    random_long(m, r);
    r->d[0] |= 0xFFF80000u;
    wr32(m, a1 + 0x1Cu, r->d[0]);
    next_random(m, r, 0x15A252u);
    r->d[0] = set_word(r->d[0], (r->d[0] & 7u) | 1u);
    wr16(m, a1 + 0x16u, (uint16_t)r->d[0]);
    r->a[7] += 4u;
}

static void init_particles(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2], a4 = r->a[4];
    uint32_t count = a2 + 0x5AEu;

    /* 0x15A10C */
    wr16(m, count, 0u);
    r->a[1] = a2 + 2u;
    for (unsigned group = 0; group < 2; ++group) {
        /* 0x15A112 and 0x15A170 */
        r->d[1] = set_word(r->d[1], 0x13u);
        do {
            /* 0x15A11A and 0x15A174 */
            uint32_t a1 = r->a[1];
            wr16(m, a1, 0xFFFFu);
            next_random(m, r, group == 0 ? 0x15A124u : 0x15A17Eu);
            unsigned index = (r->d[0] & 3u) + (group == 0 ? 4u : 0u);
            r->d[0] = set_word(r->d[0], index);
            wr16(m, a1 + 0x22u, group == 0 ? 0xFFFFu : 0u);
            r->a[3] = rd32(m, 0x15A1F4u + index * 4u);
            wr32(m, a1 + 0x12u, r->a[3]);
            wr32(m, a1 + 2u, rd32(m, a4 + 0x46u));
            r->d[0] = rd32(m, a4 + 0x4Au) - 0x40000u;
            wr32(m, a1 + 6u, r->d[0]);
            push_long(m, r, group == 0 ? 0x15A156u : 0x15A1ACu);
            seed_velocity(m, r);

            /* 0x15A156 and 0x15A1AC */
            wr32(m, a1 + 0xEu, rd32(m, r->a[3] + 2u));
            wr16(m, a1 + 0x20u, 0x50u);
            wr16(m, count, rd16(m, count) + 1u);
            r->a[1] += 0x24u;
            r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 1u);
        } while ((uint16_t)r->d[1] != 0xFFFFu);
    }
    r->a[7] += 4u;
}

static void queue_graphics(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000C5C */
    uint32_t sp = r->a[7];
    push_long(m, r, r->a[6]);
    push_movem(m, r, 0x0506u);

    /* 0x000C64 */
    uint32_t block = rd32(m, sp + 4u);
    uint32_t type = rd32(m, sp + 8u);
    uint32_t height = rd32(m, sp + 12u);
    uint16_t count = rd16(m, 0x417240u);
    if ((int16_t)count < 0x30) {
        uint32_t slot = 0x416000u + (int16_t)(uint16_t)(count << 3);
        wr16(m, slot, (uint16_t)height);
        wr32(m, slot + 2u, block);
        wr16(m, slot + 6u, (uint16_t)type);
        wr16(m, 0x417242u, 2u);
        wr16(m, 0x417240u, count + 1u);
        r->d[0] = 0u;
    } else {
        r->d[0] = UINT32_MAX;
    }

    /* 0x000CA0 */
    r->d[1] = rd32(m, sp - 20u);
    r->d[2] = rd32(m, sp - 16u);
    r->a[0] = rd32(m, sp - 12u);
    r->a[2] = rd32(m, sp - 8u);
    r->a[6] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;
}

static void install_graphics(const f3mem_t *m, f3regs_t *r)
{
    /* 0x15A1C8 */
    push_long(m, r, 6u);
    push_long(m, r, 0x5B50u);
    push_long(m, r, 0x15AA20u);
    push_long(m, r, 0x15A1E0u);
    queue_graphics(m, r);
    r->a[7] += 12u;

    /* 0x15A1E4 */
    wr32(m, r->a[4] + 0xE2u, 0x15A79Cu);
    wr16(m, r->a[4] + 0xE6u, 3u);
    r->a[7] += 4u;
}

int Ea_15A0BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x15A0BA */
    wr8(m, a4 + 0xADu, rd8(m, a4 + 0xADu) & 0xFEu);
    r->a[2] = r->a[5] + 0x37B4u;
    r->d[1] = set_word(r->d[1], 2u);

    /* 0x15A0C8 */
    do {
        if (rd16(m, r->a[2]) == 0u) {
            wr16(m, r->a[2], 0xFFFFu);
            wr32(m, a4 + 0xDEu, r->a[2]);
            push_long(m, r, 0x15A0DAu);
            init_particles(m, r);
            push_long(m, r, 0x15A0DEu);
            install_graphics(m, r);
            wr16(m, a4 + 0x4Eu, 1u);
            goto done;
        }
        r->a[2] += 0x5B2u;
        r->d[1] = set_word(r->d[1], (uint16_t)r->d[1] - 1u);
    } while ((uint16_t)r->d[1] != 0xFFFFu);

    /* 0x15A0EE */
    wr32(m, a4 + 0xDEu, 0u);
    wr32(m, a4 + 0x1Cu, 0x15A06Cu);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);

done:
    /* 0x15A10A */
    r->a[7] += 4u;
    return 0;
}
