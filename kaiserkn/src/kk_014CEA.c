/* ROM 0x014CEA: set animation id 0x58 and run the advancing attack routine at 0x014D00 (Kk_014CFA). */
#include "kk_auto.h"

int Kk_014CEA(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x5Au, 0x58u);                                  /* 0x014CEA move.w #$58, $5a(a2) */
    r->pc = 0x014D00u;                                                 /* 0x014CF0 bra.b $14d00 */
    return Kk_014CFA(m, r);
}
