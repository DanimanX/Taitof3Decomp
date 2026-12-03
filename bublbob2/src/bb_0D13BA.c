/* ROM 0x0D13BA: clear bit 2 of (A6), reset script +0x26/+0x2A/+0x66 to 0x0CDE6C, and clear timer +0x2E.w. */
#include "bb_auto.h"

int Bb_0D13BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    wr8(m, a6, rd8(m, a6) & (uint8_t)~0x04u);  /* 0x0D13BA bclr.b #$2,(a6) */
    wr32(m, a6 + 0x26u, 0x000CDE6Cu);          /* 0x0D13BE */
    wr32(m, a6 + 0x2Au, rd32(m, a6 + 0x26u));  /* 0x0D13C6 */
    wr16(m, a6 + 0x2Eu, 0u);                   /* 0x0D13CC clr.w $2e(a6) */
    wr32(m, a6 + 0x66u, rd32(m, a6 + 0x26u));  /* 0x0D13D0 */
    r->a[7] += 4u;                             /* 0x0D13D6 rts */
    return 0;
}
