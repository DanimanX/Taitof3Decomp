/* ROM 0x0465B8: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0465B8: shared epilogue: drop 16 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0465B8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 16u;   /* 0x0465B8 adda.w #$10,a7 */
    r->a[7] += 4u;   /* 0x0465BC rts */
    return 0;
}
