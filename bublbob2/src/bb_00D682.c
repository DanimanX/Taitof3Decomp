/* ROM 0x00D682: tail-branch to the continue overlay's state update. */
#include "bb_auto.h"

int Bb_00D682(const f3mem_t *m, f3regs_t *r)
{
    return Bb_00D69A(m, r);                    /* 0x00D682 bra.b */
}
