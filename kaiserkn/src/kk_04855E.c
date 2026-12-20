/* ROM 0x04855E: read (D0,D1,D2,word->D3) records from A1, apply offsets, call 0x04D1CE, loop D7+1 times */
#include "kk_auto.h"

int Kk_04855E(const f3mem_t *m, f3regs_t *r)
{
    int16_t cnt;

    do {
        /* 0x04855E movem.l (a1)+, d0-d2 */
        r->d[0] = rd32(m, r->a[1]); r->a[1] += 4u;
        r->d[1] = rd32(m, r->a[1]); r->a[1] += 4u;
        r->d[2] = rd32(m, r->a[1]); r->a[1] += 4u;
        /* 0x048562 move.l d5, d3 */
        r->d[3] = r->d[5];
        /* 0x048564 move.w (a1)+, d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | rd16(m, r->a[1]);
        r->a[1] += 2u;
        /* 0x048566 add.w a3, d3 */
        r->d[3] = (r->d[3] & 0xFFFF0000u) | (uint16_t)(r->d[3] + r->a[3]);
        /* 0x048568 add.l d6, d2 */
        r->d[2] += r->d[6];
        /* 0x04856A jsr $4d1ce(pc) */
        push_long(m, r, 0x04856Eu);
        if (Kk_04D1CE(m, r) != 0)
            return -1;
        /* 0x04856E dbra d7, $4855e */
        cnt = (int16_t)((uint16_t)r->d[7] - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)cnt;
    } while (cnt != -1);

    /* 0x048572 rts */
    r->a[7] += 4u;
    return 0;
}
