/* ROM 0x0C38D4: test bit 0x800 of the long reached through the memory-indirect
 * operand ([$AE,A4],$C) -- fetch a long pointer at A4+0xAE, add the outer
 * displacement 0xC, and read the long there.  If that bit is set, clear the
 * long at $56(A4):
 *
 *   0C38D4  move.l ([$AE,A4],$C),D0   ; D0 = *(long*)(*(long*)(A4+0xAE) + 0xC)
 *   0C38DC  andi.l #$800,D0
 *   0C38E2  beq.b  $C38E8             ; bit clear -> straight to the rts
 *   0C38E4  clr.l  $56(A4)
 *   0C38E8  rts
 *
 * The move.l and the andi.l both write the whole D0; A4 and the other
 * registers are untouched, and the rts pops the caller's return address. */
#include "ea_auto.h"

int Ea_0C38D4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t p, d0;

    p = rd32(m, a4 + 0x00AEu);                  /* 0x0C38D4 base displacement (16-bit) */
    d0 = rd32(m, p + 0x0000000Cu);              /* 0x0C38D4 outer displacement, then indirect */
    d0 &= 0x00000800u;                          /* 0x0C38DC andi.l #$800,D0 */
    r->d[0] = d0;

    if (d0 != 0u)                               /* 0x0C38E2 beq.b $C38E8 not taken */
        wr32(m, a4 + 0x0056u, 0u);              /* 0x0C38E4 clr.l $56(A4) */

    r->a[7] += 4u;                              /* 0x0C38E8 rts pops the return address */
    return 0;
}
