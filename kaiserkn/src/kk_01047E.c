/* ROM 0x01047E: dispatch action 2 to move 0x58 on a matching input
 * history, otherwise enter the backward walk / guard handler. */
#include "kk_auto.h"

int Kk_01047E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x010482u);                 /* 0x01047E jsr $7792.w */
    if (Kk_007792(m, r) < 0)
        return -1;

    if ((int16_t)r->d[0] >= 0)                  /* 0x010482 tst.w d0 ; 0x010484 bpl.w $11474 */
        r->pc = 0x011474u;
    else
        r->pc = 0x00569Cu;                     /* 0x010488 jmp $569c.w */
    return 0;
}
