/* ROM 0x00CF80: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00CF80: shared epilogue: drop 2 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_00CF80(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x00CF80 addq.l #2,a7 */
    r->a[7] += 4u;   /* 0x00CF82 rts */
    return 0;
}
