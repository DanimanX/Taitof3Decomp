/* ROM 0x02C208: AI range-approach check via Kk_02AC20 (0x003C00E0), then PRNG & 3 check to exit to 0x02C068. */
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

int Kk_02C208(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->d[0] = 0x003C00E0u;                                         /* 0x02C208..0x02C20E move.w #$3c,d0 ; swap d0 ; move.w #$e0,d0 */
    push_long(m, r, 0x0002C218u);                                  /* 0x02C212 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02C218 beq.w $2c068 */
        /* 0x02C218 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002C220u);                                  /* 0x02C21C jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02C220 andi.w #$3, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x02C224 beq.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    /* 0x02C228 jsr $2c378(pc) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
