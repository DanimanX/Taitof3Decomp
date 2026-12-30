/* ROM 0x005628: compute tilemap row offset D2 = D7.w * 0x80 and set stride constants D1/D3/D4. */
#include "pb_auto.h"

int Pb_005628(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d7w = (uint16_t)r->d[7];
    uint32_t d2;
    (void)m;

    d2 = (uint32_t)d7w * 0x0080u;                  /* 0x005628..0x00562A move.w d7, d2 ; mulu.w #$80, d2 */
    r->d[2] = d2;
    r->d[1] = set_word(r->d[1], 0x8000u);           /* 0x00562E move.w #$8000, d1 */
    r->d[3] = set_word(r->d[3], 0x0002u);           /* 0x005632 move.w #$2, d3 */
    r->d[4] = set_word(r->d[4], 0xFF80u);           /* 0x005636 move.w #$ff80, d4 */
    r->a[7] += 4u;                                  /* 0x00563A rts */
    return 0;
}
