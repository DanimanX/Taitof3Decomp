/* ROM 0x001AB4: clear the lock-out bits of all the coin slots: 0x0018F2 (slots 1 and 2), then 0x001914 (slots 3 and 4). Nothing known calls it.
 * Exit: r->pc = 0x001914 */
#include "kk_auto.h"

int Kk_001AB4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x001AB8u);                                      /* 0x001AB4 bsr.w $18f2 */
    if (Kk_0018F2(m, r) < 0) return -1;
    r->pc = 0x001914u;                                               /* 0x001AB8 bra.w $1914 */
    return 0;
}
