/* ROM 0x0091D0: (mid-instruction entry inside 0x0091CE move.w #$8300,d6) execute sbcd.b d0,d1 and return. */
#include "kk_auto.h"

int Kk_0091D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t src = r->d[0] & 0xFFu;
    uint32_t dst = r->d[1] & 0xFFu;
    uint32_t x = (r->sr >> 4) & 1u;
    uint32_t res = (dst - src - x) & 0xFFFFFFFFu;                  /* 0x0091D0 sbcd.b d0,d1 */
    uint32_t borrow = 0u;
    uint16_t sr = (uint16_t)(r->sr & ~0x001Fu);

    (void)m;
    if (((dst ^ src ^ res) & 0x10u) != 0u) {
        res -= 6u;
    }
    if ((res & 0x100u) != 0u) {
        res -= 0x60u;
        borrow = 1u;
    }
    res &= 0xFFu;
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | res;
    if (borrow) {
        sr |= 0x0011u;
    }
    if (res == 0u) {
        sr |= (uint16_t)(r->sr & 0x0004u);
    }
    if ((res & 0x80u) != 0u) {
        sr |= 0x0008u;
    }
    r->sr = sr;
    r->a[7] += 4u;                                                 /* 0x0091D2 rts */
    return 0;
}
