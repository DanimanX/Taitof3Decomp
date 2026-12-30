/* ROM 0x001108: TRAP #5 handler; save task context, clear top two bits of status word at *(A5-0x29B0), and tail-branch to scheduler 0x001404. */
#include "pb_auto.h"

int Pb_001108(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t save_sp = sp - 60u;
    uint32_t a6, a4;
    uint16_t d0w;
    uint32_t i;

    r->sr |= 0x0700u;                               /* 0x001108 ori.w #$700, sr */

    r->a[7] = save_sp;                              /* 0x00110C movem.l d0-d7/a0-a6, -(a7) */
    for (i = 0u; i < 8u; i++) {
        wr32(m, save_sp + i * 4u, r->d[i]);
    }
    for (i = 0u; i < 7u; i++) {
        wr32(m, save_sp + 32u + i * 4u, r->a[i]);
    }

    a6 = rd32(m, a5 - 0x29B4u);                     /* 0x001110 movea.l -$29b4(a5), a6 */
    r->a[6] = a6;
    wr32(m, a6, save_sp);                           /* 0x001114 move.l a7, (a6) */

    a4 = rd32(m, a5 - 0x29B0u);                     /* 0x001116 movea.l -$29b0(a5), a4 */
    r->a[4] = a4;
    d0w = rd16(m, a4) & 0x3FFFu;                    /* 0x00111A..0x00111C move.w (a4), d0 ; andi.w #$3fff, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a4, d0w);                               /* 0x001120 move.w d0, (a4) */

    return Pb_001404(m, r);                         /* 0x001122 bra.w $1404 */
}
