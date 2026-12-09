/* ROM 0x077732: recompute the x-axis approach speed of the A4 object from the
 * distance between the target $7C(A4) and the position $8(A4): the distance/2
 * goes to $88(A4) (the "close enough" window) and the distance>>5, clamped to
 * +-0x600, to the speed $70(A4). */
#include "gl_auto.h"

int Gl_077732(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0, d1;

    /* 0x077732 move.l $7c(a4),d0 ; 0x077736 sub.l $8(a4),d0 ;
     * 0x07773A move.l d0,d1 ; 0x07773C bpl.b $77740 ; 0x07773E neg.l d0 */
    d0 = rd32(m, a4 + 0x7Cu) - rd32(m, a4 + 0x08u);
    d1 = d0;
    if ((d0 & 0x80000000u) != 0u)
        d0 = 0u - d0;

    d0 = (uint32_t)((int32_t)d0 >> 1);                  /* 0x077740 asr.l #$1,d0 */
    wr32(m, a4 + 0x88u, d0);                           /* 0x077742 move.l d0,$88(a4) */

    d1 = (uint32_t)((int32_t)d1 >> 5);                 /* 0x077746 asr.l #$5,d1 */
    if ((d1 & 0x80000000u) == 0u) {                    /* 0x077748/0x07774A bmi.b $7775c */
        if ((int32_t)d1 < 0x00000600)                  /* 0x07774C cmpi.l #$600,d1 ; 0x077752 blt */
            goto store;
        d1 = 0x00000600u;                              /* 0x077754 move.l #$600,d1 */
    } else {
        if ((int32_t)d1 > (int32_t)0xFFFFFA00u)        /* 0x07775C cmpi.l #$fffffa00 ; 0x077762 bgt */
            goto store;
        d1 = 0xFFFFFA00u;                              /* 0x077764 move.l #$fffffa00,d1 */
    }
store:
    wr32(m, a4 + 0x70u, d1);                           /* 0x07776A move.l d1,$70(a4) */

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] = sp + 4u;                                 /* 0x07776E rts */
    return 0;
}
