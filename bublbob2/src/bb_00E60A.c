/* ROM 0x00E60A: countdown digit of the object A6: tile at +0x84 from
 * 0x00E61E for the seconds left (+0x38 frames / 60, negative = 0). */
#include "bb_auto.h"

int Bb_00E60A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], d1;
    uint16_t w = rd16(m, a6 + 0x38u);

    d1 = (r->d[1] & 0xFFFF0000u) | w;          /* 0x00E60A move.w $38(a6),d1 */
    if (w & 0x8000u)                           /* 0x00E60E bpl */
        d1 = 0u;                               /* 0x00E610 moveq #0 */
    if (d1 / 60u <= 0xFFFFu)                   /* 0x00E612 divu.w #$3c (no overflow) */
        d1 = ((d1 % 60u) << 16) | (d1 / 60u);
    r->d[1] = d1;
    wr16(m, a6 + 0x84u, rd16(m, 0x0000E61Eu + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u)); /* 0x00E616 */
    r->a[7] += 4u;                             /* 0x00E61C rts */
    return 0;
}
