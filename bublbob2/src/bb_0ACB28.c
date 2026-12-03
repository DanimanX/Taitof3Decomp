/* ROM 0x0ACB28: item state 0x0F: if +0x25 bit 3 is set and +2 bit 7 is clear,
 * step animation via 0x0431AE; otherwise clear +0x25 bit 3, set +2 bit 6, and
 * switch state +0x24 to 0x11. */
#include "bb_auto.h"

int Bb_0ACB28(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd8(m, a4 + 0x25u) & 0x08u) {          /* 0x0ACB28 */
        if (!(rd8(m, a4 + 2u) & 0x80u)) {      /* 0x0ACB30 */
            r->a[7] -= 4u; wr32(m, r->a[7], a4); /* 0x0ACB4C pea (a4) */
            push_long(m, r, 0x000ACB54u);      /* 0x0ACB4E jsr 0x0431AE */
            if (Bb_0431AE(m, r) < 0)
                return -1;
            r->a[7] += 4u;                     /* 0x0ACB54 */
            r->a[7] += 4u;                     /* 0x0ACB58 rts */
            return 0;
        }
        wr8(m, a4 + 0x25u, (uint8_t)(rd8(m, a4 + 0x25u) & ~0x08u)); /* 0x0ACB38 */
    }
    wr8(m, a4 + 2u, (uint8_t)(rd8(m, a4 + 2u) | 0x40u)); /* 0x0ACB3E */
    wr8(m, a4 + 0x24u, 0x11u);                 /* 0x0ACB44 */
    r->a[7] += 4u;                             /* 0x0ACB4A rts */
    return 0;
}
