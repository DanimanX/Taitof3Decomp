/* ROM 0x143F3C: if the A5+0x1CF0 display-list slot count is non-zero, push an
 * 18-byte entry (tag 0x021FA6, words 0,0,0x80,0x78,0x3A,0,0) backwards from the
 * A5+0x1D00 write pointer, then decrement the count and store the new pointer.
 * Always first pushes one byte of D0 onto the A6 byte stack. */
#include "ea_auto.h"

int Ea_143F3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t n;

    r->a[6] -= 1u;                                 /* 0x143F3C move.b d0,-(a6) */
    wr8(m, r->a[6], (uint8_t)r->d[0]);

    if (rd16(m, a5 + 0x1CF0u) == 0)                /* 0x143F3E tst.w/beq */
        goto done;

    a0 = rd32(m, a5 + 0x1D00u);                    /* 0x143F44 movea.l $1d00(a5),a0 */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x143F48 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x143F4A clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0x003Au);                /* 0x143F4C move.w #$3a,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0078u);                /* 0x143F50 move.w #$78,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0080u);                /* 0x143F54 move.w #$80,-(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x143F58 clr.w -(a0) */
    a0 -= 2u; wr16(m, a0, 0u);                     /* 0x143F5A clr.w -(a0) */
    a0 -= 4u; wr32(m, a0, 0x00021FA6u);            /* 0x143F5C move.l #$21fa6,-(a0) */

    n = rd16(m, a5 + 0x1CF0u);                     /* 0x143F62 subq.w #1,$1cf0(a5) */
    wr16(m, a5 + 0x1CF0u, (uint16_t)(n - 1u));
    wr32(m, a5 + 0x1D00u, a0);                     /* 0x143F66 move.l a0,$1d00(a5) */

done:
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x143F6A rts */
    return 0;
}
