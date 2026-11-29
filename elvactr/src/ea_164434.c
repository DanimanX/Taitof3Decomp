/* ROM 0x164434: store -2 (0xFFFE) into the step/selector field at A5+0x1C10 */
#include "ea_auto.h"

int Ea_164434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr16(m, a5 + 0x1C10u, 0xFFFEu);                /* 0x164434 move.w #$FFFE,$1C10(A5) */
    r->a[7] = sp + 4u;                             /* 0x16443A rts */
    return 0;
}
