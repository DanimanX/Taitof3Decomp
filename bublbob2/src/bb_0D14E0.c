/* ROM 0x0D14E0: set A6 position words to A0 + (+0x62, +0x64). */
#include "bb_auto.h"

int Bb_0D14E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a6 = r->a[6];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D14E0-0x0D14E4 */
    wr16(m, a6 + 6u, d0);                      /* 0x0D14E8 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D14EC-0x0D14F0 */
    wr16(m, a6 + 0x0Au, d0);                   /* 0x0D14F4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                             /* 0x0D14F8 rts */
    return 0;
}
