/* ROM 0x0039E0: clear 58 longs at A0 (copied from A4) */
#include "ea_auto.h"

int Ea_0039E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->a[0] = r->a[4];                                /* 0x0039E0 movea.l a4, a0 */
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x39u;        /* 0x0039E2 move.w #$39, d2 */
    r->d[1] = 0u;                                     /* 0x0039E6 moveq #$0, d1 */

    for (int i = 0; i < 58; i++) {                    /* 0x0039E8..0039EE dbra loop */
        wr32(m, r->a[0], 0u);
        r->a[0] += 4u;
    }
    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;                               /* 0x0039EE dbra final value */

    r->a[7] = sp + 4u;                                /* the rts pops the caller's PC */
    return 0;
}
