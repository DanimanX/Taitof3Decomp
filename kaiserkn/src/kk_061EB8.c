/* ROM 0x061EB8: reset A5+0x677E and step sprite animation slot 1 via 0x05FB8A (D0=0x8001000A, D4=0). */
#include "kk_auto.h"

int Kk_061EB8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp;

    wr16(m, a5 + 0x677Eu, 0u);                                     /* 0x061EB8 move.w #$0,$677e(a5) */

    sp = r->a[7] - 20u;                                            /* 0x061EBE movem.l d0-d4,-(a7) */
    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);

    r->d[0] = 0x8001000Au;                                         /* 0x061EC2 move.l #$8001000a,d0 */
    r->d[4] = 0u;                                                  /* 0x061EC8 moveq #$0,d4 */

    push_long(m, r, 0x00061ED0u);                                  /* 0x061ECA jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x061ED0 movem.l (a7)+,d0-d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;
    r->a[7] += 4u;                                                 /* 0x061ED4 rts */
    return 0;
}
