/* ROM 0x00141C: arm the sound boot/reset timer (A5-0x7F5C = 0xFF, A5-0x7F5A = 0) if bit 7 of A5-0x7F5C is clear. */
#include "gl_auto.h"

int Gl_00141C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) == 0u) { /* 0x00141C..0x001420 tst.b -$7f5c(a5) ; bmi.b $142a */
        wr8(m, a5 - 0x7F5Cu, 0xFFu);           /* 0x001422 st.b -$7f5c(a5) */
        wr16(m, a5 - 0x7F5Au, 0u);             /* 0x001426 clr.w -$7f5a(a5) */
    }
    r->a[7] += 4u;                             /* 0x00142A rts */
    return 0;
}
