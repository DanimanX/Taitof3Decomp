/* ROM 0x037DE6: Choose guard or approach according to the opponent state. */
#include "kk_auto.h"

/* leave the segment at another ROM address (external branch, or a callee that can yield) */
static int leave(f3regs_t *r, uint32_t pc)
{
    r->pc = pc;
    return 0;
}

int Kk_037DE6(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[3] + 0x1Au) != 0u) return leave(r, 0x037D20u);    /* 0x037DE6 tst.w $1a(a3); 0x037DEA bne.w $37d20 */
    return leave(r, 0x00037DEEu);
}
