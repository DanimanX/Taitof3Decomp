/* ROM 0x0A2F4A: clear the text-layer message window: 28 rows (stride 0x80)
 * of 39 words each, starting at 0x61CE82 in Text RAM. */
#include "ea_auto.h"

int Ea_0A2F4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0, d2;

    /* 0x0A2F4A movem.l d0-d2/a0,-(SP) */
    r->a[7] = sp - 16u;
    wr32(m, sp - 16u, r->d[0]);
    wr32(m, sp - 12u, r->d[1]);
    wr32(m, sp - 8u, r->d[2]);
    wr32(m, sp - 4u, r->a[0]);

    a0 = 0x61CE82u;                        /* 0x0A2F4E lea.l $61ce82.l,a0 */
    for (unsigned y = 0; y < 28u; y++) {    /* d0 = 0x1B, dbra -> 28 rows */
        d2 = a0;                           /* 0x0A2F5C move.l a0,d2 */
        for (unsigned x = 0; x < 39u; x++) { /* d1 = 0x26, dbra -> 39 words */
            wr16(m, a0, 0u);               /* 0x0A2F5E clr.w (a0)+ */
            a0 += 2u;
        }
        a0 = d2 + 0x80u;                   /* 0x0A2F64/0x0A2F66 */
    }

    /* 0x0A2F6E movem.l (SP)+,d0-d2/a0 */
    r->d[0] = rd32(m, sp - 16u);
    r->d[1] = rd32(m, sp - 12u);
    r->d[2] = rd32(m, sp - 8u);
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                     /* 0x0A2F72 rts */
    return 0;
}
