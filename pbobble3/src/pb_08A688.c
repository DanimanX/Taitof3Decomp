/* ROM 0x08A688: clear active task bit D0 (or current slot A5-0x03E6 if D0.w < 0) in A5-0x03EA. */
#include "pb_auto.h"

int Pb_08A688(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t bit = (uint16_t)r->d[0];
    uint32_t d1;

    r->a[7] -= 8u;                                  /* 0x08A688 movem.l d0-d1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);

    if ((int16_t)bit < 0) {                         /* 0x08A68C..0x08A68E tst.w d0 ; bpl.b */
        bit = rd16(m, a5 - 0x03E6u);                /* 0x08A690 move.w -$3e6(a5), d0 */
    }
    d1 = rd32(m, a5 - 0x03EAu);                     /* 0x08A694 move.l -$3ea(a5), d1 */
    d1 &= ~(1u << (bit & 31u));                     /* 0x08A698 bclr d0, d1 */
    wr32(m, a5 - 0x03EAu, d1);                      /* 0x08A69A move.l d1, -$3ea(a5) */

    r->d[0] = rd32(m, r->a[7] + 0u);                /* 0x08A69E movem.l (a7)+, d0-d1 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A6A2 rts */
    return 0;
}
