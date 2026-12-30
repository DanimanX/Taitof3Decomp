/* ROM 0x00563C: compute tilemap word offset D2 = D7 * 0x80 + D6 * 2 and set stride constants D1/D3/D4. */
#include "pb_auto.h"

int Pb_00563C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d6w = (uint16_t)r->d[6];
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t d2;
    uint16_t d2w;
    (void)m;

    d2 = (uint32_t)d7w * 0x0080u;                  /* 0x00563C..0x00563E move.w d7, d2 ; mulu.w #$80, d2 */
    d2w = (uint16_t)(d2 + d6w);                     /* 0x005642 add.w d6, d2 */
    d2w = (uint16_t)(d2w + d6w);                    /* 0x005644 add.w d6, d2 */
    r->d[2] = set_word(d2, d2w);
    r->d[1] = set_word(r->d[1], 0x8100u);           /* 0x005646 move.w #$8100, d1 */
    r->d[3] = set_word(r->d[3], 0xFFFEu);           /* 0x00564A move.w #$fffe, d3 */
    r->d[4] = set_word(r->d[4], 0xFF80u);           /* 0x00564E move.w #$ff80, d4 */
    r->a[7] += 4u;                                  /* 0x005652 rts */
    return 0;
}
