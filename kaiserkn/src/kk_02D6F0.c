/* ROM 0x02D6F0: AI close-range attack decision handler; checks A3+0x1A and A2+1, rolls PRNG attack distance via Kk_02AC2E (D0.w=0x60), exiting to 0x02D4D8. */
#include "kk_auto.h"

/* ROM 0x001FFA: advance 16-bit PRNG state at (A5-0x1E40) and return new word in D0.w. */
static void helper_001FFA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 - 0x1E40u);                          /* 0x001FFA move.w -$1e40(a5),d0 */

    d0w ^= 0x9630u;                                                /* 0x001FFE eori.w #$9630,d0 */
    d0w = (uint16_t)(d0w - 0x6553u);                               /* 0x002002 subi.w #$6553,d0 */
    d0w = (uint16_t)((d0w << 2) | (d0w >> 14));                    /* 0x002006 rol.w #$2,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a5 - 0x1E40u, d0w);                                    /* 0x002008 move.w d0,-$1e40(a5) */
    r->a[7] += 4u;                                                 /* 0x00200C rts */
}

int Kk_02D6F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = r->a[2];
    uint32_t a3 = r->a[3];
    uint16_t d0w;

    for (;;) {
        if (rd16(m, a3 + 0x1Au) != 0u) {                           /* 0x02D6F0..0x02D6F4 tst.w $1a(a3) ; bne.w $2d7d4 */
            uint8_t d0b = rd8(m, a2 + 1u) & 0x03u;                 /* 0x02D7D4..0x02D7D8 move.b $1(a2),d0 ; andi.b #$3,d0 */
            r->d[0] = (r->d[0] & 0xFFFFFF00u) | d0b;
            if (d0b != 0u) {                                       /* 0x02D7DC bne.w $2d4d8 */
                return 0;                                          /* exits to 0x02D4D8 (stack untouched) */
            }
            /* 0x02D7E0..0x02D82E (no capture reaches it yet, not counted) -> 0x02AAB8 -> 0x02A8A2 -> 0x000A86 */
            return -1;
        }

        push_long(m, r, 0x0002D6FCu);                              /* 0x02D6F8 jsr $1ffa.w */
        helper_001FFA(m, r);
        d0w = (uint16_t)(r->d[0] & 0x0003u);                       /* 0x02D6FC andi.w #$3,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        if (d0w != 0u) {                                           /* 0x02D700 beq.b $2d6f0 */
            break;
        }
    }

    d0w = (uint16_t)(d0w << 2);                                    /* 0x02D702 lsl.w #$2,d0 */
    r->d[0] = ((uint32_t)d0w << 16) | 0x0060u;                     /* 0x02D704..0x02D706 swap d0 ; move.w #$60,d0 */

    push_long(m, r, 0x0002D710u);                                  /* 0x02D70A jsr $2ac2e.l */
    if (Kk_02AC2E(m, r) < 0) {
        return -1;
    }
    if (r->d[0] == 0u) {                                           /* 0x02D710 beq.w $2d4d8 */
        return 0;
    }

    push_long(m, r, 0x0002D718u);                                  /* 0x02D714 jsr $1ffa.w */
    helper_001FFA(m, r);
    if ((int16_t)(uint16_t)r->d[0] < 0) {                          /* 0x02D718 bmi.w $2d4d8 */
        return 0;                                                  /* exits to 0x02D4D8 (stack untouched) */
    }

    /* 0x02D71C..0x02D72C (no capture reaches it yet, not counted) -> 0x02A96A -> 0x02A8A2 -> 0x000A86 */
    return -1;
}
