/* ROM 0x05B20A: Round two angle bytes into a table index and store the signed lookup result. */
#include "gl_auto.h"

int Gl_05B20A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    r->d[0] = 0u; /* 0x05B20A */
    uint8_t x = rd8(m, obj + 0x41u); /* 0x05B20C */
    x = (uint8_t)(x + 8u); /* 0x05B210 */
    x >>= 4; /* 0x05B212 */
    uint8_t y = rd8(m, obj + 0x43u); /* 0x05B214 */
    y = (uint8_t)(y + 8u); /* 0x05B218 */
    y &= 0xF0u; /* 0x05B21A */
    r->d[0] = x + y; /* 0x05B21E */
    uint8_t value = rd8(m, 0x05B22Cu + r->d[0]); /* 0x05B220 */
    r->d[1] = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)value); /* 0x05B224 */
    wr16(m, obj + 0x80u, (uint16_t)r->d[1]); /* 0x05B226 */
    r->a[7] += 4u; /* 0x05B22A */
    return 0;
}
