/* ROM 0x0E9224: rebuild the whole video layout for a stage: clear sprite RAM
 * 0x600000/0x610000/0x620000/0x630000 through Line-A 0xA01B (0x0E90EE), copy
 * the 0x2000-long palette from ROM 0x0F505A to 0x440000 (0x0EDE84), clear
 * 0x61E000 (0x0F545C),
 * reset the scroll registers (0x0EDB76), rebuild line RAM from the section
 * table at 0x0EE298 and the 4x4 tile descriptor at 0x0EE2B8 with Line-A
 * 0xA039/0xA03A (0x0EE224), then clear sprite RAM again, install the 0x30-byte
 * sprite tables at 0x600000/0x608000 and the 0x2E0-byte block tables at
 * 0x600030/0x608030 (0x0EF19E) and finally fill 0x630000 (0x0E924C).
 *
 * Fixed (stack check): every Line-A frame stacks SR 0x2700 (supervisor, IPL
 * mask 7, CCR 0) instead of r->sr, and each frame's PC is the dispatcher's
 * resumption PC (trap + 4, i.e. past the trap's nop), not the nop address. */
#include "bb_auto.h"

/* 0x0EA2BC Line-A dispatcher frame (see bb_0004F6.c): the 68020 format-0
 * exception frame is SR, PC, 0x0028, then the dispatcher does link a6,#0 (so
 * the pushed arguments start at A6+0xC), saves D0/A0 at A6-8/A6-4, calls the
 * handler and restores them. */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR: S=1, IPL=7, CCR 0 */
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

        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC -> Bb_0EE180 */
        line_a_frame(m, r, 0x000EE0F6u, &inner_a6);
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
static int line_a_a01b(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0ED962(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* 0x0EA2BC -> Bb_0EE11C (0x0EE11C): Line-A 0xA039 line-RAM column fill. */
static int line_a_a039(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (Bb_0EE11C(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* 0x0EA2BC -> 0x0EE0DC: Line-A 0xA03A descriptor fill. */
static int line_a_a03a(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t frame;

    line_a_frame(m, r, ret_pc, &frame);
    if (s_0EE0DC(m, r) < 0)
        return -1;
    line_a_done(m, r, frame);
    return 0;
}

/* ROM 0x0E90EE: fill 0x8000 words of 0x600000 (sprite RAM), 0x610000, 0x620000
 * and 0x630000 (playfield / line RAM) with the word at 0x0E926E through
 * Line-A 0xA01B. */
static int sub_0E90EE(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E926Eu);               /* 0x0E90EE pea.l $e926e(pc) */
    push_long(m, r, 0x00600000u);               /* 0x0E90F2 pea.l $600000.l */
    push_word(m, r, 0x8000u);                   /* 0x0E90F8 move.w #$8000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E90FC move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9102 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000E910Au) < 0)     /* 0x0E9106 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0E910A adda.w #$10,a7 */

    push_long(m, r, 0x000E926Eu);               /* 0x0E910E pea.l $e926e(pc) */
    push_long(m, r, 0x00610000u);               /* 0x0E9112 pea.l $610000.l */
    push_word(m, r, 0x8000u);                   /* 0x0E9118 move.w #$8000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E911C move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9122 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000E912Au) < 0)     /* 0x0E9126 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0E912A adda.w #$10,a7 */

    push_long(m, r, 0x000E926Eu);               /* 0x0E912E pea.l $e926e(pc) */
    push_long(m, r, 0x00620000u);               /* 0x0E9132 pea.l $620000.l */
    push_word(m, r, 0x8000u);                   /* 0x0E9138 move.w #$8000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E913C move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9142 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000E914Au) < 0)     /* 0x0E9146 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0E914A adda.w #$10,a7 */

    push_long(m, r, 0x000E926Eu);               /* 0x0E914E pea.l $e926e(pc) */
    push_long(m, r, 0x00630000u);               /* 0x0E9152 pea.l $630000.l */
    push_word(m, r, 0x8000u);                   /* 0x0E9158 move.w #$8000,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E915C move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9162 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000E916Au) < 0)     /* 0x0E9166 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0E916A adda.w #$10,a7 */
    r->a[7] += 4u;                              /* 0x0E916E rts */
    return 0;
}

/* ROM 0x0E924C: fill 0x1800 words of 0x630000 from 0x0E926E (stride 2). */
static int sub_0E924C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E926Eu);               /* 0x0E924C pea.l $e926e(pc) */
    push_long(m, r, 0x00630000u);               /* 0x0E9250 pea.l $630000.l */
    push_word(m, r, 0x1800u);                   /* 0x0E9256 move.w #$1800,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E925A move.l #$20000,-(a7) */
    push_word(m, r, 2u);                        /* 0x0E9260 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000E9268u) < 0)     /* 0x0E9264 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0E9268 adda.w #$10,a7 */
    r->a[7] += 4u;                              /* 0x0E926C rts */
    return 0;
}

/* ROM 0x0F545C: fill 0x1000 words of 0x61E000 from 0x0F5480 (stride 2). */
static int sub_0F545C(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000F5480u);               /* 0x0F545C pea.l $f5480(pc) */
    push_long(m, r, 0x0061E000u);               /* 0x0F5460 pea.l $61e000.l */
    push_word(m, r, 0x1000u);                   /* 0x0F5466 move.w #$1000,-(a7) */
    push_long(m, r, 0x00020002u);               /* 0x0F546A move.l #$20002,-(a7) */
    push_word(m, r, 2u);                        /* 0x0F5470 move.w #$2,-(a7) */
    if (line_a_a01b(m, r, 0x000F5478u) < 0)     /* 0x0F5474 dc.w $a01b */
        return -1;
    r->a[7] += 0x10u;                           /* 0x0F5478 adda.w #$10,a7 */
    r->a[7] += 4u;                              /* 0x0F547C rts */
    return 0;
}

/* ROM 0x0EDE84: copy 0x2000 longs from ROM 0x0F505A to the palette at 0x440000
 * (the bsr at 0x0EDE84 only calls the copy loop at 0x0EDE8A). */
static int sub_0EDE84(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x000F505Au, a1 = 0x00440000u; /* 0x0EDE8A / 0x0EDE90 */
    uint16_t d0 = 0x1FFFu;                       /* 0x0EDE96 move.w #$1fff,d0 */
    uint32_t d1 = 0u;

    for (;;) {
        d1 = rd32(m, a0);                        /* 0x0EDE9A move.l (a0)+,d1 */
        a0 += 4u;
        wr32(m, a1, d1);                         /* 0x0EDE9C move.l d1,(a1)+ */
        a1 += 4u;
        d0 = (uint16_t)(d0 - 1u);                /* 0x0EDE9E dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x0EDE88 rts */
    return 0;
}

/* ROM 0x0EDB76: clear the scroll state and set the mode-dependent video
 * register values (copied from bb_0E90D2.c, the else path is 0x0EDBF8). */
static int sub_0EDB76(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    wr32(m, a5 - 0x7D74u, 0u);                   /* 0x0EDB76 */
    wr32(m, a5 - 0x7D60u, 0u);                   /* 0x0EDB7A */
    wr32(m, a5 - 0x7D84u, 0u);                   /* 0x0EDB7E */
    wr32(m, a5 - 0x7D70u, 0u);                   /* 0x0EDB82 */
    wr32(m, a5 - 0x7D80u, 0u);                   /* 0x0EDB86 */
    wr32(m, a5 - 0x7D6Cu, 0u);                   /* 0x0EDB8A */
    wr32(m, a5 - 0x7D7Cu, 0u);                   /* 0x0EDB8E */
    wr32(m, a5 - 0x7D68u, 0u);                   /* 0x0EDB92 */
    wr32(m, a5 - 0x7D78u, 0u);                   /* 0x0EDB96 */
    wr32(m, a5 - 0x7D64u, 0u);                   /* 0x0EDB9A */

    if (rd16(m, a5 - 0x8000u) == 0u) {           /* 0x0EDB9E-0x0EDBA2 */
        wr16(m, 0x660018u, 0x0029u);             /* 0x0EDBA6 */
        wr16(m, 0x66001Au, 0x001Fu);             /* 0x0EDBAE */
        wr16(m, 0x660000u, 0xF600u);             /* 0x0EDBB6 */
        wr16(m, 0x660008u, 0xFF80u);             /* 0x0EDBBE */
        wr16(m, 0x660002u, 0xF700u);             /* 0x0EDBC6 */
        wr16(m, 0x66000Au, 0xFF80u);             /* 0x0EDBCE */
        wr16(m, 0x660004u, 0xF800u);             /* 0x0EDBD6 */
        wr16(m, 0x66000Cu, 0xFF80u);             /* 0x0EDBDE */
        wr16(m, 0x660006u, 0xF900u);             /* 0x0EDBE6 */
        wr16(m, 0x66000Eu, 0xFF80u);             /* 0x0EDBEE */
    } else {
        wr16(m, 0x660018u, 0x009Eu);             /* 0x0EDBF8 */
        wr16(m, 0x66001Au, 0x0101u);             /* 0x0EDC00 */
        wr16(m, 0x660000u, 0x5A00u);             /* 0x0EDC08 */
        wr16(m, 0x660008u, 0x7080u);             /* 0x0EDC10 */
        wr16(m, 0x660002u, 0x5900u);             /* 0x0EDC18 */
        wr16(m, 0x66000Au, 0x7080u);             /* 0x0EDC20 */
        wr16(m, 0x660004u, 0x5800u);             /* 0x0EDC28 */
        wr16(m, 0x66000Cu, 0x7080u);             /* 0x0EDC30 */
        wr16(m, 0x660006u, 0x5700u);             /* 0x0EDC38 */
        wr16(m, 0x66000Eu, 0x7080u);             /* 0x0EDC40 */
    }
    r->a[7] += 4u;                               /* 0x0EDBF6 / 0x0EDC48 rts */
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
        if (line_a_a039(m, r, 0x000EE25Cu) < 0)  /* 0x0EE258 dc.w $a039 */
            return -1;
        r->a[7] += 8u;                           /* 0x0EE25C addq.l #8,a7 */

        push_word(m, r, d1);                     /* 0x0EE25E move.w d1,-(a7) */
        push_word(m, r, d2);                     /* 0x0EE260 move.w d2,-(a7) */
        push_word(m, r, 0x0001u);                /* 0x0EE262 */
        push_word(m, r, 0x00DFu);                /* 0x0EE266 */
        if (line_a_a039(m, r, 0x000EE26Eu) < 0)  /* 0x0EE26A dc.w $a039 */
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
    if (line_a_a03a(m, r, 0x000EE27Cu) < 0)      /* 0x0EE278 dc.w $a03a */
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

/* ROM 0x0EF20A: copy 12 longs from ROM 0x0EF246 (0x0EF276 when flipped) to
 * both 0x600000 and 0x608000. */
static int sub_0EF20A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = (rd16(m, r->a[5] - 0x8000u) == 0u) ? 0x000EF246u : 0x000EF276u;
    uint32_t a1 = 0x00600000u, a2 = 0x00608000u;
    uint16_t d0 = 0x000Bu;                       /* 0x0EF224 moveq #$b,d0 */

    do {
        wr32(m, a1, rd32(m, a0));                /* 0x0EF226 move.l (a0),(a1)+ */
        a1 += 4u;
        wr32(m, a2, rd32(m, a0));                /* 0x0EF228 move.l (a0)+,(a2)+ */
        a0 += 4u;
        a2 += 4u;
        d0 = (uint16_t)(d0 - 1u);                /* 0x0EF22A dbra d0 */
    } while (d0 != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] += 4u;                               /* 0x0EF22E rts */
    return 0;
}

/* ROM 0x0EF1DC: load the 16-byte block at 0x0EF2A6 into d1-d4 and write it
 * 0x2E times to 0x600030 and 0x608030. */
static int sub_0EF1DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = 0x00600030u;                   /* 0x0EF1DC lea.l $600030.l,a0 */
    uint32_t a1 = 0x00608030u;                   /* 0x0EF1E2 lea.l $608030.l,a1 */
    uint32_t d1, d2, d3, d4;
    uint16_t d0 = 0x002Du;

    d1 = rd32(m, 0x000EF2A6u);                   /* 0x0EF1E8 movem.l $ef2a6(pc),d1-d4 */
    d2 = rd32(m, 0x000EF2AAu);
    d3 = rd32(m, 0x000EF2AEu);
    d4 = rd32(m, 0x000EF2B2u);
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    /* 0x0EF1EE nop */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x002Du; /* 0x0EF1F0 move.w #$2d,d0 */
    do {
        wr32(m, a0 + 0u, d1);                    /* 0x0EF1F4 movem.l d1-d4,(a0) */
        wr32(m, a0 + 4u, d2);
        wr32(m, a0 + 8u, d3);
        wr32(m, a0 + 12u, d4);
        wr32(m, a1 + 0u, d1);                    /* 0x0EF1F8 movem.l d1-d4,(a1) */
        wr32(m, a1 + 4u, d2);
        wr32(m, a1 + 8u, d3);
        wr32(m, a1 + 12u, d4);
        a0 += 0x10u;                             /* 0x0EF1FC adda.w #$10,a0 */
        a1 += 0x10u;                             /* 0x0EF200 adda.w #$10,a1 */
        d0 = (uint16_t)(d0 - 1u);                /* 0x0EF204 dbra d0 */
    } while (d0 != 0xFFFFu);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] += 4u;                               /* 0x0EF208 rts */
    return 0;
}

