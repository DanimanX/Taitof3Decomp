/* ROM 0x0AA290: update player SP+4 status bits in A5+0x6A61 (set bit 6+p, clear
 * bit 4+p). d0-d1 are saved and restored. */
#include "bb_auto.h"

int Bb_0AA290(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint16_t p = (uint16_t)(rd16(m, sp + 4u) & 1u); /* 0x0AA294-0x0AA298 */
    uint8_t v = rd8(m, a5 + 0x6A61u);

    v |= (uint8_t)(1u << (p + 6u));            /* 0x0AA29C-0x0AA2A0 bset.b d1,$6a61(a5) */
    v &= (uint8_t)~(1u << (p + 4u));           /* 0x0AA2A4-0x0AA2A6 bclr.b d0,$6a61(a5) */
    wr8(m, a5 + 0x6A61u, v);
    r->a[7] = sp + 4u;                         /* 0x0AA2AA-0x0AA2AE movem.l (a7)+,d0-d1 ; rts */
    return 0;
}
