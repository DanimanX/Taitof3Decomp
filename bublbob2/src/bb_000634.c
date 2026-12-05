/* ROM 0x000634: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x000634: shared epilogue: drop 8 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_000634(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 8u;   /* 0x000634 addq.l #8,a7 */
    r->a[7] += 4u;   /* 0x000636 rts */
    return 0;
}
