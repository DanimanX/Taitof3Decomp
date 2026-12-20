/* ROM 0x04F00A: dispatch floating object state based on flag at A2+0x1D to 0x04EECE (Kk_04EEDA) or 0x04EF40 (Kk_04EF4C). */
#include "kk_auto.h"

int Kk_04F00A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    if (rd8(m, a2 + 0x1Du) == 0u) {                                /* 0x04F00A..0x04F00E tst.b $1d(a2) ; beq.w $4eece */
        /* 0x04EECE */
        wr8(m, a2 + 0x1Du, 0u);                                    /* 0x04EECE sf.b $1d(a2) */
        wr32(m, a2 - 0x0Cu, 0x0004EEDAu);                          /* 0x04EED2 move.l #$4eeda,-$c(a2) */
        return Kk_04EEDA(m, r);                                    /* 0x04EEDA fall-through to Kk_04EEDA */
    }
    /* 0x04F012..0x04EF40 bra.w $4ef40 */
    wr8(m, a2 + 0x1Du, 0xFFu);                                     /* 0x04EF40 st.b $1d(a2) */
    wr32(m, a2 - 0x0Cu, 0x0004EF4Cu);                              /* 0x04EF44 move.l #$4ef4c,-$c(a2) */
    return Kk_04EF4C(m, r);                                        /* 0x04EF4C fall-through to Kk_04EF4C */
}
