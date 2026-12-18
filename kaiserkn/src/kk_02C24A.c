/* ROM 0x02C24A: AI branch on A3+0x1A: check facing/distance via A2+1 or Kk_02AC2E + PRNG, exiting to 0x02C068 or yielding via 0x02A96A/0x02AAB8/0x02AB1E. */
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

int Kk_02C24A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    if (rd16(m, a3 + 0x1Au) != 0u) {                               /* 0x02C24A..0x02C24E tst.w $1a(a3) ; bne.w $2c346 */
        uint8_t d0b;
        if ((uint16_t)r->d[2] >= 0x0080u) {                        /* 0x02C346..0x02C34A cmpi.w #$80, d2 ; bcc.w $2c22e */
            /* 0x02C22E (no capture reaches it yet, not counted) -> 0x02A770 / 0x02AB1E -> 0x000A86 */
            return -1;
        }
        d0b = (uint8_t)(rd8(m, a2 + 1u) & 0x03u);                  /* 0x02C34E..0x02C352 move.b $1(a2), d0 ; andi.b #$3, d0 */
        r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
        if (d0b != 0u) {                                           /* 0x02C356 bne.w $2c068 */
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02C35A (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02A8A2 -> 0x000A86 */
        return -1;
    }

    for (;;) {
        push_long(m, r, 0x0002C256u);                              /* 0x02C252 jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02C256 andi.w #$3, d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02C25A beq.b $2c24a */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 2);                                    /* 0x02C25C lsl.w #$2, d0 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x0068u;                     /* 0x02C25E..0x02C260 swap d0 ; move.w #$68, d0 */
    push_long(m, r, 0x0002C26Au);                                  /* 0x02C264 jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02C26A beq.w $2c068 */
        /* 0x02C26A (no capture reaches it yet, not counted) */
        return 0;
    }

    push_long(m, r, 0x0002C272u);                                  /* 0x02C26E jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02C272 bmi.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    /* 0x02C276 (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
