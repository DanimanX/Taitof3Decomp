/* ROM 0x02AFBC: roll non-zero 2-bit PRNG via 0x001FFA, test range >= 0xE0 via Kk_02AC20, and exit to 0x02AE64. */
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

int Kk_02AFBC(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;

    do {
        push_long(m, r, 0x0002AFC0u);                              /* 0x02AFBC jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 3u);                            /* 0x02AFC0 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
    } while (d0w == 0u);                                           /* 0x02AFC4 beq.b $2afbc */

    d0w = (uint16_t)(d0w << 3);                                    /* 0x02AFC6 lsl.w #$3,d0 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x00E0u;                     /* 0x02AFC8..0x02AFCA swap d0 ; move.w #$e0,d0 */

    push_long(m, r, 0x0002AFD4u);                                  /* 0x02AFCE jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] != 0u) {                                 /* 0x02AFD4 bne.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    /* 0x02AFD8..0x02AFE8 (no capture reaches it yet, not counted) -> 0x02B174 -> 0x02A96A -> 0x000A86 */
    return -1;
}