/* ROM 0x0EF19E: clear sprite RAM 0x600000-0x60FFFF, install the sprite tables
 * (0x0EF20A, Bb_0EF230, 0x0EF1DC), publish the sprite control word at
 * 0x60002A/0x60802A and the two 0x00603420/0x0060B420 scroll descriptors. */
static int sub_0EF19E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x00600000u;                   /* 0x0EF19E lea.l $600000.l,a0 */
    uint16_t d0 = 0x7FFFu;                       /* 0x0EF1A4 move.w #$7fff,d0 */

    for (;;) {
        wr16(m, a0, 0u);                         /* 0x0EF1A8 clr.w (a0)+ */
        a0 += 2u;
        d0 = (uint16_t)(d0 - 1u);                /* 0x0EF1AA dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;

    push_long(m, r, 0x000EF1B2u);                /* 0x0EF1AE bsr.w $ef20a */
    if (sub_0EF20A(m, r) < 0)
        return -1;
    push_long(m, r, 0x000EF1B6u);                /* 0x0EF1B2 bsr.w $ef230 */
    if (Bb_0EF230(m, r) < 0)
        return -1;
    push_long(m, r, 0x000EF1BAu);                /* 0x0EF1B6 bsr.w $ef1dc */
    if (sub_0EF1DC(m, r) < 0)
        return -1;

    wr16(m, 0x0060002Au, rd16(m, a5 - 0x7388u)); /* 0x0EF1BA move.w -$7388(a5),$60002a */
    wr16(m, 0x0060802Au, rd16(m, a5 - 0x7388u)); /* 0x0EF1C2 move.w -$7388(a5),$60802a */
    wr32(m, a5 - 0x7390u, 0x00603420u);          /* 0x0EF1CA move.l #$603420,-$7390(a5) */
    wr32(m, a5 - 0x738Cu, 0x0060B420u);          /* 0x0EF1D2 move.l #$60b420,-$738c(a5) */
    r->a[7] += 4u;                               /* 0x0EF1DA rts */
    return 0;
}

int Bb_0E9224(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E9228u);                /* 0x0E9224 bsr.w $e90ee */
    if (sub_0E90EE(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E922Eu);                /* 0x0E9228 jsr $ede84.l */
    if (sub_0EDE84(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E9234u);                /* 0x0E922E jsr $f545c.l */
    if (sub_0F545C(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E923Au);                /* 0x0E9234 jsr $edb76.l */
    if (sub_0EDB76(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E9240u);                /* 0x0E923A jsr $ee224.l */
    if (sub_0EE224(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E9246u);                /* 0x0E9240 jsr $ef19e.l */
    if (sub_0EF19E(m, r) < 0)
        return -1;
    push_long(m, r, 0x000E924Au);                /* 0x0E9246 bsr.w $e924c */
    if (sub_0E924C(m, r) < 0)
        return -1;
    r->a[7] += 4u;                               /* 0x0E924A rts */
    return 0;
}
