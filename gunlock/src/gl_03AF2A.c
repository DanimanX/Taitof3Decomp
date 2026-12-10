/* ROM 0x03AF2A: Start a projected debris animation and spawn a child when the cooldown expires. */
#include "gl_auto.h"

/* ROM 0x03B5F0: Select the stream and sprite descriptor for this effect. */
/* ROM 0x03B7BC: Install the movement callback and initialize the projected effect. */
/* ROM 0x03B83A: Arm the unscaled animation loop. */
/* ROM 0x03B842: Queue the first frame of the unscaled animation. */
static int start_projected_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 0x60u, 0x03B9B8u); /* 0x03B5F0 */
    wr32(m, obj + 0x64u, 0x0C4CCCu); /* 0x03B5F8 / 0x03B600 */
    wr32(m, obj + 0x6Cu, 0x03B86Cu); /* 0x03B7BC / 0x03B7C4 */
    r->d[0] = set_word(r->d[0], (uint16_t)((rd8(m, obj + 0x41u) & 0xC0u) + 10u)); /* 0x03B7CE / 0x03B7D2 / 0x03B7D6 */
    wr16(m, obj + 0x46u, (uint16_t)r->d[0]); /* 0x03B7DA */
    r->d[0] = set_word(r->d[0], 0u); /* 0x03B7DE / 0x03B7E2: 0x03AF3C cleared the scale. */

    wr32(m, obj + 4u, 0x03B842u); /* 0x03B83A */
    r->a[0] = rd32(m, obj + 0x60u); /* 0x03B842 */
    int8_t frame = rd8(m, r->a[0]++); /* 0x03B846 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B848 */
    if (frame < 0) { /* 0x03B84A */
        wr16(m, obj, 0u); /* 0x03B868 */
        r->a[7] += 4u; /* 0x03B86A */
        return 0;
    }
    wr32(m, obj + 0x60u, r->a[0]); /* 0x03B84C */
    r->d[0] = rd32(m, obj + 8u); /* 0x03B850 */
    r->d[1] = rd32(m, obj + 12u);
    r->d[2] = rd32(m, obj + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u)); /* 0x03B856 */
    r->a[0] = rd32(m, obj + 0x64u); /* 0x03B85A */
    push_long(m, r, rd32(m, obj + 0x6Cu)); /* 0x03B85E */
    if (Gl_029BD8(m, r) < 0) /* 0x03B862 */
        return -1;

    /* ROM 0x03B86C: Integrate the three velocity components after the sprite queue returns. */
    r->d[0] = rd32(m, obj + 0x18u); /* 0x03B86C */
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]); /* 0x03B870 */
    r->d[0] = rd32(m, obj + 0x1Cu); /* 0x03B874 */
    wr32(m, obj + 12u, rd32(m, obj + 12u) + r->d[0]); /* 0x03B878 */
    r->d[0] = rd32(m, obj + 0x20u); /* 0x03B87C */
    wr32(m, obj + 16u, rd32(m, obj + 16u) + r->d[0]); /* 0x03B880 */
    r->a[7] += 4u; /* 0x03B884 */
    return 0;
}

/* ROM 0x0B562A: Gate the breakup sound command. */
static int breakup_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 || /* 0x0B562A / 0x0B562E */
         (rd8(m, a5 - 0x5D50u) != 0 && rd8(m, a5 - 0x5CF7u) != 0)) && /* 0x0B5630–0x0B563A */
        (int8_t)rd8(m, a5 - 0x7F5Cu) >= 0)
        return -1; /* 0x0B5644 (no capture reaches it yet, not counted). */
    r->a[7] += 4u; /* 0x0B563C / 0x0B5642 */
    return 0;
}

int Gl_03AF2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u); /* 0x03AF2A */
    push_long(m, r, 0x03AF34u); /* 0x03AF2E */
    if (breakup_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x03AF34 */
    wr8(m, obj + 0x41u, rd8(m, obj + 0x47u)); /* 0x03AF36 */
    wr16(m, obj + 0x42u, 0u); /* 0x03AF3C */

    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 3u); /* 0x03AF40 */
    wr16(m, a5 + 0x6218u, timer);
    if ((int16_t)timer < 0) { /* 0x03AF44 */
        unsigned rotation = rd16(m, obj + 2u) & 31u; /* 0x03AF48 / 0x03AF4C */
        r->d[6] = set_word(r->d[6], rotation);
        uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x03AF50 */
        r->d[7] = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x03AF54 */
        timer = (r->d[7] & 7u) + 4u; /* 0x03AF56 / 0x03AF58 / 0x03AF5C */
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, a5 + 0x6218u, timer); /* 0x03AF5E */
        r->d[4] = r->d[4] << 24; /* 0x03AF62 / 0x03AF64 */
        push_long(m, r, 0x03AF6Eu); /* 0x03AF6A */
        if (Gl_03AE34(m, r) < 0)
            return -1;
    }
    return start_projected_debris(m, r); /* 0x03AF44 / 0x03AF6E */
}
