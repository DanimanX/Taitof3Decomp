/* ROM 0x0D1598: latch visibility bit 2/(+0x6A bit 6) once Y <= -16 while boss *(A5+0x6EF8) mode +0x3E == 0. */
#include "bb_auto.h"

int Bb_0D1598(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint32_t a0;

    wr32(m, r->a[7] - 16u, r->d[0]);           /* 0x0D1598 movem.l d0-d1/a0-a1,-(a7) */
    wr32(m, r->a[7] - 12u, r->d[1]);
    wr32(m, r->a[7] - 8u, r->a[0]);
    wr32(m, r->a[7] - 4u, r->a[1]);
    a0 = rd32(m, a5 + 0x6EF8u);                /* 0x0D159C */
    if (rd16(m, a0 + 0x3Eu) == 0u &&           /* 0x0D15A0-0x0D15A6 */
        !(rd8(m, a6 + 0x6Au) & 0x40u)) {       /* 0x0D15A8-0x0D15AE */
        int16_t y = (int16_t)rd16(m, a6 + 0x0Au);

        wr8(m, a6, rd8(m, a6) & (uint8_t)~0x04u); /* 0x0D15B0 bclr.b #$2,(a6) */
        if (y < 0 && y <= -16) {               /* 0x0D15B4-0x0D15C0 tst.w/bpl, cmpi.w #$fff0/bgt */
            wr8(m, a6 + 0x6Au, (uint8_t)(rd8(m, a6 + 0x6Au) | 0x40u)); /* 0x0D15C2 */
            wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u)); /* 0x0D15C8 */
        }
    }
    r->a[7] += 4u;                             /* 0x0D15CC-0x0D15D0 movem.l (a7)+ ; rts */
    return 0;
}
