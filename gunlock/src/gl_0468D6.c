/* ROM 0x0468D6: Initialize the shadow component and its motion state. */
#include "gl_auto.h"

int Gl_0468D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x184u, 0x46B56u); /* 0x0468D6 */
    wr16(m, a4 + 0x180u, 0xFFFFu); /* 0x0468DE */
    wr16(m, a4 + 0x182u, 0x239u); /* 0x0468E4 */
    wr16(m, a4 + 0x188u, 0xFFFFu); /* 0x0468EA */
    wr8(m, a4 + 0x18Au, 0u); /* 0x0468F0 */
    wr8(m, a4 + 0x20Fu, 0u); /* 0x0468F4 */
    r->d[0] = 0u; /* 0x0468F8 */
    wr32(m, a4 + 0x19Cu, r->d[0]); /* 0x0468FA */
    wr32(m, a4 + 0x1A0u, r->d[0]); /* 0x0468FE */
    wr32(m, a4 + 0x1A4u, r->d[0]); /* 0x046902 */
    wr32(m, a4 + 0x1A8u, r->d[0]); /* 0x046906 */
    wr32(m, a4 + 0x2D0u, 0x1000u); /* 0x04690A */
    r->a[7] += 4u; /* 0x046912 */
    return 0;
}
