/* ROM 0x003BF4: take the next long from the stream at A3, run it through the
 * 0x3DC4 tag check, store it at A4+0x10 and finish on the shared tail 0x3DBE
 * that records the advanced A3 at A4+0x1C:
 *
 *   003BF4  move.l (a3)+,d0
 *   003BF6  bsr.w  $3dc4        ; d0 == 0x3B96 -> sets A4+0x44 else just rts
 *   003BFA  move.l d0,$10(a4)
 *   003BFE  bra.w  $3dbe        ; tail: move.l a3,$1c(a4) ; rts
 *
 * Only D0 and A3 change, plus the two A4 fields (and whatever 0x3DC4 sets). */
#include "ea_auto.h"

int Ea_003BF4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];

    r->d[0] = rd32(m, r->a[3]);                    /* 0x003BF4 move.l (a3)+,d0 */
    r->a[3] = r->a[3] + 4u;

    push_long(m, r, 0x003BFAu);                    /* 0x003BF6 bsr.w $3dc4 */
    Ea_003DC4(m, r);                               /* pops its own return address */

    wr32(m, r->a[4] + 0x10u, r->d[0]);             /* 0x003BFA move.l d0,$10(a4) */

    wr32(m, r->a[4] + 0x1Cu, r->a[3]);             /* 0x003DBE move.l a3,$1c(a4) */
    r->a[7] = sp + 4u;                             /* 0x003DC2 rts */
    return 0;
}
