/* ROM 0x04799E: Initialize the left-moving component and its velocity. */
#include "gl_auto.h"

int Gl_04799E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x94u, 0x47A70u); /* 0x04799E */
    wr16(m, a4 + 0x90u, 0x1u); /* 0x0479A6 */
    wr16(m, a4 + 0x92u, 0x21Bu); /* 0x0479AC */
    wr16(m, a4 + 0x98u, 0xFFFFu); /* 0x0479B2 */
    r->d[0] = 0u; /* 0x0479B8 */
    wr32(m, a4 + 0xA8u, r->d[0]); /* 0x0479BA */
    wr32(m, a4 + 0xACu, r->d[0]); /* 0x0479BE */
    wr32(m, a4 + 0xB0u, r->d[0]); /* 0x0479C2 */
    wr32(m, a4 + 0xB4u, 0xFFFFE000u); /* 0x0479C6 */
    wr32(m, a4 + 0xB8u, 0u); /* 0x0479CE */
    wr32(m, a4 + 0xBCu, 0x800u); /* 0x0479D6 */
    r->a[7] += 4u; /* 0x0479DE */
    return 0;
}
