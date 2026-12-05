/* ROM 0x0F5478: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x0F5478: shared epilogue: drop 16 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_0F5478(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 16u;   /* 0x0F5478 adda.w #$10,a7 */
    r->a[7] += 4u;   /* 0x0F547C rts */
    return 0;
}
