/* ROM 0x0EE25C: tail of the line-RAM rebuild loop 0x0EE224-0x0EE296 after the
 * first Line-A 0xA039: drop the two words pushed for it, fill the section's
 * column (count 0xDF, start line 1, value D2, section D1) through Line-A
 * 0xA039, drop those words too, and when D0 runs out paint the 4x4 tile grid
 * descriptor at 0x0EE2B8 with Line-A 0xA03A and store the section flag 0x0800
 * in 0x626000 (0x6261C2 on a flipped screen) before returning.
 * Fixed: Line-A frame SR is the supervisor value (0x2000). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (see bb_0004BA.c). */
static void line_a_frame(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc, uint32_t *frame)
{
    uint32_t sv_a6 = r->a[6];

    r->a[7] -= 8u;                             /* 0x0EA2BC exception frame */
    /* The CPU pushes its supervisor SR (S set, no CCR bit left by the
     * preceding instruction); the stacked PC is the module address of the
     * Line-A word, and the dispatcher skips opcode + extension word. */
    wr16(m, r->a[7] + 0u, 0x2000u);          /* CCR is clear at the trap */
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                    /* 0x0EA2BC link.w a6,#0 */
    *frame = r->a[7];
    r->a[6] = *frame;
    r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    push_long(m, r, 0x000EA2DAu);              /* 0x0EA2D4 jsr */
}

static void line_a_done(const f3mem_t *m, f3regs_t *r, uint32_t frame)
{
    r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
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

/* ROM 0x0EE0DC: Line-A 0xA03A handler (model copied from bb_0E9224.c). Iterate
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

int Bb_0EE25C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    r->a[7] += 8u;                             /* 0x0EE25C addq.l #8,a7 */
    push_word(m, r, (uint16_t)r->d[1]);        /* 0x0EE25E move.w d1,-(a7) */
    push_word(m, r, (uint16_t)r->d[2]);        /* 0x0EE260 move.w d2,-(a7) */
    push_word(m, r, 1u);                       /* 0x0EE262 move.w #$1,-(a7) */
    push_word(m, r, 0x00DFu);                  /* 0x0EE266 move.w #$df,-(a7) */
    if (line_a_a039(m, r, 0x000EE26Eu) < 0)    /* 0x0EE26A dc.w $a039 */
        return -1;
    r->a[7] += 8u;                             /* 0x0EE26E addq.l #8,a7 */

    d0 = (uint16_t)((uint16_t)r->d[0] - 1u);   /* 0x0EE270 dbra d0,$ee230 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (d0 != 0xFFFFu) {
        /* back into the loop body at 0x0EE230 (inside 0x0EE224, which is not
         * translated here): no capture reaches this path. */
        return -1;
    }

    push_long(m, r, 0x000EE2B8u);              /* 0x0EE274 pea.l $ee2b8(pc) */
    if (line_a_a03a(m, r, 0x000EE27Cu) < 0)    /* 0x0EE278 dc.w $a03a */
        return -1;
    r->a[7] += 4u;                             /* 0x0EE27C addq.l #4,a7 */

    if (rd16(m, a5 - 0x8000u) == 0u) {         /* 0x0EE27E tst.w -$8000(a5) ; bne */
        wr16(m, 0x00626000u, 0x0800u);         /* 0x0EE284 move.w #$800,$626000.l */
    } else {
        wr16(m, 0x006261C2u, 0x0800u);         /* 0x0EE28E move.w #$800,$6261c2.l */
    }
    r->a[7] += 4u;                             /* 0x0EE28C / 0x0EE296 rts */
    return 0;
}
