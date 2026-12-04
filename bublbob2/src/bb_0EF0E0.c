/* ROM 0x0EF0E0: fetch the 32-bit entry (A6+0x0C & 0x1FFF) of the pointer
 * table selected by (A6+0x0C >> 13) & 3 (0x0EECBC, four copies of 0x75C6C)
 * and store it at A6-8. D0 ends as the masked index, D1 is restored. */
#include "bb_auto.h"

int Bb_0EF0E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0, a6 = r->a[6], d0, d1;
    uint16_t idx;

    r->a[7] -= 2u;                                     /* 0x0EF0E0 move.w d1,-(a7) */
    wr16(m, r->a[7], (uint16_t)r->d[1]);

    d1 = (r->d[1] & 0xFFFF0000u) | 0x000Du;            /* 0x0EF0E2 move.w #$d,d1 */
    d0 = (r->d[0] & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu); /* 0x0EF0E6 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 >> ((uint16_t)d1 & 15u))); /* 0x0EF0EA lsr.w d1,d0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & 3u));  /* 0x0EF0EC */
    idx = (uint16_t)d0;
    a0 = rd32(m, 0x000EECBCu + (uint32_t)idx * 4u);    /* 0x0EF0F0 full-format PC index */
    d1 = (d1 & 0xFFFF0000u) | 0x1FFFu;                 /* 0x0EF0F6 move.w #$1fff,d1 */
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a6 + 0x0Cu);     /* 0x0EF0FA */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 & (uint16_t)d1)); /* 0x0EF0FE and.w d1,d0 */
    wr32(m, a6 - 0x8u, rd32(m, a0 + (uint32_t)(uint16_t)d0 * 4u)); /* 0x0EF100 */

    r->d[0] = d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7]); /* 0x0EF106 move.w (a7)+,d1 */
    r->a[0] = a0;
    r->a[7] += 6u;                                     /* 0x0EF108 rts */
    return 0;
}
