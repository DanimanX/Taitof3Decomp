/* ROM 0x0004B4: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0004B4: shared epilogue: drop 48 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0004B4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 48u;   /* 0x0004B4 adda.w #$30,a7 */
    r->a[7] += 4u;   /* 0x0004B8 rts */
    return 0;
}
