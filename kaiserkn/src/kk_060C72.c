/* ROM 0x060C72: step sprite animation slot 1 via 0x05FB8A (D0=0x10002, D1.b=0, D4=0). */
#include "kk_auto.h"

int Kk_060C72(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 20u;                                   /* 0x060C72 movem.l d0-d4,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);

    r->d[0] = 0x00010002u;                                         /* 0x060C76 move.l #$10002,d0 */
    r->d[1] &= 0xFFFFFF00u;                                        /* 0x060C7C move.b #$0,d1 */
    r->d[4] = 0u;                                                  /* 0x060C80 moveq #$0,d4 */

    push_long(m, r, 0x00060C88u);                                  /* 0x060C82 jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x060C88 movem.l (a7)+,d0-d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;
    r->a[7] += 4u;                                                 /* 0x060C8C rts */
    return 0;
}
