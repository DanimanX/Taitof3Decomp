/* ROM 0x0B0160: set field at A4+0x52 to 8 if A4+0xAC is non-zero, else 0xFFFFFFF8 */
#include "ea_auto.h"

int Ea_0B0160(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];                     /* 0x0B0160 move.w #$fff8, d0 */
    d0 = (d0 & 0xFFFF0000u) | 0xFFF8u;

    if (rd16(m, a4 + 0xACu) != 0)              /* 0x0B0164..0x0B0168 tst.w/beq.b */
        d0 = (d0 & 0xFFFF0000u) | 0x0008u;     /* 0x0B016A neg.w d0 */

    wr16(m, a4 + 0x52u, (uint16_t)d0);         /* 0x0B016C move.w d0, $52(a4) */
    r->d[0] = d0;                              /* 0x0B0170 rts leaves d0 modified */
    r->a[7] = r->a[7] + 4u;                    /* rts pops return address */
    return 0;
}
