/* ROM 0x0A164C: set sprite flag bit 2 and schedule the next blink step. */
#include "bb_auto.h"

int Bb_0A164C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr8(m, sprite, (uint8_t)(rd8(m, sprite) | 0x04u)); /* 0x0A164C bset */
    wr16(m, task + 8u, 0u);                           /* 0x0A1650 */
    wr32(m, task + 4u, 0x000A1660u);                  /* 0x0A1656 */
    r->a[7] += 4u;                                    /* 0x0A165E rts */
    return 0;
}
