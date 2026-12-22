/* ROM 0x002DCE: copy D3 words from A3 to A4 and A4-0x3FF, byte-swapping each word */
#include "kk_auto.h"

int Kk_002DCE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3];
    uint32_t a4 = r->a[4];
    uint32_t d3 = r->d[3];
    uint32_t d1;

    /* 0x002DCE: move.w a3, d1 */
    d1 = (uint16_t)a3;

    do {
        /* 0x002DD0: ror.w #$8, d1 */
        d1 = (uint16_t)((d1 >> 8) | (d1 << 8));
        /* 0x002DD2: move.b d1, (a4) */
        wr8(m, a4, (uint8_t)(d1 & 0xFF));
        /* 0x002DD4: ror.w #$8, d1 */
        d1 = (uint16_t)((d1 >> 8) | (d1 << 8));
        /* 0x002DD6: move.b d1, -$3ff(a4) */
        wr8(m, a4 - 0x03FFu, (uint8_t)(d1 & 0xFF));
        /* 0x002DDA: addq.l #$2, a4 */
        a4 += 2u;
        /* 0x002DDC: dbra d3, $2dd0 */
        d3--;
    } while ((int16_t)d3 != -1);

    /* 0x002DE0: rts */
    r->a[4] = a4;
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (d1 & 0xFFFFu);
    r->a[7] += 4u;
    return 0;
}
