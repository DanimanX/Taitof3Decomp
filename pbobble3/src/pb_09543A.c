/* ROM 0x09543A: look up character portrait sprite pointer (D0.l), X offset (D1.w), and flip flag (D2.w) by character index D0.w. */
#include "pb_auto.h"

int Pb_09543A(const f3mem_t *m, f3regs_t *r)
{
    int32_t idx = (int32_t)(int16_t)r->d[0];

    r->d[2] = set_word(r->d[2], rd16(m, (uint32_t)(0x00095494 + idx * 2))); /* 0x09543A move.w $95494(pc, d0.w*2), d2 */
    r->d[1] = set_word(r->d[1], rd16(m, (uint32_t)(0x00095474 + idx * 2))); /* 0x095442 move.w $95474(pc, d0.w*2), d1 */
    r->d[0] = rd32(m, (uint32_t)(0x00095454 + idx * 4));                    /* 0x09544A move.l $95454(pc, d0.w*4), d0 */
    r->a[7] += 4u;                                                          /* 0x095452 rts */
    return 0;
}
