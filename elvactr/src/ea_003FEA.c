/* ROM 0x003FEA: call routine at 0x3FF4, then branch to 0x3FB6 */
#include "ea_auto.h"

static int ea_003fea_body(const f3mem_t *m, f3regs_t *r)
{
    Ea_003FF4(m, r);
    return 0;
}

/* 0x003FEA leaves through an rts on a balanced stack: A7 at exit is the entry A7
 * plus the return address the rts pops, whatever its inner calls did to it. */
int Ea_003FEA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t sp = r->a[7];
    int rc = ea_003fea_body(m, r);

    if (rc == 0)
        r->a[7] = sp + 4u;
    return rc;
}
