/* ROM 0x03C200: seed and queue particles with drift and depth acceleration. */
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

int Gl_03C200(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    /* 0x03C200, 0x03C204 */
    uint16_t count = rd16(m, a4 + 0x64u);
    r->d[0] = set_word(r->d[0], count);
    if ((int16_t)count >= 0) {
        /* 0x03C208–0x03C214: 28 bytes per slot */
        r->a[2] = rd32(m, a4 + 0x28u);
        uint16_t offset = (uint16_t)(count << 5);
        r->d[1] = set_word(r->d[1], offset >> 3);
        r->d[0] = set_word(r->d[0], (uint16_t)(offset - (offset >> 3)));
        uint32_t slot = a4 + 0x68u + (int32_t)(int16_t)r->d[0];
        r->a[3] = slot;
        /* 0x03C218, 0x03C21C, 0x03C21E, 0x03C222: choose a sprite */
        uint32_t random = with_byte(r->d[0], rd8(m, a5 - 0x7F09u));
        r->d[0] = (random >> 5) | (random << 27);
        r->d[0] &= 0xFFFF001Fu;
        wr32(m, slot, rd32(m, rd32(m, a4 + 0x60u) + (uint16_t)r->d[0] * 4u));
        /* 0x03C228–0x03C234: initial lifetime */
        r->d[0] = with_byte(r->d[0], (rd8(m, a5 - 0x7F0Au) & 7u) + 0x18u);
        wr8(m, slot, (uint8_t)r->d[0]);
        /* 0x03C236–0x03C244: scale the randomized speed */
        uint16_t speed = rd16(m, a5 - 0x7F08u) & 15u;
        r->d[0] = set_word(r->d[0], speed >> 2);
        r->d[6] = set_word(r->d[6], speed - (speed >> 2) + 5u);
        /* 0x03C246–0x03C254: depth velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2] + 1u));
        push_long(m, r, 0x03C250u);
        sine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        wr32(m, slot + 0x14u, r->d[0]);
        /* 0x03C258–0x03C264: planar speed factor */
        r->d[0] = with_byte(r->d[0], rd8(m, a4 + 0x43u));
        push_long(m, r, 0x03C262u);
        cosine(m, r);
        r->d[2] = r->d[0] = shift_right(r->d[0], 6);
        /* 0x03C266–0x03C276: X velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2]));
        push_long(m, r, 0x03C26Eu);
        cosine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        r->d[0] = shift_right(signed_product(r->d[0], r->d[2]), 8);
        wr32(m, slot + 4u, r->d[0]);
        /* 0x03C27A–0x03C28A: Y velocity */
        r->d[0] = with_byte(r->d[0], rd8(m, r->a[2]));
        push_long(m, r, 0x03C282u);
        sine(m, r);
        r->d[0] = signed_product(shift_right(r->d[0], 7), r->d[6]);
        r->d[0] = shift_right(signed_product(r->d[0], r->d[2]), 8);
        wr32(m, slot + 0xCu, r->d[0]);
        /* 0x03C28E, 0x03C294, 0x03C29A: copy origin */
        for (unsigned i = 0; i < 3; ++i)
            wr32(m, slot + 8u + i * 8u, rd32(m, a4 + 8u + i * 4u));
        /* 0x03C2A0–0x03C2BC: flip velocity by orientation */
        uint8_t facing = rd8(m, a4 + 0x43u);
        r->d[0] = with_byte(r->d[0], facing);
        if (facing != 0u && facing != 2u)
            wr32(m, slot + 4u, 0u - rd32(m, slot + 4u));
        if (facing == 2u || facing == 3u)
            wr32(m, slot + 0xCu, 0u - rd32(m, slot + 0xCu));
        /* 0x03C2C0–0x03C2CE: inherit emitter velocity */
        for (unsigned i = 0; i < 3; ++i) {
            uint32_t velocity = slot + 4u + i * 8u;
            r->d[i] = rd32(m, a4 + 0x18u + i * 4u);
            wr32(m, velocity, rd32(m, velocity) + r->d[i]);
        }
        /* 0x03C2D2, 0x03C2D6 */
        wr16(m, a4 + 0x64u, (uint16_t)(rd16(m, a4 + 0x64u) - 1u));
        wr32(m, a4 + 0x28u, rd32(m, a4 + 0x28u) + 2u);
    }

    /* 0x03C2DA–0x03C2E8: damp emitter X velocity */
    r->d[1] = rd32(m, a4 + 0x18u);
    r->d[0] = shift_right(r->d[1], 5);
    r->d[1] -= r->d[0];
    wr32(m, a4 + 0x18u, r->d[1]);
    wr32(m, a4 + 8u, rd32(m, a4 + 8u) + r->d[1]);
    /* 0x03C2EC–0x03C2FE: approach the global Y drift */
    r->d[1] = rd32(m, a4 + 0x1Cu);
    r->d[0] = shift_right(rd32(m, a5 - 0x294Cu) - r->d[1], 4);
    r->d[1] += r->d[0];
    wr32(m, a4 + 0x1Cu, r->d[1]);
    wr32(m, a4 + 0xCu, rd32(m, a4 + 0xCu) + r->d[1]);
    /* 0x03C302–0x03C316: approach the negative global depth velocity */
    r->d[1] = rd32(m, a4 + 0x20u);
    r->d[0] = shift_right(0u - rd32(m, a5 - 0x2950u) - r->d[1], 4);
    r->d[1] += r->d[0];
    wr32(m, a4 + 0x20u, r->d[1]);
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + r->d[1]);
    /* 0x03C31A–0x03C324 */
    wr16(m, a4 + 0x66u, (uint16_t)(rd16(m, a4 + 0x66u) + 1u));
    r->d[3] = set_word(r->d[3], rd16(m, a4 + 0x46u));
    r->d[7] = 9u;
    r->a[3] = a4 + 0x68u;
    do {
        /* 0x03C328–0x03C330: skip expired slots */
        r->d[0] = rd32(m, r->a[3]);
        r->a[3] += 4u;
        if ((int32_t)r->d[0] < 0) {
            r->a[3] += 0x18u;
        } else {
            /* 0x03C33A–0x03C358: mark activity and select tile */
            uint32_t life = r->a[3] - 4u;
            r->d[7] |= 0x80000000u;
            wr8(m, life, (uint8_t)(rd8(m, life) - 1u));
            r->d[5] = rd8(m, 0x03BEDAu + (r->d[0] >> 24));
            r->d[0] &= 0x00FFFFFFu;
            r->a[0] = r->d[0];
            /* 0x03C35A–0x03C386: integrate X drag, Y drift and depth acceleration */
            for (unsigned i = 0; i < 3; ++i) {
                uint32_t velocity = rd32(m, r->a[3]);
                switch (i) {
                case 0:
                    r->d[6] = shift_right(velocity, 5);
                    velocity -= r->d[6];
                    break;
                case 1:
                    r->d[6] = shift_right(rd32(m, a5 - 0x294Cu) - velocity, 4);
                    velocity += r->d[6];
                    break;
                case 2:
                    velocity += 0x10u;
                    break;
                }
                wr32(m, r->a[3], velocity);
                r->a[3] += 4u;
                r->d[i] = velocity + rd32(m, r->a[3]);
                wr32(m, r->a[3], r->d[i]);
                r->a[3] += 4u;
            }
            /* 0x03C388, 0x03C38A, 0x03C396, 0x03C398 */
            if ((int32_t)r->d[2] < 0) {
                r->d[5] = set_word(r->d[5], (uint16_t)(r->d[5] + 4u));
                push_long(m, r, 0x03C39Eu);
                if (Gl_029D60(m, r) < 0)
                    return -1;
            } else {
                push_long(m, r, 0x03C390u);
                if (Gl_029BD8(m, r) < 0)
                    return -1;
            }
        }
        /* 0x03C330, 0x03C390, 0x03C39E */
        r->d[7] = set_word(r->d[7], (uint16_t)(r->d[7] - 1u));
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    /* 0x03C334, 0x03C336, 0x03C3A4: retire an empty emitter */
    if ((int32_t)r->d[7] >= 0)
        wr16(m, a4, 0);
    /* 0x03C338, 0x03C394, 0x03C3A2, 0x03C3A6 */
    r->a[7] += 4u;
    return 0;
}
