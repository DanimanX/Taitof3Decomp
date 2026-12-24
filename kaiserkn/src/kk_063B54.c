/* ROM 0x063B54: step sprite animation slot 0x00 via 0x05FB8A (D0=0x8000004B). */
#include "kk_auto.h"

int Kk_063B54(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8000004Bu;                                         /* 0x063B54 move.l #$8000004b,d0 */

    push_long(m, r, 0x00063B60u);                                  /* 0x063B5A jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    r->a[7] += 4u;                                                 /* 0x063B60 rts */
    return 0;
}
