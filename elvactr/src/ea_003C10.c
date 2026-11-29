/* ROM 0x003C10: script/bytecode dispatcher handler - fetch the next long word
 * from the stream at (A3) into D0 (A3 advances by 4), let helper 0x003DC4
 * inspect it, store the value at A4+0x18 and the advanced stream pointer at
 * A4+0x1C, then return to the dispatcher.
 *
 *   003C10  move.l (a3)+,d0
 *   003C12  bsr.w  $3DC4
 *   003C16  move.l d0,$18(a4)
 *   003C1A  bra.w  $3DBE        ; 003DBE move.l a3,$1c(a4) ; 003DC2 rts
 *
 * Only D0, A3 and the two long words at A4+0x18/+0x1C change. */
#include "ea_auto.h"

int Ea_003C10(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t a3 = r->a[3];

    r->d[0] = rd32(m, a3);                         /* 0x003C10 move.l (a3)+,d0 */
    a3 += 4u;
    r->a[3] = a3;

    push_long(m, r, 0x003C16u);                    /* 0x003C12 bsr.w $3DC4 */
    Ea_003DC4(m, r);

    wr32(m, a4 + 0x18u, r->d[0]);                  /* 0x003C16 move.l d0,$18(a4) */

    wr32(m, a4 + 0x1Cu, a3);                       /* 0x003DBE move.l a3,$1c(a4) */

    r->a[7] = sp + 4u;                             /* 0x003DC2 rts pops the caller's PC */
    return 0;
}
