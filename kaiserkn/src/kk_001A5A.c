/* ROM 0x001A5A: coin 2 stuck-switch timer at A5-0x1E5F; increments while
 * A5-0x1E74 == 2 (and would halt at 0x001B24 on 30), else resets to 0. */
#include "kk_auto.h"

/* ROM 0x001A78: the same timer for coin switch 3 (A5-0x1E72, A5-0x1E5E); called from 0x0016AA. */
static int coin3_timer(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->pc = rd32(m, r->a[7]);                         /* where both rts go */
    if (rd16(m, a5 - 0x1E72u) == 2u) {                /* 0x001A78, 0x001A7E */
        uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E5Eu) + 1u);
        wr8(m, a5 - 0x1E5Eu, cnt);                    /* 0x001A80 */
        if (cnt == 0x1Eu)                             /* 0x001A84, 0x001A8A */
            return -1;                                /* 0x001B56 (no capture reaches it yet, not counted) */
        r->a[7] += 4u;                                /* 0x001A8E */
        return 0;
    }
    wr8(m, a5 - 0x1E5Eu, 0u);                         /* 0x001A90 */
    r->a[7] += 4u;                                    /* 0x001A94 */
    return 0;
}

int Kk_001A5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (r->pc == 0x001A78u) return coin3_timer(m, r);

    if (rd16(m, a5 - 0x1E74u) == 2u) {                /* 0x001A5A cmpi.w #2, -$1e74(a5) */
        uint8_t cnt = (uint8_t)(rd8(m, a5 - 0x1E5Fu) + 1u); /* 0x001A62 addq.b #1, -$1e5f(a5) */
        wr8(m, a5 - 0x1E5Fu, cnt);
        if (cnt == 0x1Eu) {                           /* 0x001A66 cmpi.b #$1e, -$1e5f(a5) ; 0x001A6C beq.w $1b24 */
            return -1;                                /* 0x001B24 (no capture reaches it yet, not counted) */
        }
    } else {
        wr8(m, a5 - 0x1E5Fu, 0u);                     /* 0x001A72 clr.b -$1e5f(a5) */
    }
    r->a[7] += 4u;                                    /* 0x001A70 / 0x001A76 rts */
    return 0;
}
