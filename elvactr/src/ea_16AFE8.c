/* ROM 0x16AFE8: set bit 4 of A4+0x5E, write 0xFFD4 to A4+0xF0, increment A5+0x4E02 */
#include "ea_auto.h"

int Ea_16AFE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x5Eu, rd16(m, a4 + 0x5Eu) | 0x10u); /* 0x16AFE8 bfset */
    wr16(m, a4 + 0xF0u, 0xFFD4u);                      /* 0x16AFEE move.w */
    wr16(m, a5 + 0x4E02u, rd16(m, a5 + 0x4E02u) + 1); /* 0x16AFF4 addq.w */

    r->a[7] = sp + 4u;                                 /* 0x16AFF8 rts */
    return 0;
}
