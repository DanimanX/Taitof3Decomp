/* ROM 0x0AB02C: draw "PUSH START" at P2 prompt position (0xD0, 0) via Pb_0A9C68. */
#include "pb_auto.h"

int Pb_0AB02C(const f3mem_t *m, f3regs_t *r)
{
    r->d[1] = set_word(r->d[1], 0x00D0u);           /* 0x0AB02C move.w #$d0, d1 */
    /* 0x0AB030 bra.b $ab036 */
    r->d[2] = set_word(r->d[2], 0x0000u);           /* 0x0AB036 move.w #$0, d2 */
    r->a[1] = 0x000AB044u;                          /* 0x0AB03A lea.l $ab044.l, a1 ("PUSH START") */
    return Pb_0A9C68(m, r);                         /* 0x0AB040 bra.w $a9c68 */
}
