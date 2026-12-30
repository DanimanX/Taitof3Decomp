/* ROM 0x09C7DE: re-arm state pointer at (A6) to 0x0009C7E6. */
#include "pb_auto.h"

int Pb_09C7DE(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6], 0x0009C7E6u);              /* 0x09C7DE move.l #$9c7e6, (a6) */
    r->a[7] += 4u;                              /* 0x09C7E4 rts */
    return 0;
}
