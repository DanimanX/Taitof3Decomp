/* ROM 0x090614: run palette/scroll init helpers 0x0058DA and 0x0058B0, then advance task pointer A5+0x2FEE to 0x09062A. */
#include "pb_auto.h"

int Pb_090614(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0009061Au);                   /* 0x090614 jsr $58da.l */
    rc = Pb_0058DA(m, r);
    if (rc < 0) {
        return rc;
    }

    push_long(m, r, 0x00090620u);                   /* 0x09061A jsr $58b0.l */
    rc = Pb_0058B0(m, r);
    if (rc < 0) {
        return rc;
    }

    wr32(m, r->a[5] + 0x2FEEu, 0x0009062Au);        /* 0x090620 move.l #$9062a, $2fee(a5) */
    r->a[7] += 4u;                                  /* 0x090628 rts */
    return 0;
}
