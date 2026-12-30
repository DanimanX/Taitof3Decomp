/* ROM 0x0AE092: look up sprite frame pointer D3.w inside entry D2.w of table 0x0C80DC -> A1, D2.w. */
#include "pb_auto.h"

int Pb_0AE092(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a1 = 0x000C80DCu;                          /* 0x0AE092 */
    int16_t d2s = (int16_t)(uint16_t)r->d[2];
    int16_t d3s = (int16_t)(uint16_t)r->d[3];
    uint16_t d2w;

    a1 = rd32(m, a1 + (uint32_t)(d2s * 4));             /* 0x0AE098 */
    d2w = rd16(m, a1);                                  /* 0x0AE09C */
    if (d2w == 0xFFFFu) {                               /* 0x0AE09E..0x0AE0A2 */
        /* 0x0AE0A4 (no capture reaches it yet, not counted) */
        d2w = (uint16_t)((uint16_t)rd8(m, r->a[0] + 2u) - 1u + 0x0108u);
        r->d[2] = (uint32_t)d2w;
    } else {
        r->d[2] = set_word(r->d[2], d2w);
    }

    a1 += 4u;                                           /* 0x0AE0B2 */
    r->a[1] = rd32(m, a1 + (uint32_t)(d3s * 4));        /* 0x0AE0B8 */
    r->a[7] += 4u;                                      /* 0x0AE0BC */
    return 0;
}
