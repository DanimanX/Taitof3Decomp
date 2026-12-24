/* ROM 0x063AD6: step sprite animation slot 0x0A via 0x05FB8A (D4=0x50500000, D0=0x800A0045). */
#include "kk_auto.h"

int Kk_063AD6(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x50500000u;                                         /* 0x063AD6 move.l #$50500000,d4 */
    r->d[0] = 0x800A0045u;                                         /* 0x063ADC move.l #$800a0045,d0 */

    push_long(m, r, 0x00063AE8u);                                  /* 0x063AE2 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063AE8 rts */
    return 0;
}
