/* ROM 0x002D2C: copy 9 palette blocks from ROM 0x081EB4 to palette RAM 0x440000 using descriptor table 0x081E7E. */
#include "pb_auto.h"

int Pb_002D2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a2 = 0x00081E7Eu;                      /* 0x002D30 lea.l $81e7e.l, a2 */
    uint32_t a0 = 0x00440000u;                      /* 0x002D36 lea.l $440000.l, a0 */
    uint32_t a1 = 0x00081EB4u;                      /* 0x002D3C lea.l $81eb4.l, a1 */
    uint16_t d3w = 0x0008u;                         /* 0x002D2C move.w #$8, d3 */
    uint16_t d0w = (uint16_t)r->d[0];
    uint16_t d1w = (uint16_t)r->d[1];
    uint16_t d2w;

    do {
        d2w = (uint16_t)(rd16(m, a2) - 1u);         /* 0x002D42..0x002D44 move.w (a2)+, d2 ; subq.w #$1, d2 */
        a2 += 2u;
        d0w = rd16(m, a2);                          /* 0x002D46 move.w (a2)+, d0 */
        a2 += 2u;
        d1w = rd16(m, a2);                          /* 0x002D48 move.w (a2)+, d1 */
        a2 += 2u;
        do {                                        /* 0x002D4A..0x002D54 */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d1w,
                 rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0w));
            d0w = (uint16_t)(d0w + 4u);             /* 0x002D50 addq.w #$4, d0 */
            d1w = (uint16_t)(d1w + 4u);             /* 0x002D52 addq.w #$4, d1 */
            d2w = (uint16_t)(d2w - 1u);
        } while (d2w != 0xFFFFu);
        d3w = (uint16_t)(d3w - 1u);                 /* 0x002D58 dbra d3, $2d42 */
    } while (d3w != 0xFFFFu);

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->d[2] = set_word(r->d[2], d2w);
    r->d[3] = set_word(r->d[3], d3w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                                  /* 0x002D5C rts */
    return 0;
}
