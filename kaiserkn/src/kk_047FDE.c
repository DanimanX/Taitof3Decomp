/* ROM 0x047FDE: copy A4+6 sprite entry blocks from A1 (and reversed long rows from A1[4+D0*4]) into A0. */
#include "kk_auto.h"

int Kk_047FDE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->a[1];
    uint32_t a4 = r->a[4];
    uint16_t d0w = (uint16_t)(r->d[0] & 0xFFFFu);
    uint16_t d1w = (uint16_t)(rd16(m, a4 + 6u) - 1u);              /* 0x047FDE..0x047FE2 move.w $6(a4), d1 ; subq.w #1, d1 */
    uint32_t d2;
    uint16_t d2w;

    for (;;) {
        d2 = rd32(m, a1 + (int32_t)(int16_t)d0w * 4 + 4);          /* 0x047FE4 move.l $4(a1, d0.w*4), d2 */
        r->d[2] = d2;
        if (d2 != 0u) {                                            /* 0x047FE8 beq.b $48000 */
            uint32_t a3 = d2;                                      /* 0x047FEA movea.l d2, a3 */
            uint32_t a6 = a0;                                      /* 0x047FEC movea.l a0, a6 */

            d2w = rd16(m, a4 + 4u);                                /* 0x047FEE move.w $4(a4), d2 */
            a3 = a3 + (int32_t)(int16_t)d2w * 4;                   /* 0x047FF2 lea.l (a3, d2.w*4), a3 */
            d2w = (uint16_t)(d2w - 1u);                            /* 0x047FF6 subq.w #1, d2 */
            wr32(m, a6, rd32(m, a1));                              /* 0x047FF8 move.l (a1), (a6)+ */
            a6 += 4u;
            do {
                a3 -= 4u;
                wr32(m, a6, rd32(m, a3));                          /* 0x047FFA move.l -(a3), (a6)+ */
                a6 += 4u;
                d2w = (uint16_t)(d2w - 1u);                        /* 0x047FFC dbra d2, $47ffa */
            } while (d2w != 0xFFFFu);
            r->a[3] = a3;
            r->a[6] = a6;
        }
        d2w = rd16(m, a4 + 4u);                                    /* 0x048000 move.w $4(a4), d2 */
        r->d[2] = set_word(r->d[2], d2w);
        a0 = a0 + (int32_t)(int16_t)d2w * 4 + 4;                   /* 0x048004 lea.l $4(a0, d2.w*4), a0 */
        a1 += 0x10u;                                               /* 0x048008 lea.l $10(a1), a1 */
        d1w = (uint16_t)(d1w - 1u);                                /* 0x04800C dbra d1, $47fe4 */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                                                 /* 0x048010 rts */
    return 0;
}
