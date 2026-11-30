/* ROM 0x0015D0: "can a game start" test in D0.b: in free play
 * (A5-0x7DA6 == 0) true when no credit screen (A5-0x7DDE) is shown;
 * otherwise false while A5-0x7DDE is set, else credits A5-0x7DA4 minus the
 * cost A5-0x7DD4 (word; true 0xFF when the cost is 0). */
#include "bb_auto.h"

int Bb_0015D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x7DA6u) == 0u)           /* 0x0015D0 ; beq 0x0015F4 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | (rd16(m, a5 - 0x7DDEu) == 0u ? 0xFFu : 0u); /* 0x0015F4 seq */
    else if (rd16(m, a5 - 0x7DDEu) != 0u)      /* 0x0015D6 */
        r->d[0] = 0u;                          /* 0x0015F0 moveq #0 */
    else if (rd16(m, a5 - 0x7DD4u) == 0u)      /* 0x0015DC */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | 0xFFu; /* 0x0015E2 seq */
    else
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, a5 - 0x7DA4u) - rd16(m, a5 - 0x7DD4u)); /* 0x0015E6-0x0015EA */
    r->a[7] += 4u;                             /* 0x0015FA rts */
    return 0;
}
