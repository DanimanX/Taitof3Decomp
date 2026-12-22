/* ROM 0x025E12: look up task id from table at 0x025E30 by D0.b, spawn task via 0x000C3E with A0 arg, and set bit 7 of A0+2. */
#include "kk_auto.h"

int Kk_025E12(const f3mem_t *m, f3regs_t *r)
{
    uint16_t idx = (uint16_t)(r->d[0] & 0x00FFu);                  /* 0x025E12 andi.w #$ff, d0 */
    uint16_t task_id = rd16(m, 0x00025E30u + (uint32_t)idx * 2u);  /* 0x025E16..0x025E1C move.w $25e30(pc, d0.w*2), d0 ; nop ; nop */

    r->d[0] = set_word(r->d[0], task_id);
    push_long(m, r, r->a[0]);                                      /* 0x025E1E move.l a0, -(a7) */
    push_word(m, r, task_id);                                      /* 0x025E20 move.w d0, -(a7) */
    push_long(m, r, 0x00025E26u);                                  /* 0x025E22 jsr $c3e.w */
    if (Kk_000C3E(m, r) < 0) {
        return -1;
    }
    r->a[7] += 6u;                                                 /* 0x025E26 addq.l #$6, a7 */
    wr8(m, r->a[0] + 2u, (uint8_t)(rd8(m, r->a[0] + 2u) | 0x80u)); /* 0x025E28 bset.b #$7, $2(a0) */
    r->a[7] += 4u;                                                 /* 0x025E2E rts */
    return 0;
}
