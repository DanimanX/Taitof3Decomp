/* ROM 0x04D422: store D1 word to A5+0x5E90, then swap D1 halves and
 * conditionally swap D0/D1 so that D0 holds the larger unsigned word */
#include "kk_auto.h"

int Kk_04D422(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];

    /* 0x04D422  move.w d1, $5e90(a5) */
    wr16(m, a5 + 0x5E90u, (uint16_t)d1);

    /* 0x04D426  move.w d1, d0 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)d1;

    /* 0x04D428  swap d1 */
    d1 = (d1 << 16) | (d1 >> 16);

    /* 0x04D42A  cmp.w d1, d0  — sets flags for (d0.w - d1.w) */
    {
        int16_t diff = (int16_t)((uint16_t)d0 - (uint16_t)d1);
        int gt = (diff > 0);
        int lt = (diff < 0);

        /* 0x04D42C  sgt.b $5e94(a5) */
        wr8(m, a5 + 0x5E94u, (uint8_t)(gt ? 0xFF : 0x00));

        /* 0x04D430  ble.b $4d434 — branch if !(gt || eq) i.e. lt */
        if (!lt) {
            /* 0x04D432  exg.l d0, d1 */
            uint32_t tmp = d0;
            d0 = d1;
            d1 = tmp;
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u; /* rts pops return address */
    return 0;
}
