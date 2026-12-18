/* ROM 0x04E456: advance PRNG seed at A5+0x5E9A and return it in D0. */
#include "kk_auto.h"

int Kk_04E456(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = rd32(m, r->a[5] + 0x5E9Au);                      /* 0x04E456 move.l $5e9a(a5),d0 */
    uint32_t q = d0 / 0x1357u;                                     /* 0x04E45A divu.w #$1357,d0 */

    if (q <= 0xFFFFu) {
        uint32_t rem = d0 % 0x1357u;
        d0 = (rem << 16) | q;
    }
    d0 = (d0 >> 7) | (d0 << 25);                                   /* 0x04E45E ror.l #$7,d0 */
    d0 += 0xFDB97531u;                                             /* 0x04E460 addi.l #$fdb97531,d0 */
    d0 *= 0x3579u;                                                 /* 0x04E466 mulu.l #$3579,d0 */
    d0 = (d0 >> 7) | (d0 << 25);                                   /* 0x04E46E ror.l #$7,d0 */
    wr32(m, r->a[5] + 0x5E9Au, d0);                                /* 0x04E470 move.l d0,$5e9a(a5) */
    r->d[0] = d0;
    r->a[7] += 4u;                                                 /* 0x04E474 rts */
    return 0;
}
