/* ROM 0x061E3C: step the background script of channel 0 (0x05DBD6 with D0 = 0x8000), D0 saved. */
#include "kk_auto.h"

int Kk_061E3C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, r->d[0]);                                      /* 0x061E3C movem.l d0, -(a7) */
    r->d[0] = 0x00008000u;                                         /* 0x061E40 move.l #$8000, d0 */
    push_long(m, r, 0x00061E4Cu);                                  /* 0x061E46 jsr $5dbd6.l */
    if (Kk_05DBD6(m, r) < 0) return -1;
    r->d[0] = rd32(m, r->a[7]);                                    /* 0x061E4C movem.l (a7)+, d0 */
    r->a[7] += 4u;
    r->pc = rd32(m, r->a[7]);                                      /* 0x061E50 rts */
    r->a[7] += 4u;
    return 0;
}
