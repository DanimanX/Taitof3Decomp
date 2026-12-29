/* ROM 0x0029A0: pack camera/scroll words at A5-0x23FE and A5-0x23FA with mask
 * 0x0FFF0FFF | 0x50000000 and write to sprite RAM at 0x600024 and 0x608024. */
#include "pb_auto.h"

int Pb_0029A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;

    wr32(m, sp - 8u, r->d[0]);                  /* 0x0029A0 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, r->a[0]);

    d0 = ((uint32_t)rd16(m, a5 - 0x23FEu) << 16) | rd16(m, a5 - 0x23FAu); /* 0x0029A4..0x0029AA */
    d0 = (d0 & 0x0FFF0FFFu) | 0x50000000u;      /* 0x0029AE..0x0029B4 */
    wr32(m, 0x00600024u, d0);                   /* 0x0029BA..0x0029C0 */
    wr32(m, 0x00608024u, d0);                   /* 0x0029C2..0x0029C8 */

    r->a[7] = sp + 4u;                          /* 0x0029CA..0x0029CE movem.l (a7)+; rts */
    return 0;
}
