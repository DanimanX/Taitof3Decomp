/* ROM 0x0018F2: clear bits 0 and 1 of the byte at A5-0x1E7A (0x406186) */
#include "kk_auto.h"

int Kk_0018F2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t addr = a5 - 0x1E7Au;   /* 0x406186 */

    /* 0x0018F2  bclr.b #$0, -$1e7a(a5) */
    {
        uint8_t v = rd8(m, addr);
        v &= (uint8_t)~0x01;
        wr8(m, addr, v);
    }

    /* 0x0018F8  bclr.b #$1, -$1e7a(a5) */
    {
        uint8_t v = rd8(m, addr);
        v &= (uint8_t)~0x02;
        wr8(m, addr, v);
    }

    /* 0x0018FE  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
