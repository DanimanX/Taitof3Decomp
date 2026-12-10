/* ROM 0x03BCA2: Update the debris emitter and draw its active fragments. */
#include "gl_auto.h"

static uint32_t asr(uint32_t value, unsigned shift)
{
    return (uint32_t)((int32_t)value >> shift);
}

int Gl_03BCA2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    int finish_emission = 0;
    if ((rd8(m, object + 0x61u) & 1u) == 0u) { /* 0x03BCA2 / 0x03BCA8 */
        push_long(m, r, 0x03BCAEu); /* 0x03BCAA */
        if (Gl_03BDF8(m, r) < 0)
            return -1;

        /* 0x03BCAE–0x03BCDA: Apply and grow the emission offsets. */
        r->d[6] = 4u;
        for (unsigned axis = 0; axis < 3u; ++axis) {
            uint32_t offset = rd32(m, object + 0x70u + axis * 4u);
            uint32_t position = rd32(m, object + 0x34u + axis * 4u);
            wr32(m, object + 0x34u + axis * 4u, position - offset);
            r->d[3u + axis] = asr(offset, 4u);
            r->d[axis] = offset + r->d[3u + axis];
            wr32(m, object + 0x70u + axis * 4u, r->d[axis]);
        }
        finish_emission = rd16(m, object + 0x26u) >= 8u; /* 0x03BCE0 / 0x03BCE6 */
    }
    if (finish_emission) {
        /* 0x03BDD0 (no capture reaches it yet, not counted): switch to the drain state. */
        wr16(m, object + 0x26u, 0u);
        wr32(m, object + 4u, 0x03BDE0u);
    } else if ((int8_t)rd8(m, object + 0x62u) >= 0) { /* 0x03BCEA / 0x03BCEE */
        /* 0x03BCF0–0x03BD02: Integrate velocity directly. */
        for (unsigned axis = 0; axis < 3u; ++axis) {
            r->d[3u + axis] = rd32(m, object + 0x28u + axis * 4u);
            uint32_t position = object + 0x48u + axis * 4u;
            wr32(m, position, rd32(m, position) + r->d[3u + axis]);
        }
    } else {
        /* 0x03BD04–0x03BD40: Apply drag and converge toward the global Y/Z velocities. */
        r->d[3] = rd32(m, object + 0x28u);
        r->d[4] = asr(r->d[3], 5u);
        r->d[3] -= r->d[4];
        wr32(m, object + 0x28u, r->d[3]);
        wr32(m, object + 0x48u, rd32(m, object + 0x48u) + r->d[3]);

        uint32_t target[] = {rd32(m, r->a[5] - 0x294Cu), 0u - rd32(m, r->a[5] - 0x2950u)};
        for (unsigned axis = 0; axis < 2u; ++axis) {
            uint32_t velocity = object + 0x2Cu + axis * 4u;
            uint32_t position = object + 0x4Cu + axis * 4u;
            r->d[4] = rd32(m, velocity);
            r->d[3] = asr(target[axis] - r->d[4], 4u);
            r->d[4] += r->d[3];
            wr32(m, velocity, r->d[4]);
            wr32(m, position, rd32(m, position) + r->d[4]);
        }
    }

    wr16(m, object + 0x60u, rd16(m, object + 0x60u) + 1u); /* 0x03BD44 */
    r->a[0] = 0x0C55F0u; /* 0x03BD48 */
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x24u)); /* 0x03BD4E */
    r->a[3] = object + 0xA0u; /* 0x03BD52 */
    r->d[7] = 7u; /* 0x03BD56 */
    do {
        r->d[0] = rd32(m, r->a[3]); /* 0x03BD58 */
        if ((int32_t)r->d[0] < 0) { /* 0x03BD5A */
            r->a[3] += 0x1Cu; /* 0x03BD5C */
        } else {
            r->a[1] = r->d[0]; /* 0x03BD66 */
            int8_t frame = (int8_t)rd8(m, r->a[1]++); /* 0x03BD68 */
            r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03BD6A */
            if (frame < 0) { /* 0x03BD6C */
                wr32(m, r->a[3], UINT32_MAX); /* 0x03BD6E */
                r->a[3] += 0x1Cu; /* 0x03BD74 */
            } else {
                wr32(m, r->a[3], r->a[1]); /* 0x03BD7E */
                r->a[3] += 4u;
                /* 0x03BD80–0x03BDA8: Apply drag and integrate each fragment axis. */
                for (unsigned axis = 0; axis < 3u; ++axis) {
                    uint32_t velocity = rd32(m, r->a[3]);
                    r->d[6] = asr(velocity, 5u);
                    velocity -= r->d[6];
                    wr32(m, r->a[3], velocity);
                    r->a[3] += 4u;
                    r->d[axis] = rd32(m, r->a[3]) + velocity;
                    wr32(m, r->a[3], r->d[axis]);
                    r->a[3] += 4u;
                }
                uint32_t gravity = r->a[3] - 0x10u; /* 0x03BDAA */
                wr32(m, gravity, rd32(m, gravity) - 0x40u);
                if ((int32_t)r->d[2] < 0) { /* 0x03BDB2 / 0x03BDB4 */
                    r->d[5] = set_word(r->d[5], r->d[5] + 6u); /* 0x03BDC2 */
                    push_long(m, r, 0x03BDCAu); /* 0x03BDC4 */
                    if (Gl_029D60(m, r) < 0)
                        return -1;
                } else {
                    push_long(m, r, 0x03BDBCu); /* 0x03BDB6 */
                    if (Gl_029BD8(m, r) < 0)
                        return -1;
                }
            }
        }
        r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x03BD60 / 0x03BD78 / 0x03BDBC / 0x03BDCA */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    r->a[7] += 4u; /* 0x03BD64 / 0x03BD7C / 0x03BDC0 / 0x03BDCE */
    return 0;
}
