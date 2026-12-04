/* ROM 0x0ADABC: final state of the round-clear burst: count the word timer
 * at A4+0x26 down, and when it underflows (only possible from 0) optionally
 * queue command 0xA3 (when a player is still alive and the game is not in
 * the 2-player ending), then signal "stage finished": A5+0x102 = 0xFFFF,
 * clear the two bit-pair flags at A5+0x28A / A5+0x28E (top 2 bits),
 * A5+0x1F6 = 1 and bit 0 of A5+0x6A61. */
#include "bb_auto.h"

int Bb_0ADABC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    if (rd16(m, a4 + 0x26u) != 0u) {            /* 0x0ADABC subq.w ; 0x0ADAC0 bcs */
        wr16(m, a4 + 0x26u, (uint16_t)(rd16(m, a4 + 0x26u) - 1u));
        r->a[7] += 4u;                          /* 0x0ADAC2 rts */
        return 0;
    }
    wr16(m, a4 + 0x26u, 0xFFFFu);               /* 0x0ADABC subq.w on 0 */
    if (rd8(m, a5 + 0x21Cu) == 0u || rd8(m, a5 - 0x326Bu) == 2u) { /* 0x0ADAC4-0x0ADAD0 */
        wr16(m, a5 + 0x20C8u, 0x00A3u);         /* 0x0ADAD2 */
        push_long(m, r, 0x000ADADEu);           /* 0x0ADAD8 jsr 0x045B5C */
        if (Bb_045B5C(m, r) < 0)
            return -1;
    }
    wr16(m, a5 + 0x102u, 0xFFFFu);              /* 0x0ADADE */
    r->d[5] = set_word(r->d[5], 0u);            /* 0x0ADAE4 clr.w d5 */
    wr8(m, a5 + 0x28Au, (uint8_t)(rd8(m, a5 + 0x28Au) & 0x3Fu));      /* 0x0ADAE6 bfclr{0:2} */
    r->d[5] = set_word(r->d[5], 1u);            /* 0x0ADAEE move.w #1,d5 */
    wr8(m, a5 + 0x28Eu, (uint8_t)(rd8(m, a5 + 0x28Eu) & 0x3Fu));      /* 0x0ADAF2 bfclr{0:2} */
    wr8(m, a5 + 0x1F6u, 1u);                    /* 0x0ADAFA */
    wr8(m, a5 + 0x6A61u, (uint8_t)(rd8(m, a5 + 0x6A61u) | 1u)); /* 0x0ADB00 bset.b #0 */
    r->a[7] += 4u;                              /* 0x0ADB06 rts */
    return 0;
}
