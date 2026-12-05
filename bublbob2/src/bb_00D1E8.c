/* ROM 0x00D1E8: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00D1E8: shared epilogue: drop 8 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_00D1E8(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 8u;   /* 0x00D1E8 addq.l #8,a7 */
    r->a[7] += 4u;   /* 0x00D1EA rts */
    return 0;
}
