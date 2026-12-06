/* ROM 0x0E909A: rebuild the whole video layout — drop the 0x10 bytes of
 * arguments, call ROM 0x0EE224 (line RAM from the section table 0x0EE298 and
 * the 4x4 tile descriptor 0x0EE2B8, Line-A 0xA039/0xA03A) and return.
 * 0x0EE224 is not in bb_auto.h: it is inlined below (same model as
 * bb_0E9224.c). Its last Line-A frame lands above the entry SP, so the SR it
 * stacks is written explicitly: supervisor, mask 0, flags from the fill loop
 * (the innermost 0x0EE0F2 frame stacks 0x2000 in every captured pair).
 *
 * Fixed (stack check): the 0x0EE0F2 A038 frame used r->sr (0x2004 in the
 * capture) instead of the CCR the loop's lsl/or/move actually leaves. */
#include "bb_auto.h"

static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr,
                         uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = frame + 12u;
}

/* ROM 0x0EE0DC: Line-A 0xA03A handler (model copied from bb_006554.c). Iterate
 * (row, col, tile) triples from *(A6+0xC) until row < 0, resolve the cell with
 * Line-A 0xA038 (Bb_0EE180) and fill 0xE0 words at D0 and D0+0x800, stepping
 * by +/-2 depending on the screen flip word A5-0x8000. */
static int s_0EE0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t outer_a6 = r->a[6];
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a1 = r->a[1];
    uint32_t a1 = rd32(m, outer_a6 + 0x0Cu);            /* 0x0EE0E0 */
    uint32_t sp_entry = r->a[7];
    uint32_t sp_save;

    r->a[7] = sp_entry - 12u;                           /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_a1);
    sp_save = r->a[7];

    for (;;) {
        uint16_t row, tile;
        uint32_t d0 = 0u;                               /* 0x0EE0E4 clr.l d0 */
        uint32_t a0, inner_a6;
        int16_t step;
        int i;

        row = rd16(m, a1);                              /* 0x0EE0E6 move.w (a1)+,d0 */
        a1 += 2u;
        if (row & 0x8000u)                              /* 0x0EE0E8 bmi */
            break;
        d0 = (uint16_t)(row << 8);                      /* 0x0EE0EA lsl.w #8,d0 */
        d0 |= rd16(m, a1);                              /* 0x0EE0EC or.w (a1)+,d0 */
        a1 += 2u;
        tile = rd16(m, a1);                             /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;

        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | tile;
        r->a[1] = a1;
        r->a[7] = sp_save;
        push_long(m, r, d0);                            /* 0x0EE0F0 move.l d0,-(a7) */

        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC -> Bb_0EE180: the stacked SR is the
         * caller's S=1/IPL=0 with the CCR the loop's last ops leave: X from the
         * 0x0EE0EA lsl.w #8 (bit 8 of row), N/Z from the 0x0EE0EE move.w tile. */
        line_a_frame(m, r, 0x000EE0F6u, (uint16_t)(0x2000u
                     | (uint16_t)(((row >> 8) & 1u) << 4)
                     | (tile & 0x8000u ? 0x08u : 0u)
                     | (tile == 0u ? 0x04u : 0u)), &inner_a6);
        if (Bb_0EE180(m, r) < 0)
            return -1;
        line_a_done(m, r, inner_a6);
        r->a[7] = sp_save;                              /* 0x0EE0F6 addq.l #4,a7 */

        a0 = r->d[0];                                   /* 0x0EE0F8 movea.l d0,a0 */
        step = (rd16(m, a5 - 0x8000u) == 0u) ? 2 : -2;  /* 0x0EE0FA-0x0EE102 */
        for (i = 0; i < 0xE0; i++) {                    /* 0x0EE104-0x0EE110 dbra #$df */
            wr16(m, a0, tile);                          /* 0x0EE108 */
            wr16(m, a0 + 0x0800u, tile);                /* 0x0EE10A */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)step); /* 0x0EE10E */
        }
        r->a[0] = a0;
    }

    r->d[1] = sv_d1;                                    /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = sv_d2;
    r->a[1] = sv_a1;
    r->a[7] = sp_entry + 4u;                            /* 0x0EE11A rts */
    return 0;
}

/* 0x0EA2BC -> Bb_0ED962 (0x0ED962): Line-A 0xA01B strided copy; the caller has
 * pushed source, destination, count-1, step pair and width. */
