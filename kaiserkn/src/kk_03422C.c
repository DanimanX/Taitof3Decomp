/* ROM 0x03422C: AI action entry; writes 1 to A2+0x58 and calls 0x02A8A2 (task yield). */
#include "kk_auto.h"

int Kk_03422C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];

    wr16(m, a2 + 0x58u, 0x0001u);                                  /* 0x03422C move.w #$1,$58(a2) */
    push_long(m, r, 0x00034238u);                                  /* 0x034232 jsr $2a8a2.l */
    return 0;                                                      /* exits at 0x02A8A2 (task yield) */
}
