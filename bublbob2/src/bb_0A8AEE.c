/* ROM 0x0A8AEE: when A6+0x64 bits 4 and 3 are set, clear both and if the
 * target player A3 is within 8 pixels vertically (|A3.y - A6.y| <= 8), update
 * facing bit 0 of A6+0x03 toward A3.x. */
#include "bb_auto.h"

int Bb_0A8AEE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a3 = r->a[3];
    uint16_t d0;

    if ((rd8(m, a6 + 0x64u) & 0x10u) == 0u)             /* 0x0A8AEE-0x0A8AF4 */
        goto out;
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x10u)); /* 0x0A8AF6 */
    if ((rd8(m, a6 + 0x64u) & 0x08u) == 0u)             /* 0x0A8AFC-0x0A8B02 */
        goto out;
    wr8(m, a6 + 0x64u, (uint8_t)(rd8(m, a6 + 0x64u) & ~0x08u)); /* 0x0A8B04 */

    d0 = (uint16_t)(rd16(m, a3 + 0x0Au) - rd16(m, a6 + 0x0Au)); /* 0x0A8B0A-0x0A8B0E */
    if ((int16_t)d0 < 0)                                /* 0x0A8B12 bge */
        d0 = (uint16_t)(0u - d0);                       /* 0x0A8B14 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 8)                                /* 0x0A8B16-0x0A8B1A */
        goto out;

    d0 = (uint16_t)(rd16(m, a3 + 0x06u) - rd16(m, a6 + 0x06u)); /* 0x0A8B1C-0x0A8B20 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 < 0)                                /* 0x0A8B24 bge */
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) | 0x01u)); /* 0x0A8B26 */
    else
        wr8(m, a6 + 0x03u, (uint8_t)(rd8(m, a6 + 0x03u) & ~0x01u)); /* 0x0A8B2E */

out:
    r->a[7] += 4u;                                      /* 0x0A8B34 rts */
    return 0;
}
