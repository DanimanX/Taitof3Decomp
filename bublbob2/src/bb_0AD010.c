/* ROM 0x0AD010: boss-clear reward mode 2/3 (table 0x0AD048): look up A5+0x102
 * from 0x0469F6[((A5+0xF6 - 1) << 2) + (A4+0x28 & 3)], clear A5+0x104 and
 * A5-0x326E, set A5+0x1F6=1, set A5+0x6A61[0], and switch item state to 0x1B. */
#include "bb_auto.h"

int Bb_0AD010(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d1 = r->d[1], d0 = r->d[0];
    uint16_t w1;

    w1 = (uint16_t)(rd16(m, a5 + 0x00F6u) - 1u);         /* 0x0AD010..0x0AD014 */
    d1 = set_word(d1, w1);
    d1 <<= 2;                                            /* 0x0AD016 lsl.l #2,d1 */
    d0 = (d0 & 0xFFFFFF00u) | rd8(m, a4 + 0x28u);        /* 0x0AD018 */
    d0 = set_word(d0, (uint16_t)((d0 & 3u) + (d1 & 0xFFFFu))); /* 0x0AD01C..0x0AD020 */
    r->d[0] = d0;
    r->d[1] = d1;
    wr16(m, a5 + 0x0102u,
         rd16(m, 0x000469F6u + (uint32_t)((int32_t)(int16_t)(d0 & 0xFFFFu) * 2))); /* 0x0AD022 */
    wr16(m, a5 + 0x0104u, 0u);                           /* 0x0AD02C */
    wr8(m, a5 - 0x326Eu, 0u);                            /* 0x0AD030 */
    wr8(m, a5 + 0x01F6u, 1u);                            /* 0x0AD034 */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0AD03A */
    wr8(m, a4 + 0x24u, 0x1Bu);                           /* 0x0AD040 */
    r->a[7] += 4u;                                       /* 0x0AD046 rts */
    return 0;
}
