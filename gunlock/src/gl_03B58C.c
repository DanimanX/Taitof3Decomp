/* ROM 0x03B58C: Initialize debris animation (seq 0x03BA83, table 0x0C4F30) and enter 0x03B7BC. */
#include "gl_auto.h"

/* ROM 0x03B83A: Unscaled debris frame fallback (if reached). */
static int b83a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 4u, 0x0003B842u);            /* 0x03B83A */
    r->a[0] = rd32(m, object + 0x60u);            /* 0x03B842 */
    int8_t frame = (int8_t)rd8(m, r->a[0]++);     /* 0x03B846 */
    r->d[5] = set_word(r->d[5], (uint16_t)(int16_t)frame); /* 0x03B848 */
    if (frame < 0) {                              /* 0x03B84A */
        wr16(m, object, 0u);                      /* 0x03B868 */
        r->a[7] += 4u;                            /* 0x03B86A */
        return 0;
    }
    wr32(m, object + 0x60u, r->a[0]);             /* 0x03B84C */
    r->d[0] = rd32(m, object + 8u);               /* 0x03B850 */
    r->d[1] = rd32(m, object + 12u);
    r->d[2] = rd32(m, object + 16u);
    r->d[3] = set_word(r->d[3], rd16(m, object + 0x46u)); /* 0x03B856 */
    r->a[0] = rd32(m, object + 0x64u);            /* 0x03B85A */
    uint32_t callback = rd32(m, object + 0x6Cu);
    push_long(m, r, callback);                    /* 0x03B85E */
    if (Gl_029BD8(m, r) < 0)                      /* 0x03B862 */
        return -1;
    if (callback == 0x03B86Cu)
        return Gl_03B86C(m, r);
    if (callback == 0x03B886u)
        return Gl_03B886(m, r);
    return -1;
}

/* ROM 0x03B7BC: Initialize debris movement with callback 0x03B86C, palette, and depth scaling. */
static int b7bc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    wr32(m, object + 0x6Cu, 0x0003B86Cu);         /* 0x03B7BC */
    uint16_t palette = (uint16_t)((rd8(m, object + 0x41u) & 0xC0u) + 10u); /* 0x03B7CE-0x03B7D6 */
    wr16(m, object + 0x46u, palette);             /* 0x03B7DA */
    uint16_t scale = rd16(m, object + 0x42u);     /* 0x03B7DE */
    r->d[0] = set_word(r->d[0], scale);
    if (scale == 0u)                              /* 0x03B7E2 */
        return b83a(m, r);
    /* 0x03B7E4-0x03B7F8 (no capture reaches it yet, not counted) */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(scale + 0x100u) << 8; /* 0x03B7E4-0x03B7EA */
    wr32(m, object + 0x68u, r->d[0]);             /* 0x03B7EC */
    wr32(m, object + 4u, 0x0003B7F8u);            /* 0x03B7F0 */
    return Gl_03B7F8(m, r);                       /* 0x03B7F8 */
}

int Gl_03B58C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    wr32(m, a4 + 0x60u, 0x0003BA83u);             /* 0x03B58C */
    wr32(m, a4 + 0x64u, 0x000C4F30u);             /* 0x03B594 */
    return b7bc(m, r);                            /* 0x03B59C */
}
