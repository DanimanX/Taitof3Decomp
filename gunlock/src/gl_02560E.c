/* ROM 0x02560E: init a small object/sub-system record: clear its word flag at
 * A5-0x3CF8 (0x404308) to $FFFF and point the long at A5-0x3CF4 (0x40430C) to
 * the Work RAM table at 0x404310. */
#include "gl_auto.h"

int Gl_02560E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr16(m, a5 - 0x3CF8u, 0xFFFFu);                /* 0x02560E move.w #$ffff,-$3cf8(a5) */
    wr32(m, a5 - 0x3CF4u, 0x00404310u);            /* 0x025614 move.l #$404310,-$3cf4(a5) */

    r->a[7] = r->a[7] + 4u;                        /* 0x02561C rts */
    return 0;
}
