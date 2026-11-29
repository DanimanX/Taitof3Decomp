/* ROM 0x159094: decrement the word at A5+0x1C10 (0x409C10) by 4, then rts. */
#include "ea_auto.h"

int Ea_159094(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint16_t v;

    v = rd16(m, a5 + 0x1C10u);                     /* 0x159094 subi.w #$4,$1c10(a5) */
    v = (uint16_t)(v - 4u);
    wr16(m, a5 + 0x1C10u, v);

    r->a[7] = sp + 4u;                             /* 0x15909A rts */
    return 0;
}
