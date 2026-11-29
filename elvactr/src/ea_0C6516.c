/* ROM 0x0C6516: publish the four per-player words just built at A5+0x1CA0..0x1CA6
 * into the display mirrors at A5-0x7F12..-0x7EFA, skipping each player whose
 * slot word (A5+0xA60/0xA24/0x9E8/0x9AC) is zero:
 *
 *   0C6516  tst.w $a60(a5) ; beq 0C6522
 *   0C651C  move.w $1ca0(a5), -$7f12(a5)
 *   0C6522  tst.w $a24(a5) ; beq 0C652E
 *   0C6528  move.w $1ca2(a5), -$7f0a(a5)
 *   0C652E  tst.w $9e8(a5) ; beq 0C653A
 *   0C6534  move.w $1ca4(a5), -$7f02(a5)
 *   0C653A  tst.w $9ac(a5) ; beq 0C6546
 *   0C6540  move.w $1ca6(a5), -$7efa(a5)
 *   0C6546  rts
 *
 * No register is touched; only those four Work RAM words change. */
#include "ea_auto.h"

int Ea_0C6516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 + 0x0A60u) != 0u)                    /* 0x0C6516 tst.w/beq */
        wr16(m, a5 - 0x7F12u, rd16(m, a5 + 0x1CA0u));   /* 0x0C651C */

    if (rd16(m, a5 + 0x0A24u) != 0u)                    /* 0x0C6522 */
        wr16(m, a5 - 0x7F0Au, rd16(m, a5 + 0x1CA2u));   /* 0x0C6528 */

    if (rd16(m, a5 + 0x09E8u) != 0u)                    /* 0x0C652E */
        wr16(m, a5 - 0x7F02u, rd16(m, a5 + 0x1CA4u));   /* 0x0C6534 */

    if (rd16(m, a5 + 0x09ACu) != 0u)                    /* 0x0C653A */
        wr16(m, a5 - 0x7EFAu, rd16(m, a5 + 0x1CA6u));   /* 0x0C6540 */

    r->a[7] = r->a[7] + 4u;                             /* 0x0C6546 rts */
    return 0;
}
