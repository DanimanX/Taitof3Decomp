/* ROM 0x0442E6: write a jump target to (A6), set a word at A6+0xE, then decrement it */
#include "kk_auto.h"

int Kk_0442E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    /* 0x0442E6: move.l #$442f2, (a6) */
    wr32(m, a6, 0x000442F2u);

    /* 0x0442EC: move.w #$72, $e(a6) */
    wr16(m, a6 + 0x000Eu, 0x0072u);

    /* 0x0442F2: subq.w #$1, $e(a6) */
    wr16(m, a6 + 0x000Eu, (uint16_t)(rd16(m, a6 + 0x000Eu) - 1u));

    r->a[7] = r->a[7] + 4u;  /* rts pops return address */
    return 0;
}
