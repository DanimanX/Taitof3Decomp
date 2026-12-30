/* ROM 0x08C12C: fill paired line RAM tables (0x62A000.. / 0x628000..) from y0 to y1 using sine lookup 0x00C9F6 and quadratic fixed-point stepping. */
#include "pb_auto.h"

/* ROM 0x08BA86: compute line RAM pointer A0 for table 0x628000..0x628600 at (D0 & 3) and scanline D1 + A5-0x626. */
static int sub_08BA86(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BA86 andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BA9Cu + (uint32_t)d0w * 4u); /* 0x08BA8A movea.l $8ba9c(pc, d0.w*4), a0 */
    int32_t d1_s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BA92 adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1_s;                           /* 0x08BA96 adda.w d1, a0 */
    a0 += (uint32_t)d1_s;                           /* 0x08BA98 adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BA9A rts */
    return 0;
}

/* ROM 0x08BAEA: compute line RAM pointer A0 for table 0x62A000..0x62A600 at (D0 & 3) and scanline D1 + A5-0x626. */
static int sub_08BAEA(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)(r->d[0] & 3u);        /* 0x08BAEA andi.w #$3, d0 */
    uint32_t a0 = rd32(m, 0x0008BB00u + (uint32_t)d0w * 4u); /* 0x08BAEE movea.l $8bb00(pc, d0.w*4), a0 */
    int32_t d1_s = (int16_t)(uint16_t)r->d[1];

    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, r->a[5] - 0x0626u); /* 0x08BAF6 adda.w -$626(a5), a0 */
    a0 += (uint32_t)d1_s;                           /* 0x08BAFA adda.w d1, a0 */
    a0 += (uint32_t)d1_s;                           /* 0x08BAFC adda.w d1, a0 */

    r->d[0] = set_word(r->d[0], d0w);
    r->a[0] = a0;
    r->a[7] += 4u;                                  /* 0x08BAFE rts */
    return 0;
}

/* ROM 0x08BC36: compute reciprocal zoom via Pb_08BC16 then scaled zoom offset via Pb_08BBF2. */
static int sub_08BC36(const f3mem_t *m, f3regs_t *r)
{
    int rc;

    push_long(m, r, 0x0008BC38u);                   /* 0x08BC36 bsr.b $8bc16 */
    if ((rc = Pb_08BC16(m, r)) < 0) {
        return rc;
    }
    push_long(m, r, 0x0008BC3Au);                   /* 0x08BC38 bsr.b $8bbf2 */
    if ((rc = Pb_08BBF2(m, r)) < 0) {
        return rc;
    }
    r->a[7] += 4u;                                  /* 0x08BC3A rts */
    return 0;
}

