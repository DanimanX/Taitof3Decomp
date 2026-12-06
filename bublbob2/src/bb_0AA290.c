/* ROM 0x0AA290: update player SP+4 status bits in A5+0x6A61 (set bit 6+p, clear
 * bit 4+p). d0-d1 are saved and restored.
 *
 * Fixed (stack check): the movem.l d0-d1,-(a7) save frame (D1 at SP-4, D0 at
 * SP-8) and its restore are now written. */
#include "bb_auto.h"

int Bb_0AA290(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
    uint16_t p;
    uint8_t v;

    r->a[7] = sp - 8u;                         /* 0x0AA290 movem.l d0-d1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_d1);

    p = (uint16_t)(rd16(m, r->a[7] + 0xCu) & 1u); /* 0x0AA294-0x0AA298 move.w $c(a7),d0 */
    v = rd8(m, a5 + 0x6A61u);

    v |= (uint8_t)(1u << (p + 6u));            /* 0x0AA29C-0x0AA2A0 bset.b d1,$6a61(a5) */
    v &= (uint8_t)~(1u << (p + 4u));           /* 0x0AA2A4-0x0AA2A6 bclr.b d0,$6a61(a5) */
    wr8(m, a5 + 0x6A61u, v);

    r->d[0] = sv_d0;                           /* 0x0AA2AA movem.l (a7)+,d0-d1 */
    r->d[1] = sv_d1;
    r->a[7] = sp + 4u;                         /* 0x0AA2AE rts */
    return 0;
}
