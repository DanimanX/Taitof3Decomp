/* ROM 0x0ED670: clear the two low bits of each coin-control output latch. */
#include "bb_auto.h"

int Bb_0ED670(const f3mem_t *m, f3regs_t *r)
{
    uint32_t latch = r->a[5] - 0x7D8Au;

    wr8(m, latch, (uint8_t)(rd8(m, latch) & 0xFCu));           /* 0x0ED670-0x0ED676 */
    wr8(m, latch + 1u, (uint8_t)(rd8(m, latch + 1u) & 0xFCu)); /* 0x0ED67C-0x0ED682 */
    r->a[7] += 4u;                                           /* 0x0ED688 rts */
    return 0;
}
