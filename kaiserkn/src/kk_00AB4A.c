/* ROM 0x00AB4A: jump to 0x00AB80, pop D0-D7 from the stack, and return. */
#include "kk_auto.h"

int Kk_00AB4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];                         /* 0x00AB4A bra.b $ab80 */
    int i;

    for (i = 0; i < 8; i++) {                      /* 0x00AB80 movem.l (a7)+, d0-d7 */
        r->d[i] = rd32(m, sp);
        sp += 4u;
    }
    r->a[7] = sp;
    r->a[7] += 4u;                                 /* 0x00AB84 rts */
    return 0;
}
