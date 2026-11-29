/* ROM 0x0BEB46: copy one long out of the 3-entry ROM table at 0x0BEB5C into
 * both staging longs A4+0x52 and A4+0x56, selecting the entry with the word at
 * A4+0x4E (index 0..2, sign-extended, scaled by 4):
 *
 *   0BEB46  move.w 0x4E(A4),D0            ; word -> Dn sign-extends into D0
 *   0BEB4A  move.l (0x10,PC,D0.w*4),D0    ; brief indexed EA, ext word 0x0410
 *                                         ;   = 0x0BEB4C + 0x10 + D0.w*4 = 0x0BEB5C
 *   0BEB4E  nop
 *   0BEB50  nop
 *   0BEB52  move.l D0,0x52(A4)
 *   0BEB56  move.l D0,0x56(A4)
 *   0BEB5A  rts
 *
 * ROM 0x0BEB5C table: [0]=0x00038000 [1]=0x00028000 [2]=0x00030000 (entry 3 is
 * already code, so the table has exactly 3 longs). Only D0 and the two Work RAM
 * longs change; A4 is read only. */
#include "ea_auto.h"

int Ea_0BEB46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int32_t  idx;
    uint32_t d0;

    /* 0x0BEB46 move.w 0x4E(A4),D0 : word move to a data register sign-extends */
    idx = (int32_t)(int16_t)rd16(m, a4 + 0x004Eu);
    d0  = (uint32_t)idx;
    r->d[0] = d0;

    r->d[0] = rd32(m, 0x0BEB5Cu + (uint32_t)(idx * 4));  /* 0x0BEB4A move.l (0x10,PC,D0.w*4),D0 */

    /* 0x0BEB4E nop ; 0x0BEB50 nop */

    wr32(m, a4 + 0x0052u, r->d[0]);                      /* 0x0BEB52 move.l D0,0x52(A4) */
    wr32(m, a4 + 0x0056u, r->d[0]);                      /* 0x0BEB56 move.l D0,0x56(A4) */

    r->a[7] += 4u;                                       /* 0x0BEB5A rts */
    return 0;
}
