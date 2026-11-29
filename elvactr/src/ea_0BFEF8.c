/* ROM 0x0BFEF8: "is this object in mode 2 and does its long at A4+0x76 match
 * the long at A3+0x0E?" -- returns 0/0xFFFF in D0 (0xFFFF when both hold).
 *
 *   0BFEF8  cmpi.w  #$2,$b2(a4)
 *   0BFEFE  bne.w   0BFF46        ; 0BFF46 = moveq #0,D0 ; rts
 *   0BFF02  move.l  $76(a4),d0
 *   0BFF06  cmp.l   $e(a3),d0
 *   0BFF0A  seq.b   d0
 *   0BFF0C  ext.w   d0
 *   0BFF0E  rts
 *
 * Only D0 is written (whole register on the early-exit path, low word via
 * seq.b/ext.w on the fall-through path); A7 = entry SP + 4 after the rts. */
#include "ea_auto.h"

int Ea_0BFEF8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0;
    uint8_t  eq;

    /* 0x0BFEF8/0x0BFEFE: not mode 2 -> 0x0BFF46 moveq #0,D0 ; rts */
    if ((int16_t)rd16(m, a4 + 0x00B2u) != 2) {
        r->d[0] = 0u;                              /* 0x0BFF46 */
        r->a[7] += 4u;                             /* 0x0BFF48 rts */
        return 0;
    }

    d0 = rd32(m, a4 + 0x0076u);                    /* 0x0BFF02 move.l $76(a4),d0 */

    /* 0x0BFF06 cmp.l $e(a3),d0 ; 0x0BFF0A seq.b d0 */
    eq = (d0 == rd32(m, a3 + 0x000Eu)) ? 0xFFu : 0x00u;

    /* 0x0BFF0C ext.w d0: low byte becomes 0xFFFF/0x0000, high word kept */
    d0 = (d0 & 0xFFFF0000u) | ((uint32_t)(uint16_t)(int16_t)(int8_t)eq);
    r->d[0] = d0;

    r->a[7] += 4u;                                 /* 0x0BFF0E rts */
    return 0;
}
