/* ROM 0x03D156: case 1 of 0x03D080's jump table; emit 4 chained sprite
 * descriptors backwards at A0 using table offset 0x04(A6,D3.b<<6), advance the
 * slot coordinates at A4, and continue the 0x03D0A0 loop before returning. */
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

int Gl_03D156(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0], d1, d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6], d7 = r->d[7];

    a0 -= 8u;                                          /* 0x03D156 subq.l #8, a0 */
    d0 = set_word(d0, 0x7400u | (d5 & 0xFFu));         /* 0x03D158..0x03D15C */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D15E */

    a0 -= 8u;                                          /* 0x03D160 */
    d4 = set_word(d4, (uint16_t)d4 + 3u);              /* 0x03D162 */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D164 */

    a0 -= 8u;                                          /* 0x03D166 */
    d0 = set_word(d0, 0xCC00u | (d5 & 0xFFu));         /* 0x03D168..0x03D16C */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D16E */

    a0 -= 8u;                                          /* 0x03D170 */
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D172 */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D174 */

    a0 -= 8u;                                          /* 0x03D176 */
    d0 = set_word(d0, 0x7C00u | (d5 & 0xFFu));         /* 0x03D178..0x03D17C */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D17E */

    a0 -= 8u;                                          /* 0x03D180 */
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D182 */
    wr16(m, a0, (uint16_t)d4);                         /* 0x03D184 */

    a0 -= 8u;                                          /* 0x03D186 */
    d0 = set_word(d0, 0x0800u | (d5 & 0xFFu));         /* 0x03D188..0x03D18C */
    wr16(m, a0, (uint16_t)d0);                         /* 0x03D18E */

    d1 = (uint32_t)(d3 & 0xFFu) << 6;                  /* 0x03D190..0x03D194 */
    d1 = rd16(m, a6 + 4u + (uint32_t)(int32_t)(int16_t)d1); /* 0x03D196 move.w $4(a6,d1.w), d1 */

    d0 = rd32(m, a4);                                  /* 0x03D19A */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D19C */
    wr32(m, a4, d0);                                   /* 0x03D19E */
    a4 += 4u;
    d0 -= d6;                                          /* 0x03D1A0 */
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D1A2 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D1A4 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D1A6 */
    a0 -= 2u;                                          /* 0x03D1AA */
    wr16(m, a0, (uint16_t)d0);

    d0 = rd32(m, a4);                                  /* 0x03D1AC */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D1AE */
    wr32(m, a4, d0);                                   /* 0x03D1B0 */
    a4 += 4u;
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D1B2 */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D1B4 */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D1B6 */
    a0 -= 2u;                                          /* 0x03D1BA */
    wr16(m, a0, (uint16_t)d0);

    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D1BC */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 8));  /* 0x03D1BE */
    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D1C0 */
    a0 -= 2u;                                          /* 0x03D1C2 */
    wr16(m, a0, (uint16_t)d0);
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D1C4 */
    a0 -= 2u;                                          /* 0x03D1C6 */
    wr16(m, a0, (uint16_t)d4);

    /* 0x03D1C8 dbra d7, $3d0a0 */
    for (;;) {
        d7 = set_word(d7, (uint16_t)d7 - 1u);
        if ((uint16_t)d7 == 0xFFFFu)
            break;
        if (rd32(m, a4) != 0u) {                       /* 0x03D0A0 tst.l (a4) ; bne */
            /* 0x03D0B0 (no capture reaches a second active slot yet, not counted) */
            r->a[0] = a0; r->a[4] = a4;
            r->d[0] = d0; r->d[1] = d1; r->d[4] = d4; r->d[7] = d7;
            return -1;
        }
        a4 += 0x20u;                                   /* 0x03D0A4 */
    }

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[4] = d4;
    r->d[7] = d7;
    r->a[6] = rd32(m, r->a[7]);                        /* 0x03D1CC / 0x03D0AC */
    r->a[7] += 8u;                                     /* 0x03D1CE / 0x03D0AE */
    return 0;
}
