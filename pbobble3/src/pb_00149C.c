/* ROM 0x00149C: initialize idle task slot A5-0x2A00, unmask interrupts, and run one iteration of the idle RNG loop (0x0014AA..0x0014B0). */
#include "pb_auto.h"

int Pb_00149C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = a5 - 0x2A00u;                     /* 0x00149C lea.l -$2a00(a5), a6 */
    int rc;

    wr32(m, a6, r->a[7]);                           /* 0x0014A0 move.l a7, (a6) */
    wr32(m, a5 - 0x29B4u, a6);                      /* 0x0014A2 move.l a6, -$29b4(a5) */
    r->a[6] = a6;
    r->sr &= 0xF0FFu;                               /* 0x0014A6 andi.w #$f0ff, sr */

    push_long(m, r, 0x000014B0u);                   /* 0x0014AA jsr $159a.l */
    if ((rc = Pb_00159A(m, r)) < 0) {
        return rc;
    }

    /* 0x0014B0 bra.b $14aa: infinite idle loop (capture exits at 0x0014B0) */
    return 0;
}
