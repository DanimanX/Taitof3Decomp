/* ROM 0x0AC67E: load palette and run damped scroll/interpolation step. */
#include "gl_auto.h"

int Gl_0AC67E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t step;
    uint32_t p14;

    wr32(m, a4 + 4u, 0x000AC698u);                     /* 0x0AC67E */
    r->a[2] = 0x000B0FE0u;                             /* 0x0AC686 */
    r->a[3] = 0x00614000u;                             /* 0x0AC68C */
    push_long(m, r, 0x000AC698u);                      /* 0x0AC692 */
    if (Gl_013090(m, r) < 0)
        return -1;

    step = ((int32_t)(rd32(m, a4 + 0x64u) - 0x00100000u)) >> 7; /* 0x0AC698..0x0AC6A2 */
    r->d[0] = (uint32_t)step;
    if (r->d[0] != 0u) {                               /* 0x0AC6A4 */
        if (r->d[0] < 0x2000u)                         /* 0x0AC6A6..0x0AC6AC */
            r->d[0] = 0x2000u;                         /* 0x0AC6AE */
        wr32(m, a4 + 0x64u, rd32(m, a4 + 0x64u) - r->d[0]); /* 0x0AC6B4 */
    }

    step = ((int32_t)(rd32(m, a4 + 0x6Cu) - 0x00100000u)) >> 7; /* 0x0AC6B8..0x0AC6C2 */
    r->d[0] = (uint32_t)step;
    wr32(m, a4 + 0x6Cu, rd32(m, a4 + 0x6Cu) - r->d[0]); /* 0x0AC6C4 */

    step = ((int32_t)rd32(m, 0x4000BCu)) >> 7;         /* 0x0AC6C8..0x0AC6CE */
    r->d[0] = (uint32_t)step;
    wr32(m, 0x4000BCu, rd32(m, 0x4000BCu) - r->d[0]);  /* 0x0AC6D0 */
    wr32(m, 0x4000C4u, rd32(m, 0x4000C4u) - r->d[0]);  /* 0x0AC6D6 */

    p14 = rd32(m, a4 + 0x14u);                         /* 0x0AC6DC */
    if (rd32(m, p14 + 0x68u) > 0x201u) {               /* 0x0AC6E8 */
        /* 0x0AC6F0 (no capture reaches it yet, not counted) */
        r->a[2] = 0x000B12FAu;
        r->a[3] = 0x00614000u;
        push_long(m, r, 0x000AC702u);
        if (Gl_013090(m, r) < 0)
            return -1;
        wr16(m, a4, 0u);                               /* 0x0AC702 */
        r->a[7] += 4u;                                 /* 0x0AC704 */
        return 0;
    }

    push_long(m, r, 0x000AC6EEu);                      /* 0x0AC6EA */
    if (Gl_0AC706(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x0AC6EE */
    return 0;
}
