/* ROM 0x0AEDEC: set the word at A4+0x54 to 2 (a small state/flag field in the
 * object block A4 points at) and return; every register and flag is untouched.
 *
 *   0AEDEC  move.w   #$2, $54(a4)
 *   0AEDF2  rts
 *
 * No register is modified: A4 is only used as a base, move.w changes no
 * condition codes, and the rts pops the return address (SP += 4). */
#include "ea_auto.h"

int Ea_0AEDEC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x54u, 2u);    /* 0x0AEDEC move.w #$2,$54(a4) */
    r->a[7] += 4u;              /* 0x0AEDF2 rts pops the caller's PC */
    return 0;
}
