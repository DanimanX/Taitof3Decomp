/* ROM 0x000320: set A5-0x7EF4 to 0xFF if bit 13 of A5+0x3156 is set, else 0x00. */
#include "kk_auto.h"

int Kk_000320(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = (uint16_t)(rd16(m, a5 + 0x3156u) & 0x2000u); /* 0x000320..0x000324 */

    r->d[0] = set_word(r->d[0], d0w);
    wr8(m, a5 - 0x7EF4u, (d0w != 0u) ? 0xFFu : 0x00u);         /* 0x000328 sne.b -$7ef4(a5) */

    r->a[7] += 4u;                                              /* 0x00032C rts */
    return 0;
}
