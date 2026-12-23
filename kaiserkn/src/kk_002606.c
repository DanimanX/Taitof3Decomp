/* ROM 0x002606: clear 0x614000 (0x1000 units) through 0x001FC4. Nothing known calls it. Exit: r->pc = 0x001FC4 */
#include "kk_auto.h"

int Kk_002606(const f3mem_t *m, f3regs_t *r)
{
    (void)m;
    r->a[0] = 0x614000u;                                             /* 0x002606 lea.l $614000.l, a0 */
    r->d[1] = 0x1000u;                                               /* 0x00260C move.l #$1000, d1 */
    r->pc = 0x001FC4u;                                               /* 0x002612 jmp $1fc4.l */
    return 0;
}
