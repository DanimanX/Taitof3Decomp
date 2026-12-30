/* ROM 0x080A44: tail wrapper calling 0x0029D0 to swap sprite buffers. */
#include "pb_auto.h"

/* ROM 0x0029D0: clear sprite write index A5-0x2362 and swap/flip sprite lists via Pb_0029DE and Pb_002A14. */
static int fn_0029D0(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[5] - 0x2362u, 0u);                 /* 0x0029D0 clr.w -$2362(a5) */

    push_long(m, r, 0x000029D8u);                   /* 0x0029D4 bsr.w $29de */
    if (Pb_0029DE(m, r) < 0)
        return -1;

    push_long(m, r, 0x000029DCu);                   /* 0x0029D8 bsr.w $2a14 */
    if (Pb_002A14(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x0029DC rts */
    return 0;
}

int Pb_080A44(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00080A4Au);                   /* 0x080A44 jsr $29d0.l */
    if (fn_0029D0(m, r) < 0)
        return -1;

    r->a[7] += 4u;                                  /* 0x080A4A rts */
    return 0;
}
