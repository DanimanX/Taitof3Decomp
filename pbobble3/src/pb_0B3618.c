/* ROM 0x0B3618: step back one cell (16 bytes) from A1 into A2 and read neighbor cell byte +2 into D1.b. */
#include "pb_auto.h"

int Pb_0B3618(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                              /* 0x0B3618 movea.l a1, a2 */
    uint16_t d1w = 1u;                                  /* 0x0B361A move.w #$1, d1 */

    d1w = (uint16_t)(d1w << 4);                         /* 0x0B361E lsl.w #$4, d1 */
    a2 -= (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B3620 suba.w d1, a2 */
                                                        /* 0x0B3622 bra.b $b3656 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd8(m, a2 + 2u); /* 0x0B3656 move.b $2(a2), d1 */
    r->a[2] = a2;
    r->a[7] += 4u;                                      /* 0x0B365A rts */
    return 0;
}
