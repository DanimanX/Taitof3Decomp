/* ROM 0x0A5DD4: clear 48 bytes (12 longs) at 0x0041CF70..0x0041CF9F. */
#include "pb_auto.h"

int Pb_0A5DD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0w;

    r->a[7] = sp - 8u;                              /* 0x0A5DD4 movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    a0 = 0x0041CF70u;                               /* 0x0A5DD8 lea.l $41cf70.l, a0 */
    d0w = 2u;                                       /* 0x0A5DDE move.w #$2, d0 */
    do {                                            /* 0x0A5DE2..0x0A5DEA clr.l (a0)+ x4 ; dbra d0 */
        wr32(m, a0 + 0u, 0u);
        wr32(m, a0 + 4u, 0u);
        wr32(m, a0 + 8u, 0u);
        wr32(m, a0 + 12u, 0u);
        a0 += 16u;
    } while (d0w-- != 0u);

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x0A5DEE movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp + 4u;                              /* 0x0A5DF2 rts */
    return 0;
}
