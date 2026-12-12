/* ROM 0x013DBE: Start the timed sound sequence with a 345-frame delay. */
#include "gl_auto.h"

int Gl_013DBE(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, 0x159u);                            /* 0x013DBE */
    push_long(m, r, 0x013DC8u);                        /* 0x013DC2 */
    if (Gl_0014F2(m, r) < 0) return -1;
    /* The capture ends at the scheduler handoff. */
    return r->pc == 0x013DC8u ? -1 : 0;
}
