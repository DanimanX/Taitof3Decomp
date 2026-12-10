/* ROM 0x03B7C6: Initialize debris movement, palette and optional depth scaling. */
#include "gl_auto.h"

/* ROM 0x03B842: Queue the next unscaled debris frame. */
static int unscaled_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->a[0] = rd32(m, object + 0x60u); /* 0x03B842 */
    int8_t frame = (int8_t)rd8(m, r->a[0]++); /* 0x03B846 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B848 */
    if (frame < 0) { /* 0x03B84A */
        wr16(m, object, 0u); /* 0x03B868 */
        r->a[7] += 4u; /* 0x03B86A */
        return 0;
    }
    wr32(m, object + 0x60u, r->a[0]); /* 0x03B84C */
    r->d[0] = rd32(m, object + 8u); /* 0x03B850 */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u)); /* 0x03B856 */
    r->a[0] = rd32(m, object + 0x64u); /* 0x03B85A */
    uint32_t callback = rd32(m, object + 0x6Cu);
    push_long(m, r, callback); /* 0x03B85E */
    if (Gl_029BD8(m, r) < 0) /* 0x03B862 */
        return -1;
    if (callback == 0x03B86Cu)
        return Gl_03B86C(m, r);
    if (callback == 0x03B886u)
        return Gl_03B886(m, r);
    return -1;
}

/* ROM 0x03B7F8: Queue the next depth-scaled debris frame. */
static int scaled_frame(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    r->a[0] = rd32(m, object + 0x60u); /* 0x03B7F8 */
    int8_t frame = (int8_t)rd8(m, r->a[0]++); /* 0x03B7FC */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B7FE */
    if (frame < 0) { /* 0x03B800 */
        wr16(m, object, 0u); /* 0x03B868 */
        r->a[7] += 4u; /* 0x03B86A */
        return 0;
    }
    wr32(m, object + 0x60u, r->a[0]); /* 0x03B802 */
    int16_t depth = (int16_t)(rd16(m, object + 0x11u) + 0x100u); /* 0x03B806 / 0x03B80A */
    r->d[4] = rd32(m, object + 0x68u); /* 0x03B80E */
    if (depth == 0)
        return -1; /* 0x03B812: divide-by-zero exception. */
    int64_t dividend = (int32_t)r->d[4];
    int64_t quotient = dividend / depth; /* 0x03B812 */
    if (quotient >= INT16_MIN && quotient <= INT16_MAX)
        r->d[4] = (uint32_t)(uint16_t)(dividend % depth) << 16 | (uint16_t)quotient;
    uint16_t scale = (uint16_t)(0x100u - r->d[4]); /* 0x03B814 / 0x03B816 */
    r->d[4] = scale < 0x100u ? set_word(r->d[4], scale) : 0u; /* 0x03B81A–0x03B820 */
    r->d[0] = rd32(m, object + 8u); /* 0x03B822 */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u)); /* 0x03B828 */
    r->a[0] = rd32(m, object + 0x64u); /* 0x03B82C */
    uint32_t callback = rd32(m, object + 0x6Cu);
    push_long(m, r, callback); /* 0x03B830 */
    if (Gl_02A04E(m, r) < 0) /* 0x03B834 */
        return -1;
    if (callback == 0x03B886u)
        return Gl_03B886(m, r);
    if (callback == 0x03B86Cu)
        return Gl_03B86C(m, r);
    return -1;
}

/* ROM 0x03B83A: Arm the unscaled animation loop. */
int Gl_03B7C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x6Cu, 0x03B886u); /* 0x03B7C6 */
    uint16_t palette = (uint16_t)((rd8(m, object + 0x41u) & 0xC0u) + 10u); /* 0x03B7CE–0x03B7D6 */
    wr16(m, object + 0x46u, palette); /* 0x03B7DA */
    uint16_t scale = rd16(m, object + 0x42u); /* 0x03B7DE */
    r->d[0] = set_word(r->d[0], scale);
    if (scale == 0u) { /* 0x03B7E2 */
        wr32(m, object + 4u, 0x03B842u); /* 0x03B83A */
        return unscaled_frame(m, r);
    }
    r->d[0] = (uint32_t)(int32_t)(int16_t)(scale + 0x100u) << 8; /* 0x03B7E4–0x03B7EA */
    wr32(m, object + 0x68u, r->d[0]); /* 0x03B7EC */
    wr32(m, object + 4u, 0x03B7F8u); /* 0x03B7F0 */
    return scaled_frame(m, r);
}
