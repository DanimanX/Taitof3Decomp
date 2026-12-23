/* ROM 0x00C718: choose fighter A2+0x58 direction state (6 or 5) from CCR (after 0x00C714 sub.w $4(a2), d0) and facing bit A2+0x0C bit 0, then bra to 0x00C4DE. */
#include "kk_auto.h"

int Kk_00C718(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    int n = (r->sr & 0x0008u) != 0u;
    int v = (r->sr & 0x0002u) != 0u;
    int z = (r->sr & 0x0004u) != 0u;

    if (n != v) {                                                  /* 0x00C718 blt.b $c724 */
        wr16(m, a2 + 0x58u, 6u);                                   /* 0x00C724 move.w #$6, $58(a2) */
    } else if (!z) {                                               /* 0x00C71A bgt.b $c72e */
        wr16(m, a2 + 0x58u, 5u);                                   /* 0x00C72E move.w #$5, $58(a2) */
    } else if ((rd8(m, a2 + 0x0Cu) & 1u) != 0u) {                  /* 0x00C71C btst.b #$0, $c(a2) ; 0x00C722 beq.b $c72e */
        wr16(m, a2 + 0x58u, 6u);                                   /* 0x00C724 move.w #$6, $58(a2) */
    } else {
        wr16(m, a2 + 0x58u, 5u);                                   /* 0x00C72E move.w #$5, $58(a2) */
    }
    { r->pc = 0x00C4DEu; return 0; }                                                      /* 0x00C72A/0x00C734 bra.w $c4de (stack untouched) */
}
