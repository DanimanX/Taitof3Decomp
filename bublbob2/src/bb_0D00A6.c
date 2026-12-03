/* ROM 0x0D00A6: clear flag bit 2 and phase +0x6B while following parent A0 with offset (+0x62, +0x64). */
#include "bb_auto.h"

int Bb_0D00A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    wr8(m, a6, (uint8_t)(rd8(m, a6) & ~0x04u));                   /* 0x0D00A6 bclr #2, (a6) */
    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));     /* 0x0D00AA-0x0D00AE */
    wr16(m, a6 + 6u, d0);                                         /* 0x0D00B2 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0D00B6-0x0D00BA */
    wr16(m, a6 + 0x0Au, d0);                                      /* 0x0D00BE */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    wr8(m, a6 + 0x6Bu, 0u);                                       /* 0x0D00C2 */
    r->a[7] += 4u;                                                /* 0x0D00C6 rts */
    return 0;
}
