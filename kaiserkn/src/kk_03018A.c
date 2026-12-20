/* ROM 0x03018A: swap D0, set action D0.w=9, and call Kk_02A902 (yields at 0x000A86). */
#include "kk_auto.h"

int Kk_03018A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = r->d[0];

    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03018A swap d0 */
    d0 = set_word(d0, 0x0009u);                                    /* 0x03018C move.w #$9, d0 */
    r->d[0] = d0;
    push_long(m, r, 0x00030196u);                                  /* 0x030190 jsr $2a902.l */
    r->pc = 0x0002A902u;
    if (Kk_02A902(m, r) < 0) {
        return -1;
    }
    return 0;
    /* 0x030196 bra.w $2fdde (no capture reaches it yet, not counted) */
}
