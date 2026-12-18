/* ROM 0x0076F0: return immediately if A5+0x139A is non-zero; otherwise fall through to 0x0076F6. */
#include "kk_auto.h"

int Kk_0076F0(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, r->a[5] + 0x139Au) != 0u) {                         /* 0x0076F0..0x0076F4 tst.b $139a(a5) ; bne.b $7720 */
        /* 0x007720 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;
        return 0;
    }
    return Kk_0076F6(m, r);                                        /* fall through to 0x0076F6 */
}
