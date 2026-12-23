/* ROM 0x053658: start of a player's name entry (twin of 0x05367A): marks this player, clears the other one and points A0-A3 to the
 * joystick bytes A5+0x138C/0x1390 (this side) and 0x138A/0x138E; goes on in the common loop 0x053698. */
#include "kk_auto.h"

int Kk_053658(const f3mem_t *m, f3regs_t *r)
{
    wr8(m, r->a[5] + 0x6363u, 0u);                                     /* 0x053658 clr.b $6363(a5) */
    wr8(m, r->a[5] + 0x13CAu, 0xFFu);                                  /* 0x05365C move.b #$ff, $13ca(a5) */
    wr8(m, r->a[5] + 0x13C9u, 0u);                                     /* 0x053662 clr.b $13c9(a5) */
    r->a[0] = r->a[5] + 0x138Cu;                                       /* 0x053666 lea.l $138c(a5), a0 */
    r->a[1] = r->a[5] + 0x1390u;                                       /* 0x05366A lea.l $1390(a5), a1 */
    r->a[2] = r->a[5] + 0x138Au;                                       /* 0x05366E lea.l $138a(a5), a2 */
    r->a[3] = r->a[5] + 0x138Eu;                                       /* 0x053672 lea.l $138e(a5), a3 */
    r->pc = 0x053698u; return 0;                                       /* 0x053676 bra.w $53698 */
}
