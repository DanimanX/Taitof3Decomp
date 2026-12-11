/* ROM 0x086474: select a state handler pointer from table 0x086484 into A4+0xA4 when A4+0xAE >= 0. */
#include "gl_auto.h"

int Gl_086474(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if ((int16_t)rd16(m, a4 + 0x00AEu) >= 0) {          /* 0x086474 tst.w $ae(a4) ; 0x086478 bmi.b $8649c */
        int16_t idx = (int16_t)(uint16_t)r->d[0];
        wr32(m, a4 + 0x00A4u,                           /* 0x08647A move.l $8(pc,d0.w*4),$a4(a4) */
             rd32(m, (uint32_t)(0x00086484u + (int32_t)idx * 4)));
    }
    r->a[7] += 4u;                                      /* 0x086482 / 0x08649C rts */
    return 0;
}
