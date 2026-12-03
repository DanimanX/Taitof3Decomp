/* ROM 0x0C1960: start the enemy animation script at 0x0C14C0. */
#include "bb_auto.h"

int Bb_0C1960(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x2Au, 0x000C14C0u);  /* 0x0C1960 */
    wr16(m, r->a[6] + 0x2Eu, 0u);           /* 0x0C1968 */
    r->a[7] += 4u;                          /* 0x0C196C rts */
    return 0;
}
