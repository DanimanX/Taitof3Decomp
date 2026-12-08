/* ROM 0x013000: clear/reset a small block of driver state in Work RAM (two long
 * counters, a byte pair and a word flag around 0x4000A8..0x4000CD and
 * 0x403912..0x403918) with zero / 0x80 values, then rts. */
#include "gl_auto.h"

int Gl_013000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];

    (void)d0;

    /* 0x013000 moveq #$0,d0 */
    r->d[0] = 0u;

    /* 0x013002 move.l d0,-$7f54(a5)  -> 0x4000AC */
    wr32(m, a5 - 0x7F54u, 0u);
    /* 0x013006 move.l d0,-$7f58(a5)  -> 0x4000A8 */
    wr32(m, a5 - 0x7F58u, 0u);
    /* 0x01300A move.b d0,-$7f34(a5)  -> 0x4000CC */
    wr8(m, a5 - 0x7F34u, 0u);
    /* 0x01300E move.b #$80,-$7f33(a5) -> 0x4000CD */
    wr8(m, a5 - 0x7F33u, 0x80u);

    /* 0x013014 move.l d0,-$46ec(a5)  -> 0x403914 */
    wr32(m, a5 - 0x46ECu, 0u);
    /* 0x013018 move.l d0,-$46e8(a5)  -> 0x403918 */
    wr32(m, a5 - 0x46E8u, 0u);
    /* 0x01301C move.w #$80,-$46ee(a5) -> 0x403912 */
    wr16(m, a5 - 0x46EEu, 0x0080u);

    /* 0x013022 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
