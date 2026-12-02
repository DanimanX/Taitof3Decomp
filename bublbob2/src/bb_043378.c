/* ROM 0x043378: load the current stage's scaled parameter from its descriptor. */
#include "bb_auto.h"

int Bb_043378(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    r->a[0] = rd32(m, a5 + 0x154u);                /* 0x043378 */
    r->a[0] = rd32(m, r->a[0] + 0xCu);             /* 0x04337C */
    r->d[0] = rd8(m, r->a[0] + 0xFu);              /* 0x043380-0x043382 */
    r->d[0] *= 16u;                                /* 0x043386 */
    wr32(m, a5 + 0x158u, r->d[0]);                  /* 0x04338A */
    r->a[7] += 4u;                                 /* 0x04338E */
    return 0;
}
