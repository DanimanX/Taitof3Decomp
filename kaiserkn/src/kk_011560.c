/* ROM 0x011560: branch directly to Kk_01158C (fighter animation tick and X-history shift). */
#include "kk_auto.h"

int Kk_011560(const f3mem_t *m, f3regs_t *r)
{
    return Kk_01158C(m, r);                        /* 0x011560 bra.b $1158c */
}
