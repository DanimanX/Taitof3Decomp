/* ROM 0x0C2948: two-level 16-bit script condition on the A4 record. The word at
 * A4+0x6A picks the tested field - zero selects A4+0x34, non-zero A4+0x36 -
 * because D0 is set to 0xFFFF/0 there and used as a *2 index at displacement
 * 0x36. D0 comes back 0xFFFF when that word is positive (spl: N clear), else
 * 0x0000; the high word of D0 is preserved and nothing else is touched. */
#include "ea_auto.h"

int Ea_0C2948(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t hi = r->d[0] & 0xFFFF0000u;
    uint32_t off;
    uint16_t v;

    /* 0x0C2948 tst.w 0x6A(a4) ; 0x0C294C seq.b d0 ; 0x0C294E ext.w d0
     * d0.w = 0xFFFF when the gate word is zero (index -1 * 2 = -2 -> A4+0x34),
     * 0 otherwise (A4+0x36). */
    if (rd16(m, a4 + 0x006Au) == 0u)
        off = 0x0034u;
    else
        off = 0x0036u;

    /* 0x0C2950 tst.w 0x36(a4,d0.w*2) ; 0x0C2954 spl.b d0 ; 0x0C2956 ext.w d0
     * spl = set if plus: the byte becomes 0xFF when N is clear. */
    v = rd16(m, a4 + off);
    r->d[0] = hi | ((v & 0x8000u) ? 0u : 0xFFFFu);
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((v & 0x8000u) ? 0x0004u : 0x0008u));

    /* 0x0C2958 rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
