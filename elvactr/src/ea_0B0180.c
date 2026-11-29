/* ROM 0x0B0180: set the word at A4+0x52 to 0xFFF4, or to 0x000C when the word
 * at A4+0xAC is non-zero, then fall into the shared store tail at 0x0B016C
 * (`move.w d0,$52(a4) ; rts`) that it shares with 0x0B0160/0x0B0172/0x0B018E/
 * 0x0B019C (same "facing" test at A4+0xAC, other deltas: -8/-4/-0x10/+8).
 * D0's low word carries the stored value; only SP moves otherwise. */
#include "ea_auto.h"

int Ea_0B0180(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];                          /* 0x0B0180 move.w #$fff4, d0 */
    d0 = (d0 & 0xFFFF0000u) | 0xFFF4u;

    if (rd16(m, a4 + 0xACu) != 0)                   /* 0x0B0184 tst.w $ac(a4) ; 0x0B0188 beq.b */
        d0 = (d0 & 0xFFFF0000u) | 0x000Cu;          /* 0x0B018A neg.w d0 (neg 0xFFF4 = 0x000C) */

    wr16(m, a4 + 0x52u, (uint16_t)d0);              /* 0x0B016C move.w d0, $52(a4) */
    r->d[0] = d0;                                   /* 0x0B0170 rts leaves D0 modified */
    r->a[7] = r->a[7] + 4u;                         /* rts pops the return address */
    return 0;
}
