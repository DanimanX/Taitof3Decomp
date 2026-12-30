/* ROM 0x0662EE: compute 7 scaled word values at 0x40CFDE..0x40CFEC from nibble fields of 0x4001F0. */
#include "pb_auto.h"

int Pb_0662EE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t saved_d2 = r->d[2];
    uint32_t a0 = 0x004001F0u;                      /* 0x0662F0 movea.l #$4001f0, a0 */
    uint32_t a1 = 0x0040CFDEu;                      /* 0x0662F6 movea.l #$40cfde, a1 */
    uint32_t d0, d1, d2;
    int16_t scale;

    push_long(m, r, saved_d2);                      /* 0x0662EE move.l d2, -(a7) */

    d0 = (uint32_t)(rd16(m, a0 + 0x0Au) & 0x0003u); /* 0x0662FC bfextu $a(a0){14:2}, d0 */
    d0 <<= 4;                                       /* 0x066302 lsl.l #$4, d0 */
    d1 = 0x00000030u;                               /* 0x066304 moveq #$30, d1 */
    d0 += d1;                                       /* 0x066306 add.l d1, d0 */
    d2 = set_word(saved_d2, (uint16_t)d0);          /* 0x066308 move.w d0, d2 */
    scale = (int16_t)(uint16_t)d2;

    {
        uint8_t b14 = rd8(m, a0 + 0x14u);
        uint8_t b15 = rd8(m, a0 + 0x15u);
        uint8_t b16 = rd8(m, a0 + 0x16u);
        uint8_t b17 = rd8(m, a0 + 0x17u);
        uint32_t nibs[7] = {
            (uint32_t)(b14 >> 4),                   /* 0x06630A bfextu $14(a0){0:4}, d0 */
            (uint32_t)(b14 & 0x0Fu),                /* 0x066318 bfextu $14(a0){4:4}, d0 */
            (uint32_t)(b15 >> 4),                   /* 0x066328 bfextu $14(a0){8:4}, d0 */
            (uint32_t)(b15 & 0x0Fu),                /* 0x066338 bfextu $14(a0){12:4}, d0 */
            (uint32_t)(b16 >> 4),                   /* 0x066348 bfextu $16(a0){0:4}, d0 */
            (uint32_t)(b16 & 0x0Fu),                /* 0x066358 bfextu $16(a0){4:4}, d0 */
            (uint32_t)(b17 >> 4)                    /* 0x066368 bfextu $16(a0){8:4}, d0 */
        };
        int i;

        for (i = 0; i < 7; i++) {
            d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)nibs[i]; /* ext.l d0 */
            d0 += 1u;                               /* addq.l #$1, d0 */
            d0 = (uint32_t)((int32_t)(int16_t)(uint16_t)d0 * (int32_t)scale); /* muls.w d2, d0 */
            wr16(m, a1 + (uint32_t)(i * 2), (uint16_t)d0); /* move.w d0, offset(a1) */
        }
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[2] = rd32(m, r->a[7]);                     /* 0x066378 move.l (a7)+, d2 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x06637A rts */
    return 0;
}
