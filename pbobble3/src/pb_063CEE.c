/* ROM 0x063CEE: store A3 into A4+0x1C (branch thunk to 0x063EBC). */
#include "pb_auto.h"

/* ROM 0x063EBC: store A3 into A4+0x1C and return. */
static int sub_063EBC(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0x1Cu, r->a[3]);          /* 0x063EBC move.l a3, $1c(a4) */
    r->a[7] += 4u;                              /* 0x063EC0 rts */
    return 0;
}

int Pb_063CEE(const f3mem_t *m, f3regs_t *r)
{
    return sub_063EBC(m, r);                    /* 0x063CEE bra.w $63ebc */
}
