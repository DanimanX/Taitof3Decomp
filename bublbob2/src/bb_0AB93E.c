/* ROM 0x0AB93E: select a stage-clear bonus from A1 using the random draw in D0. */
#include "bb_auto.h"

int Bb_0AB93E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[1] = r->d[0] % 10u;                      /* 0x0AB93E divu.l #$a,d1:d0 */
    r->d[0] = r->d[1];                            /* 0x0AB946 */
    wr16(m, a5 + 0x6CA8u, rd16(m, r->a[1] + 2u * r->d[0])); /* 0x0AB948 */
    wr8(m, a5 + 0x6EC2u, 0u);                     /* 0x0AB94E */
    wr8(m, a5 + 0x6A63u, 0u);                     /* 0x0AB952 */
    r->pc = rd32(m, r->a[7]);                     /* 0x0AB956 rts */
    r->a[7] += 4u;
    return 0;
}
