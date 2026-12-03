/* ROM 0x0AD85E: increment the item timer and toggle bit 2 of its flags every 16 ticks. */
#include "bb_auto.h"

int Bb_0AD85E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t item = r->a[4];
    uint16_t timer = (uint16_t)(rd16(m, item + 0x26u) + 1u);
    wr16(m, item + 0x26u, timer);              /* 0x0AD85E */
    uint16_t phase = timer & 0x0Fu;            /* 0x0AD862-0x0AD866 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | phase;
    if (phase == 0u)                          /* 0x0AD86A */
        wr8(m, item, rd8(m, item) ^ 4u);       /* 0x0AD86C */
    r->a[7] += 4u;                             /* 0x0AD870 rts */
    return 0;
}
