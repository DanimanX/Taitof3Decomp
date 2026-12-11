/* ROM 0x0A656E: Compute the two scroll offsets from the intro counter and direction. */
#include "gl_auto.h"

int Gl_0A656E(const f3mem_t *m, f3regs_t *r)
{
    r->d[0] = 0;                                                     /* 0x0A656E */
    if (rd8(m, r->a[5] - 0x5D51u) == 0u) {                          /* 0x0A6570..0A6574 */
        r->d[1] = 0xFEu;                                             /* 0x0A6576 */
        r->d[1] &= rd8(m, 0x4000CEu);                                /* 0x0A657C */
        r->d[1] *= 225u;                                              /* 0x0A6582 */
        r->d[0] = rd8(m, 0x4000CEu);                                 /* 0x0A6586 */
        r->d[0] *= 3u;                                                /* 0x0A658C */
    } else {
        r->d[1] = 0xFEu;                                             /* 0x0A6592 */
        r->d[1] &= rd8(m, 0x4000CEu);                                /* 0x0A6598 */
        /* 0x0A659E: multiplication by one leaves D1 as zero-extended. */
        r->d[0] = rd8(m, 0x4000CEu);                                 /* 0x0A65A2 */
        r->d[0] = (uint32_t)(-355 * (int32_t)r->d[0]);                /* 0x0A65A8 */
    }

    r->d[0] <<= 8;                                                   /* 0x0A65AC */
    r->d[1] <<= 8;                                                   /* 0x0A65AE */
    r->sr = (uint16_t)((r->sr & ~0x1Fu) | (r->d[1] == 0u ? 4u : 0u));
    r->a[7] += 4u;                                                   /* 0x0A65B0 */
    return 0;
}
