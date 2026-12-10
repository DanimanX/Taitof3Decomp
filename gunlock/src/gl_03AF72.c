/* ROM 0x03AF72: Start debris and spawn a child when the cooldown expires. */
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

/* ROM 0x0B562A: Gate the breakup sound command. */
static int breakup_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    if (((int8_t)rd8(m, a5 - 0x5D1Cu) < 0 || /* 0x0B562A / 0x0B562E */
         (rd8(m, a5 - 0x5D50u) != 0 && rd8(m, a5 - 0x5CF7u) != 0)) && /* 0x0B5630–0x0B563A */
        (int8_t)rd8(m, a5 - 0x7F5Cu) >= 0) /* 0x0B563E / 0x0B5642 */
        return -1; /* 0x0B5644 (no capture reaches it yet, not counted). */
    r->a[7] += 4u; /* 0x0B563C */
    return 0;
}

/* ROM 0x03B640: Select the debris animation and sprite descriptor. */
/* ROM 0x03B7BC: Install the debris movement callback and initialize the palette. */
/* ROM 0x03B83A: Arm the unscaled animation loop. */
int Gl_03AF72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u); /* 0x03AF72 */
    push_long(m, r, 0x03AF7Cu); /* 0x03AF76 */
    if (breakup_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x03AF7C */
    wr8(m, object + 0x41u, rd8(m, object + 0x47u)); /* 0x03AF7E */
    wr16(m, object + 0x42u, 0u); /* 0x03AF84 */
    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 3u); /* 0x03AF88 */
    wr16(m, a5 + 0x6218u, timer);
    if ((int16_t)timer < 0) { /* 0x03AF8C */
        unsigned rotation = rd16(m, object + 2u) & 31u; /* 0x03AF90 / 0x03AF94 */
        r->d[6] = set_word(r->d[6], rotation);
        uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x03AF98 */
        r->d[7] = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x03AF9C */
        timer = (r->d[7] & 7u) + 4u; /* 0x03AF9E / 0x03AFA0 / 0x03AFA4 */
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, a5 + 0x6218u, timer); /* 0x03AFA6 */
        r->d[4] <<= 24; /* 0x03AFAA / 0x03AFAC */
        push_long(m, r, 0x03AFB6u); /* 0x03AFB2 */
        if (Gl_03AE34(m, r) < 0)
            return -1;
    }

    wr32(m, object + 0x60u, 0x03B9D7u); /* 0x03B640 */
    wr32(m, object + 0x64u, 0x0C4D08u); /* 0x03B648 */
    wr32(m, object + 0x6Cu, 0x03B86Cu);
    r->d[0] = set_word(r->d[0], (rd8(m, object + 0x41u) & 0xC0u) + 10u); /* 0x03B7CE–0x03B7D6 */
    wr16(m, object + 0x46u, (uint16_t)r->d[0]); /* 0x03B7DA */
    r->d[0] = set_word(r->d[0], 0u); /* 0x03B7DE / 0x03B7E2 */
    wr32(m, object + 4u, 0x03B842u); /* 0x03B83A */
    return unscaled_frame(m, r);
}
