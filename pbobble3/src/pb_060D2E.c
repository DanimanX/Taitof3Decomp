/* ROM 0x060D2E: clear the first word of all 32 6-byte entries starting at 0x416180. */
#include "pb_auto.h"

int Pb_060D2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t i;

    r->a[7] -= 8u;                                  /* 0x060D2E movem.l d0/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    for (i = 0u; i < 0x20u; i++) {                  /* 0x060D32..0x060D40 clear 32 words stride 6 */
        wr16(m, 0x00416180u + i * 6u, 0u);
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x060D44 movem.l (a7)+, d0/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x060D48 rts */
    return 0;
}
