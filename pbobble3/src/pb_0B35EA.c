/* ROM 0x0B35EA: read neighbor bubble color byte +2 at slot A1 + 0x10 into D1.b. */
#include "pb_auto.h"

int Pb_0B35EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[1];                              /* 0x0B35EA movea.l a1, a2 */
    uint16_t d1w = 1u;                                  /* 0x0B35EC move.w #$1, d1 */

    d1w = (uint16_t)(d1w << 4);                         /* 0x0B35F0 lsl.w #$4, d1 */
    a2 += (uint32_t)(int32_t)(int16_t)d1w;              /* 0x0B35F2 adda.w d1, a2 */
                                                        /* 0x0B35F4 bra.b $b3656 */
    r->a[2] = a2;
    r->d[1] = (set_word(r->d[1], d1w) & 0xFFFFFF00u) | rd8(m, a2 + 2u); /* 0x0B3656 move.b $2(a2), d1 */
    r->a[7] += 4u;                                      /* 0x0B365A rts */
    return 0;
}
