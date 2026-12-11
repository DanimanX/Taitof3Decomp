/* ROM 0x08550E: select a state handler pointer from table 0x08551E into A4+0xC4 when A4+0xCA >= 0. */
#include "gl_auto.h"

int Gl_08550E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x00CAu) >= 0) {          /* 0x08550E tst.w $ca(a4) ; 0x085512 bmi.b $85536 */
        int16_t idx = (int16_t)(uint16_t)r->d[0];
        wr32(m, a4 + 0x00C4u,                           /* 0x085514 move.l $8(pc,d0.w*4),$c4(a4) */
             rd32(m, (uint32_t)(0x0008551Eu + (int32_t)idx * 4)));
    }
    r->a[7] += 4u;                                      /* 0x08551C / 0x085536 rts */
    return 0;
}
