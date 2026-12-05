/* ROM 0x0E916A: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0E916A: shared epilogue: drop 16 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0E916A(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 16u;   /* 0x0E916A adda.w #$10,a7 */
    r->a[7] += 4u;   /* 0x0E916E rts */
    return 0;
}
