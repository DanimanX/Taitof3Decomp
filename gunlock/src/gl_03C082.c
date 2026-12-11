/* ROM 0x03C082: seed a particle, integrate velocities and queue each active particle. */
#include "gl_auto.h"

/* ROM 0x009E4E: fetch a signed sine table entry. */
static void sine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009EF6u; /* 0x009E4E */
    /* 0x009E52, 0x009E56, 0x009E5A */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint8_t)r->d[0] * 2u);
    r->a[7] += 4u; /* 0x009E5C */
}

/* ROM 0x009E5E: fetch a signed cosine table entry. */
static void cosine(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x009F76u; /* 0x009E5E */
    /* 0x009E62, 0x009E66, 0x009E6A */
    r->d[0] = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[0] + (uint8_t)r->d[0] * 2u);
    r->a[7] += 4u; /* 0x009E6C */
}

static uint32_t with_byte(uint32_t reg, uint8_t byte)
{
    return (reg & 0xFFFFFF00u) | byte;
}

static uint32_t signed_product(uint32_t lhs, uint32_t rhs)
{
    return (uint32_t)((int32_t)(int16_t)lhs * (int16_t)rhs);
}

static uint32_t shift_right(uint32_t value, unsigned count)
{
    return (uint32_t)((int32_t)value >> count);
}

