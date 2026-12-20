/* ROM 0x0608D0: end the current task (jsr $cfe: clear the task slot's flag word, enter the scheduler) */
#include "kk_auto.h"

int Kk_0608D0(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000608D4u);                  /* 0x0608D0 jsr $cfe.w */
    r->a[6] = rd32(m, 0x0040E162u);                /* 0x000CFE movea.l $40e162,a6 */
    wr16(m, r->a[6] - 2u, 0u);                     /* 0x000D04 clr.w -2(a6) */
    r->pc = 0x000A92u;                             /* 0x000D08 bra.w $a92 (never returns) */
    return 0;
}
