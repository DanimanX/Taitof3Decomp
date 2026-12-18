/* ROM 0x002DE2: fill (D3.w + 1) words starting at A4 with A3.w. */
#include "kk_auto.h"

int Kk_002DE2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d1 = (uint16_t)r->a[3];                  /* 0x002DE2 move.w a3, d1 */
    uint16_t cnt = (uint16_t)r->d[3];

    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    do {
        wr16(m, a4, d1);                              /* 0x002DE4 move.w d1, (a4)+ */
        a4 += 2u;
    } while ((cnt--) != 0u);                          /* 0x002DE6 dbra d3, $2de4 */

    r->d[3] = (r->d[3] & 0xFFFF0000u) | 0xFFFFu;
    r->a[4] = a4;
    r->a[7] += 4u;                                    /* 0x002DEA rts */
    return 0;
}
