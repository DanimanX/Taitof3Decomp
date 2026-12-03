/* ROM 0x0C48B0: if bit 7 of +2(A6) is set, clear (A6), then step animation via 0x0431AE(A6). */
#include "bb_auto.h"

int Bb_0C48B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 2u) & 0x80u) {             /* 0x0C48B0-0x0C48B6 */
        wr32(m, a6, 0u);                       /* 0x0C48B8 */
    }
    push_long(m, r, a6);                       /* 0x0C48BA */
    push_long(m, r, 0x000C48C2u);              /* 0x0C48BC jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0C48C2 */
    r->a[7] += 4u;                             /* 0x0C48C6 rts */
    return 0;
}
