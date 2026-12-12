/* ROM 0x0A8E6C: Update the screen twice around a 60-tick task delay. */
#include "gl_auto.h"

int Gl_0A8E6C(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x292au, 32); /* 0x0A8E6C */
    push_long(m, r, 0x0A8E78u); /* 0x0A8E72 */
    if (Gl_02E3AC(m, r)) return -1;
    push_word(m, r, 60); /* 0x0A8E78 */
    push_long(m, r, 0x0A8E82u); /* 0x0A8E7C */
    if (Gl_0014F2(m, r)) return -1;
    if (r->pc != 0x0A8E82u) return 0; /* Control passed to the scheduler. */
    r->a[7] += 2u; /* 0x0A8E82 */
    wr16(m, r->a[5] - 0x292au, 1000); /* 0x0A8E84 */
    push_long(m, r, 0x0A8E90u); /* 0x0A8E8A */
    if (Gl_02E3AC(m, r)) return -1;
    wr32(m, 0x4000c4u, 0x1000000u); /* 0x0A8E90 */
    wr32(m, 0x4000c0u, 0xb00000u); /* 0x0A8E9A */
    r->a[7] += 4u; /* 0x0A8EA4 */
    return 0;
}
