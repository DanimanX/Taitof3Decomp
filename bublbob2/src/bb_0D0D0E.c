/* ROM 0x0D0D0E: snap A6 to parent (A0+6/+0xA) + offset (+0x62/+0x64) and ensure script 0xCDE5C. */
#include "bb_auto.h"

int Bb_0D0D0E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D0D0E-0x0D0D12 */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D0D16 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0D1A-0x0D0D1E */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D0D22 */
    r->d[0] = set_word(r->d[0], d0);
    if (rd32(m, a6 + 0x26u) != 0x000CDE5Cu) {                  /* 0x0D0D26-0x0D0D2E */
        wr32(m, a6 + 0x26u, 0x000CDE5Cu);                      /* 0x0D0D30 */
        wr32(m, a6 + 0x2Au, 0x000CDE5Cu);                      /* 0x0D0D38 */
        wr32(m, a6 + 0x2Eu, 0u);                               /* 0x0D0D3E clr.l */
        wr32(m, a6 + 0x66u, 0x000CDE5Cu);                      /* 0x0D0D42 */
    }
    r->a[7] += 4u;                                             /* 0x0D0D48 rts */
    return 0;
}
