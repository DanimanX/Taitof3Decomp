/* ROM 0x0AC71C: switch the item in A4 to state 8 when the global flag is set. */
#include "bb_auto.h"

int Bb_0AC71C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];

    if (rd8(m, r->a[5] + 0x6CEEu) != 0u) {    /* 0x0AC71C-0x0AC720 */
        wr8(m, item, rd8(m, item) | 4u);       /* 0x0AC724 */
        wr8(m, item + 0x24u, 8u);              /* 0x0AC728 */
    }
    r->a[7] += 4u;                             /* 0x0AC72E */
    return 0;
}
