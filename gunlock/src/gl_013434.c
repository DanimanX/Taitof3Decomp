/* ROM 0x013434: configure video/scroll control bits and constant 0x00F0 at A5-0x7F2C..A5-0x7F22. */
#include "gl_auto.h"

int Gl_013434(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    /* 0x013434  andi.w #$fd00, -$7f2c(a5) */
    /* 0x01343A  ori.w  #$2ff, -$7f2c(a5) */
    wr16(m, a5 - 0x7F2Cu, (uint16_t)((rd16(m, a5 - 0x7F2Cu) & 0xFD00u) | 0x02FFu));
    /* 0x013440  ori.w  #$f000, -$7f22(a5) */
    wr16(m, a5 - 0x7F22u, (uint16_t)(rd16(m, a5 - 0x7F22u) | 0xF000u));
    /* 0x013446  andi.w #$3fff, -$7f24(a5) */
    wr16(m, a5 - 0x7F24u, (uint16_t)(rd16(m, a5 - 0x7F24u) & 0x3FFFu));
    /* 0x01344C  move.w #$f0, -$7f2a(a5) */
    wr16(m, a5 - 0x7F2Au, 0x00F0u);

    r->a[7] += 4u;                              /* 0x013452 rts */
    return 0;
}
