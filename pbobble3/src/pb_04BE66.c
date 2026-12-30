/* ROM 0x04BE66: fill paired line RAM tables (0x62A000.. / 0x628000..) from y0 to y1 using sine lookup 0x00C868 and quadratic fixed-point stepping. */
#include "pb_auto.h"

/* ROM 0x04B7C0: compute line RAM pointer A0 for table 0x628000..0x628600 at (D0 & 3) and scanline D1 + A5-0x626. */
static int sub_04B7C0(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B7C0 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B7D6u + (uint32_t)d0w * 4u); /* 0x04B7C4 movea.l $4b7d6(pc, d0.w*4), a0 */
    int32_t d1_s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B7CC adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1_s;                           /* 0x04B7D0 adda.w d1, a0 */
    a0 += (uint32_t)d1_s;                           /* 0x04B7D2 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B7D4 rts */
    return 0;
}

/* ROM 0x04B824: compute line RAM pointer A0 for table 0x62A000..0x62A600 at (D0 & 3) and scanline D1 + A5-0x626. */
static int sub_04B824(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x04B824 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0004B83Au + (uint32_t)d0w * 4u); /* 0x04B828 movea.l $4b83a(pc, d0.w*4), a0 */
    int32_t d1_s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x04B830 adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1_s;                           /* 0x04B834 adda.w d1, a0 */
    a0 += (uint32_t)d1_s;                           /* 0x04B836 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x04B838 rts */
    return 0;
}

