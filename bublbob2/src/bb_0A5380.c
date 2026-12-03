/* ROM 0x0A5380: initialize the four fixed sprites at the start of the credits. */
#include "bb_auto.h"

int Bb_0A5380(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t tile[] = { 1u, 1u, 0xE23u, 0xE24u }; /* 0x0A538C / 0x0A53B2 / 0x0A53D8 / 0x0A53FE */
    static const uint16_t x[] = { 0xFFB0u, 0x50u, 0x40u, 0xE0u }; /* 0x0A5392 / 0x0A53B8 / 0x0A53DE / 0x0A5404 */
    static const uint16_t y[] = { 0x13Eu, 0x13Eu, 0x100u, 0x60u }; /* 0x0A5398 / 0x0A53BE / 0x0A53E4 / 0x0A540A */
    uint32_t a5 = r->a[5], sprite = a5 - 0x6BB8u; /* 0x0A5384 */

    wr8(m, a5 + 0x698Du, 0u);                 /* 0x0A5380 */
    for (unsigned i = 0; i < 4u; i++) {
        wr8(m, sprite, i == 3u ? 0x80u : 0x84u); /* 0x0A5388 / 0x0A53AE / 0x0A53D4 / 0x0A53FA */
        wr16(m, sprite + 4u, tile[i]);
        wr16(m, sprite + 6u, x[i]);
        wr16(m, sprite + 0xAu, y[i]);
        wr8(m, sprite + 0xEu, rd8(m, a5 + 0x6978u + i / 2u)); /* 0x0A539E / 0x0A53C4 / 0x0A53EA / 0x0A5410 */
        wr16(m, sprite + 0x12u, i < 2u ? 5u : 10u); /* 0x0A53A4 / 0x0A53CA / 0x0A53F0 / 0x0A5416 */
        sprite += 0x20u;                      /* 0x0A53AA / 0x0A53D0 / 0x0A53F6 */
    }
    r->a[2] = sprite - 0x20u;
    wr8(m, r->a[2] + 0x14u, 7u);             /* 0x0A541C */
    r->a[7] += 4u;                            /* 0x0A5422 */
    return 0;
}
