/* ROM 0x0AD974: item drop-in: after the delay A4+0x2E runs out the item
 * slides up by 2 until y = 0x94, then waits (timer +0x26 = 0xF0, state
 * +0x24 = 0x2F). */
#include "bb_auto.h"

int Bb_0AD974(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t = rd16(m, a4 + 0x2Eu);

    if (!(t & 0x8000u))                        /* 0x0AD974 tst.w ; bmi */
        wr16(m, a4 + 0x2Eu, (uint16_t)(t - 1u)); /* 0x0AD97A */
    else if (rd16(m, a4 + 6u) != 0x94u)        /* 0x0AD980 */
        wr16(m, a4 + 6u, (uint16_t)(rd16(m, a4 + 6u) - 2u)); /* 0x0AD988 */
    else {
        wr16(m, a4 + 0x26u, 0x00F0u);          /* 0x0AD98E */
        wr8(m, a4 + 0x24u, 0x2Fu);             /* 0x0AD994 */
    }
    r->a[7] += 4u;                             /* rts */
    return 0;
}
