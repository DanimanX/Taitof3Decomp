/* ROM 0x0C1952: start the enemy animation script at 0x0C14AC. */
#include "bb_auto.h"

int Bb_0C1952(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[6] + 0x2Au, 0x000C14ACu);  /* 0x0C1952 */
    wr16(m, r->a[6] + 0x2Eu, 0u);           /* 0x0C195A */
    r->a[7] += 4u;                          /* 0x0C195E rts */
    return 0;
}
