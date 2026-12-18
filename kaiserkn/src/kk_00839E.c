/* ROM 0x00839E: clamp upper nibble of (A0) to D0 & 0xF0 if < (D1 & 0xF0), and clear (A0) unless (-1(A0) & 0xF) == 1. */
#include "kk_auto.h"

int Kk_00839E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint8_t d0b = (uint8_t)(r->d[0] & 0xF0u);                      /* 0x00839E andi.b #$f0,d0 */
    uint8_t d1b = (uint8_t)(r->d[1] & 0xF0u);                      /* 0x0083A2 andi.b #$f0,d1 */

    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    if (d0b < d1b) {                                               /* 0x0083A6..0x0083A8 cmp.b d1,d0 ; bcc.b $83b0 */
        uint8_t v = (uint8_t)((rd8(m, a0) & 0x0Fu) | d0b);         /* 0x0083AA..0x0083AE andi.b #$f,(a0) ; or.b d0,(a0) */
        wr8(m, a0, v);
    }

    d0b = (uint8_t)(rd8(m, a0 - 1u) & 0x0Fu);                      /* 0x0083B0..0x0083B4 move.b -$1(a0),d0 ; andi.b #$f,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
    if (d0b != 1u) {                                               /* 0x0083B8..0x0083BC cmpi.b #$1,d0 ; beq.b $83c0 */
        wr8(m, a0, 0u);                                            /* 0x0083BE clr.b (a0) */
    }

    r->a[7] += 4u;                                                 /* 0x0083C0 rts */
    return 0;
}
