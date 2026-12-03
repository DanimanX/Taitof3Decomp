/* ROM 0x0B64E6: name-entry rub-out animation state (state 2): decrement
 * timer A5+0x6DC2+2*D7; on underflow reset state A5+0x6DBE+2*D7, step back
 * letter slot A5+0x6DCA+D7 (clearing previous slot if > 0), write cursor 0x22,
 * and redraw via 0x0B62B0. */
#include "bb_auto.h"

/* ROM 0x0B62B0: set up sprite/name/score/colour for entry D6 and draw via 0x0B67D0. */
static int h_0B62B0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d6 = (int16_t)r->d[6];

    r->a[0] = rd32(m, 0x000B670Cu + (uint32_t)(d6 * 4)); /* 0x0B62B0 */
    r->a[2] = a5 + 0x6DCCu + (uint32_t)(d6 * 8);          /* 0x0B62B6 */
    r->d[0] = rd32(m, a5 + 0x6D6Cu + (uint32_t)(d6 * 4)); /* 0x0B62BC */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a5 + 0x6DFCu + (uint32_t)d6); /* 0x0B62C2 */
    r->d[1] = set_word(r->d[1], r->d[1] & 7u);            /* 0x0B62C8 andi.w #7 */
    push_long(m, r, 0x000B62D0u);                         /* 0x0B62CC bsr.w 0x0B67D0 */
    Bb_0B67D0_draw(m, r);
    r->a[7] += 4u;                                        /* 0x0B62D0 rts */
    return 0;
}

int Bb_0B64E6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int32_t d7 = (int16_t)r->d[7];
    uint16_t timer = (uint16_t)(rd16(m, a5 + 0x6DC2u + (uint32_t)(d7 * 2)) - 1u);
    uint8_t pos;
    uint16_t d3;

    wr16(m, a5 + 0x6DC2u + (uint32_t)(d7 * 2), timer); /* 0x0B64E6 subq.w #1 */
    if (!(timer & 0x8000u)) {                  /* 0x0B64EC bmi.b 0x0B64F0 */
        r->a[7] += 4u;                         /* 0x0B64EE rts */
        return 0;
    }
    wr16(m, a5 + 0x6DBEu + (uint32_t)(d7 * 2), 0u); /* 0x0B64F0 clr.w */
    pos = rd8(m, a5 + 0x6DCAu + (uint32_t)d7);
    d3 = (uint16_t)r->d[3];
    if (pos == 0u) {                           /* 0x0B64F6-0x0B64FC subq.b #1 ; bcc */
        wr8(m, a5 + 0x6DCAu + (uint32_t)d7, 0u); /* 0x0B64FE clr.b */
    } else {
        wr8(m, a5 + 0x6DCAu + (uint32_t)d7, (uint8_t)(pos - 1u));
        wr8(m, a5 + 0x6DCBu + (uint32_t)(int16_t)d3,
            rd8(m, a5 + 0x6DCCu + (uint32_t)(int16_t)d3)); /* 0x0B6506 */
        wr16(m, a5 + 0x6DCBu + (uint32_t)(int16_t)d3, 0u); /* 0x0B6510 clr.w */
        d3 = (uint16_t)(d3 - 1u);              /* 0x0B6516 subq.w #1,d3 */
        r->d[3] = set_word(r->d[3], d3);
    }
    wr8(m, a5 + 0x6DCCu + (uint32_t)(int16_t)d3, 0x22u); /* 0x0B6518 */
    return h_0B62B0(m, r);                     /* 0x0B6520 bra.w 0x0B62B0 */
}
