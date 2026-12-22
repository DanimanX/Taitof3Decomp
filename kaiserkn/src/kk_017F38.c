/* ROM 0x017F38: action 0x60 of 0x017ED4, resume after its first frame wait */
#include "kk_auto.h"

int Kk_017F38(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];

    goto L_017F38;
L_017F2E:
    if (rd16(m, a2 + 0x5Eu) != 0u) { r->pc = 0x017F3Au; return 0; }    /* 0x017F2E..0x017F32 tst.w $5e(a2) ; bne.b $17f3a */
    push_long(m, r, 0x017F38u);                                        /* 0x017F34 jsr $66de.w (yields inside) */
    r->pc = 0x0066DEu;
    return 0;
L_017F38:
    goto L_017F2E;                                                     /* 0x017F38 bra.b $17f2e */
}
