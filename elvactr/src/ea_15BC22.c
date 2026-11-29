/* ROM 0x15BC22: script op 4 of the object script at 0x15BBAE ({0004
 * 0015BC22}); it sets the object's wait counter at A4+0x44 to 0x1E (30
 * frames) and returns. The script interpreter 0x3A7A/0x3A90 loads +0x1C into
 * A3, requires +0x44 > 0, decrements it, then jmp (a0): +0x1C holds the table
 * pointer 0x15BBAE installed by 0x15BB94, +0x44 is the frame delay of the op.
 *
 *   15BC22  move.w  #$1e, $44(a4)
 *   15BC28  rts
 */
#include "ea_auto.h"

int Ea_15BC22(const f3mem_t *m, f3regs_t *r)
{
    wr16(m, r->a[4] + 0x44u, 0x001Eu);   /* 0x15BC22 move.w #$1e,$44(a4) */
    r->a[7] += 4u;                       /* 0x15BC28 rts pops the return address */
    return 0;
}
