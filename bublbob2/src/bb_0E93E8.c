/* ROM 0x0E93E8: initialize the heap's sentinel at 0x410000. */
#include "bb_auto.h"

int Bb_0E93E8(const f3mem_t *m, f3regs_t *r)
{
    r->a[0] = 0x00410000u;             /* 0x0E93E8 lea */
    wr32(m, r->a[0], 0u);              /* 0x0E93EE clear previous link */
    wr32(m, r->a[0] + 4u, 0x20u);     /* 0x0E93F0 sentinel size */
    wr32(m, r->a[0] + 8u, 0u);        /* 0x0E93F6 clear next link */
    wr32(m, r->a[0] + 12u, 0u);       /* 0x0E93F8 clear tag and padding */
    r->a[0] += 16u;                    /* 0x0E93EE-0x0E93F8 postincrements */
    r->a[7] += 4u;                     /* 0x0E93FA rts */
    return 0;
}
