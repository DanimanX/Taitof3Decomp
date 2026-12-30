/* ROM 0x0B660E: clear 0x41F7FC.w and 0x407B92.w and set D0.w = 1. */
#include "pb_auto.h"

int Pb_0B660E(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, 0x0041F7FCu, 0u);                       /* 0x0B660E clr.w $41f7fc.l */
    r->d[0] = set_word(r->d[0], 0x0001u);           /* 0x0B6614 move.w #$1, d0 */
    wr16(m, 0x00407B92u, 0u);                       /* 0x0B6618 clr.w $407b92.l */
    r->a[7] += 4u;                                  /* 0x0B661E rts */
    return 0;
}
