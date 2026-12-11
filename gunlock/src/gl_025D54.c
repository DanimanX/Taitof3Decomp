/* ROM 0x025D54: copy P1 scroll/position fields to P2 and yield via 0x025C58. */
#include "gl_auto.h"

int Gl_025D54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x33E4u, rd32(m, a5 - 0x34E4u));       /* 0x025D54 move.l */
    wr32(m, a5 - 0x33E0u, rd32(m, a5 - 0x34E0u));       /* 0x025D5A move.l */
    wr32(m, a5 - 0x33DCu, rd32(m, a5 - 0x34DCu));       /* 0x025D60 move.l */
    wr32(m, a5 - 0x33C8u, rd32(m, a5 - 0x34C8u));       /* 0x025D66 move.l */

    /* 0x025D6C bra.b 0x25D86 -> 0x025D86 bra.w 0x25C58 */
    push_word(m, r, 1u);                                /* 0x025C58 move.w */
    push_long(m, r, 0x025C62u);                         /* 0x025C5C jsr */
    return Gl_0014F2(m, r);
}
