/* ROM 0x08A480: clear the 128-entry object function pointer table at A5+0x0A10 and reset cursor A5+0x2416. */
#include "pb_auto.h"

int Pb_08A480(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t i;

    r->a[7] -= 8u;                                  /* 0x08A480 movem.l d7/a0, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[7]);
    wr32(m, r->a[7] + 4u, r->a[0]);

    for (i = 0u; i < 0x80u; i++) {                  /* 0x08A484..0x08A48E clear 128 longs at A5+0xA10 */
        wr32(m, a5 + 0x0A10u + i * 4u, 0u);
    }
    wr16(m, a5 + 0x2416u, 0u);                      /* 0x08A492 clr.w $2416(a5) */

    r->d[7] = rd32(m, r->a[7] + 0u);                /* 0x08A496 movem.l (a7)+, d7/a0 */
    r->a[0] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A49A rts */
    return 0;
}
