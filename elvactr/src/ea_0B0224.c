/* ROM 0x0B0224: test bit 2 of word at A4+0x5E; if set, clear it and decrement word at A5-0x60B4, then clear word at A4+0x52 */
#include "ea_auto.h"

int Ea_0B0224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint16_t w;

    /* 0x0B0224 bftst $5e(a4){13:1} */
    w = rd16(m, a4 + 0x5Eu);
    if ((w >> 2) & 1) {
        /* 0x0B022C bfclr $5e(a4){13:1} */
        wr16(m, a4 + 0x5Eu, w & ~4u);
        /* 0x0B0232 subq.w #$1, -$60b4(a5) */
        uint16_t v = rd16(m, a5 - 0x60B4u);
        wr16(m, a5 - 0x60B4u, v - 1);
    }
    /* 0x0B0236 clr.w $52(a4) */
    wr16(m, a4 + 0x52u, 0);

    /* 0x0B023A rts */
    r->a[7] += 4u;
    return 0;
}
