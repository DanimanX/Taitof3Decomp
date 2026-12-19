/* ROM 0x00B26A: zero 512 longs (2048 bytes) at $610000 via clr.l (A0)+ / dbra */
#include "kk_auto.h"

int Kk_00B26A(const f3mem_t *m, f3regs_t *r)
{
    /* 0x00B26A  lea.l $610000.l, a0 */
    r->a[0] = 0x00610000u;

    /* 0x00B270  move.w #$1ff, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x01FFu;

    /* 0x00B274  clr.l (a0)+  /  0x00B276  dbra d0, $b274  — 512 iterations */
    for (int i = 0; i < 512; i++) {
        wr32(m, r->a[0], 0u);
        r->a[0] += 4u;
    }
    /* dbra exits with D0 = 0x0000FFFF (0x01FF − 512 wraps) */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;

    /* 0x00B27A  rts */
    r->a[7] = r->a[7] + 4u;
    return 0;
}
