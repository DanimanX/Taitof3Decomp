/* ROM 0x063AEA: step sprite animation slot 0x0B via 0x05FB8A (D4=0x50500000, D0=0x800B0046). */
#include "kk_auto.h"

int Kk_063AEA(const f3mem_t *m, f3regs_t *r)
{
    r->d[4] = 0x50500000u;                                         /* 0x063AEA move.l #$50500000,d4 */
    r->d[0] = 0x800B0046u;                                         /* 0x063AF0 move.l #$800b0046,d0 */

    push_long(m, r, 0x00063AFCu);                                  /* 0x063AF6 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063AFC rts */
    return 0;
}
