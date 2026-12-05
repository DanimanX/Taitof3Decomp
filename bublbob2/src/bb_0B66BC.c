/* ROM 0x0B66BC: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0B66BC: shared epilogue: drop 2 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0B66BC(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x0B66BC addq.l #2,a7 */
    r->a[7] += 4u;   /* 0x0B66BE rts */
    return 0;
}
