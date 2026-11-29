/* ROM 0x1351A0: the "countdown expired" tail of the 0x135198 stage-mode
 * step: set the mode word A5+0x3626 to 3 and clear the countdown A5+0x3628.
 *
 *   135198  subq.w #1,$3628(a5)      (the caller's 0x135198 block)
 *   13519C  bgt.w  $1351AC           taken while the countdown is > 0
 *   1351A0  move.w #$3,$3626(a5)     <- entry here on expiry
 *   1351A6  move.w #$0,$3628(a5)
 *   1351AC  rts
 *
 * No arguments, no other register touched; only the return address is popped. */
#include "ea_auto.h"

int Ea_1351A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3626u, 3u);                     /* 0x1351A0 move.w #$3,$3626(a5) */
    wr16(m, a5 + 0x3628u, 0u);                     /* 0x1351A6 move.w #$0,$3628(a5) */
    r->a[7] += 4u;                                 /* 0x1351AC rts pops the return address */
    return 0;
}
