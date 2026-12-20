/* ROM 0x008470: set D2=6, load CCR from D0.w, call Kk_008498, and write D3.b into the low nibble of (A1). */
#include "kk_auto.h"

int Kk_008470(const f3mem_t *m, f3regs_t *r)
{
    uint8_t v;

    r->d[2] = 6u;                                                  /* 0x008470 moveq #$6,d2 */
    r->sr = (uint16_t)((r->sr & 0xFFE0u) | (r->d[0] & 0x001Fu));   /* 0x008472 move.w d0,ccr */
    push_long(m, r, 0x00008476u);                                  /* 0x008474 bsr.b $8498 */
    if (Kk_008498(m, r) < 0) {
        return -1;
    }
    v = (uint8_t)((rd8(m, r->a[1]) & 0xF0u) | (uint8_t)r->d[3]);   /* 0x008476..0x00847A andi.b #$f0,(a1) ; or.b d3,(a1) */
    wr8(m, r->a[1], v);
    r->a[7] += 4u;                                                 /* 0x00847C rts */
    return 0;
}
