/* ROM 0x0AABCA: contact/hit-point raise on the object in A4. It loads the two
 * words at A4+0x46 and A4+0x4A into the low halves of D0 and D1 and calls
 * 0x0043D8, which stages them as a spawn record and spawns the 0x88/0x89
 * contact object (0x88 when the priority word A4+0x62 is positive):
 *
 *   0AABCA  move.w $46(a4),d0
 *   0AABCE  move.w $4a(a4),d1
 *   0AABD2  jsr $43d8.l
 *   0AABD8  rts
 *
 * Only the low words of D0/D1 change; the callee restores A0 and pops its own
 * return address, and the rts then pops ours. */
#include "ea_auto.h"

int Ea_0AABCA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    /* 0x0AABCA move.w $46(a4),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[4] + 0x0046u));
    /* 0x0AABCE move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1], rd16(m, r->a[4] + 0x004Au));

    /* 0x0AABD2 jsr $43d8.l */
    push_long(m, r, 0x0AABD8u);
    if (Ea_0043D8(m, r) < 0)
        return -1;

    r->a[7] = sp + 4u;                             /* 0x0AABD8 rts */
    return 0;
}
