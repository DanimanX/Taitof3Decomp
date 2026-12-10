/* ROM 0x08ACCC: Offset the coordinates and clear objects outside the smaller bounds. */
#include "gl_auto.h"

int Gl_08ACCC(const f3mem_t *m, f3regs_t *r)
{
    /* 0x08ACCC addi.w #$80,d0 */
    uint16_t x = (uint16_t)(r->d[0] + 0x80u);
    r->d[0] = set_word(r->d[0], x);
    /* 0x08ACD0 cmpi.w #$100,d0 / 0x08ACD4 bhi */
    if (x <= 0x100u) {
        /* 0x08ACD8 addi.w #$b0,d1 */
        uint16_t y = (uint16_t)(r->d[1] + 0xB0u);
        r->d[1] = set_word(r->d[1], y);
        /* 0x08ACDC cmpi.w #$160,d1 / 0x08ACE0 bhi */
        if (y <= 0x160u) {
            r->a[7] += 4u; /* 0x08ACE4 rts */
            return 0;
        }
    }
    wr16(m, r->a[4], 0); /* 0x08AD24 clr.w (a4) */
    r->a[7] += 4u; /* 0x08AD26 rts */
    return 0;
}
