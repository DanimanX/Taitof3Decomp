/* ROM 0x087E18: reset the firing state and clear its launch request. */
#include "gl_auto.h"

int Gl_087E18(const f3mem_t *m, f3regs_t *r)
{
    wr32(m, r->a[4] + 0xA0u, 0x087E24u); /* 0x087E18 */
    wr8(m, r->a[4] + 0x64u, 0u);         /* 0x087E20 */
    /* 0x087E24 0x087E28: the request just cleared by initialization is zero. */
    r->a[7] += 4u;                        /* 0x087E2A */
    return 0;
}
