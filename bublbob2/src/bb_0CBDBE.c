/* ROM 0x0CBDBE: move toward center (0xA0, 0x70) by +0x68/+0x6C until within
 * +-10 pixels on both axes, then advance +0x67 and set timer +0x70 = 0x258. */
#include "bb_auto.h"

int Bb_0CBDBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0 = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u); /* 0x0CBDBE-0x0CBDC2 */

    if (d0 & 0x8000u)                          /* 0x0CBDC6 bpl */
        d0 = (uint16_t)(0u - d0);              /* 0x0CBDC8 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 0x000A)                  /* 0x0CBDCA-0x0CBDCE cmpi.w #$a ; bgt */
        goto step;
    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0070u); /* 0x0CBDD0-0x0CBDD4 */
    if (d0 & 0x8000u)                          /* 0x0CBDD8 bpl */
        d0 = (uint16_t)(0u - d0);              /* 0x0CBDDA neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 0x000A)                  /* 0x0CBDDC-0x0CBDE0 cmpi.w #$a ; bgt */
        goto step;
    wr8(m, a6 + 0x67u, (uint8_t)(rd8(m, a6 + 0x67u) + 1u)); /* 0x0CBDE2 */
    wr16(m, a6 + 0x70u, 0x0258u);              /* 0x0CBDE6 */
    r->a[7] += 4u;                             /* 0x0CBDEC rts */
    return 0;
step:
    r->d[0] = rd32(m, a6 + 0x68u);             /* 0x0CBDEE */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0CBDF2 */
    r->d[0] = rd32(m, a6 + 0x6Cu);             /* 0x0CBDF6 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]); /* 0x0CBDFA */
    r->a[7] += 4u;                             /* 0x0CBDFE rts */
    return 0;
}
