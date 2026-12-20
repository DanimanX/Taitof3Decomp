/* ROM 0x0447F6: decrement byte at A2+0x15 and return via 0x044786. */
#include "kk_auto.h"

int Kk_0447F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr8(m, a2 + 0x15u, (uint8_t)(rd8(m, a2 + 0x15u) - 1u));        /* 0x0447F6 subq.b #$1, $15(a2) */
    r->a[7] += 4u;                                                 /* 0x0447FA bra.b $44786 -> rts */
    return 0;
}
