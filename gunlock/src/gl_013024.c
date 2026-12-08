/* ROM 0x013024: clear a block of driver Work RAM state (two long pairs plus
 * flag bytes at A5-0x7F50..A5-0x7F2D and A5-0x44EC..A5-0x44E8) and set the
 * byte at A5-0x7F2D to $80, then rts. */
#include "gl_auto.h"

int Gl_013024(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    /* 0x013024 moveq #$0,d0 */
    r->d[0] = 0u;
    d0 = 0u;

    /* 0x013026 move.l d0,$4000B0 (A5-0x7F50) */
    wr32(m, a5 - 0x7F50u, d0);
    /* 0x01302A move.l d0,$4000B4 (A5-0x7F4C) */
    wr32(m, a5 - 0x7F4Cu, d0);
    /* 0x01302E move.b d0,$4000CE (A5-0x7F32) */
    wr8(m, a5 - 0x7F32u, (uint8_t)(d0 & 0xFFu));
    /* 0x013032 move.b #$80,$4000D3 (A5-0x7F2D) */
    wr8(m, a5 - 0x7F2Du, 0x80u);

    /* 0x013038 move.l d0,$403B14 (A5-0x44EC) */
    wr32(m, a5 - 0x44ECu, d0);
    /* 0x01303C move.l d0,$403B18 (A5-0x44E8) */
    wr32(m, a5 - 0x44E8u, d0);
    /* 0x013040 move.w #$80,$403B16 (A5-0x44EE) */
    wr16(m, a5 - 0x44EEu, 0x0080u);

    /* 0x013046 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
