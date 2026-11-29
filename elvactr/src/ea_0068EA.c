/* ROM 0x0068EA: seed D2/D3 with -4 / -0x100 and turn A1 into the row base of
 * a 0x80-byte-stride table selected by D0: A1 = A1 + D1.w*4 - 4 + ((D0.w-1)<<7),
 * where the D0.w-1 index is computed in the low word of D4 (adds signed).
 *
 *   0068EA  move.w #$FFFC,D2        select the "-4" variant
 *   0068EE  move.w #$FF00,D3        select the "-0x100" variant
 *   0068F2  lea.l -4(A1,D1.w*4),A1  brief ext word $14FC: D1.w, scale 4, disp -4
 *   0068F6  move.w D0,D4            copy the selector word (D4 high word kept)
 *   0068F8  subq.w #1,D4            index = D0.w - 1
 *   0068FA  lsl.w  #7,D4            index * 0x80 (row stride)
 *   0068FC  adda.w D4,A1            A1 += sign-extended low word of D4
 *   0068FE  rts
 *
 * No memory is touched and no callee is called: only D2.w, D3.w, D4 and A1
 * change; D0, D1, D5-D7, A0 and A2-A6 are untouched. */
#include "ea_auto.h"

int Ea_0068EA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d4;
    int32_t idx;

    (void)m;

    r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x0000FFFcu; /* 0x0068EA move.w #$FFFC,D2 */
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0x0000FF00u; /* 0x0068EE move.w #$FF00,D3 */

    /* 0x0068F2 lea.l -4(A1,D1.w*4),A1 */
    idx = (int32_t)(int16_t)(d1 & 0xFFFFu);
    r->a[1] = r->a[1] + (uint32_t)(idx * 4 - 4);

    d4 = r->d[4];
    d4 = (d4 & 0xFFFF0000u) | (d0 & 0x0000FFFFu);          /* 0x0068F6 move.w D0,D4 */
    d4 = (d4 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((d4 - 1u) & 0xFFFFu);        /* 0x0068F8 subq.w #1,D4 */
    d4 = (d4 & 0xFFFF0000u) |
         (uint32_t)(uint16_t)((d4 << 7) & 0xFFFFu);        /* 0x0068FA lsl.w #7,D4 */
    r->d[4] = d4;                                          /* D4 high word preserved */

    /* 0x0068FC adda.w D4,A1: the word source is sign-extended */
    r->a[1] = r->a[1] + (uint32_t)(int32_t)(int16_t)(d4 & 0xFFFFu);

    r->a[7] = r->a[7] + 4u;                                /* 0x0068FE rts */
    return 0;
}
