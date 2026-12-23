/* ROM 0x072AC0: unpack three components into initial values and scaled differences. */
#include "kk_auto.h"

int Kk_072AC0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t base = r->a[5];
    push_word(m, r, (uint16_t)r->d[3]); /* 0x072AC0 */
    push_word(m, r, (uint16_t)r->d[2]); /* 0x072AC2 */
    uint16_t x = (uint8_t)r->d[0], y = (uint8_t)r->d[1]; /* 0x072AC4..0x072ACA */
    x = (uint16_t)(4 * (x - y)); /* 0x072ACC..0x072AD0 */
    wr16(m, base + 0x6DDAu, x); /* 0x072AD2 */
    wr16(m, base + 0x6DD8u, y); /* 0x072AD6 */
    x = (uint16_t)r->d[0] >> 8; /* 0x072ADA */
    y = (uint16_t)r->d[1] >> 8; /* 0x072ADC */
    x = (uint16_t)(4 * (x - y)); /* 0x072ADE..0x072AE2 */
    wr16(m, base + 0x6DD6u, x); /* 0x072AE4 */
    wr16(m, base + 0x6DD4u, y); /* 0x072AE8 */
    r->d[0] = ((uint32_t)x << 16) | (r->d[0] >> 16); /* 0x072AEC */
    r->d[1] = ((uint32_t)y << 16) | (r->d[1] >> 16); /* 0x072AEE */
    x = (uint8_t)r->d[0]; /* 0x072AF0 0x072AF4 */
    y = (uint8_t)r->d[1]; /* 0x072AF2 0x072AF6 */
    x = (uint16_t)(4 * (x - y)); /* 0x072AF8..0x072AFC */
    wr16(m, base + 0x6DD2u, x); /* 0x072AFE */
    wr16(m, base + 0x6DD0u, y); /* 0x072B02 */
    r->d[2] = set_word(r->d[2], rd16(m, r->a[7])); /* 0x072B06 */
    r->d[3] = set_word(r->d[3], rd16(m, r->a[7] + 2u)); /* 0x072B08 */
    r->a[7] += 8u; /* 0x072B0A */
    return 0;
}
