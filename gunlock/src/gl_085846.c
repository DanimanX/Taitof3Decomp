/* ROM 0x085846: select a state handler pointer from table 0x085856 into A4+0xE4 when A4+0xEA >= 0. */
#include "gl_auto.h"

int Gl_085846(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x00EAu) >= 0) {          /* 0x085846 tst.w $ea(a4) ; 0x08584A bmi.b $8586e */
        int16_t idx = (int16_t)(uint16_t)r->d[0];
        wr32(m, a4 + 0x00E4u,                           /* 0x08584C move.l $8(pc,d0.w*4),$e4(a4) */
             rd32(m, (uint32_t)(0x00085856u + (int32_t)idx * 4)));
    }
    r->a[7] += 4u;                                      /* 0x085854 / 0x08586E rts */
    return 0;
}
