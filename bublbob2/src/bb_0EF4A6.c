/* ROM 0x0EF4A6: continuation inside the LineFx row blit after its first
 * Line-A 0xA050 0x20-byte heap block: build the (record index, key) queue
 * of the active 0x10-byte records at A5-0x789C, sort it with 0x0EEFC4, take
 * the 0x80-byte snapshot block, copy the rows back in sorted order, free
 * both blocks (0xA051) and publish the record holding the 0x5555 marker at
 * A6-8. Entry is a fall-through continuation: the pushed 0x20 word is the
 * first stack item, the caller's movem frame sits at SP+4.
 * Fixed: the $a0xx frames store opcode + 4 and the supervisor SR 0x2700, the
 * handler is entered with A0 = the stacked PC / D0 = opcode & 0x7F, and
 * 0x0EEFC4 now pushes its link/movem/work stack on the real stack. */
#include "bb_auto.h"

/* ROM 0x0EEFC4: non-recursive quicksort of the 4-byte records in
 * [start, end) by their low word (the key), driven by a work stack on the
 * 68020 stack itself: link.w a6, movem.l d0-d7/a0-a4 (52 bytes), clr.l -(a7)
 * and one 8-byte pair per pending range.  The movem restores every
 * data/address register it touches. */
static void h_0EEFC4(const f3mem_t *m, f3regs_t *r, uint32_t start, uint32_t end)
{
    const uint32_t mask = 0xFCu, threshold = 0x3Cu;  /* 0x0EEFD4 / 0x0EEFD6 */
    uint32_t a6, a0, a3, a1, a2, a4, d0, d1, d5;
    int done = 0;
    unsigned i;

    /* 0x0EEFC4 link.w a6,#0 ; 0x0EEFC8 movem.l d0-d7/a0-a4,-(a7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[6]);
    a6 = r->a[7];
    r->a[6] = a6;
    r->a[7] -= 52u;
    for (i = 0u; i < 8u; ++i)
        wr32(m, r->a[7] + 4u * i, r->d[i]);
    for (i = 0u; i < 5u; ++i)
        wr32(m, r->a[7] + 32u + 4u * i, r->a[i]);

    a3 = end;                                        /* 0x0EEFCC movea.l $8(a6),a3 */
    a0 = start;                                      /* 0x0EEFD0 movea.l $c(a6),a0 */
    push_long(m, r, 0u);                             /* 0x0EEFD8 clr.l -(a7) */

    while (!done) {
        d0 = a3 - a0;                                /* 0x0EEFE0 move.l a3,d0 ; sub.l a0,d0 */
        if (d0 < threshold) {                        /* 0x0EEFE4 cmp.l d3,d0 ; bcs $ef024 */
            /* insertion sort of the short range (0x0EF024-0x0EF044) */
            a2 = a3 - 4u;                            /* 0x0EF024 lea -$4(a3),a2 */
            for (;;) {                               /* 0x0EF03E movea.l a2,a1 */
                a1 = a2;
                a2 -= 4u;                            /* 0x0EF040 move.l -(a2),d0 */
                d0 = rd32(m, a2);
                if (a2 < a0)                         /* 0x0EF042 cmpa.l a0,a2 ; bcc $ef02a */
                    break;
                for (;;) {                           /* 0x0EF02A move.l (a1)+,d1 */
                    d1 = rd32(m, a1);
                    a1 += 4u;
                    if ((int16_t)d0 <= (int16_t)(uint16_t)d1) /* 0x0EF02C cmp.w d1,d0 ; ble */
                        break;
                    wr32(m, a1 - 8u, d1);            /* 0x0EF030 move.l d1,-$8(a1) */
                    if (a1 >= a3) {                  /* 0x0EF034 cmpa.l a3,a1 ; bcs $ef02a */
                        a1 += 4u;                    /* 0x0EF038 addq.l #$4,a1 */
                        break;
                    }
                }
                wr32(m, a1 - 8u, d0);                /* 0x0EF03A move.l d0,-$8(a1) */
            }
        } else {
            d0 >>= 1;                                /* 0x0EEFE8 lsr.l #$1,d0 */
            d0 &= mask;                              /* 0x0EEFEA and.l d2,d0 */
            a4 = a0 + d0;                            /* 0x0EEFEC lea (a0,d0.l),a4 */
            d0 = rd32(m, a4);                        /* 0x0EEFF0 move.l (a4),d0 pivot */
            a1 = a0;                                 /* 0x0EEFF2 movea.l a0,a1 */
            a2 = a3;                                 /* 0x0EEFF4 movea.l a3,a2 */
            for (;;) {
                /* 0x0EEFFE move.l (a1)+,d5 ; cmp.w d5,d0 ; bgt */
                do {
                    d5 = rd32(m, a1);
                    a1 += 4u;
                } while ((int16_t)d0 > (int16_t)(uint16_t)d5);
                /* 0x0EF004 move.l -(a2),d5 ; cmp.w d5,d0 ; blt */
                do {
                    a2 -= 4u;
                    d5 = rd32(m, a2);
                } while ((int16_t)d0 < (int16_t)(uint16_t)d5);
                if (a2 < a1)                         /* 0x0EF00A cmpa.l a1,a2 ; bcc $eeff8 */
                    break;
                a1 -= 4u;                            /* 0x0EEFF8 move.l -(a1),d1 */
                d1 = rd32(m, a1);
                wr32(m, a1, rd32(m, a2));            /* 0x0EEFFA move.l (a2),(a1)+ */
                a1 += 4u;
                wr32(m, a2, d1);                     /* 0x0EEFFC move.l d1,(a2) */
            }
            a1 -= 4u;                                /* 0x0EF00E subq.l #$4,a1 */
            r->a[7] -= 8u;
            if (a1 >= a4) {                          /* 0x0EF010 cmpa.l a4,a1 ; bcc $ef01c */
                wr32(m, r->a[7] + 0u, a0);           /* 0x0EF01C movem.l a0-a1,-(a7) */
                wr32(m, r->a[7] + 4u, a1);
                a0 = a1;                             /* 0x0EF020 movea.l a1,a0 */
            } else {
                wr32(m, r->a[7] + 0u, a1);           /* 0x0EF014 movem.l a1/a3,-(a7) */
                wr32(m, r->a[7] + 4u, a3);
                a3 = a1;                             /* 0x0EF018 movea.l a1,a3 */
            }
        }
        /* 0x0EF046 move.l (a7)+,d0 ; bne $eefdc */
        d0 = rd32(m, r->a[7]);
        r->a[7] += 4u;
        if (d0 != 0u) {
            a0 = d0;                                 /* 0x0EEFDC movea.l d0,a0 */
            a3 = rd32(m, r->a[7]);                   /* 0x0EEFDE movea.l (a7)+,a3 */
            r->a[7] += 4u;
        } else {
            done = 1;
        }
    }

    /* 0x0EF04C movem.l (a7)+,d0-d7/a0-a4 ; 0x0EF050 unlk a6 ; 0x0EF052 rts */
    r->a[7] += 52u;
    r->a[6] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                   /* the bsr's return address */
}

