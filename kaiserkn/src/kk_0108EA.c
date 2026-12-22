/* ROM 0x0108EA: aerial attack 0x34/0x3E, start: input move check, then 0x010906 */
#include "kk_auto.h"

int Kk_0108EA(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    if ((int8_t)rd8(m, a2) >= 0) { r->pc = 0x010614u; return 0; }      /* 0x0108EA..0x0108EC tst.b (a2) ; bpl.w $10614 */
    push_long(m, r, 0x0108F4u);                                        /* 0x0108F0 jsr $74ee.w */
    if (Kk_0074EE(m, r) < 0) return -1;
    if ((rd8(m, a2 + 0x01u) & 0x20u) == 0u) { r->pc = 0x010906u; return 0; } /* 0x0108F4..0x0108FA btst.b #$5, $1(a2) ; beq.b $10906 */
    wr8(m, a2 + 0x01u, (uint8_t)(rd8(m, a2 + 0x01u) & 0xDFu));         /* 0x0108FC..0x010902 bclr.b #$5, $1(a2) ; bra.w $103d4 */
    r->pc = 0x0103D4u; return 0;
}
