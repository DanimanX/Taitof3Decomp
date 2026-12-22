/* ROM 0x02089C: Select the effect script and enter the shared update. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_02089C(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[3] = 0x0002091Cu;                                               /* 0x02089C lea.l $2091c(pc), a3 */
    return leave(r, 0x000208ACu);                                        /* 0x0208A0 bra.b $208ac */
}
