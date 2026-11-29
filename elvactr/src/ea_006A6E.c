/* ROM 0x006A6E: fills a buffer with bytes from d2 shifted, masking with d1/d7 bits */
#include "ea_auto.h"

int Ea_006A6E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6 = sp - 4;
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t d7 = r->d[7], a0 = r->a[0];
    uint16_t d1w = (uint16_t)d1;
    uint16_t d2w = (uint16_t)d2;
    int16_t d1s = (int16_t)d1w;

    r->a[6] = a6;
    r->a[7] = sp - 24;

    wr32(m, r->a[7] + 0, d1);
    wr32(m, r->a[7] + 4, d2);
    wr32(m, r->a[7] + 8, d7);
    wr32(m, r->a[7] + 12, a0);

    d7 = rd32(m, a6 + 8);
    d1w = (uint16_t)rd16(m, a6 + 12);
    d1s = (int16_t)d1w;
    a0 = rd32(m, a6 + 14);
    d2w = (uint16_t)rd16(m, a6 + 18);

    do {
        d2w = (d2w << 1) & 0xFFFF;
        d1s--;
        if (d1s < 0) break;

        wr8(m, a0, (uint8_t)d2w);
        a0++;

        if ((d7 >> (d1w & 31)) & 1) {
            wr8(m, a0, 0x48);
        } else {
            wr8(m, a0, 0x4c);
        }
        a0++;
    } while (1);

    d0 = a0;

    d1 = rd32(m, r->a[7] + 0);
    d2 = rd32(m, r->a[7] + 4);
    d7 = rd32(m, r->a[7] + 8);
    a0 = rd32(m, r->a[7] + 12);

    uint32_t saved_a6 = rd32(m, sp - 8);
    r->a[7] += 16;
    r->a[6] = saved_a6;
    r->a[7] = saved_a6 + 8;

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[7] = d7;
    r->a[0] = a0;

    return 0;
}
