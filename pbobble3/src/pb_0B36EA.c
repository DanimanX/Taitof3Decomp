/* ROM 0x0B36EA: read cell byte +2 at slot A1 + 0x10 (1 row/entry down) into D1.b. */
#include "pb_auto.h"

int Pb_0B36EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                              /* 0x0B36EA movea.l a1, a2 */
    uint16_t d1w = 1u;                                  /* 0x0B36EC move.w #$1, d1 */

    d1w = (uint16_t)(d1w << 4);                         /* 0x0B36F0 lsl.w #$4, d1 */
    a2 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B36F2 adda.w d1, a2 */
                                                        /* 0x0B36F4 bra.b $b3756 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd8(m, a2 + 2u); /* 0x0B3756 move.b $2(a2), d1 (bits 15..8 are 0 from 0x10) */
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B375A rts */
    return 0;
}
