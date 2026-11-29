/* ROM 0x0CBC30: set flag at A5+0x1C36, call 0xCBC96, increment counter at A5+0x1C46, and set pointer at A5+0x1C42 */
#include "ea_auto.h"

int Ea_0CBC30(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];

    wr8(m, a5 + 0x1C36u, 0xFFu);                    /* 0x0CBC30 st.b $1c36(a5) */
    push_long(m, r, 0x0CBC38u);                     /* 0x0CBC34 bsr.w $cbc96 */
    Ea_0CBC96(m, r);                                /* 0x0CBC34 */
    wr16(m, a5 + 0x1C46u, (uint16_t)(rd16(m, a5 + 0x1C46u) + 1)); /* 0x0CBC38 addq.w #$1, $1c46(a5) */
    wr32(m, a5 + 0x1C42u, 0x0CBC46u);               /* 0x0CBC3C move.l #$cbc46, $1c42(a5) */
    r->a[7] = sp + 4u;                              /* 0x0CBC44 rts */
    return 0;
}
