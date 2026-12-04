/* ROM 0x0DDF6A: load the difficulty-indexed timer into enemy offset 0x78. */
#include "bb_auto.h"

int Bb_0DDF6A(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = rd16(m, r->a[5] + 0x6D3Cu);      /* 0x0DDF6A-0x0DDF6C */
    uint32_t index = (uint32_t)(int32_t)(int16_t)r->d[0];
    wr16(m, r->a[6] + 0x78u, rd16(m, 0x0DDF7Cu + index * 2u)); /* 0x0DDF70 */
    r->a[7] += 4u;                             /* 0x0DDF76-0x0DDF7A */
    return 0;
}
