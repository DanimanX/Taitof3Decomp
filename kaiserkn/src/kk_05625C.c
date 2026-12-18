/* ROM 0x05625C: set A5+0x6350 to 0x90 if $60(A0).w < 0 else 0x88. */
#include "kk_auto.h"

int Kk_05625C(const f3mem_t *m, f3regs_t *r)
{
    int16_t w = (int16_t)rd16(m, r->a[0] + 0x60u);                  /* 0x05625C tst.w $60(a0) */

    if (w < 0) {                                                   /* 0x056260 bmi.b $56264 */
        wr16(m, r->a[5] + 0x6350u, 0x0090u);                       /* 0x056264 move.w #$90,$6350(a5) */
    } else {                                                       /* 0x056262 bra.b $5626c */
        wr16(m, r->a[5] + 0x6350u, 0x0088u);                       /* 0x05626C move.w #$88,$6350(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x05626A/0x056272 rts */
    return 0;
}
