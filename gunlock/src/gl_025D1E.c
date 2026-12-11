/* ROM 0x025D1E: reset both player scroll/position structures and yield via 0x025C58. */
#include "gl_auto.h"

int Gl_025D1E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = 0u;                                       /* 0x025D1E moveq */
    r->d[1] = 0xFFFFC000u;                              /* 0x025D20 move.l */
    wr32(m, a5 - 0x34E4u, r->d[0]);                     /* 0x025D26 move.l */
    wr32(m, a5 - 0x34E0u, r->d[1]);                     /* 0x025D2A move.l */
    wr32(m, a5 - 0x34DCu, r->d[0]);                     /* 0x025D2E move.l */
    wr16(m, a5 - 0x34C8u, (uint16_t)r->d[0]);           /* 0x025D32 move.w */
    wr16(m, a5 - 0x34C6u, 0xFFC0u);                     /* 0x025D36 move.w */
    wr32(m, a5 - 0x33E4u, r->d[0]);                     /* 0x025D3C move.l */
    wr32(m, a5 - 0x33E0u, r->d[1]);                     /* 0x025D40 move.l */
    wr32(m, a5 - 0x33DCu, r->d[0]);                     /* 0x025D44 move.l */
    wr16(m, a5 - 0x33C8u, (uint16_t)r->d[0]);           /* 0x025D48 move.w */
    wr16(m, a5 - 0x33C6u, 0xFFC0u);                     /* 0x025D4C move.w */

    /* 0x025D52 bra.b 0x25D86 -> 0x025D86 bra.w 0x25C58 */
    push_word(m, r, 1u);                                /* 0x025C58 move.w */
    push_long(m, r, 0x025C62u);                         /* 0x025C5C jsr */
    return Gl_0014F2(m, r);
}
