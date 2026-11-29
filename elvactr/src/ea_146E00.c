/* ROM 0x146E00: if the A5+0x1CF0 display-list slot count is non-zero, push an
 * 18-byte entry (tag 0x028562, words 0,0,0x58,0x28,0xDC,0,0) backwards from the
 * A5+0x1D00 write pointer, then decrement the count and store the new pointer. */
#include "ea_auto.h"

int Ea_146E00(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t n;

    if (rd16(m, a5 + 0x1CF0u) == 0)                /* 0x146E00 tst.w/beq */
        goto done;

    a0 = rd32(m, a5 + 0x1D00u);                    /* 0x146E06 movea.l $1d00(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x146E0A clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x146E0C clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x00DCu);                /* 0x146E0E move.w #$dc,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0028u);                /* 0x146E12 move.w #$28,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0058u);                /* 0x146E16 move.w #$58,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x146E1A clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x146E1C clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, 0x00028562u);            /* 0x146E1E move.l #$28562,-(a0) */

    n = rd16(m, a5 + 0x1CF0u);                     /* 0x146E24 subq.w #1,$1cf0(a5) */
    wr16(m, a5 + 0x1CF0u, (uint16_t)(n - 1u));
    wr32(m, a5 + 0x1D00u, a0);                     /* 0x146E28 move.l a0,$1d00(a5) */

done:
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x146E2C rts */
    return 0;
}
