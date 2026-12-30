/* ROM 0x0052BA: draw RLE-compressed tilemap block with clip bounds, fixed palette bit (bit 25), and flip flags. */
#include "pb_auto.h"

static int cmp2_w_outside(const f3mem_t *m, uint32_t bounds_addr, uint16_t val)
{
    uint16_t lower = rd16(m, bounds_addr);
    uint16_t upper = rd16(m, bounds_addr + 2u);
    int32_t sl = (int16_t)lower;
    int32_t su = (int16_t)upper;
    int32_t sv = (int16_t)val;
    if (sl <= su) {
        return sv < sl || sv > su;
    }
    if (lower <= upper) {
        return val < lower || val > upper;
    }
    return 1;
}

static void rle_next_run_52BA(const f3mem_t *m, uint32_t *a0, uint32_t d0_val,
                              uint32_t d1_flip, uint32_t *d2, uint32_t *d3,
                              uint32_t *d4)
{
    *d2 = 0u;                                       /* 0x005326 / 0x005374 moveq #$0, d2 */
    *d3 = 0u;                                       /* 0x005328 / 0x005376 moveq #$0, d3 */
    *d4 = rd8(m, (*a0)++);                          /* 0x00532A..0x00532C move.b (a0)+, d4 */
    *d3 = rd8(m, (*a0)++);                          /* 0x00532E move.b (a0)+, d3 */
    if ((uint16_t)*d4 != 0u) {                      /* 0x005330..0x005332 tst.w d4 ; beq */
        uint32_t tile = rd32(m, *a0);               /* 0x005336 / 0x005384 move.l (a0)+, d2 */
        *a0 += 4u;
        tile |= d0_val;                             /* 0x005338 / 0x005386 or.l d0, d2 */
        *d2 = tile ^ d1_flip;                       /* 0x00533A / 0x005388 eor.l d1, d2 */
        *d4 = set_word(*d4, (uint16_t)((uint16_t)*d4 - 2u)); /* 0x00533C / 0x00538A subq.w #$2, d4 */
    }
}

