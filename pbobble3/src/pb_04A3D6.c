/* ROM 0x04A3D6: clear the 8-entry table at A5-0x044A and the long at A5-0x045E. */
#include "pb_auto.h"

int Pb_04A3D6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp - 12u;                             /* 0x04A3D6 movem.l d0-d1/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    a0 = a5 - 0x044Au;                              /* 0x04A3DA lea.l -$44a(a5), a0 */
    d0 = 7u;                                        /* 0x04A3DE..0x04A3E0 moveq #$0, d1 ; move.w #$7, d0 */
    do {                                            /* 0x04A3E4..0x04A3E6 move.l d1, (a0)+ ; dbra d0, $4a3e4 */
        wr32(m, a0, 0u);
        a0 += 4u;
    } while (d0-- != 0u);
    wr32(m, a5 - 0x045Eu, 0u);                      /* 0x04A3EA move.l d1, -$45e(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x04A3EE movem.l (a7)+, d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x04A3F2 rts */
    return 0;
}
