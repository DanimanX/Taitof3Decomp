/* ROM 0x0AB142: draw "GAME OVER" at P2 prompt position (0xD0, 0) via Pb_0A9C68. */
#include "pb_auto.h"

int Pb_0AB142(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x00D0u);           /* 0x0AB142 move.w #$d0, d1 */
    /* 0x0AB146 bra.b $ab14c */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB14C move.w #$0, d2 */
    r->a[1] = 0x000AB15Au;                          /* 0x0AB150 lea.l $ab15a.l, a1 ("GAME OVER") */
    return Pb_0A9C68(m, r);                         /* 0x0AB156 bra.w $a9c68 */
}
