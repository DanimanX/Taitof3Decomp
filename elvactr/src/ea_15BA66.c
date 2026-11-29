/* ROM 0x15BA66: script handler that sets the state word at A4+0x54 to 2 and
 * returns. It is one of a family of one-shot handlers (0x15BA3E/46/4E/56/5E/66
 * write 0x1A/0x22/0x1A/0x12/0x0A/0x02) pointed at by the task-script table at
 * 0x15B6xx. Only memory changes; every register is left as it was.
 *
 *   15BA66  move.w #$2,$54(a4)
 *   15BA6C  rts
 */
#include "ea_auto.h"

int Ea_15BA66(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x54u, 2u);   /* 0x15BA66 */
    r->a[7] += 4u;                  /* 0x15BA6C rts pops the return address */
    return 0;
}
