/* ROM 0x026920: conditionally set byte at A4+0xD0 to 0xFF, then clear words at A4+0x82 and A4+0x9A */
#include "gl_auto.h"

int Gl_026920(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t v;

    v = rd8(m, a4 + 0xD0u);                     /* 0x026920 tst.b */
    if ((v & 0x80u) == 0u) {                    /* 0x026924 bmi.b */
        wr8(m, a4 + 0xD0u, 0xFFu);              /* 0x026926 st.b */
    }
    wr16(m, a4 + 0x82u, 0u);                    /* 0x02692A / 0x026934 clr.w */
    wr16(m, a4 + 0x9Au, 0u);                    /* 0x02692E / 0x026938 clr.w */

    r->a[7] = sp + 4u;                          /* 0x02693C rts */
    return 0;
}
