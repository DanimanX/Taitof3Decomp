/* ROM 0x0309C6: lock-on laser wait dispatch (idle trail draw or transition to 0x0309DC) */
#include "gl_auto.h"

int Gl_0309C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0309C6 tst.w $30(a4) ; 0x0309CA bne.b $309d0 */
    if (rd16(m, a4 + 0x30u) == 0u) {
        /* 0x0309CC bra.w $31142 */
        return Gl_031142(m, r);
    }

    /* 0x0309D0 (no capture reaches it yet, not counted) */
    wr16(m, a4 + 0x5Eu, 0xFFD6u);
    wr32(m, a4, 0x000309DCu);
    return Gl_0309DC(m, r);
}
