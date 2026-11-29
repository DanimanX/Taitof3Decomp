/* ROM 0x0B025A: clear the two top flag bits of the byte field A4+0x5E
 * (68k bit-field offsets 7 and 6, width 1, count from the MSB of the byte:
 * masks 0x80>>7 = 0x01 and 0x80>>6 = 0x02).  Called by the walk states at
 * 0x0B0468/0x0B04AC as the tail of a 5-tick countdown.
 *
 *   0B025A  bfclr $5e(a4){7:1}
 *   0B0260  bfclr $5e(a4){6:1}
 *   0B0266  rts
 *
 * Only that one byte of Work RAM changes; every register survives. */
#include "ea_auto.h"

int Ea_0B025A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0B025A bfclr $5e(a4){7:1}: byte bit 7 counted from the MSB -> 0x01. */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x01u));
    /* 0x0B0260 bfclr $5e(a4){6:1} -> 0x02 */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & ~0x02u));

    r->a[7] += 4u;                                 /* 0x0B0266 rts */
    return 0;
}
