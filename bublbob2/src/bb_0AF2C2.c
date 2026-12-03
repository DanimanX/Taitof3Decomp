/* ROM 0x0AF2C2: spawn ten objects of type 0x119 along y = 0x08. */
#include "bb_auto.h"

int Bb_0AF2C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved[5];

    for (unsigned i = 0; i < 5; ++i) {           /* 0x0AF2C2 movem.l */
        saved[i] = r->d[i];
        wr32(m, r->a[7] - 20u + 4u * i, saved[i]);
    }
    r->a[7] -= 20u;
    r->d[4] = (r->d[4] & 0xFFFF0000u) | 9u;    /* 0x0AF2C6 */
    do {
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)r->d[4]; /* 0x0AF2CA */
        r->d[2] <<= 5;                         /* 0x0AF2CC */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | (uint16_t)(r->d[2] + 0x10u); /* 0x0AF2CE */
        r->a[7] -= 6u;
        wr16(m, r->a[7] + 4u, 0x119u);         /* 0x0AF2D2 */
        wr16(m, r->a[7] + 2u, (uint16_t)r->d[2]); /* 0x0AF2D6 */
        wr16(m, r->a[7], 8u);                  /* 0x0AF2D8 */
        push_long(m, r, 0x0AF2E2u);            /* 0x0AF2DC */
        if (Bb_0AFC24(m, r) < 0)
            return -1;
        r->a[7] += 6u;                         /* 0x0AF2E2 */
        r->d[4] = (r->d[4] & 0xFFFF0000u) | (uint16_t)(r->d[4] - 1u); /* 0x0AF2E6 */
    } while ((uint16_t)r->d[4] != 0xFFFFu);
    for (unsigned i = 0; i < 5; ++i)            /* 0x0AF2EA movem.l */
        r->d[i] = saved[i];
    r->a[7] += 24u;                            /* 0x0AF2EA, 0x0AF2EE rts */
    return 0;
}