static int sLineA(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t sr,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;

    r->a[7] -= 8u;                                   /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, sr);
    wr32(m, r->a[7] + 2u, opc_pc + 4u);              /* stacked PC = opcode + 4 */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                          /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                   /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = opc_pc + 4u;                           /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) |
              (uint16_t)(rd16(m, opc_pc) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x000EA2DAu);                    /* 0x0EA2D4 jsr handler */
    if (handler(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                        /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

int Bb_0EF4A6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t entry = r->a[7];
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint16_t d0w;

    r->a[7] += 4u;                                   /* 0x0EF4A6 addq.l #$4,a7 */
    r->d[2] = r->d[0];                               /* 0x0EF4A8 move.l d0,d2 */
    r->a[0] = r->d[0];                               /* 0x0EF4AA movea.l d0,a0 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0u;          /* 0x0EF4AC clr.w d1 */
    r->a[1] = a5 - 0x789Cu;                          /* 0x0EF4AE lea -$789c(a5),a1 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | 0u;          /* 0x0EF4B2 clr.w d6 */
    r->d[7] = 7u;                                    /* 0x0EF4B4 moveq #$7,d7 */
    do {
        if ((rd8(m, r->a[1]) & 0x80u) != 0u) {       /* 0x0EF4B6 btst.b #$7,(a1) ; beq $ef4c4 */
            wr16(m, r->a[0], (uint16_t)r->d[1]);     /* 0x0EF4BC move.w d1,(a0)+ */
            r->a[0] += 2u;
            wr16(m, r->a[0], rd16(m, r->a[1] + 6u)); /* 0x0EF4BE move.w $6(a1),(a0)+ */
            r->a[0] += 2u;
            r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] + 1u); /* 0x0EF4C2 */
        }
        r->a[1] += 0x10u;                            /* 0x0EF4C4 adda.w #$10,a1 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + 1u);     /* 0x0EF4C8 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u);     /* 0x0EF4CA dbra */
    } while ((uint16_t)r->d[7] != 0xFFFFu);

    push_long(m, r, r->d[0]);                        /* 0x0EF4CE move.l d0,-(a7) */
    push_long(m, r, r->a[0]);                        /* 0x0EF4D0 pea.l (a0) */
    push_long(m, r, 0x000EF4D6u);                    /* 0x0EF4D2 bsr.w $eefc4 */
    h_0EEFC4(m, r, r->d[0], r->a[0]);                /* 0x0EF4D2 bsr.w $eefc4 */
    r->a[7] += 8u;                                   /* 0x0EF4D6 addq.l #$8,a7 */
    r->a[1] = r->d[0];                               /* 0x0EF4D8 movea.l d0,a1 */

    push_long(m, r, 0x00000080u);                    /* 0x0EF4DA move.l #$80,-(a7) */
    /* 0x0EF4E0 dc.w $a050: Line-A 0x50 -> 0x0E93FC, 0x80-byte heap block */
    if (sLineA(m, r, 0x000EF4E0u, 0x2700u, Bb_0E93FC) < 0)
        return -1;
    r->a[7] += 4u;                                   /* 0x0EF4E4 addq.l #$4,a7 */
    r->d[3] = r->d[0];                               /* 0x0EF4E6 move.l d0,d3 */
    r->a[0] = r->d[0];                               /* 0x0EF4E8 movea.l d0,a0 */

    push_long(m, r, a5 - 0x789Cu);                   /* 0x0EF4EA pea.l -$789c(a5) */
    push_long(m, r, r->d[0]);                        /* 0x0EF4EE move.l d0,-(a7) */
    push_word(m, r, 0x0080u);                        /* 0x0EF4F0 move.w #$80,-(a7) */
    push_long(m, r, 0x00010001u);                    /* 0x0EF4F4 move.l #$10001,-(a7) */
    push_word(m, r, 0x0001u);                        /* 0x0EF4FA move.w #$1,-(a7) */
    /* 0x0EF4FE dc.w $a01b: Line-A 0x1B -> 0x0ED962, copy 0x80 bytes from
     * A5-0x789C into the second block (1-byte elements, step 1) */
    if (sLineA(m, r, 0x000EF4FEu, 0x2700u, Bb_0ED962) < 0)
        return -1;
    r->a[7] += 0x10u;                                /* 0x0EF502 adda.w #$10,a7 */

    r->a[2] = a5 - 0x789Cu;                          /* 0x0EF506 lea -$789c(a5),a2 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x0EF50A subq.w #1 */
    do {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[1]);   /* 0x0EF50C move.w (a1),d0 */
        r->a[1] += 4u;                                          /* 0x0EF50E addq.l #$4,a1 */
        r->d[0] = (uint16_t)r->d[0] * 0x10u;                    /* 0x0EF510 mulu.w #$10,d0 */
        r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x000Fu;             /* 0x0EF514 moveq #$f,d1 */
        do {
            d0w = (uint16_t)r->d[0];
            wr8(m, r->a[2], rd8(m, r->a[0] + (uint32_t)(int32_t)(int16_t)d0w)); /* 0x0EF516 */
            r->a[2] += 1u;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(d0w + 1u); /* 0x0EF51A addq.w #$1,d0 */
            r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] - 1u); /* 0x0EF51C */
        } while ((uint16_t)r->d[1] != 0xFFFFu);
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x0EF520 dbra */
    } while ((uint16_t)r->d[6] != 0xFFFFu);

    push_long(m, r, r->d[2]);                        /* 0x0EF524 move.l d2,-(a7) */
    /* 0x0EF526 dc.w $a051: Line-A 0x51 -> 0x0E94D4, free the queue block */
    if (sLineA(m, r, 0x000EF526u, 0x2700u, Bb_0E94D4) < 0)
        return -1;
    push_long(m, r, r->d[3]);                        /* 0x0EF52A move.l d3,-(a7) */
    /* 0x0EF52C dc.w $a051: Line-A 0x51 -> 0x0E94D4, free the snapshot block */
    if (sLineA(m, r, 0x000EF52Cu, 0x2700u, Bb_0E94D4) < 0)
        return -1;
    r->a[7] += 8u;                                   /* 0x0EF530 addq.l #$8,a7 */

    r->a[0] = a5 - 0x78ACu;                          /* 0x0EF532 lea -$78ac(a5),a0 */
    r->d[7] = 7u;                                    /* 0x0EF536 moveq #$7,d7 */
    for (;;) {
        r->a[0] += 0x10u;                            /* 0x0EF538 adda.w #$10,a0 */
        if (rd16(m, r->a[0] + 0x0Cu) == 0x5555u)     /* 0x0EF53C cmpi.w #$5555,$c(a0) ; dbeq */
            break;
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x0EF542 */
        if ((uint16_t)r->d[7] == 0xFFFFu)
            break;
    }
    wr16(m, r->a[0] + 0x0Cu, 0u);                    /* 0x0EF546 clr.w $c(a0) */
    wr32(m, a6 - 8u, r->a[0]);                       /* 0x0EF54A move.l a0,-$8(a6) */

    r->d[1] = rd32(m, entry + 4u);                                 /* 0x0EF54E movem.l (a7)+,d1-d3/d6-d7/a1-a2 */
    r->d[2] = rd32(m, entry + 8u);
    r->d[3] = rd32(m, entry + 12u);
    r->d[6] = rd32(m, entry + 16u);
    r->d[7] = rd32(m, entry + 20u);
    r->a[1] = rd32(m, entry + 24u);
    r->a[2] = rd32(m, entry + 28u);
    /* Fixed: the capture posts at 0x0EF552 before the rts runs (post SP =
     * entry + 0x20, the movem restore only), so no +4 for the return address. */
    r->a[7] = entry + 32u;                               /* 0x0EF552 rts */
    return 0;
}
