/* ROM 0x0B0172: set the word at A4+0x52 to 0xFFFC, or to 0x0004 when the word
 * at A4+0xAC is non-zero, then fall into the shared store tail at 0x0B016C
 * (`move.w d0,$52(a4) ; rts`) that it shares with 0x0B0160/0x0B0180/0x0B018E/
 * 0x0B019C (same test, other deltas). D0's low word carries the stored value. */
#include "ea_auto.h"

int Ea_0B0172(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];                     /* 0x0B0172 move.w #$fffc, d0 */
    d0 = (d0 & 0xFFFF0000u) | 0xFFFCu;

    if (rd16(m, a4 + 0xACu) != 0)              /* 0x0B0176..0x0B017A tst.w/beq.b */
        d0 = (d0 & 0xFFFF0000u) | 0x0004u;     /* 0x0B017C neg.w d0 */

    wr16(m, a4 + 0x52u, (uint16_t)d0);         /* 0x0B016C move.w d0, $52(a4) */
    r->d[0] = d0;                              /* 0x0B0170 rts leaves d0 modified */
    r->a[7] = r->a[7] + 4u;                    /* rts pops the return address */
    return 0;
}
