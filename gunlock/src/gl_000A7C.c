/* ROM 0x000A7C: reset entry segment ending at the jump to 0x000400. */
#include "gl_auto.h"

int Gl_000A7C(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000A7C RESET and 0x000A80 MOVEC to CACR have no fields in f3regs_t. */
    (void)m;
    r->d[0] = 0;            /* 0x000A7E */
    r->sr = 0x2700u;        /* 0x000A84 */
    r->a[7] = 0x41FFFCu;    /* 0x000A88 */
    r->a[0] = 0x000400u;    /* 0x000A8E */
    r->pc = r->a[0];        /* 0x000A94 */
    return 0;
}
