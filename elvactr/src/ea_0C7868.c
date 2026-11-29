/* ROM 0x0C7868: reset the A5+0x1CAA count word to 0xFFFF to empty the linked list. */
#include "ea_auto.h"

int Ea_0C7868(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x1CAAu, 0xFFFFu);   /* 0x0C7868 move.w #$ffff,$1caa(a5) */
    r->a[7] += 4u;                          /* 0x0C786E rts */
    return 0;
}
