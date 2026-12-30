/* ROM 0x005614: compute signed tilemap word offset D2 = (int16_t)(D6.w * 2) and set stride constants D1/D3/D4. */
#include "pb_auto.h"

int Pb_005614(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d2w = (uint16_t)((uint16_t)r->d[6] * 2u); /* 0x005614..0x005616 move.w d6, d2 ; add.w d2, d2 */
    (void)m;

    r->d[2] = (uint32_t)(int32_t)(int16_t)d2w;      /* 0x005618 ext.l d2 */
    r->d[1] = set_word(r->d[1], 0x0100u);           /* 0x00561A move.w #$100, d1 */
    r->d[3] = set_word(r->d[3], 0xFFFEu);           /* 0x00561E move.w #$fffe, d3 */
    r->d[4] = set_word(r->d[4], 0x0080u);           /* 0x005622 move.w #$80, d4 */
    r->a[7] += 4u;                                  /* 0x005626 rts */
    return 0;
}
