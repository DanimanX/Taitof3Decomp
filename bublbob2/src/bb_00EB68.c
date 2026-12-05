/* ROM 0x00EB68: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00EB68: shared epilogue: drop 2 bytes of stack arguments and return */
#include "bb_auto.h"

int Bb_00EB68(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x00EB68 addq.l #2,a7 */
    r->a[7] += 4u;   /* 0x00EB6A rts */
    return 0;
}
