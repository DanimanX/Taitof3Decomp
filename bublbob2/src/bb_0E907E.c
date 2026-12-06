/* ROM 0x0E907E: clear the text plane at 0x620000 and lay down the eight
 * 0x200-word attribute rows that follow it.
 *
 *   0E907E  pea.l $e926e(pc) ; pea.l $620000.l ; move.w #$800,-(a7)
 *   0E908C  move.l #$20000,-(a7) ; move.w #$2,-(a7)
 *   0E9096  dc.w $a01b                       (Line-A 0xA01B -> 0x0ED962 copy)
 *   0E909A  adda.w #$10,a7
 *   0E909E  jsr $ee224.l                     (row/line attribute builder)
 *   0E90A4  rts
 *
 * The 0xA01B frame reads width 2 (A6+0xC), destination step 2 (A6+0xE, the
 * high word of the 0x00020000 long), source step 0 (A6+0x10), count 0x800
 * (A6+0x12), source 0x0E926E (A6+0x18), destination 0x620000 (A6+0x14).
 *
 * Fixed (stack check): every Line-A frame stacks SR 0x2700 (supervisor, IPL
 * mask 7, CCR 0); the old code copied r->sr, which the harness seeds with 0. */
#include "bb_auto.h"

/* ROM 0x0EA2BC: the 68020 Line-A frame and its handler dispatch (see
 * bb_0004BA.c). */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2700u);             /* SR: S=1, IPL=7, CCR 0 */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    /* 0x0EA2C4-0x0EA2CC: the dispatcher reads the opcode at the stacked PC and
     * stores stacked PC + 4 back, so the rte resumes after the trap's nop. */
    wr32(m, frame + 6u, opc_pc + 4u);
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

/* ROM 0x0EE0DC: Line-A 0xA03A handler. Walk the (column, row, value) word
 * triples at A6+0xC and stamp 224 line-RAM columns of `value` at the cell the
 * 0xA038 address (0x0EE180) computes; a triple whose first word is negative
 * ends the list. */
static int sub_0EE0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t frame = r->a[6];
    uint32_t a1, a0;
    uint16_t d1, d2;
    int32_t step;

    r->a[7] -= 12u;                             /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    wr32(m, r->a[7] + 8u, r->a[1]);
    a1 = rd32(m, frame + 0x0Cu);                /* 0x0EE0E0 movea.l $c(a6),a1 */
    for (;;) {
        r->d[0] = 0u;                           /* 0x0EE0E4 clr.l d0 */
        r->d[0] = set_word(r->d[0], rd16(m, a1)); /* 0x0EE0E6 move.w (a1)+,d0 */
        a1 += 2u;
        if (r->d[0] & 0x8000u) {                /* 0x0EE0E8 bmi 0x0EE116 */
            r->a[1] = a1;
            r->d[1] = rd32(m, r->a[7] + 0u);    /* 0x0EE116 movem.l (a7)+ */
            r->d[2] = rd32(m, r->a[7] + 4u);
            r->a[1] = rd32(m, r->a[7] + 8u);
            r->a[7] += 12u;
            r->a[7] += 4u;                      /* 0x0EE11A rts */
            return 0;
        }
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] << 8) & 0xFFFFu)); /* 0x0EE0EA lsl.w #8 */
        r->d[0] = set_word(r->d[0], (uint16_t)((r->d[0] | rd16(m, a1)) & 0xFFFFu)); /* 0x0EE0EC */
        a1 += 2u;
        d1 = rd16(m, a1);                       /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;
        r->d[1] = set_word(r->d[1], d1);
        r->a[1] = a1;
        push_long(m, r, r->d[0]);               /* 0x0EE0F0 move.l d0,-(a7) */
        if (line_a(m, r, 0x000EE0F2u, 0xA038u, Bb_0EE180) < 0) /* 0x0EE0F2 */
            return -1;
        r->a[7] += 4u;                          /* 0x0EE0F6 addq.l #$4,a7 */
        r->a[0] = r->d[0];                      /* 0x0EE0F8 movea.l d0,a0 */
        r->d[0] = 2u;                           /* 0x0EE0FA moveq #$2,d0 */
        step = 2;
        if (rd16(m, a5 - 0x8000u) != 0u) {      /* 0x0EE0FC tst.w ; 0x0EE100 beq */
            r->d[0] = set_word(r->d[0], (uint16_t)-2); /* 0x0EE102 neg.w d0 */
            step = -2;
        }
        d2 = 0x00DFu;                           /* 0x0EE104 move.w #$df,d2 */
        a0 = r->a[0];
        do {
            wr16(m, a0, d1);                    /* 0x0EE108 move.w d1,(a0) */
            wr16(m, a0 + 0x800u, d1);           /* 0x0EE10A move.w d1,$800(a0) */
            a0 += (uint32_t)step;               /* 0x0EE10E adda.w d0,a0 */
            d2 = (uint16_t)(d2 - 1u);           /* 0x0EE110 dbra d2 */
        } while (d2 != 0xFFFFu);
        r->a[0] = a0;
        r->d[2] = set_word(r->d[2], d2);
        r->a[1] = a1;
        /* 0x0EE114 bra 0x0EE0E4 */
    }
}

