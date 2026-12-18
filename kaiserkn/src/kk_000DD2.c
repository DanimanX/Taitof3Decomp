/* ROM 0x000DD2: look up 16-bit table entry at 0x000DF6[(D0 & 0xFF)] into D0.w. */
#include "kk_auto.h"

int Kk_000DD2(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);     /* 0x000DD2 andi.w #$ff, d0 */
    uint16_t val = rd16(m, 0x000DF6u + (uint32_t)idx * 2u); /* 0x000DD6 move.w $1e(pc, d0.w * 2), d0 */

    r->d[0] = (r->d[0] & 0xFFFF0000u) | val;
    r->a[7] += 4u;                                    /* 0x000DDC rts */
    return 0;
}
