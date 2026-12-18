/* ROM 0x02C1C0: roll PRNG stride for Kk_02AC20 (0x00s000E0), test Kk_02AE04 trigger, and branch on PRNG to 0x02C068 or yielding attack helpers. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02C1C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    do {
        push_long(m, r, 0x0002C1C4u);                              /* 0x02C1C0 jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02C1C4 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w == 0u);                                           /* 0x02C1C8 beq.b $2c1c0 */

    d0w <<= 3;                                                     /* 0x02C1CA lsl.w #$3,d0 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x00E0u;                     /* 0x02C1CC..0x02C1CE swap d0 ; move.w #$e0,d0 */
    push_long(m, r, 0x0002C1D8u);                                  /* 0x02C1D2 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0002C1DEu);                                  /* 0x02C1D8 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02C1DE beq.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    push_long(m, r, 0x0002C1E6u);                                  /* 0x02C1E2 jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02C1E6 bmi.b $2c21c */
        push_long(m, r, 0x0002C220u);                              /* 0x02C21C jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02C220 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w == 0u) {                                           /* 0x02C224 beq.w $2c068 */
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02C228 (no capture reaches it yet, not counted) -> 0x02C378 -> 0x02A96A -> 0x000A86 */
        return -1;
    }

    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02C1E8 andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x02C1EC bne.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    /* 0x02C1F0..0x02C204 (no capture reaches it yet, not counted) -> 0x02C400 / 0x02C3B6 -> 0x02A96A -> 0x000A86 */
    return -1;
}
