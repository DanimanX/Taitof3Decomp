/* ROM 0x0B6554: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0B6554: shared epilogue: drop 2 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0B6554(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x0B6554 addq.l #2,a7 */
    r->a[7] += 4u;   /* 0x0B6556 rts */
    return 0;
}
