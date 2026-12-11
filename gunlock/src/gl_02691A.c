/* ROM 0x02691A: clear the "count done" flag byte at A4+0xD0 and jump into
 * the shared tail at 0x2692A (within 0x0026920), which clears the word
 * counters at A4+0x82 and A4+0x9A and returns. */
#include "gl_auto.h"

int Gl_02691A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr8(m, a4 + 0xD0u, 0u);                         /* 0x02691A sf.b $d0(a4) */
    /* 0x02691E bra.b $2692a (inside 0x0026920, not a separate function) */
    wr16(m, a4 + 0x82u, 0u);                        /* 0x02692A clr.w $82(a4) */
    wr16(m, a4 + 0x9Au, 0u);                        /* 0x02692E clr.w $9a(a4) */
    /* 0x026932 bra.b $2693c */
    r->a[7] += 4u;                                  /* 0x02693C rts */
    return 0;
}
