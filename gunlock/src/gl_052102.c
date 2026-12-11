/* ROM 0x052102: check if player 1 or 2 is in front and within +-0x28 Y of the
 * turret/arm at A3; when triggered, arm burst state 0x0521BA with difficulty-
 * scaled burst count and delay. */
#include "gl_auto.h"

int Gl_052102(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a3 = r->a[3], a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, d1w;
    uint8_t d1b;

    /* 0x052102 move.l #$52108, (a3) */
    wr32(m, a3, 0x00052108u);
    /* 0x052108..05211C */
    if (rd8(m, a4 + 0x63u) != 0u || rd8(m, a3 + 4u) != 0u || rd8(m, a3 + 6u) != 0u) {
        r->a[7] += 4u;                          /* 0x0522B4 rts */
        return 0;
    }

    /* 0x052120 move.b -$34ef(a5), d1 ; beq.w $522b4 */
    d1b = rd8(m, a5 - 0x34EFu);
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | d1b;
    if (d1b == 0u) {
        r->a[7] += 4u;
        return 0;
    }

    /* 0x052128 btst.b #$0, d1 ; beq.b $52154 */
    if ((d1b & 1u) != 0u) {
        d0w = (uint16_t)(rd16(m, a5 - 0x34C8u) - rd16(m, a3 + 8u));
        if (rd8(m, a3 + 0x12u) == 0u)
            d0w = (uint16_t)(0u - d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {
            d0w = (uint16_t)(rd16(m, a5 - 0x34C6u) - rd16(m, a3 + 0x0Au) + 0x0028u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w <= 0x0050u)
                goto trigger;
        }
    }

    /* 0x052154 btst.b #$1, d1 ; beq.w $522b4 */
    if ((d1b & 2u) != 0u) {
        d0w = (uint16_t)(rd16(m, a5 - 0x33C8u) - rd16(m, a3 + 8u));
        if (rd8(m, a3 + 0x12u) == 0u)
            d0w = (uint16_t)(0u - d0w);
        r->d[0] = set_word(r->d[0], d0w);
        if ((int16_t)d0w >= 0) {
            d0w = (uint16_t)(rd16(m, a5 - 0x33C6u) - rd16(m, a3 + 0x0Au) + 0x0028u);
            r->d[0] = set_word(r->d[0], d0w);
            if (d0w <= 0x0050u)
                goto trigger;
        }
    }

    r->a[7] += 4u;                              /* 0x0522B4 rts */
    return 0;

trigger:
    /* 0x052186..0521BA */
    wr32(m, a3, 0x000521BAu);
    d0w = (uint16_t)((rd16(m, a5 - 0x5CF0u) >> 2) + 2u);
    if (d0w > 4u) {
        r->d[0] = 4u;
        d0w = 4u;
    } else {
        r->d[0] = set_word(r->d[0], d0w);
    }
    d1w = (uint16_t)(d0w + d0w);
    r->d[1] = set_word(r->d[1], d1w);
    d0w = (uint16_t)(d0w + d1w);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Eu, d0w);

    d0w = (uint16_t)((uint16_t)(0u - (rd16(m, a5 - 0x5CF0u) >> 1)) + 8u);
    r->d[0] = set_word(r->d[0], d0w);
    wr16(m, a3 + 0x0Cu, d0w);
    wr16(m, a3 + 0x10u, 0u);

    /* 0x0521BA subq.w #$1, $c(a3) ; bpl.w $522b4 */
    d0w = (uint16_t)(rd16(m, a3 + 0x0Cu) - 1u);
    wr16(m, a3 + 0x0Cu, d0w);
    if ((int16_t)d0w < 0) {
        return -1; /* 0x0521C2.. (no capture reaches it yet, not counted) */
    }
    r->a[7] += 4u;
    return 0;
}
