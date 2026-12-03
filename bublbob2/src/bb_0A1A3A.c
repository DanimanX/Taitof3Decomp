/* ROM 0x0A1A3A: deactivate sprite A3 and task A6 by clearing bit 7 of byte 0. */
#include "bb_auto.h"

int Bb_0A1A3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sprite = r->a[3];
    uint32_t task = r->a[6];

    wr8(m, sprite, (uint8_t)(rd8(m, sprite) & 0x7Fu)); /* 0x0A1A3A bclr #7,(a3) */
    wr8(m, task, (uint8_t)(rd8(m, task) & 0x7Fu));     /* 0x0A1A3E bclr #7,(a6) */
    r->a[7] += 4u;                                     /* 0x0A1A42 rts */
    return 0;
}
