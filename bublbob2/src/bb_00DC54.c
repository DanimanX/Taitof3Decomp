/* ROM 0x00DC54: enable sprite A6 (bit 2 of (A6)) and update its tile (+4) from
 * the animation table at 0x00DC78[+0x2A + +0x2C][script[+0x22] - 1]. */
#include "bb_auto.h"

#define SX(x) ((uint32_t)(int32_t)(int16_t)(uint16_t)(x))

int Bb_00DC54(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0, a1;
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) | 0x04u));                   /* 0x00DC54 */
    d0 = (uint16_t)(rd16(m, a6 + 0x2Au) + rd16(m, a6 + 0x2Cu));  /* 0x00DC58-0x00DC5C */
    a0 = rd32(m, 0x0000DC78u + SX(d0) * 4u);                     /* 0x00DC60 */
    a1 = rd32(m, a6 + 0x1Eu);                                    /* 0x00DC64 */
    d0 = rd16(m, a6 + 0x22u);                                    /* 0x00DC68 */
    d0 = rd16(m, a1 + SX(d0) * 4u);                              /* 0x00DC6C */
    wr16(m, a6 + 4u, rd16(m, a0 + SX(d0) * 2u - 2u));            /* 0x00DC70 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                               /* 0x00DC76 rts */
    return 0;
}
