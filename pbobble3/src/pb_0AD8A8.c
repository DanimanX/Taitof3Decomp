/* ROM 0x0AD8A8: initialize 54 ceiling-chain sprite slots at 0x41F110 from ROM table 0x0AD994 and assign frame indices. */
#include "pb_auto.h"

int Pb_0AD8A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 8u;
    uint32_t a0, a1;
    uint16_t d0w, d1w;
    uint16_t base_x, base_y;

    r->a[7] = save_sp;                              /* 0x0AD8A8 movem.l a0-a1, -(a7) */
    wr32(m, save_sp + 0u, r->a[0]);
    wr32(m, save_sp + 4u, r->a[1]);

    wr8(m, 0x0041F879u, 0u);                        /* 0x0AD8AC clr.b $41f879.l */
    base_y = (uint16_t)(rd16(m, 0x0041F802u) - 0x0040u); /* 0x0AD8B2..0x0AD8B8 */
    wr16(m, 0x0041F80Au, base_y);                   /* 0x0AD8BC move.w d0, $41f80a.l */

    base_x = 0x0016u;                               /* 0x0AD8C2 move.w #$16, $41f808.l */
    wr16(m, 0x0041F808u, base_x);
    if ((rd8(m, 0x0041F83Eu) & 0x80u) != 0u) {      /* 0x0AD8CA..0x0AD8D2 btst.b #$7, $41f83e.l ; beq.b $ad8dc */
        base_x = 0x00FEu;                           /* 0x0AD8D4 move.w #$fe, $41f808.l */
        wr16(m, 0x0041F808u, base_x);
    }

    a0 = 0x0041F110u;                               /* 0x0AD8DC lea.l $41f110.l, a0 */
    a1 = 0x000AD994u;                               /* 0x0AD8E2 lea.l $ad994.l, a1 */
    d1w = 0x0035u;                                  /* 0x0AD8E8 move.w #$35, d1 */
    for (;;) {
        uint16_t w0 = rd16(m, a1 + 0u);
        uint16_t w2 = rd16(m, a1 + 2u);
        uint16_t w4 = rd16(m, a1 + 4u);
        uint16_t w6 = rd16(m, a1 + 6u);

        wr8(m, a0 + 0u, 0u);                        /* 0x0AD8EC clr.b (a0) */
        wr8(m, a0 + 1u, (uint8_t)w6);               /* 0x0AD8EE..0x0AD8F2 move.w $6(a1), d0 ; move.b d0, $1(a0) */
        wr16(m, a0 + 2u, w0);                       /* 0x0AD8F6 move.w (a1), $2(a0) */
        wr16(m, a0 + 4u, w4);                       /* 0x0AD8FA..0x0AD8FE move.w $4(a1), d0 ; move.w d0, $4(a0) */
        wr16(m, a0 + 6u, 0u);                       /* 0x0AD902 clr.w $6(a0) */
        wr32(m, a0 + 8u, 0u);                       /* 0x0AD906 clr.l $8(a0) */
        wr16(m, a0 + 0x0Cu, (uint16_t)(rd16(m, 0x0041F808u) + w2)); /* 0x0AD90A..0x0AD914 */
        wr16(m, a0 + 0x0Eu, (uint16_t)(rd16(m, 0x0041F80Au) + 8u)); /* 0x0AD918..0x0AD922 */
        wr16(m, a0 + 8u, w6);                       /* 0x0AD926..0x0AD92A move.w $6(a1), d0 ; move.w d0, $8(a0) */
        a1 += 8u;                                   /* 0x0AD92E adda.l #$8, a1 */
        a0 += 0x10u;                                /* 0x0AD934 adda.l #$10, a0 */
        d1w = (uint16_t)(d1w - 1u);                 /* 0x0AD93A dbra d1, $ad8ec */
        if (d1w == 0xFFFFu) {
            break;
        }
    }

    a0 = 0x0041F120u;                               /* 0x0AD93E..0x0AD944 lea.l $41f110.l, a0 ; adda.l #$10, a0 */
    d0w = 2u;                                       /* 0x0AD94A move.w #$2, d0 */
    for (;;) {
        for (uint8_t f = 0u; f < 5u; f += 1u) {     /* 0x0AD94E..0x0AD984 */
            wr8(m, a0 + 6u, f);
            a0 += 0x10u;
        }
        d0w = (uint16_t)(d0w - 1u);                 /* 0x0AD98A dbra d0, $ad94e */
        if (d0w == 0xFFFFu) {
            break;
        }
    }

    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[0] = rd32(m, save_sp + 0u);                /* 0x0AD98E movem.l (a7)+, a0-a1 */
    r->a[1] = rd32(m, save_sp + 4u);
    r->a[7] = save_sp + 8u + 4u;                    /* 0x0AD992 rts */
    return 0;
}
