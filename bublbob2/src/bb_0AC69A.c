/* ROM 0x0AC69A: step animation of object A4 via 0x0431AE; when finished
 * (bit 7 of +2 set), switch state +0x24 to 5. */
#include "bb_auto.h"

int Bb_0AC69A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    r->a[7] -= 4u; wr32(m, r->a[7], a4);       /* 0x0AC69A pea (a4) */
    push_long(m, r, 0x000AC6A2u);              /* 0x0AC69C jsr 0x0431AE */
    if (Bb_0431AE(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0AC6A2 lea 4(a7),a7 */
    if (rd8(m, a4 + 2u) & 0x80u)               /* 0x0AC6A6 btst #7,$2(a4) ; beq */
        wr8(m, a4 + 0x24u, 5u);                /* 0x0AC6AE */
    r->a[7] += 4u;                             /* 0x0AC6B4 rts */
    return 0;
}
