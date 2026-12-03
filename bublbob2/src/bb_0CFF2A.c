/* ROM 0x0CFF2A: follow parent A0 with offset (+0x62, +0x64) and reset script to 0x0CDE40 if needed. */
#include "bb_auto.h"

int Bb_0CFF2A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a0 = r->a[0];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a0 + 6u) + rd16(m, a6 + 0x62u));     /* 0x0CFF2A-0x0CFF2E */
    wr16(m, a6 + 6u, d0);                                         /* 0x0CFF32 */
    d0 = (uint16_t)(rd16(m, a0 + 0x0Au) + rd16(m, a6 + 0x64u)); /* 0x0CFF36-0x0CFF3A */
    wr16(m, a6 + 0x0Au, d0);                                      /* 0x0CFF3E */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (rd32(m, a6 + 0x26u) != 0x000CDE40u) {                    /* 0x0CFF42-0x0CFF4A */
        wr32(m, a6 + 0x26u, 0x000CDE40u);                         /* 0x0CFF4C */
        wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));                 /* 0x0CFF54 */
        wr16(m, a6 + 0x2Eu, 0u);                                  /* 0x0CFF5A */
        wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));                 /* 0x0CFF5E */
    }
    r->a[7] += 4u;                                                /* 0x0CFF64 rts */
    return 0;
}
