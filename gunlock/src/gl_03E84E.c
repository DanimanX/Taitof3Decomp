/* ROM 0x03E84E: Turn the boss toward the travel heading and advance when aligned. */
#include "gl_auto.h"

int Gl_03E84E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t boss = r->a[4];
    uint8_t heading_delta;

    push_long(m, r, 0x03E852u);                                       /* 0x03E84E */
    if (Gl_03F2E8(m, r) != 0)
        return -1;

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, boss + 0x38u);        /* 0x03E852 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0200u;                      /* 0x03E856 */
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, boss + 0x60u);         /* 0x03E85A */
    push_long(m, r, 0x03E864u);                                       /* 0x03E85E */
    if (Gl_03A982(m, r) != 0)
        return -1;

    wr16(m, boss + 0x38u, (uint16_t)r->d[0]);                         /* 0x03E864 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)r->d[0] >> 8); /* 0x03E868 */
    heading_delta = (uint8_t)(r->d[0] - rd8(m, boss + 0x60u));         /* 0x03E86A */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | heading_delta;
    if (heading_delta == 0u) {                                        /* 0x03E86E */
        wr32(m, boss + 4u, 0x03E890u);                                /* 0x03E870 */
        wr16(m, boss + 0x88u, 0x28u);                                 /* 0x03E878 */
    }

    r->d[2] = rd32(m, boss + 0x64u);                                  /* 0x03E87E */
    r->d[6] = rd8(m, boss + 0x60u);                                   /* 0x03E882..03E884 */
    push_long(m, r, 0x03E88Cu);                                       /* 0x03E888 */
    if (Gl_03F2B2(m, r) != 0)
        return -1;
    return Gl_03F4EA(m, r);                                            /* 0x03E88C */
}