int Gl_03C082(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    /* 0x03C082, 0x03C086 */
    uint16_t count = rd16(m, a4 + 0x64u);
    r->d[0] = set_word(r->d[0], count);
    if ((int16_t)count >= 0) {
        /* 0x03C08A–0x03C096: 28 bytes per slot */
        r->a[2] = rd32(m, a4 + 0x28u);
        uint16_t offset = (uint16_t)(count << 5);
        r->d[1] = set_word(r->d[1], offset >> 3);
        r->d[0] = set_word(r->d[0], (uint16_t)(offset - (offset >> 3)));
        uint32_t slot = a4 + 0x68u + (int32_t)(int16_t)r->d[0];
        r->a[3] = slot;
        /* 0x03C09A, 0x03C09E, 0x03C0A0, 0x03C0A4: choose a sprite */
        uint32_t random = with_byte(r->d[0], rd8(m, a5 - 0x7F09u));
        r->d[0] = (random >> 5) | (random << 27);
        r->d[0] &= 0xFFFF001Fu;
        wr32(m, slot, rd32(m, rd32(m, a4 + 0x60u) + (uint16_t)r->d[0] * 4u));
        /* 0x03C0AA–0x03C0B6: initial lifetime */
        r->d[0] = with_byte(r->d[0], (rd8(m, a5 - 0x7F0Au) & 7u) + 0x18u);
        wr8(m, slot, (uint8_t)r->d[0]);
        /* 0x03C0B8–0x03C0C6: scale the randomized speed */
        uint16_t speed = rd16(m, a5 - 0x7F08u) & 15u;
        r->d[0] = set_word(r->d[0], speed >> 2);
        r->d[6] = set_word(r->d[6], speed - (speed >> 2) + 5u);
        /* 0x03C0C8–0x03C0D6: depth velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2] + 1u));
        push_long(m, r, 0x03C0D2u);
        sine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        wr32(m, slot + 0x14u, r->d[0]);
        /* 0x03C0DA–0x03C0E6: planar speed factor */
        r->d[0] = with_byte(r->d[0], rd8(m, a4 + 0x43u));
        push_long(m, r, 0x03C0E4u);
        cosine(m, r);
        r->d[2] = r->d[0] = shift_right(r->d[0], 6);
        /* 0x03C0E8–0x03C0F8: X velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2]));
        push_long(m, r, 0x03C0F0u);
        cosine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        r->d[0] = shift_right(signed_product(r->d[0], r->d[2]), 8);
        wr32(m, slot + 4u, r->d[0]);
        /* 0x03C0FC–0x03C10C: Y velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2]));
        push_long(m, r, 0x03C104u);
        sine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        r->d[0] = shift_right(signed_product(r->d[0], r->d[2]), 8);
        wr32(m, slot + 0xCu, r->d[0]);
        /* 0x03C110, 0x03C116, 0x03C11C: copy origin */
        for (unsigned i = 0; i < 3; ++i)
            wr32(m, slot + 8u + i * 8u, rd32(m, a4 + 8u + i * 4u));
        /* 0x03C122–0x03C13E: flip velocity by orientation */
        uint8_t facing = rd8(m, a4 + 0x43u);
        r->d[0] = with_byte(r->d[0], facing);
        if (facing != 0u && facing != 2u)
            wr32(m, slot + 4u, 0u - rd32(m, slot + 4u));
        if (facing == 2u || facing == 3u)
            wr32(m, slot + 0xCu, 0u - rd32(m, slot + 0xCu));
        /* 0x03C142–0x03C150: inherit emitter velocity */
        for (unsigned i = 0; i < 3; ++i) {
            uint32_t velocity = slot + 4u + i * 8u;
            r->d[i] = rd32(m, a4 + 0x18u + i * 4u);
            wr32(m, velocity, rd32(m, velocity) + r->d[i]);
        }
        /* 0x03C154, 0x03C158 */
        wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) - 1u));
        wr32(m, a4 + 0x28u, rd32(m, a4 + 0x28u) + 2u);
    }

    /* 0x03C15C–0x03C16A: integrate the emitter */
    for (unsigned i = 0; i < 3; ++i) {
        uint32_t position = a4 + 8u + i * 4u;
        r->d[i] = rd32(m, a4 + 0x18u + i * 4u);
        wr32(m, position, rd32(m, position) + r->d[i]);
    }
    /* 0x03C16E–0x03C178 */
    wr16(m, a4 + 0x66u, (uint16_t)(rd16(m, a4 + 0x66u) + 1u));
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[7] = 9u;
    r->a[3] = a4 + 0x68u;
    do {
        /* 0x03C17C–0x03C184: skip expired slots */
        r->d[0] = rd32(m, r->a[3]);
        r->a[3] += 4u;
        if ((int32_t)r->d[0] < 0) {
            r->a[3] += 0x18u;
        } else {
            /* 0x03C18E–0x03C1AC: mark activity and select tile */
            uint32_t life = r->a[3] - 4u;
            r->d[7] |= 0x80000000u;
            wr8(m, life, (uint8_t)(rd8(m, life) - 1u));
            r->d[5] = rd8(m, 0x03BEDAu + (r->d[0] >> 24));
            r->d[0] &= 0x00FFFFFFu;
            r->a[0] = r->d[0];
            /* 0x03C1AE–0x03C1D6: damp and integrate each axis */
            for (unsigned i = 0; i < 3; ++i) {
                uint32_t velocity = rd32(m, r->a[3]);
                r->d[6] = shift_right(velocity, 5);
                velocity -= r->d[6];
                wr32(m, r->a[3], velocity);
                r->a[3] += 4u;
                r->d[i] = velocity + rd32(m, r->a[3]);
                wr32(m, r->a[3], r->d[i]);
                r->a[3] += 4u;
            }
            /* 0x03C1D8, 0x03C1DA, 0x03C1E6, 0x03C1E8 */
            if ((int32_t)r->d[2] < 0) {
                r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 4u));
                push_long(m, r, 0x03C1EEu);
                if (Gl_029D60(m, r) < 0)
                    return -1;
            } else {
                push_long(m, r, 0x03C1E0u);
                if (Gl_029BD8(m, r) < 0)
                    return -1;
            }
        }
        /* 0x03C184, 0x03C1E0, 0x03C1EE */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    /* 0x03C188, 0x03C18A, 0x03C1F4: retire an empty emitter */
    if ((int32_t)r->d[7] >= 0)
        wr16(m, a4, 0);
    /* 0x03C18C, 0x03C1E4, 0x03C1F2, 0x03C1F6 */
    r->a[7] += 4u;
    return 0;
}
