/* ROM 0x0010C0: TRAP #4 handler; save task context, mark task sleeping for word arg at SP+10 (A7+0x46), clear reload PC, and tail-branch to scheduler 0x001404. */
#include "pb_auto.h"

int Pb_0010C0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a6, a4, d0;
    uint16_t d1w, d0w;
    uint32_t i;

    r->sr |= 0x0700u;                               /* 0x0010C0 ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x0010C4 movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    a6 = rd32(m, a5 - 0x29B4u);                     /* 0x0010C8 movea.l -$29b4(a5), a6 */
    r->a[6] = a6;
    wr32(m, a6, save_sp);                           /* 0x0010CC move.l a7, (a6) */

    d1w = rd16(m, a5 - 0x29BAu);                    /* 0x0010CE move.w -$29ba(a5), d1 */
    d0w = (uint16_t)(d1w | 0xA000u);                /* 0x0010D2..0x0010D4 move.w d1, d0 ; ori.w #$a000, d0 */
    d0 = (r->d[0] & 0xFFFF0000u) | d0w;
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x0010D8 swap d0 */
    d0 = set_word(d0, rd16(m, save_sp + 0x46u));    /* 0x0010DA move.w $46(a7), d0 */
    r->d[0] = d0;

    a4 = rd32(m, a5 - 0x29B0u);                     /* 0x0010DE movea.l -$29b0(a5), a4 */
    wr32(m, a4, d0);                                /* 0x0010E2 move.l d0, (a4) */

    a4 = a5 - 0x296Cu;                              /* 0x0010E4 lea.l -$296c(a5), a4 */
    r->a[4] = a4;
    d1w = (uint16_t)(d1w << 2);                     /* 0x0010E8 asl.w #$2, d1 */
    r->d[1] = set_word(r->d[1], d1w);
    wr32(m, a4 + (uint32_t)(int32_t)(int16_t)d1w, 0u); /* 0x0010EA clr.l (a4, d1.w) */

    return Pb_001404(m, r);                         /* 0x0010EE bra.w $1404 */
}
