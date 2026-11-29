/* ROM 0x143D0E: per-frame tick of the stage-end "COMPLETED" caption: it calls
 * the caption/record builder 0x143E84 (an immediate rts unless A5+0x34FE is
 * clear) and then the 1/4-rate A5+0x34FC timer with the backdrop repaint
 * routine 0x132A62:
 *
 *   143D0E  bsr.w $143e84
 *   143D12  jsr   $132a62.l
 *   143D18  rts
 *
 * Ea_143E84's capture stops at the 0x143F3E tail entry, so when the gate was
 * clear this routine finishes the 4th 18-byte ring record there and performs
 * the rts at 0x143F6A itself. */
#include "ea_auto.h"

int Ea_143D0E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint16_t gate = rd16(m, a5 + 0x34FEu);

    /* 0x143D0E bsr.w $143e84 : Ea_143E84 pops the return address when the gate
     * is set; with the gate clear it stops at 0x143F3E with SP still holding it. */
    push_long(m, r, 0x00143D12u);
    Ea_143E84(m, r);

    if (gate == 0u) {
        /* 0x143F3E tst.w $1cf0(a5) ; 0x143F42 beq.b $143f6a */
        if (rd16(m, a5 + 0x1CF0u) != 0u) {
            uint32_t a0 = rd32(m, a5 + 0x1D00u);    /* 0x143F44 movea.l $1d00(a5),a0 */

            wr16(m, a0 - 2u, 0u);                   /* 0x143F48 clr.w -(a0) */
            wr16(m, a0 - 4u, 0u);                   /* 0x143F4A clr.w -(a0) */
            wr16(m, a0 - 6u, 0x003Au);              /* 0x143F4C move.w #$3a,-(a0) */
            wr16(m, a0 - 8u, 0x0078u);               /* 0x143F50 move.w #$78,-(a0) */
            wr16(m, a0 - 10u, 0x0080u);             /* 0x143F54 move.w #$80,-(a0) */
            wr16(m, a0 - 12u, 0u);                  /* 0x143F58 clr.w -(a0) */
            wr16(m, a0 - 14u, 0u);                  /* 0x143F5A clr.w -(a0) */
            wr32(m, a0 - 18u, 0x00021FA6u);         /* 0x143F5C move.l #$21fa6,-(a0) */
            wr16(m, a5 + 0x1CF0u,
                 (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u)); /* 0x143F62 subq.w #1 */
            wr32(m, a5 + 0x1D00u, a0 - 18u);        /* 0x143F66 move.l a0,$1d00(a5) */
            r->a[0] = a0 - 18u;
        }
        r->a[7] += 4u;                              /* 0x143F6A rts */
    }

    /* 0x143D12 jsr $132a62.l */
    push_long(m, r, 0x00143D18u);
    Ea_132A62(m, r);
    r->a[7] += 4u;                                  /* 0x143D18 rts */
    return 0;
}
