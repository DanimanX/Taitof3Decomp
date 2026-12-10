/* ROM 0x03AEBC: Start the fixed debris animation and spawn a child when the cooldown expires. */
#include "gl_auto.h"

/* ROM 0x03B244: Select the debris stream and sprite descriptor. */
/* ROM 0x03B410: Install the animation state. */
/* ROM 0x03B418: Queue the next frame and integrate debris velocity. */
static int animate_debris(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    wr32(m, obj + 4u, 0x03B418u); /* 0x03B410 */
    r->a[0] = rd32(m, obj + 0x60u); /* 0x03B418 */
    int8_t frame = rd8(m, r->a[0]++); /* 0x03B41C */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B41E */
    if (frame < 0) { /* 0x03B420 */
        wr16(m, obj, 0u); /* 0x03B44C */
        r->a[7] += 4u; /* 0x03B44E */
        return 0;
    }
    wr32(m, obj + 0x60u, r->a[0]); /* 0x03B422 */
    r->d[0] = rd32(m, obj + 8u); /* 0x03B426 */
    r->d[1] = rd32(m, obj + 12u); /* 0x03B42A */
    r->d[3] = 10u; /* 0x03B42E */
    r->a[0] = rd32(m, obj + 0x64u); /* 0x03B430 */
    push_long(m, r, 0x03B43Au); /* 0x03B434 */
    if (Gl_02D544(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, obj + 0x18u); /* 0x03B43A */
    wr32(m, obj + 8u, rd32(m, obj + 8u) + r->d[0]); /* 0x03B43E */
    r->d[0] = rd32(m, obj + 0x1Cu); /* 0x03B442 */
    wr32(m, obj + 12u, rd32(m, obj + 12u) + r->d[0]); /* 0x03B446 */
    r->a[7] += 4u; /* 0x03B44A */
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

int Gl_03AEBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4], a5 = r->a[5];
    push_word(m, r, 0x31u); /* 0x03AEBC */
    push_long(m, r, 0x03AEC6u); /* 0x03AEC0 */
    if (breakup_sound(m, r) < 0)
        return -1;
    r->a[7] += 2u; /* 0x03AEC6 */
    wr32(m, obj + 0x10u, 0u); /* 0x03AEC8 */
    wr32(m, obj + 0x20u, 0u); /* 0x03AECC */

    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6218u) - 1u); /* 0x03AED0 */
    wr16(m, a5 + 0x6218u, timer);
    if ((int16_t)timer < 0) { /* 0x03AED4 */
        unsigned rotation = rd16(m, obj + 2u) & 31u; /* 0x03AED8 / 0x03AEDC */
        r->d[6] = set_word(r->d[6], rotation);
        uint32_t random = rd32(m, a5 - 0x7F0Au); /* 0x03AEE0 */
        r->d[7] = (random >> rotation) | (random << ((32u - rotation) & 31u)); /* 0x03AEE4 */
        timer = (r->d[7] & 7u) + 4u; /* 0x03AEE6 / 0x03AEE8 / 0x03AEEC */
        r->d[0] = set_word(r->d[0], timer);
        wr16(m, a5 + 0x6218u, timer); /* 0x03AEEE */
        r->d[4] = r->d[4] << 24; /* 0x03AEF2 / 0x03AEF4 */
        push_long(m, r, 0x03AEFEu); /* 0x03AEFA */
        if (Gl_03AE34(m, r) < 0)
            return -1;
    }
    /* 0x03AED4 / 0x03AEFE branch to 0x03B244. */
    wr32(m, obj + 0x60u, 0x03B9B8u); /* 0x03B244 */
    wr32(m, obj + 0x64u, 0x0C4CCCu); /* 0x03B24C */
    return animate_debris(m, r); /* 0x03B254 */
}
