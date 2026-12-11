/* ROM 0x03E8D2: decelerate the boss, then switch back to powered movement. */
#include "gl_auto.h"

int Gl_03E8D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t object = r->a[4];
    uint16_t frame;
    uint8_t timer;

    push_long(m, r, 0x03E8D6u);                                       /* 0x03E8D2 */
    if (Gl_03F2E8(m, r) != 0)
        return -1;

    frame = (uint16_t)(rd16(m, object + 0x74u) + 1u);                  /* 0x03E8D6 */
    wr16(m, object + 0x74u, frame);
    if (((frame - 12u) & 0x8000u) == 0u)                              /* 0x03E8DA..03E8E0 */
        wr16(m, object + 0x74u, 0);                                    /* 0x03E8E2 */

    timer = (uint8_t)(rd8(m, object + 0x6Bu) + 1u);                   /* 0x03E8E6 */
    wr8(m, object + 0x6Bu, timer);
    if (timer == 0x21u) {                                              /* 0x03E8EA..03E8F0 */
        wr32(m, object + 4u, 0x03E910u);                              /* 0x03E8F2 */
        wr8(m, object + 0x6Au, 0xFFu);                                /* 0x03E8FA */
        r->d[2] = rd32(m, object + 0x64u);                            /* 0x03E8FE */
        r->d[6] = rd8(m, object + 0x60u);                             /* 0x03E902..03E904 */
        push_long(m, r, 0x03E90Cu);                                   /* 0x03E908 */
        if (Gl_03F2B2(m, r) != 0)
            return -1;
        return Gl_03F4EA(m, r);                                        /* 0x03E90C */
    }

    r->d[0] = 0;                                                      /* 0x03E8A6 */
    r->d[1] = 0;                                                      /* 0x03E8A8 */
    r->d[0] -= rd32(m, object + 0x18u);                               /* 0x03E8AA */
    r->d[1] -= rd32(m, object + 0x1Cu);                               /* 0x03E8AE */
    r->d[0] = (uint32_t)((int32_t)r->d[0] >> 6);                      /* 0x03E8B2 */
    r->d[1] = (uint32_t)((int32_t)r->d[1] >> 6);                      /* 0x03E8B4 */
    wr32(m, object + 0x18u, rd32(m, object + 0x18u) + r->d[0]);        /* 0x03E8B6 */
    wr32(m, object + 0x1Cu, rd32(m, object + 0x1Cu) + r->d[1]);        /* 0x03E8BA */
    r->d[0] = rd32(m, object + 0x18u);                                /* 0x03E8BE */
    r->d[1] = rd32(m, object + 0x1Cu);                                /* 0x03E8C2 */
    wr32(m, object + 8u, rd32(m, object + 8u) + r->d[0]);              /* 0x03E8C6 */
    wr32(m, object + 0xCu, rd32(m, object + 0xCu) + r->d[1]);           /* 0x03E8CA */
    return Gl_03F4EA(m, r);                                            /* 0x03E8CE */
}
