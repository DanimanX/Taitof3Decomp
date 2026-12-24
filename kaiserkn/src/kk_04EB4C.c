/* ROM 0x04EB4C: tick walker pause timer; when expired reset timer to 0x17, set frame 0x2E0, switch handler to 0x04EB6E, and draw via 0x04EC56. */
#include "kk_auto.h"

int Kk_04EB4C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a5 = r->a[5];
    uint16_t w;

    if ((rd8(m, a5 + 0x13A9u) & 1u) != 0u) {                       /* 0x04EB4C..0x04EB52 btst.b #0,$13a9(a5) ; bne $4ec56 */
        /* 0x04EB52 (not run in this copy, not counted here: validated in another file) */
        return Kk_04EC56(m, r);
    }
    w = (uint16_t)(rd16(m, a2) - 1u);                              /* 0x04EB56 subq.w #$1,(a2) */
    wr16(m, a2, w);
    if ((w & 0x8000u) == 0u) {                                     /* 0x04EB58 bpl.w $4ec56 */
        return Kk_04EC56(m, r);
    }

    wr16(m, a2 + 2u, 0x02E0u);                                     /* 0x04EB5C move.w #$2e0,$2(a2) */
    wr16(m, a2, 0x0017u);                                          /* 0x04EB62 move.w #$17,(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EB6Eu);                              /* 0x04EB66 move.l #$4eb6e,-$c(a2) */

    /* Fall through into 0x04EB6E: $13a9(a5) bit 0 is 0; subq.w #1,(a2) -> 0x16 (bpl -> 0x04EC56). */
    wr16(m, a2, 0x0016u);                                          /* 0x04EB78 subq.w #$1,(a2) */
    return Kk_04EC56(m, r);                                    /* 0x04EB7A bpl.w $4ec56 */
}
