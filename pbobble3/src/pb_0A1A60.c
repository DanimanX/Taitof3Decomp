/* ROM 0x0A1A60: clear bit 0 of flag byte at A5-0x46A. */
#include "pb_auto.h"

int Pb_0A1A60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t addr = r->a[5] - 0x046Au;

    wr8(m, addr, (uint8_t)(rd8(m, addr) & ~0x01u)); /* 0x0A1A60 bclr.b #$0, -$46a(a5) */
    r->a[7] += 4u;                                  /* 0x0A1A66 rts */
    return 0;
}
