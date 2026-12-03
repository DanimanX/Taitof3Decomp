/* ROM 0x0AFD2E: set the state byte to 5 in every active bubble. */
#include "bb_auto.h"

int Bb_0AFD2E(const f3mem_t *m, f3regs_t *r)
{
    push_movem(m, r, 0x0480u);                 /* 0x0AFD2E movem.l d7/a2 */
    uint32_t bubble = 0x401948u;               /* 0x0AFD32 */
    for (unsigned i = 0; i < 24; ++i, bubble += 0x40u) { /* 0x0AFD38, 0x0AFD48-0x0AFD4E */
        if (rd8(m, bubble) & 0x80u)            /* 0x0AFD3C-0x0AFD40 */
            wr8(m, bubble + 0x2Bu, 5u);        /* 0x0AFD42 */
    }
    r->a[7] += 12u;                            /* 0x0AFD52-0x0AFD56 */
    return 0;
}
