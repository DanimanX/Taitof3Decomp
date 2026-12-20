/* ROM 0x005B76: set AI-check limit D7.w to 4 and branch to 0x005B7C (identical entry to Kk_005B7A). */
#include "kk_auto.h"

int Kk_005B76(const f3mem_t *m, f3regs_t *r)
{
    return Kk_005B7A(m, r);                                        /* 0x005B76 moveq #$4,d7 ; 0x005B78 bra.b $5b7c */
}
