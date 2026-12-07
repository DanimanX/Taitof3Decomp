/* ROM 0x002946: Advance and return the 32-bit PRNG state at A5-0x7F0A (0x4000F6) */
#include "gl_auto.h"

static uint32_t ror32(uint32_t v, unsigned n)
{
    return (v >> n) | (v << (32u - n));
}

int Gl_002946(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = rd32(m, a5 - 0x7F0Au);         /* 0x002946 move.l -$7f0a(a5), d0 */
    uint32_t q = d0 / 0x1357u;                   /* 0x00294A divu.w #$1357, d0 */

    if (q <= 0xFFFFu) {
        d0 = ((d0 % 0x1357u) << 16) | q;
    }
    d0 = ror32(d0, 7u);                          /* 0x00294E ror.l #$7, d0 */
    d0 += 0xFDB97531u;                           /* 0x002950 addi.l #$fdb97531, d0 */
    d0 *= 0x3579u;                               /* 0x002956 mulu.l #$3579, d0 */
    d0 = ror32(d0, 7u);                          /* 0x00295E ror.l #$7, d0 */
    wr32(m, a5 - 0x7F0Au, d0);                   /* 0x002960 move.l d0, -$7f0a(a5) */
    r->d[0] = d0;
    r->a[7] += 4u;                               /* 0x002964 rts */
    return 0;
}
