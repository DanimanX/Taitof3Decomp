/* ROM 0x09A95A: decrement timer +0x70; if < 0 clear (A4) (0x09A7F8), else add scroll delta -0x294C(A5) to +0x0C(A4). */
#include "gl_auto.h"

int Gl_09A95A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;
    uint32_t d0;

    w = (uint16_t)(rd16(m, a4 + 0x70u) - 1u);       /* 0x09A95A subq.w #$1,$70(a4) */
    wr16(m, a4 + 0x70u, w);
    if ((int16_t)w < 0) {                           /* 0x09A95E bmi.w $9a7f8 */
        wr16(m, a4, 0u);                            /* 0x09A7F8 clr.w (a4) */
        r->a[7] += 4u;                              /* 0x09A7FA rts */
        return 0;
    }

    d0 = rd32(m, r->a[5] - 0x294Cu);                /* 0x09A962 move.l -$294c(a5),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) + d0);  /* 0x09A966 add.l d0,$c(a4) */
    r->a[7] += 4u;                                  /* 0x09A96A rts */
    return 0;
}
