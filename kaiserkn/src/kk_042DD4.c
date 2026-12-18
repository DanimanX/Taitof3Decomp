/* ROM 0x042DD4: look up scroll/zoom mode word at A5+0x454C[A6-0x20], store in A6-0x1E, and compare against previous A6-0x1E. */
#include "kk_auto.h"

int Kk_042DD4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a6 = r->a[6];
    uint16_t d1w = rd16(m, a6 - 0x1Eu);                            /* 0x042DD4 move.w -$1e(a6), d1 */
    int16_t idx = (int16_t)rd16(m, a6 - 0x20u);                    /* 0x042DD8 move.w -$20(a6), d0 */
    uint16_t d0w = rd16(m, a5 + 0x454Cu + (uint32_t)((int32_t)idx * 2)); /* 0x042DDC move.w $454c(a5, d0.w * 2), d0 */
    uint16_t diff = (uint16_t)(d1w - d0w);

    r->d[1] = set_word(r->d[1], d1w);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a6 - 0x1Eu, d0w);                                      /* 0x042DE2 move.w d0, -$1e(a6) */

    r->sr &= (uint16_t)~0x000Fu;                                   /* 0x042DE6 cmp.w d0, d1 */
    if (diff == 0u) r->sr |= 0x0004u;
    if ((diff & 0x8000u) != 0u) r->sr |= 0x0008u;
    if (d1w < d0w) r->sr |= 0x0001u;
    if ((((d1w ^ d0w) & (d1w ^ diff)) & 0x8000u) != 0u) r->sr |= 0x0002u;

    r->a[7] += 4u;                                                 /* 0x042DE8 rts */
    return 0;
}