static int line_a_a01b(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, sr, &frame);
    if (Bb_0ED962(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* 0x0EA2BC -> Bb_0EE11C (0x0EE11C): Line-A 0xA039 line-RAM column fill. */
static int line_a_a039(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, sr, &frame);
    if (Bb_0EE11C(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* 0x0EA2BC -> 0x0EE0DC: Line-A 0xA03A descriptor fill. */
static int line_a_a03a(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint16_t sr)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, sr, &frame);
    if (s_0EE0DC(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x0EE224: rebuild line RAM. For each of the 8 (index, mask) pairs at
 * 0x0EE298 write 0x100 words of table[index] (0x0EE170) | mask | 0xF to
 * 0x620000, then fill the section in two Line-A 0xA039 calls; finally paint
 * the 4x4 tile grid descriptor at 0x0EE2B8 with Line-A 0xA03A and write the
 * section flag 0x0800 to 0x626000 (0x6261C2 when flipped). */
static int sub_0EE224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x000EE298u;                   /* 0x0EE224 lea.l $ee298(pc),a0 */
    uint32_t a1 = 0x00620000u;                   /* 0x0EE228 lea.l $620000.l,a1 */
    uint16_t d1 = 0u, d2 = 0u, d3 = 0u;
    uint16_t n = 7u;

    r->d[0] = 7u;                                /* 0x0EE22E moveq #$7,d0 */
    for (;;) {
        uint16_t v;
        int i;

        d1 = rd16(m, a0);                        /* 0x0EE230 move.w (a0)+,d1 */
        a0 += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
        d2 = rd16(m, a0);                        /* 0x0EE232 move.w (a0)+,d2 */
        a0 += 2u;
        r->d[2] = (r->d[2] & 0xFFFF0000u) | d2;
        v = rd16(m, 0x000EE170u + (uint32_t)d1 * 2u); /* 0x0EE234 move.w (d8,pc,d1.w*2),d3 */
        v |= d2;                                 /* 0x0EE23A or.w d2,d3 */
        v |= 0x000Fu;                            /* 0x0EE23C ori.w #$f,d3 */
        d3 = v;
        r->d[3] = (r->d[3] & 0xFFFF0000u) | d3;
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0x00FFu; /* 0x0EE240 move.w #$ff,d4 */
        for (i = 0; i < 0x100; i++) {            /* 0x0EE244-0x0EE246 dbra #$ff */
            wr16(m, a1, d3);                     /* 0x0EE244 move.w d3,(a1)+ */
            a1 += 2u;
        }
        r->d[4] = (r->d[4] & 0xFFFF0000u) | 0xFFFFu;
        r->a[0] = a0;
        r->a[1] = a1;

        push_word(m, r, d1);                     /* 0x0EE24A move.w d1,-(a7) */
        push_word(m, r, 0x000Fu);                /* 0x0EE24C */
        push_word(m, r, 0x0000u);                /* 0x0EE250 */
        push_word(m, r, 0x0001u);                /* 0x0EE254 */
        if (line_a_a039(m, r, 0x000EE25Cu, (uint16_t)r->sr) < 0)  /* 0x0EE258 dc.w $a039 */
            return -1;
        r->a[7] += 8u;                           /* 0x0EE25C addq.l #8,a7 */

        push_word(m, r, d1);                     /* 0x0EE25E move.w d1,-(a7) */
        push_word(m, r, d2);                     /* 0x0EE260 move.w d2,-(a7) */
        push_word(m, r, 0x0001u);                /* 0x0EE262 */
        push_word(m, r, 0x00DFu);                /* 0x0EE266 */
        if (line_a_a039(m, r, 0x000EE26Eu, (uint16_t)r->sr) < 0)  /* 0x0EE26A dc.w $a039 */
            return -1;
        r->a[7] += 8u;                           /* 0x0EE26E addq.l #8,a7 */

        d1 = (uint16_t)r->d[1];                  /* the handlers restore d1/d2 */
        d2 = (uint16_t)r->d[2];
        n = (uint16_t)(n - 1u);                  /* 0x0EE270 dbra d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | n;
        if (n == 0xFFFFu)
            break;
    }

    r->a[0] = a0;                                /* = 0x0EE2B8 */
    r->a[1] = a1;                                /* = 0x621000 */
    push_long(m, r, 0x000EE2B8u);                /* 0x0EE274 pea.l $ee2b8(pc) */
    if (line_a_a03a(m, r, 0x000EE27Cu, 0x2000u) < 0)      /* 0x0EE278 dc.w $a03a */
        return -1;
    r->a[7] += 4u;                               /* 0x0EE27C addq.l #4,a7 */

    if (rd16(m, a5 - 0x8000u) == 0u) {           /* 0x0EE27E-0x0EE282 */
        wr16(m, 0x00626000u, 0x0800u);           /* 0x0EE284 */
    } else {
        wr16(m, 0x006261C2u, 0x0800u);           /* 0x0EE28E */
    }
    r->a[7] += 4u;                               /* 0x0EE28C / 0x0EE296 rts */
    return 0;
}

int Bb_0E909A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 0x0010u;                        /* 0x0E909A adda.w #$10,a7 */
    push_long(m, r, 0x000E90A4u);              /* 0x0E909E jsr $ee224.l */
    if (sub_0EE224(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x0E90A4 rts */
    return 0;
}
