/* ROM 0x08A648: register task handler A0 in slot D0.w of table A5-0x03D6 and set active bit D0 in A5-0x03EA. */
#include "pb_auto.h"

int Pb_08A648(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a1 = a5 - 0x03D6u;                     /* 0x08A64C lea.l -$3d6(a5), a1 */
    int32_t idx = (int32_t)(int16_t)(uint16_t)r->d[0];
    uint32_t d1;

    r->a[7] -= 8u;                                  /* 0x08A648 movem.l d1/a1, -(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->a[1]);

    wr32(m, a1 + (uint32_t)(idx * 4), r->a[0]);     /* 0x08A650 move.l a0, (a1, d0.w * 4) */
    d1 = rd32(m, a5 - 0x03EAu);                     /* 0x08A654 move.l -$3ea(a5), d1 */
    d1 |= (1u << (r->d[0] & 31u));                  /* 0x08A658 bset d0, d1 */
    wr32(m, a5 - 0x03EAu, d1);                      /* 0x08A65A move.l d1, -$3ea(a5) */

    r->d[1] = rd32(m, r->a[7] + 0u);                /* 0x08A65E movem.l (a7)+, d1/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                  /* 0x08A662 rts */
    return 0;
}
