/* ROM 0x0AFD58: remove all active bubbles and decrement the active count for each. */
#include "bb_auto.h"

int Bb_0AFD58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t count = r->a[5] + 0x35Au;
    push_movem(m, r, 0x0480u);                 /* 0x0AFD58 movem.l d7/a2 */
    uint32_t bubble = 0x401948u;               /* 0x0AFD5C */
    for (unsigned i = 0; i < 24; ++i, bubble += 0x40u) { /* 0x0AFD62, 0x0AFD72-0x0AFD78 */
        if (rd8(m, bubble) & 0x80u) {          /* 0x0AFD66-0x0AFD6A */
            wr32(m, bubble, 0u);               /* 0x0AFD6C */
            wr16(m, count, (uint16_t)(rd16(m, count) - 1u)); /* 0x0AFD6E */
        }
    }
    r->a[7] += 12u;                            /* 0x0AFD7C-0x0AFD80 */
    return 0;
}
