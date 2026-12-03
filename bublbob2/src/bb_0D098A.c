/* ROM 0x0D098A: copy parent position (A0+6, A0+0xA) plus offset (+0x62, +0x64) to A6. */
#include "bb_auto.h"

int Bb_0D098A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u)); /* 0x0D098A-0x0D098E */
    wr16(m, a6 + 6u, d0);                                      /* 0x0D0992 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D0996-0x0D099A */
    wr16(m, a6 + 0x0Au, d0);                                   /* 0x0D099E */
    r->d[0] = set_word(r->d[0], d0);
    r->a[7] += 4u;                                             /* 0x0D09A2 rts */
    return 0;
}
