/* ROM 0x063B7C: step sprite animation slot 2 via 0x05FB8A (D0=0x8002004D). */
#include "kk_auto.h"

int Kk_063B7C(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x8002004Du;                                         /* 0x063B7C move.l #imm,d0 */
    push_long(m, r, 0x00063B88u);                                  /* 0x063B82 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x063B88 rts */
    return 0;
}
