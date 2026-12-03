/* ROM 0x0AC678: raise the item and switch to state 3 when its timer underflows. */
#include "bb_auto.h"

int Bb_0AC678(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint16_t timer;

    r->d[0] = rd32(m, item + 0x2Cu);                            /* 0x0AC678 */
    wr32(m, item + 0x0Au, rd32(m, item + 0x0Au) - r->d[0]);    /* 0x0AC67C */
    timer = rd16(m, item + 0x26u);                              /* 0x0AC680 */
    wr16(m, item + 0x26u, (uint16_t)(timer - 1u));
    if (timer == 0u)                                           /* 0x0AC684 */
        wr8(m, item + 0x24u, 3u);                              /* 0x0AC686 */
    r->a[7] += 4u;                                             /* 0x0AC68C */
    return 0;
}
