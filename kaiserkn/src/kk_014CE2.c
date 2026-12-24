/* ROM 0x014CE2: set animation id 0x57 and run the advancing attack routine at 0x014D00 (Kk_014CFA). */
#include "kk_auto.h"

int Kk_014CE2(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[2] + 0x5Au, 0x57u);                                  /* 0x014CE2 move.w #$57, $5a(a2) */
    r->pc = 0x014D00u;                                                 /* 0x014CE8 bra.b $14d00 */
    return Kk_014CFA(m, r);
}
