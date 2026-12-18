/* ROM 0x002344: add 0x30 to low byte of D4 in D6.w, push to -(A0), and sign-extend high word of D4. */
#include "kk_auto.h"

int Kk_002344(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d4 = r->d[4];
    uint32_t d6 = r->d[6];
    uint32_t a0 = r->a[0];
    uint16_t d6w;

    r->d[5] = set_word(r->d[5], 0x0030u);                          /* 0x002344 move.w #$30,d5 */
    d6 = (d6 & 0xFFFFFF00u) | (uint8_t)d4;                         /* 0x002348 move.b d4,d6 */
    d6w = (uint16_t)((uint16_t)d6 + 0x0030u);                      /* 0x00234A add.w d5,d6 */
    d6 = set_word(d6, d6w);
    a0 -= 2u;                                                      /* 0x00234C move.w d6,-(a0) */
    wr16(m, a0, d6w);
    d4 = (uint32_t)(int32_t)(int16_t)(d4 >> 16);                   /* 0x00234E..0x002350 swap d4 ; ext.l d4 */

    r->d[4] = d4;
    r->d[6] = d6;
    r->a[0] = a0;
    r->a[7] += 4u;                                                 /* 0x002352 rts */
    return 0;
}
