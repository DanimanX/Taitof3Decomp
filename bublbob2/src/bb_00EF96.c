/* ROM 0x00EF96: weak capture (an empty function also passes); checked by hand against the ROM bytes. */
/* ROM 0x00EF96: shared epilogue: drop 2 bytes of stack arguments and return
 * Fixed: SP - the capture stops at the 0x00EF98 rts, so no +4 for the return address. */
#include "bb_auto.h"

int Bb_00EF96(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[7] += 2u;   /* 0x00EF96 addq.l #2,a7 */
    /* 0x00EF98: capture stops at the rts (no return-address pop) */
    return 0;
}
