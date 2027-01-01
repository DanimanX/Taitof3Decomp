/* ROM 0x0B35F6: read cell byte +2 at slot A1 - ((*(0x41F828) - 1) << 4) into D1.b. */
#include "pb_auto.h"

int Pb_0B35F6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                              /* 0x0B35F6 movea.l a1, a2 */
    uint16_t d1w = (uint16_t)rd8(m, 0x0041F828u);       /* 0x0B35F8..0x0B35FA moveq #$0, d1 ; move.b $41f828.l, d1 */

    d1w = (uint16_t)(d1w - 1u);                         /* 0x0B3600 subq.w #$1, d1 */
    d1w = (uint16_t)(d1w << 4);                         /* 0x0B3602 lsl.w #$4, d1 */
    a2 -= (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B3604 suba.w d1, a2 */
                                                        /* 0x0B3606 bra.b $b3656 */
    r->a[2] = a2;
    r->d[1] = (uint32_t)(d1w & 0xFF00u) | rd8(m, a2 + 2u); /* 0x0B3656 move.b $2(a2), d1 */
    r->a[7] += 4u;                                      /* 0x0B365A rts */
    return 0;
}
