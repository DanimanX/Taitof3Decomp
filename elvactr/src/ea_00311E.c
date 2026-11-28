/* ROM 0x00311E: copy 'count' bytes from A0 to (A1+D1), increment D1 mod 1024, and return */
#include "ea_auto.h"

int Ea_00311E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t d0 = r->d[0];
    uint32_t d1 = r->d[1];
    uint16_t idx = (uint16_t)d1;
    uint8_t val;

    d0 = 0;                                          /* 0x00311E moveq #$0, d0 */

    val = rd8(m, a0);                                /* 0x003120 move.b (a0)+, d0 */
    a0 += 1;
    d0 = val;

    /* 0x003122 bra.b $312e -> skip first iteration, loop runs 'd0' times */
    for (uint16_t i = 0; i < d0; i++) {
        val = rd8(m, a0);                            /* 0x003124 move.b (a0)+, (a1, d1.w) */
        a0 += 1;
        wr8(m, a1 + idx, val);

        idx += 1;                                    /* 0x003128 addq.w #$1, d1 */
        idx &= 0x3FF;                                /* 0x00312A andi.w #$3ff, d1 */
    }

    d0 = (d0 & 0xFFFF0000u) | 0xFFFFu;               /* 0x00312E dbra d0 -> ends at -1 */
    d1 = (d1 & 0xFFFF0000u) | idx;

    r->d[0] = d0;                                    /* 0x003132 rts */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;
    return 0;
}
