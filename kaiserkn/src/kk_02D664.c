/* ROM 0x02D664: AI attack decision handler; check |D2.w| >= 0xE0 via Kk_02AC20, aggressiveness via Kk_02AE04, and PRNG low 2 bits, exiting to 0x02D4D8. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void sKk_001FFA(const f3mem_t *m, f3regs_t *r)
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

int Kk_02D664(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    r->d[0] = set_word(r->d[0], 0x003Cu);                          /* 0x02D664 move.w #$3c,d0 */
    r->d[0] = (r->d[0] << 16) | 0x00E0u;                           /* 0x02D668..0x02D66A swap d0 ; move.w #$e0,d0 */

    push_long(m, r, 0x0002D674u);                                  /* 0x02D66E jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02D674 beq.w $2d4d8 */
        /* 0x02D674 (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002D67Eu);                                  /* 0x02D678 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02D67E beq.w $2d4d8 */
        return 0;                                                  /* exits to 0x02D4D8 (stack untouched) */
    }

    push_long(m, r, 0x0002D686u);                                  /* 0x02D682 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02D686 andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x02D68A beq.w $2d4d8 */
        return 0;                                                  /* exits to 0x02D4D8 (stack untouched) */
    }

    /* 0x02D68E..0x02D6B0 (no capture reaches it yet, not counted) -> 0x02D832 -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
