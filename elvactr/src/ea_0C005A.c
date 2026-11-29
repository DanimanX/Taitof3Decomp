/* ROM 0x0C005A: A4-relative predicate. It is a thunk (`jmp 0x0C2A20`); the body
 * tests the signed word at A4+0x38 and returns D0.w = 0xFFFF when it is
 * negative, 0x0000 otherwise, leaving D0's upper word intact:
 *
 *   0C005A  jmp 0x0C2A20          ; tail call, the callee's rts returns to caller
 *   0C2A20  tst.w 0x38(A4)        ; N = bit 15 of the object word
 *   0C2A24  smi.b D0             ; low byte = 0xFF if N, else 0x00
 *   0C2A26  ext.w D0             ; sign-extend that byte into the low word
 *   0C2A28  rts
 *
 * Callers reach it through the per-object function tables (e.g. 0xD3832,
 * 0x0DB2F4, 0x0E3F7A) with A4 = the object base, which is the only input. */
#include "ea_auto.h"

int Ea_0C005A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];

    /* 0x0C005A: jmp 0x0C2A20 */
    if ((rd16(m, r->a[4] + 0x38u) & 0x8000u) != 0u) {
        /* 0x0C2A20 tst.w 0x38(A4) ; 0x0C2A24 smi.b D0 ; 0x0C2A26 ext.w D0 */
        d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;
    } else {
        d0 = d0 & 0xFFFF0000u;
    }

    r->d[0] = d0;
    r->a[7] += 4u;                                  /* 0x0C2A28 rts */
    return 0;
}
