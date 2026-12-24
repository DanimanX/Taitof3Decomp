/* ROM 0x0628CA: step sprite animation slot 0 via 0x05FB8A (D0=0x80000014, D1.b=0xFF, D4=3). */
#include "kk_auto.h"

int Kk_0628CA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7] - 20u;                                   /* 0x0628CA movem.l d0-d4,-(a7) */

    r->a[7] = sp;
    wr32(m, sp + 0u, r->d[0]);
    wr32(m, sp + 4u, r->d[1]);
    wr32(m, sp + 8u, r->d[2]);
    wr32(m, sp + 12u, r->d[3]);
    wr32(m, sp + 16u, r->d[4]);

    r->d[0] = 0x80000014u;                                         /* 0x0628CE move.l #$80000014,d0 */
    r->d[4] = 3u;                                                  /* 0x0628D4 moveq #$3,d4 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;                     /* 0x0628D6 move.b #$ff,d1 */

    push_long(m, r, 0x000628E0u);                                  /* 0x0628DA jsr $5fb8a.l */
    if (Kk_05FB8A(m, r) < 0) {
        return -1;
    }

    sp = r->a[7];                                                  /* 0x0628E0 movem.l (a7)+,d0-d4 */
    r->d[0] = rd32(m, sp + 0u);
    r->d[1] = rd32(m, sp + 4u);
    r->d[2] = rd32(m, sp + 8u);
    r->d[3] = rd32(m, sp + 12u);
    r->d[4] = rd32(m, sp + 16u);
    r->a[7] = sp + 20u;
    r->a[7] += 4u;                                                 /* 0x0628E4 rts */
    return 0;
}
