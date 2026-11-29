/* ROM 0x003D08: copy the two words the script cursor A3 points at into the
 * object's fields +0x80 and +0x82, leave A3 pointing past them, then fall
 * through (bra.w) into the shared tail at 0x3DBE which latches that advanced
 * cursor into the object's saved script pointer +0x1C.
 *
 *   003D08  move.w (a3)+,0x80(a4)   ; first script word -> field +0x80
 *   003D0C  move.w (a3)+,0x82(a4)   ; second script word -> field +0x82
 *   003D10  bra.w  $3dbe
 *   003DBE  move.l a3,0x1c(a4)      ; shared tail: save the cursor
 *   003DC2  rts
 *
 * Only A3 (+4), A7 (+4 from the rts) and those three object fields change;
 * D0-D7 and A0-A2/A5/A6 are untouched. */
#include "ea_auto.h"

int Ea_003D08(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];

    /* 0x003D08..0x003D0C: two post-increment word loads/stores, in order */
    wr16(m, a4 + 0x0080u, rd16(m, a3));
    a3 += 2u;
    wr16(m, a4 + 0x0082u, rd16(m, a3));
    a3 += 2u;
    r->a[3] = a3;

    /* 0x003D10 bra.w 0x003DBE ; 0x003DBE move.l a3,0x1c(a4) */
    wr32(m, a4 + 0x001Cu, a3);

    r->a[7] += 4u;                                 /* 0x003DC2 rts pops the PC */
    return 0;
}
