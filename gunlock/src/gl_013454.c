/* ROM 0x013454: clear the hardware control/status word pair at 0x4000D4..0x4000DF
 * (mask 0x4000D4, 0x4000DC, 0x4000DE) and set 0x4000D6 to $00F0. */
#include "gl_auto.h"

int Gl_013454(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];                        /* 0x408000 */

    /* 0x013454 andi.w #$fd00,$-7f2c(a5) -> 0x4000D4 */
    wr16(m, a5 - 0x7F2Cu, (uint16_t)(rd16(m, a5 - 0x7F2Cu) & 0xFD00u));

    /* 0x01345A ori.w #$0255,$-7f2c(a5) -> 0x4000D4 */
    wr16(m, a5 - 0x7F2Cu, (uint16_t)(rd16(m, a5 - 0x7F2Cu) | 0x0255u));

    /* 0x013460 andi.w #$0fff,$-7f22(a5) -> 0x4000DE */
    wr16(m, a5 - 0x7F22u, (uint16_t)(rd16(m, a5 - 0x7F22u) & 0x0FFFu));

    /* 0x013466 andi.w #$3fff,$-7f24(a5) -> 0x4000DC */
    wr16(m, a5 - 0x7F24u, (uint16_t)(rd16(m, a5 - 0x7F24u) & 0x3FFFu));

    /* 0x01346C move.w #$00f0,$-7f2a(a5) -> 0x4000D6 */
    wr16(m, a5 - 0x7F2Au, 0x00F0u);

    /* 0x013472 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
