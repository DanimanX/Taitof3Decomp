/* ROM 0x016B34: fighter state dispatcher: clear A2+0x1A and bit 2 of A2+1, then dispatch A2+0x58 via PC-relative jump table 0x016B4C. */
#include "kk_auto.h"

int Kk_016B34(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint16_t st, disp;
    uint32_t target;

    wr16(m, a2 + 0x1Au, 0u);                                       /* 0x016B34 clr.w $1a(a2) */
    wr8(m, a2 + 1u, (uint8_t)(rd8(m, a2 + 1u) & ~0x04u));          /* 0x016B38 bclr.b #$2, $1(a2) */
    st = rd16(m, a2 + 0x58u);                                      /* 0x016B3E move.w $58(a2), d0 */
    disp = rd16(m, 0x00016B4Cu + (uint32_t)(int32_t)(int16_t)(st * 2u)); /* 0x016B42..0x016B44 add.w d0, d0 ; move.w $16b4c(pc, d0.w), d0 */
    r->d[0] = set_word(r->d[0], disp);
    target = (uint32_t)(0x00016B4C + (int32_t)(int16_t)disp);      /* 0x016B48 jmp $16b4c(pc, d0.w) */

    switch (target) {
    case 0x00016C6Cu:
        return Kk_016C6C(m, r);
    default:
        /* remaining 0x016B4C table entries (no capture reaches them yet, not counted) */
        return -1;
    }
}
