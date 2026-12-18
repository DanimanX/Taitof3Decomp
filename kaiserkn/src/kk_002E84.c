/* ROM 0x002E84: convert D3+1 15-bit palette words at (A3)+ into 32-bit 0x00BBGGRR palette longs at (A4)+ via table 0x002ED4. */
#include "kk_auto.h"

int Kk_002E84(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(r->d[3] & 0xFFFFu);
    uint32_t d1 = r->d[1];
    uint16_t w, idx = 0u;

    do {
        w = rd16(m, r->a[3]);                                      /* 0x002E84 move.w (a3),d0 */
        idx = (uint16_t)(((w >> 3) & 0x001Eu) | ((w >> 1) & 1u));  /* 0x002E86..0x002E94 */
        d1 = (d1 & 0xFFFFFF00u) | rd8(m, 0x002ED4u + idx);         /* 0x002E96 move.b $2ed4(pc,d0.w),d1 */
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x002E9A ror.l #8,d1 */

        w = rd16(m, r->a[3]);                                      /* 0x002E9C move.w (a3),d0 */
        idx = (uint16_t)(((w >> 7) & 0x001Eu) | ((w >> 2) & 1u));  /* 0x002E9E..0x002EAC */
        d1 = (d1 & 0xFFFF0000u) | rd8(m, 0x002ED4u + idx);         /* 0x002E9E..0x002EAE */
        d1 = (d1 >> 8) | (d1 << 24);                               /* 0x002EB2 ror.l #8,d1 */

        w = rd16(m, r->a[3]);                                      /* 0x002EB4 move.w (a3)+,d0 */
        r->a[3] += 2u;
        idx = (uint16_t)(((uint16_t)((w << 5) | (w >> 11)) & 0x001Eu) /* 0x002EB6..0x002EC4 */
                         | ((w >> 3) & 1u));
        d1 = (d1 & 0xFFFF0000u) | rd8(m, 0x002ED4u + idx);         /* 0x002EB6..0x002EC6 */
        d1 = (d1 >> 16) | (d1 << 16);                              /* 0x002ECA swap d1 */
        wr32(m, r->a[4], d1);                                      /* 0x002ECC move.l d1,(a4)+ */
        r->a[4] += 4u;

        cnt = (uint16_t)(cnt - 1u);                                /* 0x002ECE dbra d3,$2e84 */
    } while (cnt != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    r->d[1] = d1;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                 /* 0x002ED2 rts */
    return 0;
}
