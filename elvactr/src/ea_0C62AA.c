/* ROM 0x0C62AA: clamp the camera rail value at A5+0x1C00 into the [start,end]
 * window at A5+0x1C06/A5+0x1C08 and publish the two clamps at A5+0x1BD0 and
 * A5+0x1BD2. When A5+0x1BC0 is set the window is re-initialised first
 * (start 0, end 0x7FFF):
 *
 *   0C62AA  tst.w $1bc0(a5) ; beq.b $c62ba
 *   0C62B0  clr.w $1c06(a5) ; move.w #$7fff,$1c08(a5)
 *   0C62BA  d0 = w[$1c00] ; d1 = d0
 *   0C62C0  if d0 > w[$1c06] (unsigned) d1 = w[$1c06] ; w[$1bd0] = d1
 *   0C62CE  d1 = d0 ; if d0 > w[$1c08] (unsigned) d1 = w[$1c08] ; w[$1bd2] = d1
 *   0C62DE  rts
 */
#include "ea_auto.h"

int Ea_0C62AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    if (rd16(m, a5 + 0x1BC0u) != 0u) {             /* 0x0C62AA tst.w ; 0x0C62AE beq */
        wr16(m, a5 + 0x1C06u, 0u);                 /* 0x0C62B0 clr.w $1c06(a5) */
        wr16(m, a5 + 0x1C08u, 0x7FFFu);            /* 0x0C62B4 move.w #$7fff */
    }

    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a5 + 0x1C00u); /* 0x0C62BA */
    r->d[0] = d0;
    d1 = d0;                                       /* 0x0C62BE move.w d0,d1 */
    if ((uint16_t)d0 > rd16(m, a5 + 0x1C06u))      /* 0x0C62C0 cmp.w ; 0x0C62C4 bls */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0x1C06u); /* 0x0C62C6 */
    wr16(m, a5 + 0x1BD0u, (uint16_t)d1);           /* 0x0C62CA */

    d1 = d0;                                       /* 0x0C62CE move.w d0,d1 */
    if ((uint16_t)d0 > rd16(m, a5 + 0x1C08u))      /* 0x0C62D0 cmp.w ; 0x0C62D4 bls */
        d1 = (d1 & 0xFFFF0000u) | rd16(m, a5 + 0x1C08u); /* 0x0C62D6 */
    wr16(m, a5 + 0x1BD2u, (uint16_t)d1);           /* 0x0C62DA */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                 /* 0x0C62DE rts */
    return 0;
}
