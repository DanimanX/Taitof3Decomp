/* ROM 0x002DBA: split 16-bit value A3 into high byte at (A4) and low byte at (A4)+0x401, advancing A4 by 2 for D3+1 iterations */
#include "kk_auto.h"

int Kk_002DBA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w;
    int16_t cnt;

    /* 0x002DBA move.w a3, d1 */
    d1w = (uint16_t)r->a[3];
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;

    do {
        /* 0x002DBC ror.w #$8, d1 */
        d1w = (uint16_t)((d1w >> 8) | (d1w << 8));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        /* 0x002DBE move.b d1, (a4) */
        wr8(m, r->a[4], (uint8_t)d1w);
        /* 0x002DC0 ror.w #$8, d1 */
        d1w = (uint16_t)((d1w >> 8) | (d1w << 8));
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1w;
        /* 0x002DC2 move.b d1, $401(a4) */
        wr8(m, r->a[4] + 0x401u, (uint8_t)d1w);
        /* 0x002DC6 addq.l #$2, a4 */
        r->a[4] += 2u;
        /* 0x002DC8 dbra d3, $2dbc */
        cnt = (int16_t)((uint16_t)r->d[3] - 1u);
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)cnt;
    } while (cnt != -1);

    /* 0x002DCC rts */
    r->a[7] += 4u;
    return 0;
}
