/* ROM 0x08CAE0: reset current music/sound id at A5+0x2EDE to 0xFFFF. */
#include "pb_auto.h"

int Pb_08CAE0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x2EDEu, 0xFFFFu);            /* 0x08CAE0 move.w #$ffff, $2ede(a5) */
    r->a[7] += 4u;                                  /* 0x08CAE6 rts */
    return 0;
}
