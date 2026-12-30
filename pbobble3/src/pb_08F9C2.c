/* ROM 0x08F9C2: set game-over script finished flag A5+0x2FE0 and clear timer A5+0x2FDA. */
#include "pb_auto.h"

int Pb_08F9C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr8(m, a5 + 0x2FE0u, 0xFFu);                    /* 0x08F9C2 st.b $2fe0(a5) */
    wr16(m, a5 + 0x2FDAu, 0u);                      /* 0x08F9C6 clr.w $2fda(a5) */
    r->a[7] += 4u;                                  /* 0x08F9CA rts */
    return 0;
}
