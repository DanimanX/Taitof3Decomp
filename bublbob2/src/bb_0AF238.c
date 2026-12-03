/* ROM 0x0AF238: dispatch to the pickup handler at 0x0AEA9E. */
#include "bb_auto.h"

/* ROM 0x0AEA9E: set the flag at A5+0x6A64 and clear the pickup. */
static int pickup_flag(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6A64u, 0xFFu);         /* 0x0AEA9E st.b */
    wr32(m, r->a[4], 0u);                     /* 0x0AEAA2 clr.l */
    r->a[7] += 4u;                            /* 0x0AEAA4 rts */
    return 0;
}

int Bb_0AF238(const f3mem_t *m, f3regs_t *r)
{
    return pickup_flag(m, r);                 /* 0x0AF238 bra.w 0x0AEA9E */
}
