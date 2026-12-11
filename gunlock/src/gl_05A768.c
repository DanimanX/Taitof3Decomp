/* ROM 0x05A768: initialize and steer a fragment, then queue its sprite and trail. */
#include "gl_auto.h"

int Gl_05A768(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    /* 0x05A768–0x05A786: initialize animation and velocity */
    uint16_t frame = rd16(m, a4 + 0x62u) & 0x3Fu;
    wr16(m, a4 + 0x8Cu, frame);
    r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x42u) & 0x3FFu);
    r->d[0] = 0;
    wr32(m, a4 + 0x18u, 0);
    wr32(m, a4 + 0x1Cu, 0);
    wr16(m, a4 + 0x7Au, 0);
    /* 0x05A78A, 0x05A78E, 0x05A792 */
    wr8(m, a4 + 0x6Cu, rd8(m, a4 + 0x40u) != 0 ? 0xFFu : 0);
    wr32(m, a4 + 4u, 0x05A802u);

    /* 0x05A79A–0x05A7AE: target X from cosine */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);
    push_long(m, r, 0x05A7A2u);
    if (Gl_00A454(m, r) < 0)
        return -1;
    int32_t scaled_x = ((int16_t)((int32_t)r->d[0] >> 8) * 0x70) >> 6;
    r->d[0] = set_word((uint32_t)scaled_x, (uint16_t)(scaled_x + 0x40));
    wr16(m, a4 + 0x70u, (uint16_t)r->d[0]);
    /* 0x05A7B2–0x05A7C6: target Y from sine */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[5]);
    push_long(m, r, 0x05A7BAu);
    if (Gl_00A3F6(m, r) < 0)
        return -1;
    int32_t scaled_y = (int16_t)((int32_t)r->d[0] >> 8) * 0x80;
    r->d[0] = set_word((uint32_t)(scaled_y >> 6), (uint16_t)((scaled_y >> 6) - 0x18));
    wr16(m, a4 + 0x72u, (uint16_t)r->d[0]);
    /* 0x05A7CA–0x05A7E6: jitter the target */
    uint16_t jitter_x = (rd16(m, a5 - 0x7F08u) & 7u) - 3u;
    wr16(m, a4 + 0x70u, (uint16_t)(rd16(m, a4 + 0x70u) + jitter_x));
    uint16_t jitter_y = (rd16(m, a5 - 0x7F0Au) & 7u) - 3u;
    r->d[1] = set_word(r->d[1], jitter_y);
    wr16(m, a4 + 0x72u, (uint16_t)(rd16(m, a4 + 0x72u) + jitter_y));
    /* 0x05A7EA–0x05A7FE: depth acceleration and age */
    wr32(m, a4 + 0x74u, 2);
    wr16(m, a4 + 0x76u, (rd16(m, a5 - 0x7F08u) & 3u) + 2u);
    wr16(m, a4 + 0x78u, 0);

    /* 0x05A802–0x05A81A: accelerate in depth and check the cutoff */
    r->d[0] = rd32(m, a4 + 0x74u);
    wr32(m, a4 + 0x20u, rd32(m, a4 + 0x20u) + r->d[0] + 2u);
    if ((int32_t)(rd32(m, a4 + 0x10u) - 0x40000u) >= 0) {
        wr16(m, a4, 0);
        r->a[7] += 4u;
        return 0;
    }
    /* 0x05A81C–0x05A828: retire if the parent is gone */
    r->a[0] = rd32(m, a4 + 0x88u);
    if (rd16(m, r->a[0]) != 2u) {
        wr16(m, a4, 0);
        r->a[7] += 4u;
        return 0;
    }

    /* 0x05A82A: age */
    wr16(m, a4 + 0x78u, (uint16_t)(rd16(m, a4 + 0x78u) + 1u));
    /* 0x05A82E–0x05A86E: steer along each axis outside the dead zone */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t steering = a4 + 0x80u + 4u * i;
        r->d[2] = 0x100u;
        wr32(m, steering, 0);
        uint16_t delta = rd16(m, a4 + 0x70u + 2u * i) - rd16(m, a4 + 0x24u + 2u * i);
        if ((int16_t)delta < 0) {
            r->d[2] = 0u - r->d[2];
            delta = (uint16_t)(0u - delta);
        }
        if ((int16_t)(delta - 8u) >= 0)
            wr32(m, steering, r->d[2]);
    }
    /* 0x05A872–0x05A88A: approach target velocity */
    for (unsigned i = 0; i < 2; ++i) {
        uint32_t address = a4 + 0x18u + 4u * i;
        uint32_t velocity = rd32(m, address);
        uint32_t delta = rd32(m, a4 + 0x80u + 4u * i) - velocity;
        wr32(m, address, velocity + (uint32_t)((int32_t)delta >> 5));
    }
    /* 0x05A88E–0x05A8B2: integrate position and load sprite arguments */
    for (unsigned i = 0; i < 3; ++i) {
        uint32_t address = a4 + 8u + 4u * i;
        r->d[i] = rd32(m, address) + rd32(m, a4 + 0x18u + 4u * i);
        wr32(m, address, r->d[i]);
    }
    r->d[3] = set_word(r->d[3], 0x9Au);

    /* 0x05A8B6–0x05A8E2: choose and advance the animation bank */
    frame = rd16(m, a4 + 0x8Cu);
    if (rd8(m, a4 + 0x6Cu) != 0) {
        r->a[0] = 0x0C1E66u;
        --frame;
    } else {
        r->a[0] = 0x0C1CE6u;
        frame += 2u;
    }
    wr16(m, a4 + 0x8Cu, frame);
    r->d[5] = set_word(r->d[5], frame & 0x3Fu);
    /* 0x05A8E6, 0x05A8EC, 0x05A8F0: queue and retain projected coordinates */
    push_long(m, r, 0x05A8ECu);
    if (Gl_029BD8(m, r) < 0)
        return -1;
    wr16(m, a4 + 0x24u, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x26u, (uint16_t)r->d[1]);

    /* 0x05A8F4–0x05A904: test trail emission. Entry 0x05A768 starts
     * at age 1 here. The continuation at 0x05A802 can reach later ages. */
    uint32_t depth = rd32(m, a4 + 0x10u);
    if ((int32_t)(depth - 0x10000u) >= 0 && (rd8(m, a4 + 0x79u) & 1u) == 0) {
        /* 0x05A906–0x05A926 */
        r->d[0] = rd32(m, a4 + 8u);
        r->d[1] = rd32(m, a4 + 0xCu);
        r->d[2] = depth - 0x100u;
        r->d[3] = set_word(r->d[3], 0x1Cu);
        r->d[5] = set_word(r->d[5], rd16(m, a4 + 0x7Au));
        r->a[0] = 0x0C0088u;
        push_long(m, r, 0x05A92Cu);
        if (Gl_029B76(m, r) < 0)
            return -1;
        /* 0x05A92C, 0x05A930 */
        wr16(m, a4 + 0x7Au, (rd16(m, a4 + 0x7Au) + 1u) & 7u);
    }
    /* 0x05A936 */
    r->a[7] += 4u;
    return 0;
}
