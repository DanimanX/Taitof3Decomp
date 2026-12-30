/* ROM 0x00545C: draw RLE-compressed tilemap block without clipping using a fixed palette bit (bit 25) and flip flags. */
#include "pb_auto.h"

static void rle_next_run_545C(const f3mem_t *m, uint32_t *a0, uint32_t d0_mask,
                              uint32_t d1_flip, uint32_t *d2, uint32_t *d3,
                              uint32_t *d4)
{
    *d2 = 0u;
    *d3 = 0u;
    *d4 = rd8(m, (*a0)++);
    *d3 = rd8(m, (*a0)++);
    if ((uint16_t)*d4 != 0u) {
        uint32_t tile = rd32(m, *a0);
        *a0 += 4u;
        tile |= d0_mask;                            /* 0x0054AA / 0x0054D2 or.l d0, d2 */
        *d2 = tile ^ d1_flip;                       /* 0x0054AC / 0x0054D4 eor.l d1, d2 */
        *d4 = set_word(*d4, (uint16_t)((uint16_t)*d4 - 2u)); /* 0x0054AE / 0x0054D6 subq.w #$2, d4 */
    }
}

int Pb_00545C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x00545C link.w a6, #$fffc */
    uint32_t a0, a1, a2;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint16_t row;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = a6_frame - 4u - 44u;                  /* 0x005460 movem.l d0-d7/a0-a2, -(a7) */
    for (int i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    }
    for (int i = 0; i < 3; i++) {
        wr32(m, r->a[7] + 32u + (uint32_t)(i * 4), r->a[i]);
    }

    a0 = rd32(m, a6_frame + 8u);                    /* 0x005464 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 12u);                   /* 0x005468 movea.l $c(a6), a1 */

    d0 = set_word(r->d[0], rd16(m, a6_frame + 16u)); /* 0x00546C move.w $10(a6), d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x005470 swap d0 */
    d1 = d0;                                        /* 0x005472 move.l d0, d1 */
    d0 &= 0x02000000u;                              /* 0x005474 andi.l #$2000000, d0 */
    d1 &= 0xC0000000u;                              /* 0x00547A andi.l #$c0000000, d1 */

    d5 = rd8(m, a0++);                              /* 0x005480..0x005484 moveq #0,d5 ; move.b (a0)+,d5 */
    d6 = rd8(m, a0++);                              /* 0x005482..0x005486 moveq #0,d6 ; move.b (a0)+,d6 */
    wr16(m, a6_frame - 4u, (uint16_t)d5);           /* 0x005488 move.w d5, -$4(a6) */
    wr16(m, a6_frame - 2u, (uint16_t)d6);           /* 0x00548C move.w d6, -$2(a6) */

    d4 = (d1 << 2) | (d1 >> 30);                    /* 0x005490..0x005492 move.l d1, d4 ; rol.l #$2, d4 */
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = a1;
    push_long(m, r, 0x00005498u);                   /* 0x005494 bsr.w $54ee */
    if ((rc = Pb_0054EE(m, r)) < 0) {
        return rc;
    }
    d5 = r->d[5];
    d6 = r->d[6];
    a1 = r->a[1];

    rle_next_run_545C(m, &a0, d0, d1, &d2, &d3, &d4); /* 0x005498..0x0054AE */

    d7 = r->d[7];
    for (;;) {
        a2 = a1;                                    /* 0x0054B0 movea.l a1, a2 */
        d7 = set_word(d7, rd16(m, a6_frame - 2u));  /* 0x0054B2 move.w -$2(a6), d7 */

        for (;;) {
            wr32(m, a2, d2);                        /* 0x0054B6 move.l d2, (a2) */
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d4); /* 0x0054B8 add.w d4, d2 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x0054BA subq.w #$1, d3 */
            if ((int16_t)(uint16_t)d3 < 0) {        /* 0x0054BC bpl.w $54d8 */
                rle_next_run_545C(m, &a0, d0, d1, &d2, &d3, &d4); /* 0x0054C0..0x0054D6 */
            }
            a2 += (uint32_t)(int32_t)(int16_t)(uint16_t)d5; /* 0x0054D8 adda.w d5, a2 */
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0054DA dbra d7, $54b6 */
            if ((uint16_t)d7 == 0xFFFFu) {
                break;
            }
        }

        a1 += (uint32_t)(int32_t)(int16_t)(uint16_t)d6; /* 0x0054DE adda.w d6, a1 */
        row = (uint16_t)(rd16(m, a6_frame - 4u) - 1u); /* 0x0054E0 subq.w #$1, -$4(a6) */
        wr16(m, a6_frame - 4u, row);
        if ((int16_t)row < 0) {                     /* 0x0054E4 bpl.b $54b0 */
            break;
        }
    }

    for (int i = 0; i < 8; i++) {                   /* 0x0054E6 movem.l (a7)+, d0-d7/a0-a2 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    for (int i = 0; i < 3; i++) {
        r->a[i] = rd32(m, r->a[7] + 32u + (uint32_t)(i * 4));
    }

    r->a[6] = rd32(m, a6_frame);                    /* 0x0054EA unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x0054EC rts */
    return 0;
}
