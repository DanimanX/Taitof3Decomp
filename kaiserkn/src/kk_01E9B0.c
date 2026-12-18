/* ROM 0x01E9B0: if opponent A3+0x60 < 0, set A2+0x64=0x1E, A5+0x13A8=0x200, and A5+0x139A=0xFF. */
#include "kk_auto.h"

int Kk_01E9B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint32_t a5 = r->a[5];

    if ((int16_t)rd16(m, a3 + 0x60u) < 0) {                        /* 0x01E9B0..0x01E9B4 tst.w $60(a3) ; bpl.b $1e9c6 */
        wr16(m, a2 + 0x64u, 0x001Eu);                              /* 0x01E9B6 move.w #$1e,$64(a2) */
        wr16(m, a5 + 0x13A8u, 0x0200u);                            /* 0x01E9BC move.w #$200,$13a8(a5) */
        wr8(m, a5 + 0x139Au, 0xFFu);                               /* 0x01E9C2 st.b $139a(a5) */
    }
    r->a[7] += 4u;                                                 /* 0x01E9C6 rts */
    return 0;
}
