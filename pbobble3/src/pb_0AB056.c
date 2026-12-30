/* ROM 0x0AB056: draw "INSERT COIN(S)" at (8, 0) via 0x0A9C68. */
#include "pb_auto.h"

int Pb_0AB056(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0008u);           /* 0x0AB056 move.w #$8, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB05A move.w #$0, d2 */
    r->a[1] = 0x000AB068u;                          /* 0x0AB05E lea.l $ab068.l, a1 */
    return Pb_0A9C68(m, r);                         /* 0x0AB064 bra.w $a9c68 */
}
