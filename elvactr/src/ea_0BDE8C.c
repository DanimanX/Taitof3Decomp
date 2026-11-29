/* ROM 0x0BDE8C: 4-bit cell attribute of the map grid under (D0, D1). The pair
 * is mapped onto the strip grid at A5+0x9A4/0x9A6 (cell size 8, bounds at
 * A5+0x9A8/0x9AA), the row pointer table at A5+0x9A0 gives the row, and the
 * nibble at bit (D0.w << 2) of that row is returned in D0 (0 outside). */
#include "ea_auto.h"

int Ea_0BDE8C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0, row, bits;

    /* 0x0BDE8C sub.w $9a6(a5),d1 ; 0x0BDE90 asr.w #3,d1 ; 0x0BDE92 bcc out */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x09A6u)));
    r->d[1] = set_word(r->d[1], (uint16_t)((int16_t)(uint16_t)r->d[1] >> 3));
    if ((uint16_t)r->d[1] >= rd16(m, a5 + 0x09AAu))
        goto out;

    /* 0x0BDE98 sub.w $9a4(a5),d0 ; 0x0BDE9C asr.w #3,d0 ; 0x0BDE9E bcc out */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x09A4u)));
    r->d[0] = set_word(r->d[0], (uint16_t)((int16_t)(uint16_t)r->d[0] >> 3));
    if ((uint16_t)r->d[0] >= rd16(m, a5 + 0x09A8u))
        goto out;

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0];   /* 0x0BDEA4 ext.l d0 */
    d0 = (d0 << 2) & 0xFFFFFFFFu;                        /* 0x0BDEA6 lsl.l #2,d0 */
    row = rd32(m, a5 + 0x09A0u);                         /* 0x0BDEA8 movea.l $9a0(a5) */
    r->a[0] = rd32(m, row + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[1] * 4));

    /* 0x0BDEAE bfextu (a0){D0:4},d0: bit offset D0 counted from the MSB. */
    bits = ((uint32_t)rd8(m, r->a[0] + (d0 >> 3)) << 8) |
           (uint32_t)rd8(m, r->a[0] + (d0 >> 3) + 1u);
    r->d[0] = (bits >> (16u - (d0 & 7u) - 4u)) & 0x0Fu;
    r->a[7] = sp + 4u;                                   /* 0x0BDEB2 rts */
    return 0;

out:
    r->d[0] = 0u;                                        /* 0x0BDEB4 moveq #$0,d0 */
    r->a[7] = sp + 4u;                                   /* 0x0BDEB6 rts */
    return 0;
}