int Pb_0052BA(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;                    /* 0x0052BA link.w a6, #$fffc */
    uint32_t a0, a1, a2, a4;
    uint32_t d0, d1, d2, d3, d4, d5, d6, d7;
    uint16_t row;
    int rc;

    wr32(m, a6_frame, r->a[6]);
    r->a[7] = a6_frame - 4u - 48u;                  /* 0x0052BE movem.l d0-d7/a0-a2/a4, -(a7) */
    for (int i = 0; i < 8; i++) {
        wr32(m, r->a[7] + (uint32_t)(i * 4), r->d[i]);
    }
    wr32(m, r->a[7] + 32u, r->a[0]);
    wr32(m, r->a[7] + 36u, r->a[1]);
    wr32(m, r->a[7] + 40u, r->a[2]);
    wr32(m, r->a[7] + 44u, r->a[4]);

    a0 = rd32(m, a6_frame + 8u);                    /* 0x0052C2 movea.l $8(a6), a0 */
    a1 = rd32(m, a6_frame + 20u);                   /* 0x0052C6 movea.l $14(a6), a1 */

    d0 = set_word(r->d[0], rd16(m, a6_frame + 24u)); /* 0x0052CA move.w $18(a6), d0 */
    d0 = (d0 << 16) | (d0 >> 16);                   /* 0x0052CE swap d0 */
    d1 = d0;                                        /* 0x0052D0 move.l d0, d1 */
    d0 &= 0x02000000u;                              /* 0x0052D2 andi.l #$2000000, d0 */
    d1 &= 0xC0000000u;                              /* 0x0052D8 andi.l #$c0000000, d1 */

    d5 = rd8(m, a0++);                              /* 0x0052DE..0x0052E2 moveq #0,d5 ; move.b (a0)+,d5 */
    d6 = rd8(m, a0++);                              /* 0x0052E0..0x0052E4 moveq #0,d6 ; move.b (a0)+,d6 */
    wr16(m, a6_frame - 4u, (uint16_t)d5);           /* 0x0052E6 move.w d5, -$4(a6) */
    wr16(m, a6_frame - 2u, (uint16_t)d6);           /* 0x0052EA move.w d6, -$2(a6) */
    wr16(m, a5 - 0x0594u, (uint16_t)d5);            /* 0x0052EE move.w d5, -$594(a5) */
    wr16(m, a5 - 0x0592u, (uint16_t)d5);            /* 0x0052F2 move.w d5, -$592(a5) */
    wr16(m, a5 - 0x0598u, (uint16_t)d6);            /* 0x0052F6 move.w d6, -$598(a5) */
    wr16(m, a5 - 0x0596u, (uint16_t)d6);            /* 0x0052FA move.w d6, -$596(a5) */

    d7 = set_word(r->d[7], rd16(m, a6_frame + 14u)); /* 0x0052FE move.w $e(a6), d7 */
    wr16(m, a5 - 0x0592u, (uint16_t)(rd16(m, a5 - 0x0592u) - (uint16_t)d7)); /* 0x005302 */
    d7 = set_word(d7, rd16(m, a6_frame + 18u));     /* 0x005306 move.w $12(a6), d7 */
    wr16(m, a5 - 0x0594u, (uint16_t)(rd16(m, a5 - 0x0594u) - (uint16_t)d7)); /* 0x00530A */
    d7 = set_word(d7, rd16(m, a6_frame + 12u));     /* 0x00530E move.w $c(a6), d7 */
    wr16(m, a5 - 0x0596u, (uint16_t)(rd16(m, a5 - 0x0596u) - (uint16_t)d7)); /* 0x005312 */
    d7 = set_word(d7, rd16(m, a6_frame + 16u));     /* 0x005316 move.w $10(a6), d7 */
    wr16(m, a5 - 0x0598u, (uint16_t)(rd16(m, a5 - 0x0598u) - (uint16_t)d7)); /* 0x00531A */

    d4 = (d1 << 2) | (d1 >> 30);                    /* 0x00531E..0x005320 move.l d1, d4 ; rol.l #$2, d4 */
    r->d[4] = d4;
    r->d[5] = d5;
    r->d[6] = d6;
    r->a[1] = a1;
    push_long(m, r, 0x00005326u);                   /* 0x005322 bsr.w $54ee */
    if ((rc = Pb_0054EE(m, r)) < 0) {
        return rc;
    }
    d5 = r->d[5];
    d6 = r->d[6];
    a1 = r->a[1];

    rle_next_run_52BA(m, &a0, d0, d1, &d2, &d3, &d4); /* 0x005326..0x00533C */

    for (;;) {
        a2 = a1;                                    /* 0x00533E movea.l a1, a2 */
        a4 = 0u;                                    /* 0x005340 suba.l a4, a4 */
        d0 = set_word(d0, rd16(m, a6_frame - 4u));  /* 0x005342 move.w -$4(a6), d0 */
        d7 = (d7 & ~0xFFu) | (cmp2_w_outside(m, a5 - 0x0594u, (uint16_t)d0) ? 0xFFu : 0x00u); /* 0x005346..0x00534C */
        d7 = (d7 << 16) | (d7 >> 16);               /* 0x00534E swap d7 */
        d7 = set_word(d7, rd16(m, a6_frame - 2u));  /* 0x005350 move.w -$2(a6), d7 */

        for (;;) {
            if ((d7 & 0x00010000u) == 0u && !cmp2_w_outside(m, a5 - 0x0598u, (uint16_t)d7)) { /* 0x005354..0x005362 */
                wr32(m, a2, d2);                    /* 0x005366 move.l d2, (a2) */
                a2 += (uint32_t)(int32_t)(int16_t)d5; /* 0x005368 adda.w d5, a2 */
                a4 = (uint32_t)(int32_t)(int16_t)d6;  /* 0x00536A movea.w d6, a4 */
            }
            d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 + (uint16_t)d4); /* 0x00536C add.w d4, d2 */
            d3 = set_word(d3, (uint16_t)((uint16_t)d3 - 1u)); /* 0x00536E subq.w #$1, d3 */
            if ((int16_t)(uint16_t)d3 < 0) {        /* 0x005370 bpl.w $538c */
                rle_next_run_52BA(m, &a0, d0, d1, &d2, &d3, &d4); /* 0x005374..0x00538A */
            }
            d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x00538C dbra d7, $5354 */
            if ((uint16_t)d7 == 0xFFFFu) {
                break;
            }
        }

        a1 += a4;                                   /* 0x005390 adda.l a4, a1 */
        row = (uint16_t)(rd16(m, a6_frame - 4u) - 1u); /* 0x005392 subq.w #$1, -$4(a6) */
        wr16(m, a6_frame - 4u, row);
        if ((int16_t)row < 0) {                     /* 0x005396 bpl.b $533e */
            break;
        }
    }

    for (int i = 0; i < 8; i++) {                   /* 0x005398 movem.l (a7)+, d0-d7/a0-a2/a4 */
        r->d[i] = rd32(m, r->a[7] + (uint32_t)(i * 4));
    }
    r->a[0] = rd32(m, r->a[7] + 32u);
    r->a[1] = rd32(m, r->a[7] + 36u);
    r->a[2] = rd32(m, r->a[7] + 40u);
    r->a[4] = rd32(m, r->a[7] + 44u);

    r->a[6] = rd32(m, a6_frame);                    /* 0x00539C unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x00539E rts */
    return 0;
}
