/* ROM 0x1590A4: subtract 2 from the script timer word at A5+0x1C10 (0x409C10),
 * then return.  One of the small "delay N frames" script stubs at 0x159074..
 * 0x1590B4 (subi.w #4/#3/#2/#1 and a move.w #0 clear):
 *
 *   1590A4  subi.w #$2, $1c10(a5)   ; 0x409C10 -= 2, CCR only
 *   1590AA  rts
 *
 * No other register or memory access; A5 = 0x408000 so the target is the fixed
 * Work RAM word 0x409C10. */
#include "ea_auto.h"

int Ea_1590A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t v = rd16(m, a5 + 0x1C10u);            /* 0x1590A4 subi.w #$2 */

    wr16(m, a5 + 0x1C10u, (uint16_t)(v - 2u));

    r->a[7] += 4u;                                 /* 0x1590AA rts */
    return 0;
}
