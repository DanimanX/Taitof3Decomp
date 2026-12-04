/* ROM 0x000C08: entry taken after the "0x5" Line-A pause (0x000C04): when the
 * pause result D0 is not negative, clear A5-0x3267, set A5-0x3265 = 1 and
 * A5-0x326B = 3, take the state snapshot through 0x0015FC and continue into
 * the 0x000C24 argument pushes. */
#include "bb_auto.h"

int Bb_000C08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                              /* 0x000C08 addq.l #2,a7 */
    if (r->d[0] & 0x80000000u)                  /* 0x000C0A tst.l d0 ; bmi.w $bce */
        return -1;                              /* 0x000BCE path: no capture reaches it yet */

    wr8(m, a5 - 0x3267u, 0u);                   /* 0x000C10 clr.b -0x3267(a5) */
    wr8(m, a5 - 0x3265u, 1u);                   /* 0x000C14 move.b #$1,-0x3265(a5) */
    wr8(m, a5 - 0x326Bu, 3u);                   /* 0x000C1A move.b #$3,-0x326b(a5) */
    push_long(m, r, 0x000C24u);                 /* 0x000C20 bsr.w $15fc */
    if (Bb_0015FC(m, r) < 0)
        return -1;

    return 0;                                   /* captured exit 0x000C24 */
}
