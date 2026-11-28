/* ROM 0x13836A: increment and mask the word at A4+0x26 by 3 (mod 4 counter) */
#include "ea_auto.h"

int Ea_13836A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t v = rd16(m, a4 + 0x26u);      /* 0x13836A */
    v = (v + 1u) & 0xFFFFu;
    wr16(m, a4 + 0x26u, v);
    v &= 3u;                                /* 0x13836E */
    wr16(m, a4 + 0x26u, v);
    r->a[7] = r->a[7] + 4u;                 /* 0x138374 rts */
    return 0;
}
