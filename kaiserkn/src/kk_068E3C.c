/* ROM 0x068E3C: clear 16 longs starting at D4, decrementing D4 by 0x101 each iteration */
#include "kk_auto.h"

int Kk_068E3C(const f3mem_t *m, f3regs_t *r)
{
    (void)m; /* unused parameter */
    
    /* 0x068E3C: move.w #$10, d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0010u;

    /* 0x068E40: loop body */
    for (;;) {
        /* 0x068E40: subi.l #$101, d4 */
        r->d[4] = r->d[4] - 0x0101u;

        /* 0x068E46: beq.b $68E4C — taken when d4 becomes 0 */
        if ((r->d[4] & 0xFFFFFFFFu) == 0u)
            break;

        /* 0x068E48: dbra d0, $68E40 — decrement d0, branch if d0 != -1 */
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] - 1u));
        if ((int16_t)r->d[0] != -1)
            continue;
        break;
    }

    /* 0x068E4C: rts */
    r->a[7] += 4u;
    return 0;
}
