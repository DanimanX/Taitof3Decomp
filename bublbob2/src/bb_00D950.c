/* ROM 0x00D950: set up the sprite/hitbox record at A4 for the object at A6
 * with fixed tile 0x3EB: flag bit 2 of (A4), X = A6+0x2E plus side offset
 * (table 0x00D99E by bit 4 of (A6)), Y = A6+0x32 - 0x17. */
#include "bb_auto.h"

int Bb_00D950(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a6 = r->a[6];
    uint32_t d0, d1;

    wr16(m, a4 + 4u, 0x03EBu);                                   /* 0x00D950 */
    wr8(m, a4, (uint8_t)(rd8(m, a4) | 0x04u));                   /* 0x00D956 */
    d0 = (rd8(m, a6) & 0x10u) ? 0xFFFFFFFFu : 0u;                /* 0x00D95A bfexts (a6){3:1},d0 */
    d1 = (r->d[1] & 0xFFFF0000u) |
         rd16(m, 0x0000D99Eu + (uint32_t)(int32_t)(int16_t)d0 * 2u); /* 0x00D95E */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + rd16(m, a6 + 0x2Eu)); /* 0x00D962 */
    wr16(m, a4 + 6u, (uint16_t)d1);                              /* 0x00D966 */
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)(0xFFE9u + rd16(m, a6 + 0x32u)); /* 0x00D96A-0x00D96E */
    wr16(m, a4 + 0x0Au, (uint16_t)d1);                           /* 0x00D972 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                               /* 0x00D976 rts */
    return 0;
}
