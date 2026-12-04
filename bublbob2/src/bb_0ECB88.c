/* ROM 0x0ECB88: unpack the two ROM revision digits into separate bytes. */
#include "bb_auto.h"

int Bb_0ECB88(const f3mem_t *m, f3regs_t *r)
{
    uint32_t revision = rd32(m, 0x338u);             /* 0x0ECB88 */
    uint16_t tens = (uint16_t)((revision & 0xF0u) << 4); /* 0x0ECB90, 0x0ECB94 */
    uint16_t digits = (uint16_t)(tens | (revision & 0x0Fu)); /* 0x0ECB96, 0x0ECB9A */

    r->d[0] = (revision & 0xFFFF0000u) | tens;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | digits;       /* 0x0ECB8E move.w d0,d1 */
    wr16(m, r->a[5] - 0x7E4Eu, digits);              /* 0x0ECB9C */
    /* The masked word cannot shift a set bit into X. The final move sets N/Z and clears V/C. */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) | (digits == 0u ? 0x04u : 0u));
    r->a[7] += 4u;                                  /* 0x0ECBA0 rts */
    return 0;
}
