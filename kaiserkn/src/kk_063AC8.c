/* ROM 0x063AC8: step sprite animation slot 8 via 0x05FB8A (D0=0x80080044). */
#include "kk_auto.h"

int Kk_063AC8(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0x80080044u;                                         /* 0x063AC8 move.l #imm,d0 */
    push_long(m, r, 0x00063AD4u);                                  /* 0x063ACE jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                                 /* 0x063AD4 rts */
    return 0;
}
