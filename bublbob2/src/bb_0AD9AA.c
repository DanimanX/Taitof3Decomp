/* ROM 0x0AD9AA: move the record at A4 up by 2 (word A4+6) while it is below
 * -200, then clear its first long (end of the effect). */
#include "bb_auto.h"

int Bb_0AD9AA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int16_t y = (int16_t)rd16(m, a4 + 6u);

    if (y > -200)                               /* 0x0AD9AA cmpi.w #$ff38,6(a4) ; ble */
        wr16(m, a4 + 6u, (uint16_t)(y - 2));    /* 0x0AD9B2 subq.w #2 */
    else
        wr32(m, a4, 0u);                        /* 0x0AD9B8 clr.l (a4) */
    r->a[7] += 4u;                              /* rts */
    return 0;
}
