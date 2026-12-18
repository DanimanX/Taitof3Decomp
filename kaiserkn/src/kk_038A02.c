/* ROM 0x038A02: check AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from difficulty table at 0x038E7C and exit to 0x037B98, else roll PRNG and exit to 0x037B98 if D6 bit 29 is clear. */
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

int Kk_038A02(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x00038A08u);                                  /* 0x038A02 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x038A08 beq.w $38e6c */
        d0w = rd16(m, a5 + 0x13BCu);                               /* 0x038E6C move.w $13bc(a5),d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x038E70 add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x038E72 move.w $38e7c(pc,d0.w),$11e(a2) */
             rd16(m, 0x00038E7Cu + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x038E78 bra.w $37b98 (stack untouched) */
    }

    push_long(m, r, 0x00038A10u);                                  /* 0x038A0C jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x038A10 andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w != 0u) {                                               /* 0x038A14 beq.b $38a30 */
        if ((r->d[6] & 0x20000000u) == 0u) {                       /* 0x038A16..0x038A1A btst #$1d,d6 ; beq.w $37b98 */
            return 0;                                              /* exits to 0x037B98 (stack untouched) */
        }
        /* 0x038A1E (no capture reaches it yet, not counted) -> 0x02A770 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    if ((r->d[6] & 0x20000000u) == 0u) {                           /* 0x038A30..0x038A34 btst #$1d,d6 ; beq.w $37b98 */
        return 0;                                                  /* exits to 0x037B98 (stack untouched) */
    }
    /* 0x038A38 (no capture reaches it yet, not counted) -> 0x02A770 -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
