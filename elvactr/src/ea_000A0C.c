/* ROM 0x000A0C: increment byte at A0+2, manage bit D1 in (A4) based on counter thresholds, decrement byte at A0+1 */
#include "ea_auto.h"

int Ea_000A0C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint8_t counter = (uint8_t)(rd8(m, a0 + 2u) + 1u);   /* 0x000A0C addq.b #$1, $2(a0) */
    uint8_t result;
    uint8_t bit;

    wr8(m, a0 + 2u, counter);
    result = (uint8_t)(rd8(m, a0 + 2u) - 5u);            /* 0x000A10 move.b $2(a0), d0 / 0x000A14 subq.b #$5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | result;
    if ((int8_t)result < 0) {                            /* 0x000A16 bge.b $a1c */
        bit = (uint8_t)(1u << (r->d[1] & 7u));           /* 0x000A18 bset.b d1, (a4) */
        wr8(m, a4, (uint8_t)(rd8(m, a4) | bit));
        r->a[7] = sp + 4u;                               /* 0x000A1A bra.b $a2c -> rts */
        return 0;
    }

    result = (uint8_t)(result - 5u);                     /* 0x000A1C subq.b #$5, d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | result;
    if ((int8_t)result < 0) {                            /* 0x000A1E bge.b $a24 */
        bit = (uint8_t)(1u << (r->d[1] & 7u));           /* 0x000A20 bclr.b d1, (a4) */
        wr8(m, a4, (uint8_t)(rd8(m, a4) & (uint8_t)~bit));
        r->a[7] = sp + 4u;                               /* 0x000A22 bra.b $a2c -> rts */
        return 0;
    }

    wr8(m, a0 + 2u, 0u);                                 /* 0x000A24 clr.b $2(a0) */
    wr8(m, a0 + 1u, (uint8_t)(rd8(m, a0 + 1u) - 1u));    /* 0x000A28 subq.b #$1, $1(a0) */
    r->a[7] = sp + 4u;                                   /* 0x000A2C rts */
    return 0;
}
