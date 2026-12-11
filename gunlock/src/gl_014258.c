/* ROM 0x014258: set flag at A5-0x5CD0, call 0x009DFC, and set state pointer (A4) to 0x01426A. */
#include "gl_auto.h"

int Gl_014258(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] - 0x5CD0u, 0xFFu);               /* 0x014258 st.b -$5cd0(a5) */
    push_long(m, r, 0x00014262u);                   /* 0x01425C jsr $9dfc.l */
    if (Gl_009DFC(m, r) < 0)
        return -1;
    wr32(m, r->a[4], 0x0001426Au);                  /* 0x014262 move.l #$1426a, (a4) */
    r->a[7] += 4u;                                  /* 0x014268 rts */
    return 0;
}
