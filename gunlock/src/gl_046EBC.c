/* ROM 0x046EBC: Initialize the second shadow component and its motion state. */
#include "gl_auto.h"

int Gl_046EBC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x1B4u, 0x47140u); /* 0x046EBC */
    wr16(m, a4 + 0x1B0u, 0xFFFFu); /* 0x046EC4 */
    wr16(m, a4 + 0x1B2u, 0x239u); /* 0x046ECA */
    wr16(m, a4 + 0x1B8u, 0xFFFFu); /* 0x046ED0 */
    wr8(m, a4 + 0x1BAu, 0u); /* 0x046ED6 */
    wr8(m, a4 + 0x23Fu, 0u); /* 0x046EDA */
    r->d[0] = 0u; /* 0x046EDE */
    wr32(m, a4 + 0x1CCu, r->d[0]); /* 0x046EE0 */
    wr32(m, a4 + 0x1D0u, r->d[0]); /* 0x046EE4 */
    wr32(m, a4 + 0x1D4u, r->d[0]); /* 0x046EE8 */
    wr32(m, a4 + 0x1D8u, r->d[0]); /* 0x046EEC */
    wr32(m, a4 + 0x2D4u, 0x1000u); /* 0x046EF0 */
    r->a[7] += 4u; /* 0x046EF8 */
    return 0;
}
