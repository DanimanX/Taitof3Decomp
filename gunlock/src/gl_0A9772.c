/* ROM 0x0A9772: save D0/D1/A0, call the object/anim helper at 0x002C50 with
 * D0 = $4804, D1 = $1E, A0 = table at $0A9982, then restore and rts.
 *
 *   0A9772  movem.l d0-d1/a0,-(a7)
 *   0A9776  move.w  #$4804,d0
 *   0A977A  move.w  #$1E,d1
 *   0A977E  lea.l   $A9982.l,a0
 *   0A9784  jsr     $2C50.l
 *   0A978A  movem.l (a7)+,d0-d1/a0
 *   0A978E  rts
 *
 * Only the stack moves; every register is restored to its entry value. */
#include "gl_auto.h"

int Gl_0A9772(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], a0 = r->a[0];

    /* 0x0A9772 movem.l d0-d1/a0,-(a7) : D0 at SP-12, D1 at SP-8, A0 at SP-4 */
    r->a[7] = sp - 12u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, a0);

    /* 0x0A9776 move.w #$4804,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x4804u;
    /* 0x0A977A move.w #$1E,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x001Eu;
    /* 0x0A977E lea.l $A9982.l,a0 */
    r->a[0] = 0x000A9982u;

    /* 0x0A9784 jsr $2C50.l : push the return address, callee pops it */
    push_long(m, r, 0x000A978Au);
    Gl_002C50(m, r);

    /* 0x0A978A movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                              /* 0x0A978E rts */
    return 0;
}