/* ROM 0x0EE224: build the eight 0x200-word attribute rows at 0x620000 (the
 * pattern word comes from the 0x0EE170 section table OR'ed with the table
 * byte pair at 0x0EE298) and fill line RAM through Line-A 0xA039
 * (0x0EE11C) before stamping the 0x0EE2B8 triple list through 0xA03A. */
static int sub_0EE224(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = 0x000EE298u;                  /* 0x0EE224 lea $ee298(pc),a0 */
    uint32_t a1 = 0x00620000u;                  /* 0x0EE228 lea $620000.l,a1 */
    uint16_t d1, d2, d3, d4, count;

    r->d[0] = 0x00000007u;                      /* 0x0EE22E moveq #$7,d0 */
    count = 7u;
    for (;;) {
        d1 = rd16(m, a0);                       /* 0x0EE230 move.w (a0)+,d1 */
        a0 += 2u;
        d2 = rd16(m, a0);                       /* 0x0EE232 move.w (a0)+,d2 */
        a0 += 2u;
        r->d[1] = set_word(r->d[1], d1);
        r->d[2] = set_word(r->d[2], d2);
        d3 = rd16(m, 0x000EE170u + (uint32_t)(uint16_t)d1 * 2u); /* 0x0EE234 */
        d3 = (uint16_t)(d3 | d2);               /* 0x0EE23A or.w d2,d3 */
        d3 = (uint16_t)(d3 | 0x000Fu);          /* 0x0EE23C ori.w #$f,d3 */
        r->d[3] = set_word(r->d[3], d3);
        d4 = 0x00FFu;                           /* 0x0EE240 move.w #$ff,d4 */
        r->d[4] = set_word(r->d[4], d4);
        do {
            wr16(m, a1, d3);                    /* 0x0EE244 move.w d3,(a1)+ */
            a1 += 2u;
            d4 = (uint16_t)(d4 - 1u);           /* 0x0EE246 dbra d4 */
        } while (d4 != 0xFFFFu);
        r->a[1] = a1;
        r->d[4] = set_word(r->d[4], d4);

        push_word(m, r, d1);                    /* 0x0EE24A move.w d1,-(a7) */
        push_word(m, r, 0x000Fu);               /* 0x0EE24C */
        push_word(m, r, 0x0000u);               /* 0x0EE250 */
        push_word(m, r, 0x0001u);               /* 0x0EE254 */
        if (line_a(m, r, 0x000EE258u, 0xA039u, Bb_0EE11C) < 0) /* 0x0EE258 */
            return -1;
        r->a[7] += 8u;                          /* 0x0EE25C addq.l #$8,a7 */

        push_word(m, r, d1);                    /* 0x0EE25E move.w d1,-(a7) */
        push_word(m, r, d2);                    /* 0x0EE260 move.w d2,-(a7) */
        push_word(m, r, 0x0001u);               /* 0x0EE262 */
        push_word(m, r, 0x00DFu);               /* 0x0EE266 */
        if (line_a(m, r, 0x000EE26Au, 0xA039u, Bb_0EE11C) < 0) /* 0x0EE26A */
            return -1;
        r->a[7] += 8u;                          /* 0x0EE26E addq.l #$8,a7 */

        count = (uint16_t)(count - 1u);         /* 0x0EE270 dbra d0 */
        if (count == 0xFFFFu)
            break;
    }
    r->d[0] = set_word(r->d[0], count);
    r->a[0] = a0;
    r->a[1] = a1;

    push_long(m, r, 0x000EE2B8u);               /* 0x0EE274 pea.l $ee2b8(pc) */
    if (line_a(m, r, 0x000EE278u, 0xA03Au, sub_0EE0DC) < 0) /* 0x0EE278 */
        return -1;
    r->a[7] += 4u;                              /* 0x0EE27C addq.l #$4,a7 */

    if (rd16(m, a5 - 0x8000u) != 0u) {          /* 0x0EE27E tst.w ; bne 0x0EE28E */
        wr16(m, 0x006261C2u, 0x0800u);          /* 0x0EE28E */
        r->a[7] += 4u;                          /* 0x0EE296 rts */
        return 0;
    }
    wr16(m, 0x00626000u, 0x0800u);              /* 0x0EE284 */
    r->a[7] += 4u;                              /* 0x0EE28C rts */
    return 0;
}

int Bb_0E907E(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x000E926Eu);               /* 0x0E907E pea.l $e926e(pc) */
    push_long(m, r, 0x00620000u);               /* 0x0E9082 pea.l $620000.l */
    push_word(m, r, 0x0800u);                   /* 0x0E9088 move.w #$800,-(a7) */
    push_long(m, r, 0x00020000u);               /* 0x0E908C move.l #$20000,-(a7) */
    push_word(m, r, 0x0002u);                   /* 0x0E9092 move.w #$2,-(a7) */
    if (line_a(m, r, 0x000E9096u, 0xA01Bu, Bb_0ED962) < 0) /* 0x0E9096 dc.w $a01b */
        return -1;
    r->a[7] += 16u;                             /* 0x0E909A adda.w #$10,a7 */

    push_long(m, r, 0x000E90A4u);               /* 0x0E909E jsr $ee224.l */
    if (sub_0EE224(m, r) < 0)
        return -1;

    r->a[7] += 4u;                              /* 0x0E90A4 rts */
    return 0;
}
