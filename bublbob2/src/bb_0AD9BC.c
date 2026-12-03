/* ROM 0x0AD9BC: change the item to state 0x30 when the global flag is set. */
#include "bb_auto.h"

int Bb_0AD9BC(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x6DC7u) != 0u)     /* 0x0AD9BC-0x0AD9C0 */
        wr8(m, r->a[4] + 0x24u, 0x30u);      /* 0x0AD9C2 */
    r->a[7] += 4u;                             /* 0x0AD9C8 rts */
    return 0;
}
