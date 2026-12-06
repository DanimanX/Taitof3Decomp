/* ROM 0x0BDA94: after 30 turns (+0x6A) on the ground, the ledge state +0x64
 * becomes 3 (jump); the pending counter is cleared. */
#include "bb_auto.h"

int Bb_0BDA94(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];

    if (rd8(m, a6 + 0x64u) != 0u) {           /* 0x0BDA94 tst.b $64(a6) ; 0x0BDA98 bne */
        r->a[7] += 4u;                        /* 0x0BDAAC rts */
        return 0;
    }
    if (rd8(m, a6 + 0x6Au) != 0x1Eu) {        /* 0x0BDA9A cmpi.b #$1e,$6a(a6) ; 0x0BDAA0 bne */
        r->a[7] += 4u;                        /* 0x0BDAAC rts */
        return 0;
    }
    wr8(m, a6 + 0x6Au, 0u);                   /* 0x0BDAA2 clr.b $6a(a6) */
    wr8(m, a6 + 0x64u, 3u);                   /* 0x0BDAA6 move.b #$3,$64(a6) */
    r->a[7] += 4u;                            /* 0x0BDAAC rts */
    return 0;
}
