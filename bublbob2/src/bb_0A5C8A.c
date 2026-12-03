/* ROM 0x0A5C8A: finish copying ending palette indices and drop the
 * word left on the stack by the preceding Line-A call. */
#include "bb_auto.h"

int Bb_0A5C8A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4;

    r->a[7] += 2u;                                       /* 0x0A5C8A */
    a4 = a5 + 0x23BCu;                                   /* 0x0A5C8C */
    r->a[4] = a4;
    wr8(m, a5 + 0x6991u, rd8(m, a4 + 0x17u));            /* 0x0A5C90 */
    wr8(m, a5 + 0x6992u, rd8(m, a4 + 0x18u));            /* 0x0A5C96 */
    wr8(m, a5 + 0x6994u, rd8(m, a4 + 0x1Fu));            /* 0x0A5C9C */
    wr8(m, a5 + 0x6995u, rd8(m, a4 + 0x20u));            /* 0x0A5CA2 */
    wr8(m, a5 + 0x6996u, rd8(m, a4 + 0x1Du));            /* 0x0A5CA8 */
    wr8(m, a5 + 0x6997u, rd8(m, a4 + 0x1Eu));            /* 0x0A5CAE */
    wr8(m, a5 + 0x6999u, rd8(m, a4 + 0x23u));            /* 0x0A5CB4 */
    r->a[7] += 4u;                                       /* 0x0A5CBA */
    return 0;
}
