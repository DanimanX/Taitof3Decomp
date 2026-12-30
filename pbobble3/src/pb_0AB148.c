/* ROM 0x0AB148: draw "GAME OVER" at P1 prompt position (8, 0) via Pb_0A9C68. */
#include "pb_auto.h"

int Pb_0AB148(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x0008u);           /* 0x0AB148 move.w #$8, d1 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB14C move.w #$0, d2 */
    r->a[1] = 0x000AB15Au;                          /* 0x0AB150 lea.l $ab15a.l, a1 ("GAME OVER") */
    return Pb_0A9C68(m, r);                         /* 0x0AB156 bra.w $a9c68 */
}
