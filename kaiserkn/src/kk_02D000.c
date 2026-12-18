/* ROM 0x02D000: AI aggressiveness check via Kk_02AE04 and PRNG roll to set cooldown A2+0x11E or exit to 0x02C068. */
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

int Kk_02D000(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w;

    push_long(m, r, 0x0002D006u);                                  /* 0x02D000 jsr $2ae04.l */
    if (Kk_02AE04(m, r) < 0) {
        return -1;
    }
    if ((uint16_t)r->d[0] == 0u) {                                 /* 0x02D006 beq.w $2d48a */
        d0w = (uint16_t)(rd16(m, a5 + 0x13BCu) * 2u);              /* 0x02D48A..0x02D48E move.w $13bc(a5),d0 ; add.w d0,d0 */
        r->d[0] = set_word(r->d[0], d0w);
        wr16(m, r->a[2] + 0x011Eu,                                 /* 0x02D490 move.w $2d49a(pc,d0.w),$11e(a2) */
             rd16(m, 0x0002D49Au + (uint32_t)(int32_t)(int16_t)d0w));
        return 0;                                                  /* 0x02D496 bra.w $2c068 (stack untouched) */
    }

    push_long(m, r, 0x0002D00Eu);                                  /* 0x02D00A jsr $1ffa.w */
    helper_001FFA(m, r);
    d0w = (uint16_t)(r->d[0] & 0x0003u);                           /* 0x02D00E andi.w #$3,d0 */
    r->d[0] = set_word(r->d[0], d0w);
    if (d0w == 0u) {                                               /* 0x02D012 beq.w $2cf60 */
        if ((r->d[6] & 0x20000000u) == 0u) {                       /* 0x02CF60..0x02CF64 btst.b #$1d,d6 ; beq.w $2c068 */
            return 0;                                              /* exits to 0x02C068 (stack untouched) */
        }
        /* 0x02CF68 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
        return -1;
    }

    if (rd16(m, r->a[3] + 0x5Cu) != 4u) {                          /* 0x02D016..0x02D01C cmpi.w #$4,$5c(a3) ; bne.w $2c068 */
        return 0;                                                  /* exits to 0x02C068 (stack untouched) */
    }

    /* 0x02D020 (no capture reaches it yet, not counted) -> 0x02A8A2 -> 0x000A86 (task yield, undecompiled) */
    return -1;
}
