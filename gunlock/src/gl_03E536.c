/* ROM 0x03E536: once the +0x26(A4) counter has gone negative, latch the
 * 0x03E548 state vector at +0x4(A4) and stamp the +0xf2(A4) flag, then enter
 * 0x03E548 (both ways end there):
 *
 *   03E536  tst.w  $26(a4) ; bmi.b $3e548
 *   03E53C  move.l #$3e548, $4(a4) ; st.b $f2(a4)
 */
#include "gl_auto.h"

int Gl_03E536(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x03E536 tst.w $26(a4) ; 0x03E53A bmi.b $3e548 */
    if ((int16_t)rd16(m, a4 + 0x0026u) < 0) {
        return Gl_03E548(m, r);                     /* tail jump */
    }
    /* 0x03E53C move.l #$3e548, $4(a4) */
    wr32(m, a4 + 0x0004u, 0x0003E548u);
    /* 0x03E544 st.b $f2(a4) */
    wr8(m, a4 + 0x00F2u, 0xFFu);
    /* fall through into 0x03E548 */
    return Gl_03E548(m, r);
}
