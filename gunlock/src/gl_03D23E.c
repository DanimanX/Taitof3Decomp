/* ROM 0x03D23E: case 2 of 0x03D080's jump table; emit 9 chained sprite
 * descriptors backwards at A0 using table offset 0x06(A6,D3.b<<6), advance the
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

int Gl_03D23E(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t k_attr[9] = {
        0x7400u, 0x7C00u, 0xCC00u, 0x7C00u, 0x7C00u,
        0xCC00u, 0x7C00u, 0x7C00u, 0x0800u
    };
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t a6 = r->a[6];
    uint32_t d0 = r->d[0], d1, d2 = r->d[2];
    uint32_t d3 = r->d[3], d4 = r->d[4], d5 = r->d[5];
    uint32_t d6 = r->d[6], d7 = r->d[7];
    int i;

    for (i = 0; i < 9; i++) {                          /* 0x03D23E..0x03D2C6 */
        a0 -= 8u;
        d0 = set_word(d0, k_attr[i] | (d5 & 0xFFu));
        wr16(m, a0, (uint16_t)d0);
        if (i < 8) {
            a0 -= 8u;
            d4 = set_word(d4, (i == 0) ? (uint16_t)(d4 + 8u) : (uint16_t)(d4 - 1u));
            wr16(m, a0, (uint16_t)d4);
        }
    }

    d1 = (uint32_t)(d3 & 0xFFu) << 6;                  /* 0x03D2C8..0x03D2CC */
    d1 = rd16(m, a6 + 6u + (uint32_t)(int32_t)(int16_t)d1); /* 0x03D2CE move.w $6(a6,d1.w), d1 */

    d0 = rd32(m, a4);                                  /* 0x03D2D2 */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D2D4 */
    wr32(m, a4, d0);                                   /* 0x03D2D6 */
    a4 += 4u;
    d0 -= d6;                                          /* 0x03D2D8 */
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D2DA */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D2DC */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D2DE */
    a0 -= 2u;                                          /* 0x03D2E2 */
    wr16(m, a0, (uint16_t)d0);

    d0 = rd32(m, a4);                                  /* 0x03D2E4 */
    a4 += 4u;
    d0 += rd32(m, a4);                                 /* 0x03D2E6 */
    wr32(m, a4, d0);                                   /* 0x03D2E8 */
    a4 += 4u;
    d0 = divs_w(d0, (uint16_t)d2);                     /* 0x03D2EA */
    d0 = set_word(d0, (uint16_t)d0 - (uint16_t)d1);    /* 0x03D2EC */
    d0 = set_word(d0, (uint16_t)d0 & 0x0FFFu);         /* 0x03D2EE */
    a0 -= 2u;                                          /* 0x03D2F2 */
    wr16(m, a0, (uint16_t)d0);

    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D2F4 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 << 8));  /* 0x03D2F6 */
    d0 = (d0 & 0xFFFFFF00u) | (d3 & 0xFFu);            /* 0x03D2F8 */
    a0 -= 2u;                                          /* 0x03D2FA */
    wr16(m, a0, (uint16_t)d0);
    d4 = set_word(d4, (uint16_t)d4 - 1u);              /* 0x03D2FC */
    a0 -= 2u;                                          /* 0x03D2FE */
    wr16(m, a0, (uint16_t)d4);

    /* 0x03D300 dbra d7, $3d0a0 */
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
    r->a[6] = rd32(m, r->a[7]);                        /* 0x03D304 / 0x03D0AC */
    r->a[7] += 8u;                                     /* 0x03D306 / 0x03D0AE */
    return 0;
}
