/* ROM 0x0C1D48: rebase a world/scroll coordinate against the A5+0x1BAC origin:
 * D1 = (D0 - origin) & 0x1FFFF lands at A5+0x1BB0, the page-aligned part
 * ((D0 - origin) & 0xFFFE0000) at A5+0x1BDC, and the page size 0x20000 at
 * A5+0x1BE0.
 *
 *   0C1D48  sub.l $1bac(a5),d0
 *   0C1D4C  d1 = d0 ; andi.l #$1ffff,d1 ; A5+0x1BB0 = d1
 *   0C1D58  andi.l #$fffe0000,d0 ; A5+0x1BDC = d0
 *   0C1D62  move.l #$20000,A5+0x1BE0 ; rts
 */
#include "ea_auto.h"

int Ea_0C1D48(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t d0, d1;

    d0 = r->d[0] - rd32(m, a5 + 0x1BACu);          /* 0x0C1D48 sub.l $1bac(a5),d0 */
    r->d[0] = d0;

    d1 = d0 & 0x0001FFFFu;                         /* 0x0C1D4C move.l d0,d1 ; andi.l */
    r->d[1] = d1;
    wr32(m, a5 + 0x1BB0u, d1);                     /* 0x0C1D54 move.l d1,$1bb0(a5) */

    d0 &= 0xFFFE0000u;                             /* 0x0C1D58 andi.l #$fffe0000,d0 */
    r->d[0] = d0;
    wr32(m, a5 + 0x1BDCu, d0);                     /* 0x0C1D5E move.l d0,$1bdc(a5) */
    wr32(m, a5 + 0x1BE0u, 0x00020000u);            /* 0x0C1D62 move.l #$20000,$1be0(a5) */

    r->a[7] += 4u;                                 /* 0x0C1D6A rts */
    return 0;
}
