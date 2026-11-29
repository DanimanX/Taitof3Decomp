/* ROM 0x135476: arm the countdown pair at A5+0x3626/A5+0x3628 (A5=0x408000,
 * so 0x40B626/0x40B628): mode word 0x3626 = 10 and timer 0x3628 = 0, then
 * return; the successor at 0x135484 decrements 0x3628, reloads it from
 * (0x3702(A5)) when it expires and drops to 0x12FF40 when that reload is <= 0.
 *
 *   135476  move.w #$a,$3626(a5)
 *   13547C  move.w #$0,$3628(a5)
 *   135482  rts
 *
 * No register is touched; only the two Work RAM words change and the rts
 * pops the caller's PC (SP + 4). */
#include "ea_auto.h"

int Ea_135476(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 + 0x3626u, 0x000Au);                /* 0x135476 */
    wr16(m, a5 + 0x3628u, 0x0000u);                /* 0x13547C */

    r->a[7] += 4u;                                 /* 0x135482 rts */
    return 0;
}
