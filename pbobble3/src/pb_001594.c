/* ROM 0x001594: IRQ5_Timer handler; increment 16-bit counter at A5-0x620 and return from exception. */
#include "pb_auto.h"

int Pb_001594(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x0620u;          /* 0x001594 addq.w #$1, -$620(a5) */
    uint32_t sp = r->a[7];

    wr16(m, addr, (uint16_t)(rd16(m, addr) + 1u));
    r->sr = rd16(m, sp);                        /* 0x001598 rte */
    r->pc = rd32(m, sp + 2u);
    r->a[7] = sp + 8u;
    return 0;
}
