/* ROM 0x002E3A: convert D3+1 15-bit palette words at (A3)+ into packed 24-bit RGB bytes at (A4)+ via table 0x002ED4. */
#include "kk_auto.h"

int Kk_002E3A(const f3mem_t *m, f3regs_t *r)
{
    uint16_t cnt = (uint16_t)(r->d[3] & 0xFFFFu);
    uint16_t w, idx, d1w = 0u;

    do {
        w = rd16(m, r->a[3]);                                      /* 0x002E3A move.w (a3),d0 */
        idx = (uint16_t)(((uint16_t)((w << 5) | (w >> 11)) & 0x001Eu) /* 0x002E3C..0x002E4A */
                         | ((w >> 3) & 0x0001u));
        wr8(m, r->a[4], rd8(m, 0x002ED4u + idx));                  /* 0x002E4C move.b $2ed4(pc,d0.w),(a4)+ */
        r->a[4] += 1u;

        w = rd16(m, r->a[3]);                                      /* 0x002E52 move.w (a3),d0 */
        idx = (uint16_t)(((w >> 7) & 0x001Eu)                      /* 0x002E54..0x002E62 */
                         | ((w >> 2) & 0x0001u));
        wr8(m, r->a[4], rd8(m, 0x002ED4u + idx));                  /* 0x002E64 move.b $2ed4(pc,d0.w),(a4)+ */
        r->a[4] += 1u;

        w = rd16(m, r->a[3]);                                      /* 0x002E68 move.w (a3)+,d0 */
        r->a[3] += 2u;
        d1w = (uint16_t)((w >> 1) & 0x0001u);                      /* 0x002E6A..0x002E74 */
        idx = (uint16_t)(((w >> 3) & 0x001Eu) | d1w);              /* 0x002E6C..0x002E78 */
        wr8(m, r->a[4], rd8(m, 0x002ED4u + idx));                  /* 0x002E7A move.b $2ed4(pc,d0.w),(a4)+ */
        r->a[4] += 1u;

        cnt = (uint16_t)(cnt - 1u);                                /* 0x002E7E dbra d3,$2e3a */
    } while (cnt != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | idx;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->a[7] += 4u;                                                 /* 0x002E82 rts */
    return 0;
}
