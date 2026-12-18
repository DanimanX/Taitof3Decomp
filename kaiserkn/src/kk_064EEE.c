/* ROM 0x064EEE: upload 32-entry palette at index D0.w*16 from A0 via Kk_0027FA, preserving D0-D1/A0. */
#include "kk_auto.h"

int Kk_064EEE(const f3mem_t *m, f3regs_t *r)
{
    uint16_t lo;

    r->a[7] -= 12u;                                                /* 0x064EEE movem.l d0-d1/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    lo = (uint16_t)r->d[0];                                        /* 0x064EF2 rol.w #$4,d0 */
    lo = (uint16_t)((lo << 4) | (lo >> 12));
    r->d[0] = ((uint32_t)lo << 16) | 0x001Fu;                      /* 0x064EF4..0x064EF6 swap d0 ; move.w #$1f,d0 */

    push_long(m, r, 0x00064F00u);                                  /* 0x064EFA jsr $27fa.l */
    if (Kk_0027FA(m, r) < 0) {
        return -1;
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                               /* 0x064F00 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                                 /* 0x064F04 rts */
    return 0;
}
