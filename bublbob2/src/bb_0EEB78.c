/* ROM 0x0EEB78: Line-A 0xA00A handler. Walk the block script whose record the
 * caller passed at A6+0xC (word row count-1, word outer count-1, word start
 * column, word row offset, long data block, then one word parameter per row)
 * and blit every row through Line-A 0xA009 (0x0EEA78). The running column D2
 * advances by the block's word 0 after each row and by its word 1 after a
 * whole row group, +1 each time.
 *
 *   0EEB78  movem.l d1-d7/a1,-(a7)
 *   0EEB7C  movea.l $c(a6),a0 ; move.w (a0)+,d0 ; (a0)+,d1 ; (a0)+,d2 ; (a0)+,d3
 *   0EEB88  move.w d0,d7 ; move.w d2,d6
 *   0EEB8C  movea.l (a0)+,a1 ; move.w d2,-(a7) ; move.w d3,-(a7)
 *   0EEB92  move.w (a0)+,-(a7) ; pea.l (a1) ; dc.w $a009 ; nop
 *   0EEB9A  adda.w #$a,a7 ; add.w (a1),d2 ; addq.w #$1,d2 ; dbra d0,0EEB8C
 *   0EEBA6  add.w $2(a1),d2 ; addq.w #$1,d2 ; move.w d7,d0 ; move.w d6,d2
 *   0EEBB0  dbra d1,0EEB8C
 *   0EEBB4  movem.l (a7)+,d1-d7/a1 ; rts
 *
 * Fixed (full-register check): the movem.l d1-d7/a1 pushes eight longs (32
 * bytes), not 28: D7 and A1 were saved to the same frame slot, so D7 came back
 * with A1's entry value (0x0040822A instead of 0x0000FFFF).
 * Fixed: the Line-A frame now carries the capture's supervisor SR (the injected
 * call runs without the noirq mask: S=1, IPM 0, CCR Z), the dispatcher hands
 * A0 = the stacked PC to the handler, and this routine keeps r->d[0..3] and
 * r->a[0]/r->a[1] in step with its locals so the frame saves are the ROM's. */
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
    wr16(m, r->a[7] + 0u, 0x2004u);             /* the CPU's SR at the trap */
    wr32(m, r->a[7] + 2u, opc_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 */
    r->a[0] = opc_pc + 4u;                      /* 0x0EA2C4-0x0EA2CC stacked PC */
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

int Bb_0EEB78(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a6 = r->a[6];
    const uint32_t sp = r->a[7];
    const uint32_t frame = sp - 32u;
    uint32_t a0, a1;
    uint16_t d0, d1, d2, d3;
    unsigned i;

    /* 0x0EEB78 movem.l d1-d7/a1,-(a7) */
    r->a[7] = frame;
    for (i = 1u; i <= 7u; ++i)
        wr32(m, frame + 4u * (i - 1u), r->d[i]);
    wr32(m, frame + 28u, r->a[1]);

    a0 = rd32(m, a6 + 0x0Cu);                   /* 0x0EEB7C movea.l $c(a6),a0 */
    d0 = rd16(m, a0);                           /* 0x0EEB80 move.w (a0)+,d0 */
    a0 += 2u;
    d1 = rd16(m, a0);                           /* 0x0EEB82 move.w (a0)+,d1 */
    a0 += 2u;
    d2 = rd16(m, a0);                           /* 0x0EEB84 move.w (a0)+,d2 */
    a0 += 2u;
    d3 = rd16(m, a0);                           /* 0x0EEB86 move.w (a0)+,d3 */
    a0 += 2u;
    r->d[7] = set_word(r->d[7], d0);            /* 0x0EEB88 move.w d0,d7 */
    r->d[6] = set_word(r->d[6], d2);            /* 0x0EEB8A move.w d2,d6 */

    for (;;) {
        a1 = rd32(m, a0);                       /* 0x0EEB8C movea.l (a0)+,a1 */
        a0 += 4u;
        r->d[0] = set_word(r->d[0], d0);        /* the dispatcher saves D0 */
        r->d[1] = set_word(r->d[1], d1);        /* 0x0EEA78 saves D1-D4/A1 */
        r->d[2] = set_word(r->d[2], d2);
        r->d[3] = set_word(r->d[3], d3);
        r->a[1] = a1;
        push_word(m, r, d2);                    /* 0x0EEB8E move.w d2,-(a7) */
        push_word(m, r, d3);                    /* 0x0EEB90 move.w d3,-(a7) */
        push_word(m, r, rd16(m, a0));           /* 0x0EEB92 move.w (a0)+,-(a7) */
        a0 += 2u;
        push_long(m, r, a1);                    /* 0x0EEB94 pea.l (a1) */
        r->a[0] = a0;                           /* the record cursor */
        if (line_a(m, r, 0x000EEB96u, 0xA009u, Bb_0EEA78) < 0) /* 0x0EEB96 */
            return -1;
        r->a[7] += 10u;                         /* 0x0EEB9A adda.w #$a,a7 */

        d2 = (uint16_t)(d2 + rd16(m, a1));      /* 0x0EEB9E add.w (a1),d2 */
        d2 = (uint16_t)(d2 + 1u);               /* 0x0EEBA0 addq.w #$1,d2 */
        r->d[2] = set_word(r->d[2], d2);
        d0 = (uint16_t)(d0 - 1u);               /* 0x0EEBA2 dbra d0 */
        if (d0 != 0xFFFFu) {
            r->d[0] = set_word(r->d[0], d0);
            continue;
        }
        r->d[0] = set_word(r->d[0], d0);

        d2 = (uint16_t)(d2 + rd16(m, a1 + 2u)); /* 0x0EEBA6 add.w $2(a1),d2 */
        d2 = (uint16_t)(d2 + 1u);               /* 0x0EEBAA addq.w #$1,d2 */
        d0 = (uint16_t)r->d[7];                 /* 0x0EEBAC move.w d7,d0 */
        d2 = (uint16_t)r->d[6];                 /* 0x0EEBAE move.w d6,d2 */
        r->d[0] = set_word(r->d[0], d0);
        r->d[2] = set_word(r->d[2], d2);
        d1 = (uint16_t)(d1 - 1u);               /* 0x0EEBB0 dbra d1 */
        r->d[1] = set_word(r->d[1], d1);
        if (d1 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;

    /* 0x0EEBB4 movem.l (a7)+,d1-d7/a1 */
    for (i = 1u; i <= 7u; ++i)
        r->d[i] = rd32(m, frame + 4u * (i - 1u));
    r->a[1] = rd32(m, frame + 28u);
    r->a[7] = sp + 4u;                          /* 0x0EEBB8 rts */
    return 0;
}