int Pb_08C12C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a6_frame = sp - 4u;
    uint32_t save_sp = a6_frame - 44u;
    uint16_t d0w, d1w, d7w;
    uint32_t d3, d4, d5, d6;
    uint32_t a0, a1;
    uint16_t step;
    int rc;

    wr32(m, a6_frame, r->a[6]);                     /* 0x08C12C link.w a6, #$0 */
    r->a[7] = save_sp;                              /* 0x08C130 movem.l d0-d7/a0-a2, -(a7) */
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

    d0w = rd16(m, a6_frame + 8u);                   /* 0x08C134 move.w $8(a6), d0 */
    d1w = rd16(m, a6_frame + 10u);                  /* 0x08C138 move.w $a(a6), d1 */
    r->d[0] = set_word(r->d[0], d0w);
    r->d[1] = set_word(r->d[1], d1w);
    r->a[6] = a6_frame;

    push_long(m, r, 0x0008C140u);                   /* 0x08C13C bsr.w $8baea */
    sub_08BAEA(m, r);
    a1 = r->a[0];                                   /* 0x08C140 movea.l a0, a1 */
    r->a[1] = a1;

    push_long(m, r, 0x0008C146u);                   /* 0x08C142 bsr.w $8ba86 */
    sub_08BA86(m, r);
    a0 = r->a[0];
    d0w = (uint16_t)r->d[0];

    d7w = (uint16_t)(rd16(m, a6_frame + 12u) - d1w); /* 0x08C146..0x08C14C move.w $c(a6), d7 ; sub.w d1, d7 */
    d6 = 2u;                                        /* 0x08C14A moveq #$2, d6 */
    if ((int16_t)d7w < 0) {                         /* 0x08C14E bpl.b $8c154 */
        d7w = (uint16_t)(0u - d7w);                 /* 0x08C150 neg.w d7 */
        d6 = set_word(d6, (uint16_t)(0u - (uint16_t)d6)); /* 0x08C152 neg.w d6 */
    }

    d3 = rd32(m, a6_frame + 18u);                   /* 0x08C154 move.l $12(a6), d3 */
    d4 = rd32(m, a6_frame + 22u);                   /* 0x08C158 move.l $16(a6), d4 */
    d5 = rd32(m, a6_frame + 26u);                   /* 0x08C15C move.l $1a(a6), d5 */
    r->d[3] = d3;
    r->d[4] = d4;
    r->d[5] = d5;

    d6 = set_word(d6, (uint16_t)(rd16(m, a6_frame + 16u) + 2u)); /* 0x08C160..0x08C164 move.w $10(a6), d6 ; addq.w #$2, d6 */
    d6 = (d6 >> 16) | (d6 << 16);                   /* 0x08C166 swap d6 */
    d6 = set_word(d6, 2u);                          /* 0x08C168 move.w #$2, d6 */
    d7w = (uint16_t)(rd16(m, a6_frame + 12u) - d1w); /* 0x08C16C..0x08C170 move.w $c(a6), d7 ; sub.w d1, d7 */
    if ((int16_t)d7w < 0) {                         /* 0x08C172 bpl.b $8c178 */
        d6 = set_word(d6, (uint16_t)(0u - (uint16_t)d6)); /* 0x08C174 neg.w d6 */
        d7w = (uint16_t)(0u - d7w);                 /* 0x08C176 neg.w d7 */
    }

    r->d[1] = set_word(r->d[1], d0w);               /* 0x08C178 move.w d0, d1 */
    r->d[2] = (uint32_t)(int32_t)(int16_t)(rd16(m, a6_frame + 14u) + 0x0017u); /* 0x08C17A..0x08C182 */
    r->d[6] = d6;
    r->d[7] = set_word(r->d[7], d7w);
    r->a[0] = a0;
    r->a[2] = 0x0000C9F6u;                          /* 0x08C184 lea.l $c9f6.l, a2 */

    do {
        uint16_t tbl_idx;
        int32_t tbl_val;
        uint32_t sh;
        uint32_t val;
        uint16_t w;

        d6 = (d6 >> 16) | (d6 << 16);               /* 0x08C18A swap d6 */
        r->d[6] = d6;
        tbl_idx = (uint16_t)((d3 >> 16) & 0x00FFu); /* 0x08C18C..0x08C190 */
        tbl_val = (int16_t)rd16(m, 0x0000C9F6u + (uint32_t)tbl_idx * 2u); /* 0x08C194..0x08C19A */
        val = (uint32_t)(tbl_val + 0x00008000);     /* 0x08C19C addi.l #$8000, d0 */
        sh = d6 & 63u;                              /* 0x08C1A2 asl.l d6, d0 */
        r->d[0] = (sh < 32u) ? (val << sh) : 0u;

        push_long(m, r, 0x0008C1A8u);               /* 0x08C1A4 bsr.w $8bbd8 */
        if ((rc = Pb_08BBD8(m, r)) < 0) {
            return rc;
        }

        wr32(m, save_sp - 4u, r->d[0]);             /* 0x08C1A8 movem.l d0, -(a7) */
        r->a[7] = save_sp - 4u;
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x08C1AC swap d1 */
        w = rd16(m, a0);                            /* 0x08C1AE move.w (a0), d1 */
        w = (uint16_t)((w & 0x00FFu) | ((r->d[0] & 0x00FFu) << 8)); /* 0x08C1B0 bfins d0, d1{16:8} */
        wr16(m, a0, w);                             /* 0x08C1B4 move.w d1, (a0) */
        r->d[1] = set_word(r->d[1], w);
        r->d[1] = (r->d[1] >> 16) | (r->d[1] << 16); /* 0x08C1B6 swap d1 */
        r->d[0] = rd32(m, save_sp - 4u);            /* 0x08C1B8 movem.l (a7)+, d0 */
        r->a[7] = save_sp;

        push_long(m, r, 0x0008C1C0u);               /* 0x08C1BC bsr.w $8bc36 */
        if ((rc = sub_08BC36(m, r)) < 0) {
            return rc;
        }
        wr16(m, a1, (uint16_t)r->d[0]);             /* 0x08C1C0 move.w d0, (a1) */

        d3 += d4;                                   /* 0x08C1C2 add.l d4, d3 */
        d4 += d5;                                   /* 0x08C1C4 add.l d5, d4 */
        d6 = (d6 >> 16) | (d6 << 16);               /* 0x08C1C6 swap d6 */
        step = (uint16_t)d6;
        a0 += (uint32_t)(int32_t)(int16_t)step;     /* 0x08C1C8 adda.w d6, a0 */
        a1 += (uint32_t)(int32_t)(int16_t)step;     /* 0x08C1CA adda.w d6, a1 */
        r->d[3] = d3;
        r->d[4] = d4;
        r->d[6] = d6;
        r->a[0] = a0;
        r->a[1] = a1;
    } while (d7w-- != 0u);                          /* 0x08C1CC dbra d7, $8c18a */

    r->d[0] = rd32(m, save_sp + 0u);                /* 0x08C1D0 movem.l (a7)+, d0-d7/a0-a2 */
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
    r->a[6] = rd32(m, a6_frame);                    /* 0x08C1D4 unlk a6 */
    r->a[7] = sp + 4u;                              /* 0x08C1D6 rts */
    return 0;
}
