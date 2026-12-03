/* ROM 0x0CEB9C: move boss toward (0xA0, 0x73) by (+0x64,+0x68); on arrival advance +0x6C and set +0x62 = 0x258. */
#include "bb_auto.h"

int Bb_0CEB9C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6];
    uint16_t d0;

    d0 = (uint16_t)(rd16(m, a6 + 6u) - 0x00A0u); /* 0x0CEB9C-0x0CEBA0 */
    if (d0 & 0x8000u)                            /* 0x0CEBA4 bpl */
        d0 = (uint16_t)(-(int16_t)d0);           /* 0x0CEBA6 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10)                        /* 0x0CEBA8-0x0CEBAC cmpi.w #$a,d0 ; bgt */
        goto move_step;

    d0 = (uint16_t)(rd16(m, a6 + 0x0Au) - 0x0073u); /* 0x0CEBAE-0x0CEBB2 */
    if (d0 & 0x8000u)                            /* 0x0CEBB6 bpl */
        d0 = (uint16_t)(-(int16_t)d0);           /* 0x0CEBB8 neg.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if ((int16_t)d0 > 10)                        /* 0x0CEBBA-0x0CEBBE cmpi.w #$a,d0 ; bgt */
        goto move_step;

    wr8(m, a6 + 0x6Cu, (uint8_t)(rd8(m, a6 + 0x6Cu) + 1u)); /* 0x0CEBC0 */
    wr16(m, a6 + 0x62u, 0x0258u);                /* 0x0CEBC4 */
    r->a[7] += 4u;                               /* 0x0CEBCA rts */
    return 0;

move_step:
    r->d[0] = rd32(m, a6 + 0x64u);               /* 0x0CEBCC */
    wr32(m, a6 + 6u, rd32(m, a6 + 6u) + r->d[0]); /* 0x0CEBD0 */
    r->d[0] = rd32(m, a6 + 0x68u);               /* 0x0CEBD4 */
    wr32(m, a6 + 0x0Au, rd32(m, a6 + 0x0Au) + r->d[0]); /* 0x0CEBD8 */
    r->a[7] += 4u;                               /* 0x0CEBDC rts */
    return 0;
}
