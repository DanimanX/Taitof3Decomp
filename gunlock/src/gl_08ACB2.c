/* ROM 0x08ACB2: Offset the coordinates and clear the object when out of bounds. */
#include "gl_auto.h"

int Gl_08ACB2(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08ACB2 addi.w #$90,d0 */
    uint16_t x = (uint16_t)(r->d[0] + 0x90u);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | x;
    /* 0x08ACB6 cmpi.w #$120,d0 / 0x08ACBA bhi */
    if (x <= 0x120u) {
        /* 0x08ACBE addi.w #$f0,d1 */
        uint16_t y = (uint16_t)(r->d[1] + 0xF0u);
        r->d[1] = (r->d[1] & 0xFFFF0000u) | y;
        /* 0x08ACC2 cmpi.w #$1e0,d1 / 0x08ACC6 bhi */
        if (y <= 0x1E0u) {
            r->a[7] += 4u; /* 0x08ACCA rts */
            return 0;
        }
    }
    wr16(m, r->a[4], 0); /* 0x08AD24 clr.w (a4) */
    r->a[7] += 4u; /* 0x08AD26 rts */
    return 0;
}
