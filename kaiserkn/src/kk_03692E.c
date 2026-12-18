/* ROM 0x03692E: roll non-zero 2-bit PRNG wait count, run approach check via Kk_02AC20, and exit to 0x0367D6 when Kk_02AE04 misses or D2.w > 0x70. */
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

int Kk_03692E(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w;
    uint32_t d0l;

    for (;;) {
        push_long(m, r, 0x00036932u);                              /* 0x03692E jsr $1ffa.w */
        sKk_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x036932 andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x036936 beq.b $3692e */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 3);                                    /* 0x036938 lsl.w #$3,d0 */
    d0l = (r->d[0] & 0xFFFF0000u) | d0w;
    d0l = (d0l << 16) | (d0l >> 16);                               /* 0x03693A swap d0 */
    r->d[0] = (d0l & 0xFFFF0000u) | 0x00E0u;                       /* 0x03693C move.w #$e0,d0 */

    push_long(m, r, 0x00036946u);                                  /* 0x036940 jsr $2ac20.l */
    if (Kk_02AC20(m, r) < 0) {
        return -1;
    }

    push_long(m, r, 0x0003694Cu);                                  /* 0x036946 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x03694C beq.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }
    if ((uint16_t)r->d[2] > 0x0070u) {                             /* 0x036950..0x036954 cmpi.w #$70,d2 ; bhi.w $367d6 */
        return 0;                                                  /* exits to 0x0367D6 (stack untouched) */
    }

    /* 0x036958 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
