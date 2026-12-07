/* ROM 0x00288C: Set video/scroll control flag bits in Work RAM (0x4000DC..0x4000E8) */
#include "gl_auto.h"

int Gl_00288C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->d[0] = set_word(r->d[0], 0x2000u);        /* 0x00288C move.w #$2000, d0 */
    wr16(m, a5 - 0x7F1Eu, rd16(m, a5 - 0x7F1Eu) | 0x2000u); /* 0x002890 or.w d0, -$7f1e(a5) */
    wr16(m, a5 - 0x7F1Cu, rd16(m, a5 - 0x7F1Cu) | 0x2000u); /* 0x002894 or.w d0, -$7f1c(a5) */
    wr16(m, a5 - 0x7F1Au, rd16(m, a5 - 0x7F1Au) | 0x2000u); /* 0x002898 or.w d0, -$7f1a(a5) */
    wr16(m, a5 - 0x7F18u, rd16(m, a5 - 0x7F18u) | 0x2000u); /* 0x00289C or.w d0, -$7f18(a5) */
    wr16(m, a5 - 0x7F24u, rd16(m, a5 - 0x7F24u) | 0x2000u); /* 0x0028A0 or.w d0, -$7f24(a5) */
    r->d[0] = set_word(r->d[0], 0x0200u);        /* 0x0028A4 move.w #$200, d0 */
    wr16(m, a5 - 0x7F22u, rd16(m, a5 - 0x7F22u) | 0x0200u); /* 0x0028A8 or.w d0, -$7f22(a5) */
    r->a[7] += 4u;                               /* 0x0028AC rts */
    return 0;
}
