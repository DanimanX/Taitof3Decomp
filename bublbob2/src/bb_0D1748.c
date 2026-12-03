/* ROM 0x0D1748: if object A6 has bit 4 of +3 set, flag target A0 +0x6F = 4,
 * decrement boss HP A5+0x6F0C and A0+0x60, and clear bit 4 of A6+3; clears D0. */
#include "bb_auto.h"

int Bb_0D1748(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], a0 = r->a[0];

    r->d[0] = 0u;                              /* 0x0D1748 moveq #0,d0 */
    if (rd8(m, a6 + 3u) & 0x10u) {             /* 0x0D174A-0x0D1750 btst #4,3(a6) ; beq */
        wr8(m, a0 + 0x6Fu, 4u);                /* 0x0D1752 move.b #4,$6f(a0) */
        wr16(m, a5 + 0x6F0Cu, (uint16_t)(rd16(m, a5 + 0x6F0Cu) - 1u)); /* 0x0D1758 */
        wr16(m, a0 + 0x60u, (uint16_t)(rd16(m, a0 + 0x60u) - 1u));     /* 0x0D175C */
        wr8(m, a6 + 3u, (uint8_t)(rd8(m, a6 + 3u) & ~0x10u));          /* 0x0D1760 */
    }
    r->a[7] += 4u;                             /* 0x0D1766 rts */
    return 0;
}
