/* ROM 0x03B7F8: Queue the next depth-scaled debris frame. */
#include "gl_auto.h"

int Gl_03B7F8(const f3mem_t *m, f3regs_t *r)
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
