/* ROM 0x02FFBE: AI range-retreat check via Kk_02AC2E, then signed PRNG sign check to exit to 0x02FDDE. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5), d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630, d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553, d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0, -$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02FFBE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0002FFC4u);                                  /* 0x02FFBE jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02FFC4 beq.w $2fdde */
        /* 0x02FFC4 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002FFCCu);                                  /* 0x02FFC8 jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02FFCC bmi.w $2fdde */
        return 0;                                                  /* exits to 0x02FDDE (stack untouched) */
    }

    /* 0x02FFD0..0x02FFDA -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
