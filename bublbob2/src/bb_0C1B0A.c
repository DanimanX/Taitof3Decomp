/* ROM 0x0C1B0A: subtract the stored vertical displacement from enemy Y. */
#include "bb_auto.h"

int Bb_0C1B0A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t enemy = r->a[6];
    r->d[0] = rd32(m, enemy + 0x64u);                       /* 0x0C1B0A */
    wr32(m, enemy + 0x0Au, rd32(m, enemy + 0x0Au) - r->d[0]); /* 0x0C1B0E */
    r->a[7] += 4u;                                         /* 0x0C1B12 rts */
    return 0;
}
