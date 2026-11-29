/* ROM 0x0AEDC4: end of the sub-state, clear A4+0x52 and bit 13 of A4+0x5E,
 * retarget the script to 0x0AF55A with the cursor at A4+0x34, clear A4+0x44. */
#include "ea_auto.h"

int Ea_0AEDC4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w;

    wr16(m, a4 + 0x52u, 0u);                       /* 0x0AEDC4 clr.w $52(a4) */
    w = rd16(m, a4 + 0x5Eu);
    if ((w & 0x0004u) != 0u) {                     /* 0x0AEDC8 bftst $5e(a4){13:1} ; beq */
        w = (uint16_t)(w & (uint16_t)~0x0004u);    /* 0x0AEDD0 bfclr */
        wr16(m, a4 + 0x5Eu, w);
    }
    wr32(m, a4 + 0x1Cu, 0x000AF55Au);              /* 0x0AEDD6 move.l #$af55a,$1c(a4) */
    r->a[0] = a4 + 0x34u;                          /* 0x0AEDDE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                  /* 0x0AEDE2 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                       /* 0x0AEDE6 clr.w $44(a4) */
    r->a[7] += 4u;                                 /* 0x0AEDEA rts */
    return 0;
}
