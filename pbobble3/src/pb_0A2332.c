/* ROM 0x0A2332: set main state 0x41F772 = 0x1F and dispatch through 0x0A1AB6 to 0x0A1D8A. */
#include "pb_auto.h"

int Pb_0A2332(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = 0x001Fu;
    uint32_t a1;

    wr16(m, 0x0041F772u, d0w);                      /* 0x0A2332 move.w #$1f, $41f772.l */
    /* 0x0A233A bra.w $a1ab6 */
    d0w = rd16(m, 0x0041F772u);                     /* 0x0A1AB6 move.w $41f772.l, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    a1 = rd32(m, 0x000A1AD0u + (uint32_t)((int32_t)(int16_t)d0w * 4)); /* 0x0A1AC4 movea.l $a1ad0(pc, d0.w * 4), a1 */
    r->a[1] = a1;                                   /* 0x0A1ACC jmp (a1) -> 0x000A1D8A */
    return Pb_0A1D8A(m, r);
}
