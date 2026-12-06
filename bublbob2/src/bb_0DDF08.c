/* ROM 0x0DDF08: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0DDF08: bare rts. It is the shared tail 0x0DCD10 jumps to (bra.w)
 * after the diagonal step of the boss movement tick; it pops the jsr return
 * address and touches nothing else (so no capture can distinguish it from an
 * empty function). */
#include "bb_auto.h"

int Bb_0DDF08(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 4u;                                 /* 0x0DDF08 rts */
    return 0;
}
