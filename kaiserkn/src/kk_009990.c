/* ROM 0x009990: set the byte at A5-0x7EA0 to 0xFF and return. */
#include "kk_auto.h"

int Kk_009990(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x7EA0u, 0xFFu);              /* 0x009990 st.b -$7ea0(a5) */
    r->a[7] += 4u;                                 /* 0x009994 rts */
    return 0;
}
