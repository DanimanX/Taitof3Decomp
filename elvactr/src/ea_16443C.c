/* ROM 0x16443C: store 0xFFFF into A5+0x1C10 and return. */
#include "ea_auto.h"

int Ea_16443C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] + 0x1C10u, 0xFFFFu);            /* 0x16443C */
    r->a[7] += 4u;                                  /* 0x164442 rts */
    return 0;
}
