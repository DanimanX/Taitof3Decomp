/* ROM 0x0BF1A4: take the word at A4+0xA4, add 0x2E to it and store the result
 * into the two word fields at A4+0x66 and A4+0x68:
 *
 *   0BF1A4  move.w   $a4(a4),d0
 *   0BF1A8  addi.w   #$2E,d0
 *   0BF1AC  move.w   d0,$66(a4)
 *   0BF1B0  move.w   d0,$68(a4)
 *   0BF1B4  rts
 *
 * .w operations: only D0's low word changes and the high word of D0 is kept;
 * the two Work RAM words at A4+0x66 / A4+0x68 are written. A4 is untouched. */
#include "ea_auto.h"

int Ea_0BF1A4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v;

    v = (uint16_t)(rd16(m, a4 + 0x00A4u) + 0x2Eu); /* 0x0BF1A4 move.w / 0x0BF1A8 addi.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;         /* move.w into D0.w */
    wr16(m, a4 + 0x0066u, v);                      /* 0x0BF1AC */
    wr16(m, a4 + 0x0068u, v);                      /* 0x0BF1B0 */

    r->a[7] = r->a[7] + 4u;                        /* 0x0BF1B4 rts pops the caller's PC */
    return 0;
}
