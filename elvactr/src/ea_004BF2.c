/* ROM 0x004BF2: the "set" arm of FUN_00004B6E's three-way mode dispatch
 * (D0 = A5-0x6106 & 3: 1 -> 0x004BE6 bclr, 0/2 -> this routine).
 *
 *   004BF2  bset.b #$3,$10(a0)   mark the record at A0 as "count into the
 *                               A5+0x9A list" (0x4A50 picks A5+0x9A over
 *                               A5-0x842 on this bit)
 *   004BF8  bsr.w $4a50         hand the record to the map-timer/staging
 *                               routine; it then reads the id at A4+0x5A,
 *                               the flip bit at A4+0x5E, tests the map cell
 *                               at A4+0x4A and adds the result to the
 *                               A5+0x9A+0x62 (= 0x4080FC) accumulator
 *   004BFC  rts
 *
 * A0 is the caller's record (FUN_00004B6E loads it from *(A4+4)); bit 5 of
 * A0+0x10 makes 0x4A50 cancel everything, bit 7 of it skips the second
 * doubling, so the bset is the only write this routine makes itself.
 * No register changes: 0x4A50 saves/restores D0-D1/A1 and A0. */
#include "ea_auto.h"

int Ea_004BF2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];

    /* 0x004BF2 bset.b #$3,$10(a0) */
    wr8(m, a0 + 0x0010u, (uint8_t)(rd8(m, a0 + 0x0010u) | 0x08u));

    /* 0x004BF8 bsr.w $4a50 (return address 0x004BFC) */
    push_long(m, r, 0x004BFCu);
    Ea_004A50(m, r);

    /* 0x004BFC rts */
    r->a[7] += 4u;
    return 0;
}
