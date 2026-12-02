/* ROM 0x0C3B0E: switch to the moving effect after its opening animation. */
#include "bb_auto.h"

int Bb_0C3B0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], effect = r->a[6];
    uint32_t saved_d0 = r->d[0], saved_a0 = r->a[0];
    push_movem(m, r, 0x0101u);                              /* 0x0C3B0E */
    if (rd8(m, effect + 2u) & 0x80u) {                     /* 0x0C3B12-0x0C3B18 */
        wr32(m, r->a[4], 0x0C3B6Cu);                        /* 0x0C3B1A */
        uint32_t animation = (rd32(m, effect + 0x2Cu) & 0x80000000u)
            ? 0x0C320Cu : 0x0C31D8u;                      /* 0x0C3B20-0x0C3B2E, 0x0C3B3A-0x0C3B42 */
        wr32(m, effect + 0x38u, animation);
        wr16(m, effect + 0x3Eu, 0xFFFFu);                   /* 0x0C3B2E, 0x0C3B42 */
        wr16(m, effect + 0x3Cu, 0u);                       /* 0x0C3B34-0x0C3B38, 0x0C3B48 */
    }
    r->a[0] = rd32(m, effect + 0x30u);                     /* 0x0C3B4C */
    if (rd16(m, r->a[0] + 0x3Eu) == 0u)                   /* 0x0C3B50-0x0C3B56 */
        wr32(m, effect, 0u);                              /* 0x0C3B58 */
    push_long(m, r, effect);                                /* 0x0C3B5A */
    push_long(m, r, 0x0C3B62u);                             /* 0x0C3B5C */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                         /* 0x0C3B62 */
    r->d[0] = saved_d0;                                     /* 0x0C3B66 */
    r->a[0] = saved_a0;
    r->a[7] = sp + 4u;                                      /* 0x0C3B6A */
    return 0;
}
