/* ROM 0x0469E6: A5-0xBDB = table 0x0469F4 [bit 0 of A5-0x7FFD]
 * (bfextu -$7ffe(a5){15:1}: the low bit of the frame counter word). */
#include "bb_auto.h"

int Bb_0469E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd8(m, a5 - 0x7FFDu) & 1u;    /* 0x0469E6 bfextu -$7ffe(a5){15:1},d0 */

    wr8(m, a5 - 0x0BDBu, rd8(m, 0x000469F4u + d0)); /* 0x0469EC move.b $469f4(pc,d0.w),-$bdb(a5) */
    r->d[0] = d0;
    r->a[7] += 4u;                              /* 0x0469F2 rts */
    return 0;
}
