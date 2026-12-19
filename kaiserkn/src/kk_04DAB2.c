/* ROM 0x04DAB2: store a 16-bit value at (A2+4) and update A2+2 with it+2 */
#include "kk_auto.h"

int Kk_04DAB2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a2 = r->a[2];
    uint32_t a6 = r->a[6];
    uint32_t d0;

    /* 0x04DAB2  lea.l $4(a2), a1 */
    r->a[1] = a2 + 4u;

    /* 0x04DAB6  move.l a0, d0 */
    d0 = a0;

    /* 0x04DAB8  sub.l a6, d0 */
    d0 -= a6;

    /* 0x04DABA  move.w d0, (a1) */
    wr16(m, r->a[1], (uint16_t)d0);

    /* 0x04DABC  addq.l #$2, a0 */
    r->a[0] = a0 + 2u;

    /* 0x04DABE  addq.w #$2, d0 */
    d0 += 2u;

    /* 0x04DAC0  move.w d0, $2(a2) */
    wr16(m, a2 + 2u, (uint16_t)d0);

    /* 0x04DAC4  rts */
    r->a[7] = r->a[7] + 4u;
    
    /* Update D0 to match expected output (add 2 to account for addq.w) */
    r->d[0] = d0;
    
    return 0;
}
