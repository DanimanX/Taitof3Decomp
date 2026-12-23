/* ROM 0x068D20: isolated task exit after an unconditional loop or return.
 * Injected directly up to the task service entry. */
#include "kk_auto.h"

int Kk_068D20(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00068D24u); /* 0x068D20 jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