/* ROM 0x04B970: compute reciprocal zoom via Pb_04B950 then scaled zoom offset via Pb_04B92C. */
static int sub_04B970(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0004B972u);                   /* 0x04B970 bsr.b $4b950 */
    if ((rc = Pb_04B950(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0004B974u);                   /* 0x04B972 bsr.b $4b92c */
    if ((rc = Pb_04B92C(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x04B974 rts */
    return 0;
}

int Pb_04BE66(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 44u;
    uint16_t d0w, d1w, d7w;
    uint32_t d3, d4, d5, d6;
    uint32_t a0, a1;
    uint16_t step;
    int rc;

    wr32(m, a6_frame, r->a[6]);                     /* 0x04BE66 link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x04BE6A movem.l d0-d7/a0-a2, -(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[1]);
    wr32(m, save_sp + 8u, r->d[2]);
    wr32(m, save_sp + 12u, r->d[3]);
    wr32(m, save_sp + 16u, r->d[4]);
    wr32(m, save_sp + 20u, r->d[5]);
    wr32(m, save_sp + 24u, r->d[6]);
    wr32(m, save_sp + 28u, r->d[7]);
    wr32(m, save_sp + 32u, r->a[0]);
    wr32(m, save_sp + 36u, r->a[1]);
    wr32(m, save_sp + 40u, r->a[2]);

    d0w = rd16(m, a6_frame + 8u);                   /* 0x04BE6E move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 10u);                  /* 0x04BE72 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[6] = a6_frame;

    push_long(m, r, 0x0004BE7Au);                   /* 0x04BE76 bsr.w $4b824 */
    sub_04B824(m, r);
    a1 = r->a[0];                                   /* 0x04BE7A movea.l a0, a1 */
    r->a[1] = a1;

    push_long(m, r, 0x0004BE80u);                   /* 0x04BE7C bsr.w $4b7c0 */
    sub_04B7C0(m, r);
    a0 = r->a[0];
    d0w = (uint16_t)r->d[0];

    d7w = (uint16_t)(rd16(m, a6_frame + 12u) - d1w); /* 0x04BE80..0x04BE86 move.w $c(a6), d7 ; sub.w d1, d7 */
    d6 = 2u;                                        /* 0x04BE84 moveq #$2, d6 */
    if ((int16_t)d7w < 0) {                         /* 0x04BE88 bpl.b $4be8e */
        d7w = (uint16_t)(0u - d7w);                 /* 0x04BE8A neg.w d7 */
        d6 = set_word(d6, (uint16_t)(0u - (uint16_t)d6)); /* 0x04BE8C neg.w d6 */
    }

    d3 = rd32(m, a6_frame + 18u);                   /* 0x04BE8E move.l $12(a6), d3 */
    d4 = rd32(m, a6_frame + 22u);                   /* 0x04BE92 move.l $16(a6), d4 */
    d5 = rd32(m, a6_frame + 26u);                   /* 0x04BE96 move.l $1a(a6), d5 */
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;

    d6 = set_word(d6, (uint16_t)(rd16(m, a6_frame + 16u) + 2u)); /* 0x04BE9A..0x04BE9E move.w $10(a6), d6 ; addq.w #$2, d6 */
    d6 = (d6 >> 16) | (d6 << 16);                   /* 0x04BEA0 swap d6 */
    d6 = set_word(d6, 2u);                          /* 0x04BEA2 move.w #$2, d6 */
    d7w = (uint16_t)(rd16(m, a6_frame + 12u) - d1w); /* 0x04BEA6..0x04BEAA move.w $c(a6), d7 ; sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x04BEAC bpl.b $4beb2 */
        d6 = set_word(d6, (uint16_t)(0u - (uint16_t)d6)); /* 0x04BEAE neg.w d6 */
        d7w = (uint16_t)(0u - d7w);                 /* 0x04BEB0 neg.w d7 */
    }

    r->d[1] = set_word(r->d[1], d0w);               /* 0x04BEB2 move.w d0, d1 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)(rd16(m, a6_frame + 14u) + 0x0017u); /* 0x04BEB4..0x04BEBC */
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[2] = 0x0000C868u;                          /* 0x04BEBE lea.l $c868.l, a2 */

    do {
        uint16_t tbl_idx;
        int32_t tbl_val;
        uint32_t sh;
        uint32_t val;
        uint16_t w;

        d6 = (d6 >> 16) | (d6 << 16);               /* 0x04BEC4 swap d6 */
        r->d[6] = d6;
        tbl_idx = (uint16_t)((d3 >> 16) & 0x00FFu); /* 0x04BEC6..0x04BECA */
        tbl_val = (int16_t)rd16(m, 0x0000C868u + (uint32_t)tbl_idx * 2u); /* 0x04BECE..0x04BED4 */
        val = (uint32_t)(tbl_val + 0x00008000);     /* 0x04BED6 addi.l #$8000, d0 */
        sh = d6 & 63u;                              /* 0x04BEDC asl.l d6, d0 */
        r->d[0] = (sh < 32u) ? (val << sh) : 0u;

        push_long(m, r, 0x0004BEE2u);               /* 0x04BEDE bsr.w $4b912 */
        if ((rc = Pb_04B912(m, r)) < 0) {
            return rc;
        }

        wr32(m, save_sp - 4u, r->d[0]);             /* 0x04BEE2 movem.l d0, -(a7) */
        r->a[7] = save_sp - 4u;
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x04BEE6 swap d1 */
        w = rd16(m, a0);                            /* 0x04BEE8 move.w (a0), d1 */
        w = (uint16_t)((w & 0x00FFu) | ((r->d[0] & 0x00FFu) << 8)); /* 0x04BEEA bfins d0, d1{16:8} */
        wr16(m, a0, w);                             /* 0x04BEEE move.w d1, (a0) */
        r->d[1] = set_word(r->d[1], w);
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x04BEF0 swap d1 */
        r->d[0] = rd32(m, save_sp - 4u);            /* 0x04BEF2 movem.l (a7)+, d0 */
        r->a[7] = save_sp;

        push_long(m, r, 0x0004BEFAu);               /* 0x04BEF6 bsr.w $4b970 */
        if ((rc = sub_04B970(m, r)) < 0) {
            return rc;
        }
        wr16(m, a1, (uint16_t)r->d[0]);             /* 0x04BEFA move.w d0, (a1) */

        d3 += d4;                                   /* 0x04BEFC add.l d4, d3 */
        d4 += d5;                                   /* 0x04BEFE add.l d5, d4 */
        d6 = (d6 >> 16) | (d6 << 16);               /* 0x04BF00 swap d6 */
        step = (uint16_t)d6;
        a0 += (uint32_t)(int32_t)(int16_t)step;     /* 0x04BF02 adda.w d6, a0 */
        a1 += (uint32_t)(int32_t)(int16_t)step;     /* 0x04BF04 adda.w d6, a1 */
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[6] = d6;
        r->a[0] = a0;
        r->a[1] = a1;
    } while (d7w-- != 0u);                          /* 0x04BF06 dbra d7, $4bec4 */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x04BF0A movem.l (a7)+, d0-d7/a0-a2 */
    r->d[1] = rd32(m, save_sp + 4u);
    r->d[2] = rd32(m, save_sp + 8u);
    r->d[3] = rd32(m, save_sp + 12u);
    r->d[4] = rd32(m, save_sp + 16u);
    r->d[5] = rd32(m, save_sp + 20u);
    r->d[6] = rd32(m, save_sp + 24u);
    r->d[7] = rd32(m, save_sp + 28u);
    r->a[0] = rd32(m, save_sp + 32u);
    r->a[1] = rd32(m, save_sp + 36u);
    r->a[2] = rd32(m, save_sp + 40u);
    r->a[6] = rd32(m, a6_frame);                    /* 0x04BF0E unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x04BF10 rts */
    return 0;
}
