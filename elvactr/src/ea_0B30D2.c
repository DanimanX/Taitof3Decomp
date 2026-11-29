/* ROM 0x0B30D2: clear the long at +0x3C of the object addressed by the long
 * at +0x40 of the task struct in A4 (D0/A0 saved and restored, so the only
 * lasting effect is the cleared field):
 *
 *   0B30D2  movem.l d0/a0,-(a7)
 *   0B30D6  move.l  $40(a4),d0
 *   0B30DA  movea.l d0,a0
 *   0B30DC  clr.l   $3C(a0)
 *   0B30E0  movem.l (a7)+,d0/a0
 *   0B30E4  rts
 *
 * Its single caller is the object state machine at 0x0B3xxx (bsr.w at
 * 0x0B3EBE, right after the action timer runs out and A4+0x5E bit 0 is set);
 * A4 there is the caller's task record and +0x40 holds a pointer to the
 * child/owner block whose +0x3C the state machine wants cleared. */
#include "ea_auto.h"

int Ea_0B30D2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], a0 = r->a[0];

    /* 0x0B30D2 movem.l d0/a0,-(a7): D0 at sp-8, A0 at sp-4 */
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, d0);
    wr32(m, sp - 4u, a0);

    d0 = rd32(m, r->a[4] + 0x0040u);               /* 0x0B30D6 move.l $40(a4),d0 */
    a0 = d0;                                       /* 0x0B30DA movea.l d0,a0 */
    wr32(m, a0 + 0x003Cu, 0u);                     /* 0x0B30DC clr.l $3c(a0) */

    r->d[0] = rd32(m, sp - 8u);                    /* 0x0B30E0 movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                             /* 0x0B30E4 rts */
    return 0;
}
