/* ROM 0x0D073E: copy parent position (A0+6, A0+0xA) plus offset (+0x62, +0x64) to A6. */
#include "bb_auto.h"

int Bb_0D073E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D073E-0x0D0742 */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D0746 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D074A-0x0D074E */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D0752 */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                             /* 0x0D0756 rts */
    return 0;
}
