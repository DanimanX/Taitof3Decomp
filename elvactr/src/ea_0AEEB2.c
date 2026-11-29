/* ROM 0x0AEEB2: take the object pointer at A4+4 (0x402494); if non-null,
 * clear the low words of its +0x10 flag word unless bit 5 of the byte is set,
 * then arm the countdown word A4+0x56 (0x4024E6) to 1.
 *
 *   0AEEB2  move.l  $4(a4),D0            ; D0 = *(uint32*)(A4+4)
 *   0AEEB6  beq.b   0AEECC              ; null -> straight to the rts (A0 untouched)
 *   0AEEB8  movea.l D0,A0
 *   0AEEBA  btst.b  #5,$10(a0)          ; bit 5 of byte A0+0x10
 *   0AEEC0  bne.b   0AEEC6              ; bit set -> keep the flag word
 *   0AEEC2  clr.w   $10(a0)             ; else clear the word at A0+0x10
 *   0AEEC6  move.w  #1,$56(a4)
 *   0AEECC  rts
 *
 * No saved registers, no stack frame: only D0, A0 and the two Work RAM
 * words change; A7 pops the return address. */
#include "ea_auto.h"

int Ea_0AEEB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    d0 = rd32(m, a4 + 0x0004u);                    /* 0x0AEEB2 move.l $4(a4),D0 */
    r->d[0] = d0;

    if (d0 != 0u) {                                /* 0x0AEEB6 beq.b 0AEECC */
        uint32_t a0 = d0;

        r->a[0] = a0;                              /* 0x0AEEB8 movea.l D0,A0 */
        if ((rd8(m, a0 + 0x0010u) & 0x20u) == 0u) { /* 0x0AEEBA btst.b #5,$10(a0) */
            wr16(m, a0 + 0x0010u, 0u);             /* 0x0AEEC2 clr.w $10(a0) */
        }
        wr16(m, a4 + 0x0056u, 1u);                 /* 0x0AEEC6 move.w #1,$56(a4) */
    }

    r->a[7] = r->a[7] + 4u;                        /* 0x0AEECC rts pops the caller PC */
    return 0;
}
