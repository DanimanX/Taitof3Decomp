/* ROM 0x08A62A: clear the 8-entry task handler table at A5-0x03D6 and active bitmask at A5-0x03EA. */
#include "pb_auto.h"

int Pb_08A62A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 12u;                             /* 0x08A62A movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = a5 - 0x03D6u;                              /* 0x08A62E lea.l -$3d6(a5), a0 */
    d0 = 7u;                                        /* 0x08A632..0x08A634 moveq #$0, d1 ; move.w #$7, d0 */
    do {                                            /* 0x08A638..0x08A63A move.l d1, (a0)+ ; dbra d0, $8a638 */
        wr32(m, a0, 0u);
        a0 += 4u;
    } while (d0-- != 0u);
    wr32(m, a5 - 0x03EAu, 0u);                      /* 0x08A63E move.l d1, -$3ea(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A642 movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x08A646 rts */
    return 0;
}
