/* ROM 0x13622A: initialize a data block at A0 based on index in A5-0x6104, if valid and A5+0x1CF8 > 0 */
#include "ea_auto.h"

int Ea_13622A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)rd16(m, a5 - 0x6104u);

    d0 &= 7;                                    /* 0x13622E andi.w #$7, d0 */
    r->d[0] = d0;                               /* 0x13622A move.w (zero-extends) */

    if (rd32(m, 0x136272u + (d0 << 2)) == 0)    /* 0x136232 tst.l ... beq.w */
        goto rts;

    if (rd16(m, a5 + 0x1CF8u) == 0)             /* 0x13623E tst.w ... beq.b */
        goto rts;

    a0 = rd32(m, a5 + 0x1D10u);                 /* 0x136244 movea.l */

    wr16(m, a0 - 2, 0); a0 -= 2;                /* 0x136248 clr.w -(a0) */
    wr16(m, a0 - 2, 0); a0 -= 2;                /* 0x13624A clr.w -(a0) */
    wr16(m, a0 - 2, rd16(m, 0x136292u + (d0 << 1))); a0 -= 2; /* 0x13624C */
    wr16(m, a0 - 2, 0x20); a0 -= 2;             /* 0x136254 move.w #$20, -(a0) */
    wr16(m, a0 - 2, 0xD0); a0 -= 2;             /* 0x136258 move.w #$D0, -(a0) */
    wr16(m, a0 - 2, 0); a0 -= 2;                /* 0x13625C clr.w -(a0) */
    wr16(m, a0 - 2, 0); a0 -= 2;                /* 0x13625E clr.w -(a0) */
    wr32(m, a0 - 4, rd32(m, 0x136272u + (d0 << 2))); a0 -= 4; /* 0x136260 */

    wr16(m, a5 + 0x1CF8u, (uint16_t)(rd16(m, a5 + 0x1CF8u) - 1)); /* 0x136268 */
    wr32(m, a5 + 0x1D10u, a0);                  /* 0x13626C move.l a0, $1d10(a5) */

rts:
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4;                      /* rts pops return address */
    return 0;
}
