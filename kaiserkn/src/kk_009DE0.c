/* ROM 0x009DE0: pack 4 character/initial fields at A5+0x27E4..0x27EA into 16-bit encoded value in D0.w. */
#include "kk_auto.h"

int Kk_009DE0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0w = rd16(m, a5 + 0x27E4u);                          /* 0x009DE0 move.w $27e4(a5), d0 */
    uint16_t d1w = rd16(m, a5 + 0x27E6u);                          /* 0x009DE4 move.w $27e6(a5), d1 */
    uint16_t d2w = rd16(m, a5 + 0x27E8u);                          /* 0x009DE8 move.w $27e8(a5), d2 */
    uint16_t d3w = rd16(m, a5 + 0x27EAu);                          /* 0x009DEC move.w $27ea(a5), d3 */
    uint32_t d0, d1, d2;

    d0w = (uint16_t)((d0w >> 5) | (d0w << 11));                    /* 0x009DF0 ror.w #$5, d0 */
    d1w = (uint16_t)(d1w << 7);                                    /* 0x009DF2 lsl.w #$7, d1 */
    d2w = (uint16_t)(d2w << 3);                                    /* 0x009DF4 lsl.w #$3, d2 */

    d0 = set_word(r->d[0], d0w);
    d1 = set_word(r->d[1], d1w);
    d2 = set_word(r->d[2], d2w);

    if (d0 & (1u << 11)) {                                         /* 0x009DF6..0x009DFA bclr #$b, d0 ; beq.b $9e00 */
        d0 &= ~(1u << 11);
        d0 |= (1u << 3);                                           /* 0x009DFC bset #$3, d0 */
    }
    if (d1 & (1u << 7)) {                                          /* 0x009E00..0x009E04 bclr #$7, d1 ; beq.b $9e0a */
        d1 &= ~(1u << 7);
        d1 |= (1u << 2);                                           /* 0x009E06 bset #$2, d1 */
    }
    if (d2 & (1u << 3)) {                                          /* 0x009E0A..0x009E0E bclr #$3, d2 ; beq.b $9e14 */
        d2 &= ~(1u << 3);
        d2 |= (1u << 1);                                           /* 0x009E10 bset #$1, d2 */
    }

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 | (uint16_t)d1 | (uint16_t)d2 | d3w)); /* 0x009E14..0x009E18 or.w d1/d2/d3, d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = set_word(r->d[3], d3w);
    r->a[7] += 4u;                                                 /* 0x009E1A rts */
    return 0;
}
