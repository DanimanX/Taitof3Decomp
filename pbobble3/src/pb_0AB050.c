/* ROM 0x0AB050: draw "INSERT COIN(S)" at P2 prompt position (0xD0, 0) via Pb_0A9C68. */
#include "pb_auto.h"

int Pb_0AB050(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x00D0u);           /* 0x0AB050 move.w #$d0, d1 */
    /* 0x0AB054 bra.b $ab05a */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB05A move.w #$0, d2 */
    r->a[1] = 0x000AB068u;                          /* 0x0AB05E lea.l $ab068.l, a1 ("INSERT COIN(S)") */
    return Pb_0A9C68(m, r);                         /* 0x0AB064 bra.w $a9c68 */
}
