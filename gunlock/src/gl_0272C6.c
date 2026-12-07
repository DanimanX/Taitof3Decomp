/* ROM 0x0272C6: check P1/P2 score against 1UP threshold A4+0xD4 and award extra life */
#include "gl_auto.h"

int Gl_0272C6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    /* 0x0272C6 tst.w (a4) ; bne.b $272d0 */
    if (rd16(m, r->a[4]) == 0u) {
        /* 0x0272CA move.l -$5d16(a5),d0 */
        d0 = rd32(m, r->a[5] - 0x5D16u);
    } else {
        /* 0x0272D0 move.l -$5d12(a5),d0 */
        d0 = rd32(m, r->a[5] - 0x5D12u);
    }
    r->d[0] = d0;

    /* 0x0272D4 cmp.l $d4(a4),d0 ; bcs.b $27314 */
    if (d0 < rd32(m, r->a[4] + 0xD4u)) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0272DA tst.b -$5d1c(a5) ; bpl.b $27314 */
    if ((rd8(m, r->a[5] - 0x5D1Cu) & 0x80u) == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x0272E0..0x027310 (no capture reaches it yet, not counted) */
    return -1;
}
