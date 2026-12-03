/* ROM 0x09E3F4: select the ending dialogue table for region word 0xFFFFE
 * (0x09E41A if 1, else 0x09E41E) and copy entry A5+0x2446 to A5+0x2442. */
#include "bb_auto.h"

int Bb_09E3F4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) |
                  (rd16(m, 0x000FFFFEu) == 1u ? 0xFFu : 0u); /* 0x09E3F4-0x09E3FC */
    uint32_t a0;

    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0); /* 0x09E3FE ext.w d0 */
    a0 = rd32(m, 0x0009E41Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u); /* 0x09E400 */
    r->a[0] = a0;
    d0 = set_word(d0, rd16(m, a5 + 0x2446u)); /* 0x09E406 */
    r->d[0] = d0;
    wr32(m, a5 + 0x2442u, rd32(m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d0 * 4u)); /* 0x09E40E */
    r->a[7] += 4u;                             /* 0x09E418 rts */
    return 0;
}
