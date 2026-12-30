/* ROM 0x0B3724: read cell byte +2 at slot A1 + (rd8(0x41F828) << 4) (1 row down) into D1.b. */
#include "pb_auto.h"

int Pb_0B3724(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                              /* 0x0B3724 movea.l a1, a2 */
    uint32_t d1 = (uint32_t)rd8(m, 0x0041F828u);        /* 0x0B3726..0x0B3728 moveq #$0, d1 ; move.b $41f828.l, d1 */
    uint16_t d1w = (uint16_t)(d1 << 4);                 /* 0x0B372E lsl.w #$4, d1 */

    a2 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B3730 adda.w d1, a2 */
                                                        /* 0x0B3732 bra.b $b3756 */
    r->d[1] = (uint32_t)(d1w & 0xFF00u) | rd8(m, a2 + 2u); /* 0x0B3756 move.b $2(a2), d1 */
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B375A rts */
    return 0;
}
