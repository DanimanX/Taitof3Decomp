/* ROM 0x03D1D0: case 3 of 0x03D080's jump table; emit 4 chained sprite
 * descriptors backwards at A0 with a fixed 0x10 center offset, advance the slot
 * coordinates at A4, and continue the 0x03D0A0 loop before returning. */
#include "gl_auto.h"

static uint32_t divs_w(uint32_t dividend, uint16_t divisor)
{
    int32_t num = (int32_t)dividend;
    int32_t den = (int32_t)(int16_t)divisor;
    int32_t q, rem;

    if (den == 0)
        return dividend;
    q = num / den;
    rem = num % den;
    if (q < -32768 || q > 32767)
        return dividend;
    return ((uint32_t)(uint16_t)rem << 16) | (uint16_t)q;
}

int Gl_03D1D0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d2 = r->d[2];
    uint32_t d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6], d7 = r->d[7];

    a0 -= 8u;                                          /* 0x03D1D0 subq.l #8, a0 */
    d0 = set_word(d0, 0x7400u | (d5 & 0xFFu));         /* 0x03D1D2..0x03D1D6 */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D1D8 */

    a0 -= 8u;                                          /* 0x03D1DA */
    d4 = set_word(d4, (uint16_t)d4 + 3u);              /* 0x03D1DC */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D1DE */

    a0 -= 8u;                                          /* 0x03D1E0 */
    d0 = set_word(d0, 0xCC00u | (d5 & 0xFFu));         /* 0x03D1E2..0x03D1E6 */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D1E8 */

    a0 -= 8u;                                          /* 0x03D1EA */
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D1EC */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D1EE */

    a0 -= 8u;                                          /* 0x03D1F0 */
    d0 = set_word(d0, 0x7C00u | (d5 & 0xFFu));         /* 0x03D1F2..0x03D1F6 */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D1F8 */

    a0 -= 8u;                                          /* 0x03D1FA */
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D1FC */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D1FE */

    a0 -= 8u;                                          /* 0x03D200 */
    d0 = set_word(d0, 0x0800u | (d5 & 0xFFu));         /* 0x03D202..0x03D206 */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D208 */

    d0 = rd32(m, a4);                                  /* 0x03D20A */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D20C */
    wr32(m, a4, d0);                                   /* 0x03D20E */
    a4 += 4u;
    d0 -= d6;                                          /* 0x03D210 */
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D212 */
    d0 = set_word(d0, (uint16_t)d0 - 0x0010u);         /* 0x03D214 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D218 */
    a0 -= 2u;                                          /* 0x03D21C */
    wr16(m, a0, (uint16_t)d0);

    d0 = rd32(m, a4);                                  /* 0x03D21E */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D220 */
    wr32(m, a4, d0);                                   /* 0x03D222 */
    a4 += 4u;
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D224 */
    d0 = set_word(d0, (uint16_t)d0 - 0x0010u);         /* 0x03D226 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D22A */
    a0 -= 2u;                                          /* 0x03D22E */
    wr16(m, a0, (uint16_t)d0);

    a0 -= 2u;                                          /* 0x03D230 clr.w -(a0) */
    wr16(m, a0, 0u);
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D232 */
    a0 -= 2u;                                          /* 0x03D234 */
    wr16(m, a0, (uint16_t)d4);

    /* 0x03D236 dbra d7, $3d0a0 */
    for (;;) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
        if (rd32(m, a4) != 0u) {                       /* 0x03D0A0 tst.l (a4) ; bne */
            /* 0x03D0B0 (no capture reaches a second active slot yet, not counted) */
            r->a[0] = a0; r->a[4] = a4;
            r->d[0] = d0; r->d[4] = d4; r->d[7] = d7;
            return -1;
        }
        a4 += 0x20u;                                   /* 0x03D0A4 */
    }

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[4] = d4;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                        /* 0x03D23A / 0x03D0AC */
    r->a[7] += 8u;                                     /* 0x03D23C / 0x03D0AE */
    return 0;
}
