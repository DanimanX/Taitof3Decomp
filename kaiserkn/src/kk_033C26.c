/* ROM 0x033C26: pack (A1).w into D0 high word, (A0).w into D0 low word, 2(A0).l into D1, and call 0x02AA50. */
#include "kk_auto.h"

int Kk_033C26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = ((uint32_t)rd16(m, a1) << 16) | (uint32_t)rd16(m, a0); /* 0x033C26..0x033C2A move.w (a1),d0 ; swap d0 ; move.w (a0),d0 */
    uint32_t d1 = rd32(m, a0 + 2u);                                      /* 0x033C2C move.l 2(a0),d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x00033C36u);                                        /* 0x033C30 jsr $2aa50.l */
    return Kk_02AA50(m, r);
    /* 0x033C36 rts (0x02AA50 yields to 0x000A86 via 0x02A8A2; 0x033C36 not reached in captured calls) */
}
