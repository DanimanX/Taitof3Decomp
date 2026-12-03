/* ROM 0x0D0D64: position child A6 at parent A0 + (+0x62, +0x64) word offsets. */
#include "bb_auto.h"

int Bb_0D0D64(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 0x06u) + rd16(m, a6 + 0x62u)); /* 0x0D0D64-0x0D0D68 */
    wr16(m, a6 + 0x06u, d0);                                     /* 0x0D0D6C */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0D70-0x0D0D74 */
    wr16(m, a6 + 0x0Au, d0);                                     /* 0x0D0D78 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                               /* 0x0D0D7C rts */
    return 0;
}
