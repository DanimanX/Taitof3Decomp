/* ROM 0x15909C: subtract 3 from the word at A5+0x1C10 */
#include "ea_auto.h"

int Ea_15909C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x15909C subi.w #$3, $1c10(a5) */
    uint16_t v = rd16(m, a5 + 0x1C10u);
    v = (uint16_t)(v - 3u);
    wr16(m, a5 + 0x1C10u, v);

    /* 0x1590A2 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
