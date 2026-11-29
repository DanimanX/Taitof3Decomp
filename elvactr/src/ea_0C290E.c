/* ROM 0x0C290E: script-VM condition helper -- sets D0.w to -1 (0xFFFF) when the
 * word at A4+0x30 is negative and to 0 otherwise, leaving D0's high word alone:
 *
 *   0C290E  tst.w   $30(A4)      ; N = sign of the script context field
 *   0C2912  smi.b   D0           ; D0.b = 0xFF if N else 0x00 (other bits kept)
 *   0C2914  ext.w   D0           ; D0.w = sign-extended byte -> 0xFFFF / 0x0000
 *   0C2916  rts
 *
 * No memory is written and no other register is touched; the caller (0x0C0020,
 * inside the 0x0C0012 opcode predicate) branches on D0. */
#include "ea_auto.h"

int Ea_0C290E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = rd16(m, a4 + 0x30u);              /* 0C290E tst.w 0x30(A4) */
    uint16_t v = (w & 0x8000u) ? 0xFFFFu : 0x0000u; /* 0C2912 smi.b + 0C2914 ext.w */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | v;
    r->a[7] += 4u;                                  /* the rts pops the return PC */
    return 0;
}
