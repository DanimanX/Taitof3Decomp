/* ROM 0x040930: integrate the two velocity fields into the position:
 *
 *   040930  move.l $18(a4), d0 ; add.l d0, $8(a4)
 *   040938  move.l $1c(a4), d0 ; add.l d0, $c(a4)
 *   040940  rts
 */
#include "gl_auto.h"

int Gl_040930(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x040930 move.l $18(a4), d0 ; 0x040934 add.l d0, $8(a4) */
    r->d[0] = rd32(m, a4 + 0x0018u);
    wr32(m, a4 + 0x0008u, rd32(m, a4 + 0x0008u) + r->d[0]);
    /* 0x040938 move.l $1c(a4), d0 ; 0x04093C add.l d0, $c(a4) */
    r->d[0] = rd32(m, a4 + 0x001Cu);
    wr32(m, a4 + 0x000Cu, rd32(m, a4 + 0x000Cu) + r->d[0]);
    /* 0x040940 rts */
    r->a[7] += 4u;
    return 0;
}
