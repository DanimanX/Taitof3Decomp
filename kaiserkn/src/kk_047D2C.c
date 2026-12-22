/* ROM 0x047D2C: scale high byte of D0.w (D0.w & 0xFF00) by 0xAF or 0xAE depending on A5-0x7EFA into D1. */
#include "kk_auto.h"

int Kk_047D2C(const f3mem_t *m, f3regs_t *r)
{
    if (rd16(m, r->a[5] - 0x7EFAu) != 0u) goto L_047D3C;                /* 0x047D2C tst.w -$7efa(a5); 0x047D30 bne $47d3c */
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x047D32 move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                             /* 0x047D34 clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00AFu;                    /* 0x047D36 mulu.w #$af,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x047D3A rts */
L_047D3C:
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);                     /* 0x047D3C move.w d0,d1 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0u;                             /* 0x047D3E clr.b d1 */
    r->d[1] = (uint32_t)(uint16_t)r->d[1] * 0x00AEu;                    /* 0x047D40 mulu.w #$ae,d1 */
    r->a[7] += 4u; return 0;                                            /* 0x047D44 rts */
}
