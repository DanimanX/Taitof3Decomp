/* ROM 0x006C3A: clear 29 blocks of 76 bytes at 0x61C000, spaced 128 bytes apart */
#include "ea_auto.h"

int Ea_006C3A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t sp = r->a[7];

    r->a[7] = sp - 20u;                            /* 0x006C3A movem.l */
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, d3);
    wr32(m, r->a[7] + 16u, a0);

    a0 = 0x61C000u;                                /* 0x006C3E lea.l */
    d0 = 0u;                                       /* 0x006C44 moveq */
    d1 = 0x1Du;                                    /* 0x006C46 move.w */
    d2 = 0x13u;                                    /* 0x006C4A move.w */

    do {                                           /* 0x006C4A..0x006C5C outer dbra d1 */
        d3 = a0;                                   /* 0x006C4E move.l */
        for (int i = 0; i < 19; i++) {             /* 0x006C50..0x006C52 inner dbra d2 */
            wr32(m, a0, d0);                       /* 0x006C50 move.l */
            a0 += 4u;                              /* 0x006C50 (a0)+ */
        }
        a0 = d3 + 0x80u;                           /* 0x006C56..0x006C58 */
        d2 = 0x13u;                                /* 0x006C4A move.w */
        d1--;                                      /* 0x006C5C dbra */
    } while (d1 != 0xFFFFFFFFu);

    d0 = rd32(m, r->a[7] + 0u);                    /* 0x006C60 movem.l */
    d1 = rd32(m, r->a[7] + 4u);
    d2 = rd32(m, r->a[7] + 8u);
    d3 = rd32(m, r->a[7] + 12u);
    a0 = rd32(m, r->a[7] + 16u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                             /* the rts pops the caller's PC */
    return 0;
}
