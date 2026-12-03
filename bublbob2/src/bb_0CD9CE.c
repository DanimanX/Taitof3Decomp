/* ROM 0x0CD9CE: compare enemy Y against target *(A6+0x7C) to set vertical mode +0x70 and tick decision timer +0x60. */
#include "bb_auto.h"

int Bb_0CD9CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = rd32(m, a6 + 0x7Cu);
    uint16_t d0, t;

    r->a[0] = a0;                              /* 0x0CD9CE */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0CD9D2-0x0CD9D6 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 == 0u) {                            /* 0x0CD9DA */
        wr8(m, a6 + 0x6Cu, 0u);                /* 0x0CD9DC */
        wr8(m, a6 + 0x66u, 0u);                /* 0x0CD9E0 */
        wr8(m, a6 + 0x70u, 2u);                /* 0x0CD9E4 */
    } else if (d0 & 0x8000u) {                 /* 0x0CD9EC-0x0CD9EE tst.w ; bpl */
        wr8(m, a6 + 0x70u, 0u);                /* 0x0CD9F0 */
    } else {
        wr8(m, a6 + 0x66u, 0u);                /* 0x0CD9F6 */
        wr8(m, a6 + 0x70u, 1u);                /* 0x0CD9FA */
    }
    t = (uint16_t)(rd16(m, a6 + 0x60u) - 1u);
    wr16(m, a6 + 0x60u, t);                    /* 0x0CDA00 subq.w #1 ; bpl */
    if (t & 0x8000u) {                         /* 0x0CDA04 */
        uint16_t d1 = (uint16_t)(rd16(m, a6 + 0x7Au) << 2); /* 0x0CDA06-0x0CDA0A */

        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        wr16(m, a6 + 0x60u, d1);               /* 0x0CDA0C */
        wr8(m, a6 + 0x66u, 0u);                /* 0x0CDA10 */
        wr8(m, a6 + 0x69u, rd8(m, a6 + 0x69u) ^ 1u); /* 0x0CDA14 */
    }
    r->a[7] += 4u;                             /* 0x0CDA1A rts */
    return 0;
}
