/* ROM 0x0BFDA0: move vertically toward the target. */
#include "bb_auto.h"

int Bb_0BFDA0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    r->d[0] = rd32(m, a6 + 0x28u);                                  /* 0x0BFDA0 */
    wr32(m, a6 + 0x24u, rd32(m, a6 + 0x24u) + r->d[0]);             /* 0x0BFDA4 */
    r->d[1] = rd32(m, r->a[0] + 10u);                               /* 0x0BFDA8 */
    uint32_t y = rd32(m, a6 + 10u);
    if ((int32_t)r->d[1] > (int32_t)y)                              /* 0x0BFDAC–0x0BFDB0 */
        wr32(m, a6 + 10u, y + r->d[0]);                             /* 0x0BFDB2 */
    else
        wr32(m, a6 + 10u, y - r->d[0]);                             /* 0x0BFDB8 */
    r->a[7] += 4u;                                                   /* 0x0BFDB6, 0x0BFDBC */
    return 0;
}
