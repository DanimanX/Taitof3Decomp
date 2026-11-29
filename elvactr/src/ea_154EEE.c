/* ROM 0x154EEE: dispatch on the signed word at A4+0x56 -- if it is positive
 * jump to 0x3AAC, otherwise to 0x3B96.  Both are JMPs (tail calls): the stack
 * still holds this routine's return address, so the callee's rts pops it and
 * returns straight to our caller.
 *
 *   154EEE  tst.w    $56(a4)
 *   154EF2  bgt.w    $154efc        ; A4+0x56 > 0 (signed)
 *   154EF6  jmp      $3b96.l
 *   154EFC  jmp      $3aac.l
 *
 * Nothing is written before the jump; registers and Work RAM are whatever the
 * callee leaves. */
#include "ea_auto.h"

int Ea_154EEE(const f3mem_t *m, f3regs_t *r)
{
    int16_t v = (int16_t)rd16(m, r->a[4] + 0x56u);  /* 0x154EEE tst.w 0x56(a4) */

    if (v > 0)
        return Ea_003AAC(m, r);   /* 0x154EF2 bgt / 0x154EFC jmp $3AAC */
    return Ea_003B96(m, r);       /* 0x154EF6 jmp $3B96 */
}
