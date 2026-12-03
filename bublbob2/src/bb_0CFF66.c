/* ROM 0x0CFF66: follow parent A0 with offset (+0x62, +0x64). */
#include "bb_auto.h"

int Bb_0CFF66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));     /* 0x0CFF66-0x0CFF6A */
    wr16(m, a6 + 6u, d0);                                         /* 0x0CFF6E */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CFF72-0x0CFF76 */
    wr16(m, a6 + 0x0Au, d0);                                      /* 0x0CFF7A */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[7] += 4u;                                                /* 0x0CFF7E rts */
    return 0;
}
