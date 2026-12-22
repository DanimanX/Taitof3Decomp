/* ROM 0x001D04: debug menu with the 7 items of the list behind the jsr.
 * DATA 0x001D08-0x001D87: count, texts and handlers, read by 0x001BE8 through the return address */
#include "kk_auto.h"

int Kk_001D04(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001D08u);                                      /* 0x001D04 jsr $1be8.w */
    r->pc = 0x001BE8u;
    return 0;
}
