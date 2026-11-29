/* ROM 0x16440C: set the word at A5+0x1C10 (0x409C10) to 3. */
#include "ea_auto.h"

int Ea_16440C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x1C10u, 3u);                /* 0x16440C move.w #$3,$1C10(a5) */
    r->a[7] += 4u;                                 /* 0x164412 rts */
    return 0;
}
