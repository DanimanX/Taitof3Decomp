/* ROM 0x00B902: second fragment of the same task body: drop the word the
 * Line-A 0xA042 of 0x00B8FA left on the stack, release frame task slot 6
 * through another Line-A 0xA042 (handler 0x0E975E: it marks slot 6 inactive
 * and releases the slots slot 6 owns through 0x0E9784), and fall into 0x00B90C,
 * where the capture's post state is taken.
 * Fixed (stack check): set r->a[0] = a5-0x7FE4 (0x0E9764) and Line-A 0EA2CC resume PC (0x0E977A/0x0E9798/0x00B90C), plus CCR on move.w -(a7). */
#include "bb_auto.h"

/* ROM 0x0E9784: for every task slot whose owner byte (slot+1) equals D0,
 * release it through Line-A 0xA042 (recursively). */
static int h_0E9784(const f3mem_t *m, f3regs_t *r, uint32_t a0);

/* ROM 0x0E975E: Line-A 0xA042 service (dispatched from 0x0EA2BC): release the
 * task slot A6+0xC when it is armed (bit 7 of A5-0x7FE4 + index*0x10). */
static int h_0E975E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6], sp0 = r->a[7], sv_d1 = r->d[1];
    uint16_t d0, d1;

    push_long(m, r, sv_d1);                            /* 0x0E975E move.l d1,-(a7) */
    d0 = rd16(m, a6 + 0x0Cu);                          /* 0x0E9760 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a5 - 0x7FE4u;                            /* 0x0E9764 lea.l -$7fe4(a5),a0 */
    d1 = (uint16_t)(d0 << 4);                          /* 0x0E9768-0x0E976A */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if ((rd8(m, r->a[0] + (uint32_t)d1) & 0x80u) != 0u) { /* 0x0E976C btst.b #$7,(a0,d1.w) */
        push_word(m, r, d0);                           /* 0x0E9774 */
        r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((d0 & 0x8000u) ? 8u : 0u) | (d0 == 0u ? 4u : 0u));
        {
            uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
            y = r->a[7];
            r->a[7] -= 8u;                             /* 0x0E9776 dc.w $a013 (0x0EA330 -> 0x0E96A2) */
            wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x0700u));
            wr32(m, r->a[7] + 2u, 0x0000E977Au);
            wr16(m, r->a[7] + 6u, 0x0028u);
            push_long(m, r, sv_a6);
            frame = r->a[7];
            r->a[6] = frame;
            r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, sv_a0);
            r->a[0] = 0x0000E977Au;                    /* 0x0EA2C4-0x0EA2CC */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0013u; /* 0x0EA2D0 andi.w #$7f */
            push_long(m, r, 0x0000EA2DAu);             /* 0x0EA2D4 jsr 0x0E96A2 */
            if (Bb_0E96A2(m, r) < 0)
                return -1;
            r->d[0] = rd32(m, frame - 8u);             /* 0x0EA2DC movem.l (a7)+,d0/a0 */
            r->a[0] = rd32(m, frame - 4u);
            r->a[6] = rd32(m, frame);                  /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
            r->a[7] = y + 2u;                          /* 0x0E977A addq.l #$2,a7 */
        }
        push_long(m, r, 0x0000E9780u);                 /* 0x0E977C bsr.w $e9784 */
        if (h_0E9784(m, r, a5 - 0x7FE4u) < 0)
            return -1;
    }
    r->d[1] = sv_d1;                                   /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] = sp0 + 4u;                                /* 0x0E9782 rts */
    return 0;
}

static int h_0E9784(const f3mem_t *m, f3regs_t *r, uint32_t a0)
{
    uint32_t sp0 = r->a[7], sv_d1 = r->d[1], sv_d2 = r->d[2];
    uint16_t d0 = (uint16_t)r->d[0], d1 = 0x000Fu;
    uint16_t d2 = 0u;

    r->a[7] = sp0 - 8u;                                /* 0x0E9784 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7], sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    r->a[0] = a0;
    for (;;) {
        if (rd8(m, a0 + 1u) == (uint8_t)d0) {          /* 0x0E978C cmp.b $1(a0),d0 */
            push_word(m, r, d2);                       /* 0x0E9792 */
            r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((d2 & 0x8000u) ? 8u : 0u) | (d2 == 0u ? 4u : 0u));
            {
                uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
                y = r->a[7];
                r->a[7] -= 8u;                         /* 0x0E9794 dc.w $a042 (0x0EA3EC -> 0x0E975E) */
                wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x0700u));
                wr32(m, r->a[7] + 2u, 0x0000E9798u);
                wr16(m, r->a[7] + 6u, 0x0028u);
                push_long(m, r, sv_a6);
                frame = r->a[7];
                r->a[6] = frame;
                r->a[7] -= 8u;                         /* 0x0EA2C0 movem.l d0/a0,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, sv_a0);
                r->a[0] = 0x0000E9798u;                /* 0x0EA2C4-0x0EA2CC */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0042u; /* 0x0EA2D0 andi.w #$7f */
                push_long(m, r, 0x0000EA2DAu);         /* 0x0EA2D4 jsr 0x0E975E */
                if (h_0E975E(m, r) < 0)
                    return -1;
                r->d[0] = rd32(m, frame - 8u);         /* 0x0EA2DC movem.l (a7)+,d0/a0 */
                r->a[0] = rd32(m, frame - 4u);
                r->a[6] = rd32(m, frame);              /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
                r->a[7] = y + 2u;                      /* 0x0E9798 addq.l #$2,a7 */
            }
        }
        d2 = (uint16_t)((d2 & 0xFF00u) | ((d2 + 1u) & 0xFFu)); /* 0x0E979A addq.b #$1,d2 */
        a0 += 0x10u;                                   /* 0x0E979C adda.w #$10,a0 */
        r->a[0] = a0;
        d1 = (uint16_t)(d1 - 1u);                      /* 0x0E97A0 dbra d1,$e978c */
        if (d1 == 0xFFFFu)
            break;
    }
    r->d[1] = sv_d1;                                   /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[2] = sv_d2;
    r->a[7] = sp0 + 4u;                                /* 0x0E97A8 rts */
    return 0;
}

/* Line-A 0xA042 (0x0EA2BC -> 0x0E975E) with the task index argument. */
static int h_a042(const f3mem_t *m, f3regs_t *r, uint16_t task, uint32_t ret_pc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    push_word(m, r, task);                             /* 0x00B8FA move.w #$5,-(a7) */
    r->sr = (uint16_t)((r->sr & ~0x000Fu) | ((task & 0x8000u) ? 8u : 0u) | (task == 0u ? 4u : 0u));
    y = r->a[7];
    r->a[7] -= 8u;                                     /* dc.w $a042 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, (uint16_t)(r->sr | 0x0700u));
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = ret_pc;                                  /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0042u;       /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0E975E */
    if (h_0E975E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                     /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                                       /* the caller pops the argument word */
    return 0;
}

int Bb_00B902(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                                     /* 0x00B902 addq.l #$2,a7 */
    if (h_a042(m, r, 6u, 0x0000B90Cu) < 0)             /* 0x00B904-0x00B908 move.w #$6,-(a7) ; dc.w $a042 */
        return -1;
    /* 0x00B90C addq.l #$2,a7: the capture's post state is taken there. */
    r->pc = 0x0000B90Cu;
    return 0;
}
