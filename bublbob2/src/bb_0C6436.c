/* ROM 0x0C6436: count down to the next effect handler and reload the timer. */
#include "bb_auto.h"

int Bb_0C6436(const f3mem_t *m, f3regs_t *r)
{
    uint32_t effect = r->a[6];
    uint16_t timer = rd16(m, effect + 0x24u) - 1u;   /* 0x0C6436 */
    wr16(m, effect + 0x24u, timer);
    if (timer & 0x8000u) {                          /* 0x0C643A bpl */
        wr16(m, effect + 0x24u, 0x10u);             /* 0x0C643C */
        wr32(m, r->a[4], 0x000C64BEu);              /* 0x0C6442 */
    }
    r->a[7] += 4u;                                 /* 0x0C6448 rts */
    return 0;
}
