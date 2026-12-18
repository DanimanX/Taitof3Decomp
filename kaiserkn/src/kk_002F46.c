/* ROM 0x002F46: copy (D3.w + 1) 3-byte records (low byte of word + word) from (A3)+ to (A4)+. */
#include "kk_auto.h"

int Kk_002F46(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint16_t d3w = (uint16_t)r->d[3];

    do {
        uint16_t w = rd16(m, a3);                                  /* 0x002F46 move.w (a3)+,d0 */
        a3 += 2u;
        d0 = set_word(d0, w);
        wr8(m, a4, (uint8_t)w);                                    /* 0x002F48 move.b d0,(a4)+ */
        a4 += 1u;
        wr16(m, a4, rd16(m, a3));                                  /* 0x002F4A move.w (a3)+,(a4)+ */
        a3 += 2u;
        a4 += 2u;
    } while (--d3w != 0xFFFFu);                                    /* 0x002F4C dbra d3,$2f46 */

    r->d[0] = d0;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[3] = a3;
    r->a[4] = a4;
    r->a[7] += 4u;                                                 /* 0x002F50 rts */
    return 0;
}
