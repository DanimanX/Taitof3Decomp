/* ROM 0x0B36D8: advance grid pointer A1 by (width + 1) * 16 bytes into A2 and read neighbor cell byte +2 into D1.b. */
#include "pb_auto.h"

int Pb_0B36D8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                          /* 0x0B36D8 movea.l a1, a2 */
    uint32_t d1 = 0u;                               /* 0x0B36DA moveq #$0, d1 */
    uint16_t d1w;

    d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x0041F828u);  /* 0x0B36DC move.b $41f828.l, d1 */
    d1w = (uint16_t)((uint16_t)d1 + 1u);            /* 0x0B36E2 addq.w #$1, d1 */
    d1w = (uint16_t)(d1w << 4);                     /* 0x0B36E4 lsl.w #$4, d1 */
    a2 += (uint32_t)(int32_t)(int16_t)d1w;          /* 0x0B36E6 adda.w d1, a2 */

    r->a[2] = a2;                                   /* 0x0B36E8 bra.b $b3756 */
    r->d[1] = (uint32_t)(d1w & 0xFF00u) | rd8(m, a2 + 2u); /* 0x0B3756 move.b $2(a2), d1 */
    r->a[7] += 4u;                                  /* 0x0B375A rts */
    return 0;
}
