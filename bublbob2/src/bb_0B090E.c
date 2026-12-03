/* ROM 0x0B090E: request reselection when the previous player is inactive. */
#include "bb_auto.h"

int Bb_0B090E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    r->d[0] = rd8(m, base + 0x6D0Au);                 /* 0x0B090E bfextu */
    if (rd8(m, base - 0x3280u + r->d[0]) != 2u)       /* 0x0B0914-0x0B091C */
        wr8(m, base + 0x6D08u, rd8(m, base + 0x6D08u) | 8u); /* 0x0B091E */
    r->a[7] += 4u;                                   /* 0x0B0924 */
    return 0;
}
