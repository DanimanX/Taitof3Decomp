/* ROM 0x02AE04: roll 1-in-32 chance against A5+0x13BE when A5+0x13BC > 1 or A5+0x13A6 > 1, returning negative D0.w on hit or 0 on miss. */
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

int Kk_02AE04(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d1w = rd16(m, a5 + 0x13BCu);                          /* 0x02AE04 move.w $13bc(a5), d1 */
    uint16_t d0w;

    r->d[1] = set_word(r->d[1], d1w);
    if ((int16_t)d1w <= 1) {                                       /* 0x02AE08..0x02AE0C cmpi.w #1, d1 ; ble.b $2ae22 */
        if ((int16_t)rd16(m, a5 + 0x13A6u) <= 1) {                 /* 0x02AE22..0x02AE28 cmpi.w #1, $13a6(a5) ; bgt.b $2ae0e */
            r->d[0] = 0u;                                          /* 0x02AE2A moveq #0, d0 */
            r->a[7] += 4u;                                         /* 0x02AE2C rts */
            return 0;
        }
    }

    d1w = rd16(m, a5 + 0x13BEu);                                   /* 0x02AE0E move.w $13be(a5), d1 */
    r->d[1] = set_word(r->d[1], d1w);
    push_long(m, r, 0x0002AE16u);                                  /* 0x02AE12 jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x001Fu);                           /* 0x02AE16 andi.w #$1f, d0 */
    d0w = (uint16_t)(d0w - d1w);                                   /* 0x02AE1A sub.w d1, d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if ((int16_t)d0w >= 0) {                                       /* 0x02AE1C bmi.b $2ae20 */
        r->d[0] = 0u;                                              /* 0x02AE1E moveq #0, d0 */
    }
    r->a[7] += 4u;                                                 /* 0x02AE20 rts */
    return 0;
}
