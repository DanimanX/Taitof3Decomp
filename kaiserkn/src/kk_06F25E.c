/* ROM 0x06F25E: isolated task exit after an unconditional loop or return.
 * Injected directly up to the task service entry. */
#include "kk_auto.h"

int Kk_06F25E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0006F262u); /* 0x06F25E jsr $cfe.w */
    r->pc = 0x00000CFEu;
    return 0;
}
