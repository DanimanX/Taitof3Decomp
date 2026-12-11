/* ROM 0x047BC4: Initialize the right-moving component and its velocity. */
#include "gl_auto.h"

int Gl_047BC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0xC4u, 0x47C96u); /* 0x047BC4 */
    wr16(m, a4 + 0xC0u, 0x1u); /* 0x047BCC */
    wr16(m, a4 + 0xC2u, 0x21Bu); /* 0x047BD2 */
    wr16(m, a4 + 0xC8u, 0xFFFFu); /* 0x047BD8 */
    r->d[0] = 0u; /* 0x047BDE */
    wr32(m, a4 + 0xD8u, r->d[0]); /* 0x047BE0 */
    wr32(m, a4 + 0xDCu, r->d[0]); /* 0x047BE4 */
    wr32(m, a4 + 0xE0u, r->d[0]); /* 0x047BE8 */
    wr32(m, a4 + 0xE4u, 0x2000u); /* 0x047BEC */
    wr32(m, a4 + 0xE8u, 0u); /* 0x047BF4 */
    wr32(m, a4 + 0xECu, 0x800u); /* 0x047BFC */
    r->a[7] += 4u; /* 0x047C04 */
    return 0;
}
