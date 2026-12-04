/* ROM 0x000C74: entry taken after the "0x4" Line-A pause (0x000C70): when the
 * pause result D0 is not negative, clear A5-0x3265, set A5-0x326B = 1 and
 * A5-0x3276 = 0, then continue at 0x000C8E. */
#include "bb_auto.h"

int Bb_000C74(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x000C74 addq.l #2,a7 */
    if (r->d[0] & 0x80000000u)                  /* 0x000C76 tst.l d0 ; bmi.w $c38 */
        return -1;                              /* 0x000C38 path: no capture reaches it yet */

    wr8(m, a5 - 0x3265u, 0u);                   /* 0x000C7C move.b #$0,-0x3265(a5) */
    wr8(m, a5 - 0x326Bu, 1u);                   /* 0x000C82 move.b #$1,-0x326b(a5) */
    wr16(m, a5 - 0x3276u, 0u);                  /* 0x000C88 move.w #$0,-0x3276(a5) */

    return 0;                                   /* captured exit 0x000C8E */
}
