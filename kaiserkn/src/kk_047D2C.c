/* ROM 0x047D2C: scale high byte of D0.w (D0.w & 0xFF00) by 0xAF or 0xAE depending on A5-0x7EFA into D1. */
#include "kk_auto.h"

int Kk_047D2C(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d1w = (uint16_t)(r->d[0] & 0xFF00u);                  /* 0x047D32/3C move.w d0,d1 ; clr.b d1 */
    uint16_t factor;

    if (rd16(m, r->a[5] - 0x7EFAu) == 0u) {                        /* 0x047D2C..0x047D30 tst.w -$7efa(a5) ; bne.b $47d3c */
        factor = 0x00AFu;                                          /* 0x047D32..0x047D3A (no capture reaches it yet, not counted) */
    } else {
        factor = 0x00AEu;                                          /* 0x047D40 mulu.w #$ae,d1 */
    }
    r->d[1] = (uint32_t)d1w * (uint32_t)factor;
    r->a[7] += 4u;                                                 /* 0x047D3A / 0x047D44 rts */
    return 0;
}
