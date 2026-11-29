/* ROM 0x003C4A: pop the long at (A3)+ into D0, push the advanced A3 onto the
 * stack whose top pointer is the long field at 0x20(A4), then resume with
 * A3 = D0 (the popped node) and branch to the shared tail at 0x3DBE:
 *
 *   003C4A  move.l   (a3)+, d0
 *   003C4C  movea.l  $20(a4), a0
 *   003C50  move.l   a3, -(a0)
 *   003C52  move.l   a0, $20(a4)
 *   003C56  movea.l  d0, a3
 *   003C58  bra.w    $3dbe
 *   003DBE  move.l   a3, $1c(a4)      ; shared tail
 *   003DC2  rts
 *
 * D0, A0 and A3 are left holding the popped node, the new stack top and the
 * popped node; the shared tail stores that node at 0x1c(A4). */
#include "ea_auto.h"

int Ea_003C4A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4];
    uint32_t d0, a0;

    d0 = rd32(m, a3);                              /* 0x003C4A move.l (a3)+,d0 */
    a3 += 4u;                                      /* 0x003C4A postincrement */

    a0 = rd32(m, a4 + 0x20u);                      /* 0x003C4C movea.l $20(a4),a0 */
    a0 -= 4u;                                      /* 0x003C50 move.l a3,-(a0) */
    wr32(m, a0, a3);
    wr32(m, a4 + 0x20u, a0);                       /* 0x003C52 move.l a0,$20(a4) */

    a3 = d0;                                       /* 0x003C56 movea.l d0,a3 */

    /* 0x003C58 bra.w $3DBE: shared tail 003DBE move.l a3,$1c(a4) ; rts */
    wr32(m, a4 + 0x1Cu, a3);                       /* 0x003DBE */

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[3] = a3;
    r->a[7] += 4u;                                 /* the rts pops the caller's PC */
    return 0;
}
