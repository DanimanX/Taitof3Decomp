/* ROM 0x0D17B0: load the state byte and its indexed ROM word into
 * D0 and the low words of D4 and D5. */
#include "bb_auto.h"

int Bb_0D17B0(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t state = rd8(m, r->a[5] + 0x6F1Au);  /* 0x0D17B0-0x0D17B2 */

    r->d[0] = state;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | state;         /* 0x0D17B6 */
    r->d[5] = (r->d[5] & 0xFFFF0000u) |
              rd16(m, 0x0D17C2u + state * 2u);         /* 0x0D17B8 */
    r->a[7] += 4u;                                     /* 0x0D17BC-0x0D17C0 */
    return 0;
}
