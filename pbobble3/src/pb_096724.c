/* ROM 0x096724: reset stage selection flag A5+0x3074 to 0xFFFF. */
#include "pb_auto.h"

int Pb_096724(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x3074u, 0xFFFFu);        /* 0x096724 move.w #$ffff, $3074(a5) */
    r->a[7] += 4u;                              /* 0x09672A rts */
    return 0;
}
