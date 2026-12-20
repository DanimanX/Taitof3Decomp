/* ROM 0x03CD66: select effect 8 with flag bit 0 from A3+0x0C and tail-jump to 0x03D3EE. */
#include "kk_auto.h"

int Kk_03CD66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0 = (r->d[0] & 0xFFFFFF00u) | rd8(m, r->a[3] + 0x0Cu); /* 0x03CD66 move.b $c(a3), d0 */
    d0 = set_word(d0, (uint16_t)(d0 & 0x0001u));                   /* 0x03CD6A andi.w #$1, d0 */
    d0 = (d0 << 16) | (d0 >> 16);                                  /* 0x03CD6E swap d0 */
    d0 = set_word(d0, 0x0008u);                                    /* 0x03CD70 move.w #$8, d0 */
    r->d[0] = d0;
    return Kk_03D3EE(m, r);                                        /* 0x03CD74 jmp $3d3ee.l */
}
