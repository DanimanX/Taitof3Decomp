/* ROM 0x0C6548: scale D7 by 14 and indirect jump via PC-relative table */
#include "ea_auto.h"

int Ea_0C6548(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0C6548 move.w d7, d0 */
    uint16_t d0w = r->d[7] & 0xFFFFu;
    /* 0x0C654A mulu.w #$e, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | ((d0w * 0x0Eu) & 0xFFFFu);
    /* 0x0C654E jmp $c6552(pc, d0.w) */
    (void)m;
    return 0;
}
