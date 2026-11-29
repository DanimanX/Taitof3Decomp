/* ROM 0x1364A6: index into a ROM table based on a5-0x6104, fetch object params,
 * and push a block of data onto a buffer at a5+0x1D14 if a5+0x1CFA > 0. */
#include "ea_auto.h"

int Ea_1364A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0 = rd16(m, a5 - 0x6104u);
    d0 &= 7u;                                       /* 0x1364A6..0x1364AA */

    uint32_t tbl_val = rd32(m, 0x136506u + (d0 << 2)); /* 0x1364AE */
    if (tbl_val == 0u) {                            /* 0x1364B6 beq.w */
        r->a[7] = r->a[7] + 4u;
        return 0;
    }

    uint32_t a0 = tbl_val;                          /* 0x1364BA */
    uint32_t d1 = 0x3A312u;                         /* 0x1364C2 */
    uint16_t cnt = rd16(m, a5 + 0x1CFAu);           /* 0x1364DA */
    uint32_t a1 = rd32(m, a5 + 0x1D14u);            /* 0x1364E0 */
    uint16_t d2 = 0, d3 = 0;

    while (1) {
        uint32_t a0_val = rd32(m, a0);              /* 0x1364C8 */
        if ((int32_t)a0_val < 0) break;             /* 0x1364CA */

        d2 = rd16(m, a0); a0 += 2;                 /* 0x1364CE */
        d3 = rd16(m, a0); a0 += 2;                 /* 0x1364D0 */
        d2 += rd16(m, a5 + 0x36E0u);               /* 0x1364D2 */
        d3 += rd16(m, a5 + 0x36E4u);               /* 0x1364D6 */

        if (cnt > 0) {
            wr16(m, a1 - 2u, 0u); a1 -= 2u;        /* 0x1364E4 */
            wr16(m, a1 - 2u, 0u); a1 -= 2u;        /* 0x1364E6 */
            wr16(m, a1 - 2u, rd16(m, 0x136526u + (d0 << 1))); a1 -= 2u; /* 0x1364E8 */
            wr16(m, a1 - 2u, d3); a1 -= 2u;        /* 0x1364F0 */
            wr16(m, a1 - 2u, d2); a1 -= 2u;        /* 0x1364F2 */
            wr16(m, a1 - 2u, 0u); a1 -= 2u;        /* 0x1364F4 */
            wr16(m, a1 - 2u, 0u); a1 -= 2u;        /* 0x1364F6 */
            wr32(m, a1 - 4u, d1); a1 -= 4u;        /* 0x1364F8 */
            cnt--;                                 /* 0x1364FA */
        }
    }

    wr16(m, a5 + 0x1CFAu, cnt);                    /* 0x1364FA */
    wr32(m, a5 + 0x1D14u, a1);                     /* 0x1364FE */

    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
