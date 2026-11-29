/* ROM 0x0BEB2E: load pointer from ROM table by index word, store it and its +8 long into object A4 */
#include "ea_auto.h"

int Ea_0BEB2E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t w = rd16(m, a4 + 0x4Eu);                 /* 0BEB2E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    r->a[0] = rd32(m, 0xBF40Au + (uint32_t)((int32_t)(int16_t)w * 4)); /* 0BEB32 */
    wr32(m, a4 + 0x72u, r->a[0]);                     /* 0BEB3A */
    wr32(m, a4 + 0x76u, rd32(m, r->a[0] + 8u));       /* 0BEB3E */
    r->a[7] += 4u;                                    /* rts */
    return 0;
}
