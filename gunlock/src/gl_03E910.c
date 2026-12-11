/* ROM 0x03E910: Update the animation and turn the turret toward the body heading. */
#include "gl_auto.h"

int Gl_03E910(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t boss = r->a[4];
    uint16_t frame;
    uint8_t heading_delta;

    frame = (uint16_t)(rd16(m, boss + 0x74u) + 1u);                   /* 0x03E910 */
    wr16(m, boss + 0x74u, frame);
    if (((frame - 12u) & 0x8000u) == 0u)                             /* 0x03E914..03E91A */
        wr16(m, boss + 0x74u, 0u);                                   /* 0x03E91C */

    r->d[2] = (r->d[2] & 0xFFFFFF00u) | rd8(m, boss + 0x38u);        /* 0x03E920 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0580u;                     /* 0x03E924 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, boss + 0x62u);       /* 0x03E928 */
    push_long(m, r, 0x03E932u);                                      /* 0x03E92C */
    if (Gl_03A982(m, r) != 0)
        return -1;

    wr16(m, boss + 0x62u, (uint16_t)r->d[0]);                         /* 0x03E932 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((int16_t)r->d[0] >> 8); /* 0x03E936 */
    heading_delta = (uint8_t)(r->d[0] - rd8(m, boss + 0x38u));         /* 0x03E938 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | heading_delta;
    if (heading_delta == 0u) {                                       /* 0x03E93C */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | rd8(m, boss + 0x38u);     /* 0x03E93E */
        wr8(m, boss + 0x62u, (uint8_t)r->d[0]);                       /* 0x03E942 */
        wr32(m, boss + 4u, 0x03E960u);                               /* 0x03E946 */
    }

    r->d[2] = rd32(m, boss + 0x64u);                                 /* 0x03E94E */
    r->d[6] = rd8(m, boss + 0x60u);                                  /* 0x03E952..03E954 */
    push_long(m, r, 0x03E95Cu);                                      /* 0x03E958 */
    if (Gl_03F2B2(m, r) != 0)
        return -1;
    return Gl_03F4EA(m, r);                                           /* 0x03E95C */
}
