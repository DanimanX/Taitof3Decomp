/* ROM 0x001A5A: coin 2 stuck-switch timer at A5-0x1E5F; increments while
 * A5-0x1E74 == 2 (and would halt at 0x001B24 on 30), else resets to 0. */
#include "kk_auto.h"

int Kk_001A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd16(m, a5 - 0x1E74u) == 2u) {                /* 0x001A5A cmpi.w #2, -$1e74(a5) */
        uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E5Fu) + 1u); /* 0x001A62 addq.b #1, -$1e5f(a5) */
        wr8(m, a5 - 0x1E5Fu, cnt);
        if (cnt == 0x1Eu) {                           /* 0x001A66 cmpi.b #$1e, -$1e5f(a5) */
            return -1;                                /* 0x001B24 (no capture reaches it yet, not counted) */
        }
    } else {
        wr8(m, a5 - 0x1E5Fu, 0u);                     /* 0x001A72 (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;                                    /* 0x001A70 / 0x001A76 rts */
    return 0;
}
