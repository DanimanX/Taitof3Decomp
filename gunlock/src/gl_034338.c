/* ROM 0x034338: emit a downward 8-byte-strided record list at A0, interleaving
 * fixed command words (0x7600/0x7E00/0xCE00) with words pulled from the table
 * at A4, then append the (D5|0x0A00)/D1/D4/[A4] tail. */
#include "gl_auto.h"

int Gl_034338(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint32_t a4 = r->a[4];
    uint32_t d1 = r->d[1];
    uint32_t d4 = r->d[4];
    uint32_t d5 = r->d[5];
    uint16_t v;

    /* ---- group 1 ---- */
    a4 -= 8u;                                    /* 0x034338 subq.l #$8,a4 */
    a0 -= 8u;                                    /* 0x03433A subq.l #$8,a0 */
    wr16(m, a0, 0x7600u);                        /* 0x03433C move.w #$7600,(a0) */
    a0 -= 8u;                                    /* 0x034340 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x034342 move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x034344 */
    wr16(m, a0, 0x7E00u);                        /* 0x034346 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x03434A */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x03434C move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x03434E */
    wr16(m, a0, 0x7E00u);                        /* 0x034350 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x034354 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x034356 move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x034358 */
    wr16(m, a0, 0xCE00u);                        /* 0x03435A move.w #$ce00,(a0) */
    a0 -= 8u;                                    /* 0x03435E */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x034360 move.w (a4)+,(a0) */
    a4 -= 0x10u;                                 /* 0x034362 lea.l -$10(a4),a4 */

    /* ---- group 2 ---- */
    a0 -= 8u;                                    /* 0x034366 */
    wr16(m, a0, 0x7E00u);                        /* 0x034368 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x03436C */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x03436E move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x034370 */
    wr16(m, a0, 0x7E00u);                        /* 0x034372 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x034376 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x034378 move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x03437A */
    wr16(m, a0, 0x7E00u);                        /* 0x03437C move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x034380 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x034382 move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x034384 */
    wr16(m, a0, 0xCE00u);                        /* 0x034386 move.w #$ce00,(a0) */
    a0 -= 8u;                                    /* 0x03438A */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x03438C move.w (a4)+,(a0) */
    a4 -= 0x10u;                                 /* 0x03438E lea.l -$10(a4),a4 */

    /* ---- group 3 ---- */
    a0 -= 8u;                                    /* 0x034392 */
    wr16(m, a0, 0x7E00u);                        /* 0x034394 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x034398 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x03439A move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x03439C */
    wr16(m, a0, 0x7E00u);                        /* 0x03439E move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x0343A2 */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x0343A4 move.w (a4)+,(a0) */
    a0 -= 8u;                                    /* 0x0343A6 */
    wr16(m, a0, 0x7E00u);                        /* 0x0343A8 move.w #$7e00,(a0) */
    a0 -= 8u;                                    /* 0x0343AC */
    v = rd16(m, a4); a4 += 2u; wr16(m, a0, v);   /* 0x0343AE move.w (a4)+,(a0) */

    /* ---- tail ---- */
    a0 -= 8u;                                    /* 0x0343B0 subq.l #$8,a0 */
    d5 = (d5 & 0xFFFF0000u) | (uint16_t)((uint16_t)d5 | 0x0A00u); /* 0x0343B2 ori.w #$a00,d5 */
    wr16(m, a0, (uint16_t)d5);                   /* 0x0343B6 move.w d5,(a0) */
    a0 -= 4u;                                    /* 0x0343B8 move.l d1,-(a0) */
    wr32(m, a0, d1);
    a0 -= 2u;                                    /* 0x0343BA move.w d4,-(a0) */
    wr16(m, a0, (uint16_t)d4);
    a0 -= 2u;                                    /* 0x0343BC move.w (a4),-(a0) */
    wr16(m, a0, rd16(m, a4));

    r->a[0] = a0;
    r->a[4] = a4;
    r->d[5] = d5;
    r->a[7] = r->a[7] + 4u;                      /* 0x0343BE rts */
    return 0;
}
