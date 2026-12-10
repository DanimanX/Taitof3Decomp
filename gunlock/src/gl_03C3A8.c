/* ROM 0x03C3A8: Initialize a fragment burst, launch its first fragment and draw the active slots. */
#include "gl_auto.h"

/* ROM 0x009E4E: Look up the sine of an 8-bit angle. */
/* ROM 0x009E5E: Look up the cosine of an 8-bit angle. */
static int32_t trig(const f3mem_t *m, f3regs_t *r, uint32_t table, uint32_t angle, uint32_t ret)
{
    push_long(m, r, ret);
    r->a[0] = table; /* 0x009E4E / 0x009E5E */
    int16_t value = (int16_t)rd16(m, table + (angle & 0xFFu) * 2u); /* 0x009E52–0x009E5A / 0x009E62–0x009E6A */
    r->a[7] += 4u; /* 0x009E5C / 0x009E6C */
    return value;
}

/* ROM 0x03C3EC: Launch one fragment and advance the burst. */
static void launch_fragment(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t fragment = object + 0x68u + 28u * rd16(m, object + 0x60u); /* 0x03C3EC–0x03C400 */
    uint32_t stream = rd32(m, object + 0x28u); /* 0x03C3F4 */
    wr32(m, fragment, 0x03C56Cu); /* 0x03C404 */
    uint8_t angle = (uint8_t)(rd8(m, stream) + rd8(m, object + 0x62u)); /* 0x03C40A / 0x03C40C */
    int32_t speed = rd8(m, stream + 1u); /* 0x03C410 / 0x03C412 */
    uint8_t facing = rd8(m, object + 0x43u); /* 0x03C42E */
    uint32_t random_angle = (rd8(m, r->a[5] - 0x7F08u) & 0x7Fu) - 0x3Fu; /* 0x03C414–0x03C41C */
    int32_t z = (trig(m, r, 0x009EF6u, random_angle, 0x03C426u) >> 7) * speed; /* 0x03C420–0x03C428 */
    wr32(m, fragment + 0x14u, (uint32_t)z); /* 0x03C42A */
    int32_t horizontal = trig(m, r, 0x009F76u, facing, 0x03C438u) >> 6; /* 0x03C432–0x03C43A */
    int32_t x = (trig(m, r, 0x009F76u, angle, 0x03C444u) >> 7) * speed; /* 0x03C43C–0x03C446 */
    x = ((int16_t)x * horizontal) >> 8; /* 0x03C448 / 0x03C44A */
    int32_t y = (trig(m, r, 0x009EF6u, angle, 0x03C458u) >> 7) * speed; /* 0x03C450–0x03C45A */
    y = ((int16_t)y * horizontal) >> 8; /* 0x03C45C / 0x03C45E */

    if (facing != 0u && facing != 2u) /* 0x03C476–0x03C48E */
        x = -x;
    if (facing == 2u || facing == 3u) /* 0x03C480 / 0x03C486 / 0x03C492 */
        y = -y;
    uint32_t velocity[] = {(uint32_t)x, (uint32_t)y, (uint32_t)z};
    for (unsigned axis = 0; axis < 3u; ++axis) {
        uint32_t value = velocity[axis]; /* 0x03C44C / 0x03C460 / 0x03C42A */
        wr32(m, fragment + 4u + axis * 8u, value);
        uint32_t scaled = value << 3; /* 0x03C496–0x03C4C2 */
        uint32_t position = rd32(m, object + 8u + axis * 4u); /* 0x03C464–0x03C470 */
        wr32(m, fragment + 8u + axis * 8u, position + scaled - (uint32_t)((int32_t)scaled >> 2));
    }
    wr32(m, object + 0x28u, stream + 2u); /* 0x03C4C6 */
    wr16(m, object + 0x60u, rd16(m, object + 0x60u) - 1u); /* 0x03C4CA */
}

