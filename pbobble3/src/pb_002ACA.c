/* ROM 0x002ACA: emit one 1x1 hardware sprite entry at *(A5-0x23F4) from
 * tile descriptor (A1) and instance params (A2), advancing A5-0x2362. */
#include "pb_auto.h"

int Pb_002ACA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x23F4u);                /* 0x002ACA movea.l -$23f4(a5),a0 */
    uint32_t a1 = r->a[1];
    uint32_t a2 = r->a[2];
    uint32_t d0;
    uint16_t d1;

    wr16(m, a0, rd16(m, a1));                           /* 0x002ACE move.w (a1)+,(a0)+ */
    a1 += 2u;
    a0 += 2u;
    wr16(m, a0, rd16(m, a2));                           /* 0x002AD0 move.w (a2)+,(a0)+ */
    a2 += 2u;
    a0 += 2u;

    d0 = rd32(m, a2) & 0x0FFF0FFFu;                     /* 0x002AD2..0x002AD4 */
    a2 += 4u;
    wr32(m, a0, d0);                                    /* 0x002ADA move.l d0,(a0)+ */
    a0 += 4u;

    d0 = rd32(m, a2);                                   /* 0x002ADC move.l (a2)+,d0 */
    a2 += 4u;
    d0 = set_word(d0, (uint16_t)((d0 & 0x0003u) << 8)); /* 0x002ADE..0x002AE2 */

    d1 = (uint16_t)(rd16(m, a1) & 0x0300u);             /* 0x002AE4..0x002AE6 */
    a1 += 2u;
    d1 ^= (uint16_t)d0;                                 /* 0x002AEA eor.w d0,d1 */
    d0 = (d0 >> 16) | (d0 << 16);                       /* 0x002AEC swap d0 */
    d1 = (uint16_t)((d1 & 0xFF00u) | (d0 & 0x00FFu));   /* 0x002AEE move.b d0,d1 */
    wr16(m, a0, d1);                                    /* 0x002AF0 move.w d1,(a0) */
    a0 += 8u;                                           /* 0x002AF2 addq.w #8,a0 */
    wr16(m, a5 - 0x2362u, (uint16_t)(rd16(m, a5 - 0x2362u) + 1u)); /* 0x002AF4 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = d0;
    r->d[1] = set_word(r->d[1], d1);
    r->a[7] += 4u;                                      /* 0x002AF8 rts */
    return 0;
}
