/* ROM 0x007C6E: add D0.w to the word at A3+0xEC. */
#include "kk_auto.h"

int Kk_007C6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[3] + 0xECu;
    uint16_t val = (uint16_t)(rd16(m, addr) + (uint16_t)r->d[0]); /* 0x007C6E add.w d0, $ec(a3) */

    wr16(m, addr, val);
    r->a[7] += 4u;                                                 /* 0x007C72 rts */
    return 0;
}
