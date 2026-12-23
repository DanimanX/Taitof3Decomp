/* ROM 0x0011F4: post-RAM-test continuation after 0x0011E0; on Z=1 (SR bit 2) reset SP to 0x417FFC and jmp (A0), else branch to 0x00125A RAM error screen. */
#include "kk_auto.h"

int Kk_0011F4(const f3mem_t *m, f3regs_t *r)
{
    (void)m;

    if ((r->sr & 4u) == 0u) {                                      /* 0x0011F4 bne.w $125a */
        r->pc = 0x00125Au;                    /* continues at 0x00125A */
        return Kk_00125A(m, r);
    }

    r->a[7] = 0x00417FFCu;                                         /* 0x0011F8 lea.l $417ffc.l,a7 */
    r->pc = r->a[0];
    return 0;                                                      /* 0x0011FE jmp (a0) (stack reset, not rts) */
}
