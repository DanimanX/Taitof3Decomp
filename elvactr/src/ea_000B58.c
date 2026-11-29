/* ROM 0x000B58: upload the 14 palette blocks described by the table at
 * 0x12F5E (count, source byte offset, destination byte offset, all words) into
 * palette RAM 0x440000 from the ROM image at 0x12FB2, four bytes per step. */
#include "ea_auto.h"

int Ea_000B58(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00440000u;                          /* 0x000B62 lea.l $440000.l,a0 */
    uint32_t a1 = 0x00012FB2u;                          /* 0x000B68 lea.l $12fb2.l,a1 */
    uint32_t a2 = 0x00012F5Eu;                          /* 0x000B5C lea.l $12f5e.l,a2 */
    uint16_t d0, d1, d2;
    uint32_t d3 = 0x000Du;                              /* 0x000B58 move.w #$d,d3 */

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    do {
        d2 = rd16(m, a2);                               /* 0x000B6E move.w (a2)+,d2 */
        a2 += 2u;
        d2 = (uint16_t)(d2 - 1u);                       /* 0x000B70 subq.w #1,d2 */
        d0 = rd16(m, a2);                               /* 0x000B72 move.w (a2)+,d0 */
        a2 += 2u;
        d1 = rd16(m, a2);                               /* 0x000B74 move.w (a2)+,d1 */
        a2 += 2u;
        do {
            /* 0x000B76 move.l (a1,d0.w),(a0,d1.w) */
            wr32(m, a0 + (uint32_t)(int32_t)(int16_t)d1,
                 rd32(m, a1 + (uint32_t)(int32_t)(int16_t)d0));
            d0 = (uint16_t)(d0 + 4u);                   /* 0x000B7C addq.w #4,d0 */
            d1 = (uint16_t)(d1 + 4u);                   /* 0x000B7E addq.w #4,d1 */
            d2 = (uint16_t)(d2 - 1u);                   /* 0x000B80 dbra d2 */
        } while (d2 != 0xFFFFu);
        d3 = (uint16_t)(d3 - 1u);                       /* 0x000B84 dbra d3 */
    } while ((uint16_t)d3 != 0xFFFFu);

    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->d[0] = set_word(r->d[0], d0);
    r->d[1] = set_word(r->d[1], d1);
    r->d[2] = set_word(r->d[2], d2);
    r->d[3] = set_word(r->d[3], (uint16_t)d3);
    r->a[7] += 4u;                                      /* 0x000B88 rts */
    return 0;
}
