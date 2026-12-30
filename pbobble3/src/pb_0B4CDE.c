/* ROM 0x0B4CDE: convert bubble object pixel coordinates (A0+0xC, A0+0xE) to hex-grid cell indices (D0.w = col, D1.w = row, D2.w = row X offset, D3.w = remainder). */
#include "pb_auto.h"

int Pb_0B4CDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)(rd16(m, a0 + 0x0Eu) + 7u); /* 0x0B4CDE..0x0B4CE2 */
    uint16_t d1 = 0u;                                   /* 0x0B4CE6 clr.w d1 */
    uint16_t d2;
    uint16_t d3;

    while (d0 >= 0x000Eu) {                             /* 0x0B4CE8..0x0B4CF6 */
        d0 = (uint16_t)(d0 - 0x000Eu);
        d1 = (uint16_t)(d1 + 1u);
    }

    if ((rd8(m, 0x0041F838u) & 0x02u) == 0u) {          /* 0x0B4CF8..0x0B4D16 */
        d2 = ((d1 & 1u) != 0u) ? 0x0010u : 0x0018u;
    } else {
        d2 = ((d1 & 1u) == 0u) ? 0x0010u : 0x0018u;
    }

    d3 = (uint16_t)(rd16(m, a0 + 0x0Cu) + 8u);          /* 0x0B4D1A..0x0B4D1E */
    d0 = 0u;                                            /* 0x0B4D22 clr.w d0 */
    if (d3 >= d2) {                                     /* 0x0B4D24..0x0B4D2A */
        d3 = (uint16_t)(d3 - d2);
        d0 = (uint16_t)(d0 + 1u);
    }
    while (d3 >= 0x0010u) {                             /* 0x0B4D2E..0x0B4D3C */
        d3 = (uint16_t)(d3 - 0x0010u);
        d0 = (uint16_t)(d0 + 1u);
    }

    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], d3);
    r->a[7] += 4u;                                      /* 0x0B4D3E rts */
    return 0;
}
