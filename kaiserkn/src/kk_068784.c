/* ROM 0x068784: isolated task exit after an unconditional loop or return.
 * Injected directly up to the task service entry. */
#include "kk_auto.h"

int Kk_068784(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00068788u); /* 0x068784 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
