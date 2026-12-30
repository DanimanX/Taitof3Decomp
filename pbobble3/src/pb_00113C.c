/* ROM 0x00113C: TRAP #7 handler; save task context, mark current task blocked (bit 30) with word arg at SP+10 (A7+0x46), and tail-branch to scheduler 0x001404. */
#include "pb_auto.h"

int Pb_00113C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a6, a4, d0;
    uint32_t i;

    r->sr |= 0x0700u;                               /* 0x00113C ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x001140 movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    a6 = rd32(m, a5 - 0x29B4u);                     /* 0x001144 movea.l -$29b4(a5), a6 */
    r->a[6] = a6;
    wr32(m, a6, save_sp);                           /* 0x001148 move.l a7, (a6) */

    d0 = set_word(r->d[0], rd16(m, a5 - 0x29BAu));  /* 0x00114A move.w -$29ba(a5), d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x00114E swap d0 */
    d0 = set_word(d0, rd16(m, save_sp + 0x46u));    /* 0x001150 move.w $46(a7), d0 */
    d0 |= 0x40000000u;                              /* 0x001154 bset #$1e, d0 */
    r->d[0] = d0;

    a4 = rd32(m, a5 - 0x29B0u);                     /* 0x001158 movea.l -$29b0(a5), a4 */
    r->a[4] = a4;
    wr32(m, a4, d0);                                /* 0x00115C move.l d0, (a4) */

    return Pb_001404(m, r);                         /* 0x00115E bra.w $1404 */
}
