/* ROM 0x0ED7D8: clear all eight timed callback slots. */
#include "bb_auto.h"

int Bb_0ED7D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t slot = r->a[5] - 0x795Cu;       /* 0x0ED7D8 */

    for (unsigned i = 0; i < 8u; ++i) {     /* 0x0ED7DC / 0x0ED7E4 */
        wr16(m, slot, 0u);                  /* 0x0ED7DE */
        wr16(m, slot + 2u, 0u);             /* 0x0ED7E0 */
        wr32(m, slot + 4u, 0u);             /* 0x0ED7E2 */
        slot += 8u;
    }
    r->a[0] = slot;
    r->d[0] = 0xFFFFu;                      /* 0x0ED7DC / 0x0ED7E4 */
    r->a[7] += 4u;                          /* 0x0ED7E8 */
    return 0;
}
