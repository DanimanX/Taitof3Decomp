/* ROM 0x0D0A5A: ensure script 0xCDF18 and snap A6 to parent (A0+6/+0xA) + offset (+0x62/+0x64). */
#include "bb_auto.h"

int Bb_0D0A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    if (rd32(m, a6 + 0x26u) != 0x000CDF18u) {                  /* 0x0D0A5A-0x0D0A62 */
        wr32(m, a6 + 0x26u, 0x000CDF18u);                      /* 0x0D0A64 */
        wr32(m, a6 + 0x2Au, 0x000CDF18u);                      /* 0x0D0A6C */
        wr16(m, a6 + 0x2Eu, 0u);                               /* 0x0D0A72 */
        wr32(m, a6 + 0x66u, 0x000CDF18u);                      /* 0x0D0A76 */
    }
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D0A7C-0x0D0A80 */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D0A84 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0A88-0x0D0A8C */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D0A90 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                             /* 0x0D0A94 rts */
    return 0;
}
