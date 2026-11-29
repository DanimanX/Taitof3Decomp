/* ROM 0x15DFC0: script-state handler 0 - store word 0 at A4+0xD4 and return;
 * no register changes, the neighbouring words are left alone. */
#include "ea_auto.h"

int Ea_15DFC0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0xD4u, 0u);                  /* 0x15DFC0 move.w #$0,$d4(a4) */
    r->a[7] += 4u;                                 /* 0x15DFC6 rts */
    return 0;
}
