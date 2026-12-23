/* ROM 0x00799E: unused variant of the direction test in 0x00798C: A1 = A0 if the object faces the other way. Exit: r->pc = 0x0079A8 */
#include "kk_auto.h"

int Kk_00799E(const f3mem_t *m, f3regs_t *r)
{
    if ((rd8(m, r->a[2] + 0xCu) & 1u) != 0u)                         /* 0x00799E btst.b #$0, $c(a2) ; 0x0079A4 beq.b $79a8 */
        r->a[1] = r->a[0];                                           /* 0x0079A6 movea.l a0, a1 */
    r->pc = 0x0079A8u;
    return 0;
}
