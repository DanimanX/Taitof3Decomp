/* ROM 0x0568D0: end the current task (jsr 0x000CFE) and transfer control to the scheduler at 0x000A92; never returns. */
#include "kk_auto.h"

/* ROM 0x000CFE: clear the active word just before the current task's saved-SP slot, then enter the scheduler. */
static int sKk_000CFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, 0x0040E162u);                /* 0x000CFE movea.l $40e162.l,a6 */
    wr16(m, r->a[6] - 2u, 0u);                     /* 0x000D04 clr.w -$2(a6) */
    r->pc = 0x000A92u;                             /* 0x000D08 bra.w $a92 */
    return 0;
}

int Kk_0568D0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000568D4u);                  /* 0x0568D0 jsr $cfe.w */
    return sKk_000CFE(m, r);
}
