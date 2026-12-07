/* ROM 0x0BFED0: check word at A4+0x846, jump to 0xC2A0C if non-zero, else clear D0 and return */
#include "ea_auto.h"

int Ea_0BFED0(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[4] + 0x846u) != 0u) {
        /* 0x0BFED6 jmp $c2a0c.l — tail call: the callee's rts pops OUR
         * return address, so a[7] is untouched. */
        return Ea_0C2A0C(m, r);
    }
    /* 0x0BFEDC moveq #$0, d0 */
    r->d[0] = 0;
    /* 0x0BFEDE rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
