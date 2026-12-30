/* ROM 0x000FD8: TRAP #3 handler; mask interrupts, clear current task bit D1 in active mask A5-0x29B8, and tail-branch to scheduler 0x001404. */
#include "pb_auto.h"

int Pb_000FD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0;
    uint16_t d1w;

    r->sr |= 0x0700u;                               /* 0x000FD8 ori.w #$700, sr */
    d0 = rd32(m, a5 - 0x29B8u);                     /* 0x000FDC move.l -$29b8(a5), d0 */
    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x000FE0 move.w -$29ba(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);

    if (d1w == 0u) {                                /* 0x000FE4 beq.b $fe4 */
        /* 0x000FE4 (no capture reaches it yet, not counted) */
        return -1;
    }

    d0 &= ~(1u << (d1w & 31u));                     /* 0x000FE6 bclr d1, d0 */
    r->d[0] = d0;
    wr32(m, a5 - 0x29B8u, d0);                      /* 0x000FE8 move.l d0, -$29b8(a5) */

    return Pb_001404(m, r);                         /* 0x000FEC bra.w $1404 */
}
