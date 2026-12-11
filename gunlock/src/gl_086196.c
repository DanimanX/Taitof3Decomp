/* ROM 0x086196: select a state handler pointer from table 0x0861A6 into A4+0x84 when A4+0x8E >= 0. */
#include "gl_auto.h"

int Gl_086196(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x008Eu) >= 0) {          /* 0x086196 tst.w $8e(a4) ; 0x08619A bmi.b $861be */
        int16_t idx = (int16_t)(uint16_t)r->d[0];
        wr32(m, a4 + 0x0084u,                           /* 0x08619C move.l $8(pc,d0.w*4),$84(a4) */
             rd32(m, (uint32_t)(0x000861A6u + (int32_t)idx * 4)));
    }
    r->a[7] += 4u;                                      /* 0x0861A4 / 0x0861BE rts */
    return 0;
}
