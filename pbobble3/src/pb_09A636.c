/* ROM 0x09A636: clear 8 object-pointer slots at A5-0x670..A5-0x638 and set A5+0x30EC to 0x09A660. */
#include "pb_auto.h"

int Pb_09A636(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x0670u, 0u);                      /* 0x09A636 clr.l -$670(a5) */
    wr32(m, a5 - 0x0660u, 0u);                      /* 0x09A63A clr.l -$660(a5) */
    wr32(m, a5 - 0x0650u, 0u);                      /* 0x09A63E clr.l -$650(a5) */
    wr32(m, a5 - 0x0640u, 0u);                      /* 0x09A642 clr.l -$640(a5) */
    wr32(m, a5 - 0x0668u, 0u);                      /* 0x09A646 clr.l -$668(a5) */
    wr32(m, a5 - 0x0658u, 0u);                      /* 0x09A64A clr.l -$658(a5) */
    wr32(m, a5 - 0x0648u, 0u);                      /* 0x09A64E clr.l -$648(a5) */
    wr32(m, a5 - 0x0638u, 0u);                      /* 0x09A652 clr.l -$638(a5) */
    wr32(m, a5 + 0x30ECu, 0x0009A660u);             /* 0x09A656 move.l #$9a660, $30ec(a5) */
    r->a[7] += 4u;                                  /* 0x09A65E rts */
    return 0;
}
