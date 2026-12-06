/* ROM 0x0CF5AA: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0CF5AA: bare rts. Jump-table target of 0x0CF532 (table 0x0CF542,
 * state 0) meaning "nothing to do": it only pops the jsr return address, so
 * no capture can distinguish it from an empty function. */
#include "bb_auto.h"

int Bb_0CF5AA(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x0CF5AA rts */
    return 0;
}