static int draw_fragments(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    int32_t drift = (int32_t)rd32(m, r->a[5] - 0x2954u); /* 0x03C4CE */
    if (drift > 0x300) /* 0x03C4D2–0x03C4DA */
        drift = 0x300;
    wr32(m, object + 0x64u, (uint32_t)drift); /* 0x03C4E0 */
    wr32(m, object + 0xCu, rd32(m, object + 0xCu) - (uint32_t)drift); /* 0x03C4E4 */
    r->a[0] = 0x0C004Eu; /* 0x03C4E8 */
    r->d[3] = 10u; /* 0x03C4EE */
    r->d[7] = 9u; /* 0x03C4F0 */
    r->a[3] = object + 0x68u; /* 0x03C4F2 */
    do {
        r->d[0] = rd32(m, r->a[3]); /* 0x03C4F6 */
        if ((int32_t)r->d[0] < 0) { /* 0x03C4F8 */
            r->a[3] += 0x1Cu; /* 0x03C4FA */
        } else {
            r->a[1] = r->d[0]; /* 0x03C508 */
            r->d[5] = rd8(m, r->a[1]++); /* 0x03C50A / 0x03C50C */
            if ((int8_t)r->d[5] < 0) { /* 0x03C50E */
                wr32(m, r->a[3], UINT32_MAX); /* 0x03C510 */
                r->a[3] += 0x1Cu; /* 0x03C516 / 0x03C4FA */
            } else {
                wr32(m, r->a[3], r->a[1]); /* 0x03C518 */
                r->a[3] += 4u;
                r->d[7] |= 0x80000000u; /* 0x03C51A */
                /* 0x03C51E–0x03C54A: Apply drag and update position. */
                for (unsigned axis = 0; axis < 3u; ++axis) {
                    uint32_t velocity = rd32(m, r->a[3]);
                    r->d[6] = (uint32_t)((int32_t)velocity >> 4);
                    velocity -= r->d[6];
                    wr32(m, r->a[3], velocity);
                    r->a[3] += 4u;
                    uint32_t position = rd32(m, r->a[3]) + velocity;
                    if (axis == 1u)
                        position -= (uint32_t)drift; /* 0x03C538 */
                    r->d[axis] = position;
                    wr32(m, r->a[3], position);
                    r->a[3] += 4u;
                }
                if ((int32_t)r->d[2] < 0) { /* 0x03C54C */
                    r->d[5] = set_word(r->d[5], r->d[5] + 7u); /* 0x03C55A */
                    push_long(m, r, 0x03C562u); /* 0x03C55C */
                    if (Gl_029CFE(m, r) < 0)
                        return -1;
                } else {
                    push_long(m, r, 0x03C554u); /* 0x03C54E */
                    if (Gl_029B76(m, r) < 0)
                        return -1;
                }
            }
        }
        r->d[7] = set_word(r->d[7], r->d[7] - 1u); /* 0x03C4FE / 0x03C554 / 0x03C562 */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    if ((int32_t)r->d[7] >= 0) /* 0x03C502 / 0x03C504 */
        wr16(m, object, 0u); /* 0x03C568 */
    r->a[7] += 4u; /* 0x03C506 / 0x03C558 / 0x03C566 / 0x03C56A */
    return 0;
}

int Gl_03C3A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint32_t random = rd32(m, r->a[5] - 0x7F0Au); /* 0x03C3A8 */
    uint32_t rotated = (random << 3) | (random >> 29); /* 0x03C3AC */
    wr8(m, object + 0x62u, (uint8_t)((rotated & 31u) - 15u)); /* 0x03C3AE–0x03C3B6 */
    for (unsigned i = 0; i < 10u; ++i) /* 0x03C3BA–0x03C3C8 */
        wr32(m, object + 0x68u + i * 0x1Cu, UINT32_MAX);
    uint32_t stream = rd32(m, object + 0x28u); /* 0x03C3CC */
    unsigned count = rd8(m, stream); /* 0x03C3D0 / 0x03C3D2 */
    if (count > 9u) /* 0x03C3D4–0x03C3DA */
        count = 9u;
    wr16(m, object + 0x60u, (uint16_t)count); /* 0x03C3DC */
    wr32(m, object + 0x28u, stream + 1u); /* 0x03C3E0 */
    wr32(m, object + 4u, 0x03C3ECu); /* 0x03C3E4 */
    r->a[2] = stream + 3u; /* 0x03C3F4 / 0x03C40A / 0x03C412 */
    launch_fragment(m, r);
    return draw_fragments(m, r);
}
