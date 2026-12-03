/* ROM 0x0CA1E0: cooldown (+0x6E) and proximity check between enemy A6 and
 * target A0; when in range (|dy| <= 0x40 and (|dy| != 0 || |dx| > 0x40)) and
 * bit 7 of +2 is clear, trigger action +0x6B = 1 with script 0x0C9C5C. */
#include "bb_auto.h"

int Bb_0CA1E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t t, d0, d1;

    if (rd8(m, a6 + 0x6Bu) != 0u)                   /* 0x0CA1E0-0x0CA1E4 */
        goto out;
    t = (uint16_t)(rd16(m, a6 + 0x6Eu) - 1u);       /* 0x0CA1E6 */
    wr16(m, a6 + 0x6Eu, t);
    if (!(t & 0x8000u))                             /* 0x0CA1EA bpl */
        goto out;

    d0 = rd16(m, a6 + 0x78u);                       /* 0x0CA1EC */
    d1 = (uint16_t)(d0 >> 1);                       /* 0x0CA1F0, 0x0CA1F4 */
    d0 = (uint16_t)((d0 << 1) + d1);                /* 0x0CA1F2, 0x0CA1F6 */
    wr16(m, a6 + 0x6Eu, d0);                        /* 0x0CA1F8 */

    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - rd16(m, a0 + 0x0Au)); /* 0x0CA1FC-0x0CA200 */
    if (d0 & 0x8000u)                               /* 0x0CA204 bpl */
        d0 = (uint16_t)(0u - d0);                   /* 0x0CA206 neg.w */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;

    d1 = (uint16_t)(rd16(m, a6 + 6u) - rd16(m, a0 + 6u)); /* 0x0CA208-0x0CA20C */
    if (d1 & 0x8000u)                               /* 0x0CA210 bpl */
        d1 = (uint16_t)(0u - d1);                   /* 0x0CA212 neg.w */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

    if ((int16_t)d0 > 0x40)                         /* 0x0CA214-0x0CA218 */
        goto out;
    if (d0 == 0u && (int16_t)d1 <= 0x40)            /* 0x0CA21A-0x0CA224 */
        goto out;
    if (rd8(m, a6 + 2u) & 0x80u)                    /* 0x0CA226-0x0CA22C */
        goto out;

    wr8(m, a6 + 0x6Bu, 1u);                         /* 0x0CA22E */
    wr8(m, a6 + 0x73u, (rd8(m, a6 + 0x0Eu) == 0x98u) ? 0x0Du : 0x1Au); /* 0x0CA234-0x0CA242 */
    wr32(m, a6 + 0x2Au, 0x000C9C5Cu);               /* 0x0CA248 */
    wr16(m, a6 + 0x2Eu, 0u);                        /* 0x0CA250 */

out:
    r->a[7] += 4u;                                  /* 0x0CA254 rts */
    return 0;
}
