/* ROM 0x02BC36: roll AI aggressiveness via Kk_02AE04; on miss update A2+0x11E from 0x02C02A, else test PRNG & 3 to check D6 bit 29 at 0x02BBEC or A3+0x5C != 4 and exit to 0x02AE64. */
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

int Kk_02BC36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    push_long(m, r, 0x0002BC3Cu);                                  /* 0x02BC36 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02BC3C beq.w $2c01a */
        d0w = rd16(m, a5 + 0x13BCu);                               /* 0x02C01A move.w $13bc(a5),d0 */
        d0w = (uint16_t)(d0w + d0w);                               /* 0x02C01E add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x02C020 move.w $2c02a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002C02Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02C026 bra.w $2ae64 (stack untouched) */
    }

    push_long(m, r, 0x0002BC44u);                                  /* 0x02BC40 jsr $1ffa.w */
    sKk_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02BC44 andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x02BC48 beq.b $2bbec */
        if ((r->d[6] & (1u << 29)) == 0u) {                        /* 0x02BBEC..0x02BBF0 btst.b #$1d,d6 ; beq.w $2ae64 */
            return 0;                                              /* exits to 0x02AE64 (stack untouched) */
        }
        /* 0x02BBF4..0x02BC06 (no capture reaches it yet, not counted) -> 0x02A770 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    if (rd16(m, a3 + 0x5Cu) != 4u) {                               /* 0x02BC4A..0x02BC50 cmpi.w #$4,$5c(a3) ; bne.w $2ae64 */
        return 0;                                                  /* exits to 0x02AE64 (stack untouched) */
    }

    /* 0x02BC54..0x02BC72 (no capture reaches it yet, not counted) -> 0x02A8A2 / 0x02A96A -> 0x000A86 */
    return -1;
}
