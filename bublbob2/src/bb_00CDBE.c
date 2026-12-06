/* ROM 0x00CDBE: resume point of the round-tear-down task body 0x00CD8E, right
 * after its slot-5 Line-A 0xA042: drop that trap's word, release the frame task
 * slot 6 through another 0xA042 (handler 0x0E975E + 0x0E9784), then run the
 * field reset 0x00E9DA / 0x00D486 / 0x00D294, clear the 0x0D object group and
 * the 0x630000 tile page (0x01C78C, 0x00385A), reset the object pools
 * (0x01B3E0, 0x006480), load the message block 0x00BD88 (0x017578) and set the
 * "level loaded" byte A5+0x1FA.  The capture's post state is taken at the rts
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4); movem.l save at entry.
 * (0x00CE0A). */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 0x630000 tile page (0x4000 longs). */
static void h_00385A(const f3mem_t *m)
{
    int i;

    for (i = 0; i < 0x4000; i++)                       /* 0x00386A move.l d1,(a0)+ ; dbra */
        wr32(m, 0x00630000u + (uint32_t)i * 4u, 0u);
}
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
    d1 = (uint16_t)(d0 << 4);                          /* 0x0E9768-0x0E976A */
    if ((rd8(m, a5 - 0x7FE4u + (uint32_t)d1) & 0x80u) != 0u) { /* 0x0E976C btst.b #$7 */
        r->a[0] = a5 - 0x7FE4u;                    /* 0x0E9764 lea -$7fe4(a5),a0 */
        push_word(m, r, d0);                           /* 0x0E9774 */
        {
            uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
            y = r->a[7];
            r->a[7] -= 8u;                             /* 0x0E9776 dc.w $a013 (0x0EA330 -> 0x0E96A2) */
            wr16(m, r->a[7] + 0u, 0x2700u);
            wr32(m, r->a[7] + 2u, 0x0000E977Au);
            wr16(m, r->a[7] + 6u, 0x0028u);
            push_long(m, r, sv_a6);
            frame = r->a[7];
            r->a[6] = frame;
            r->a[7] -= 8u;                             /* 0x0EA2C0 movem.l d0/a0,-(a7) */
            wr32(m, r->a[7] + 0u, r->d[0]);
            wr32(m, r->a[7] + 4u, sv_a0);
            r->d[0] = 0x00000013u;                     /* 0x0EA2D0 andi.w #$7f */
            r->a[0] = 0x0000E977Au;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0000E977Au - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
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

    r->a[7] = sp0;                          /* 0x movem.l d1-d2,-(a7) */
    push_movem(m, r, 0x0006u);
    wr32(m, r->a[7], sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    for (;;) {
        if (rd8(m, a0 + 1u) == (uint8_t)d0) {          /* 0x0E978C cmp.b $1(a0),d0 */
            push_word(m, r, d2);                       /* 0x0E9792 */
            {
                uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;
                y = r->a[7];
                r->a[7] -= 8u;                         /* 0x0E9794 dc.w $a042 (0x0EA3EC -> 0x0E975E) */
                wr16(m, r->a[7] + 0u, 0x2700u);
                wr32(m, r->a[7] + 2u, 0x0000E9798u);
                wr16(m, r->a[7] + 6u, 0x0028u);
                push_long(m, r, sv_a6);
                frame = r->a[7];
                r->a[6] = frame;
                r->a[7] -= 8u;                         /* 0x0EA2C0 movem.l d0/a0,-(a7) */
                wr32(m, r->a[7] + 0u, r->d[0]);
                wr32(m, r->a[7] + 4u, sv_a0);
                r->d[0] = 0x00000042u;                 /* 0x0EA2D0 andi.w #$7f,d0 */
                r->a[0] = 0x0000E9798u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
                r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0000E9798u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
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
    y = r->a[7];
    r->a[7] -= 8u;                                     /* dc.w $a042 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000042u;                             /* 0x0EA2D0 andi.w #$7f */
    r->a[0] = ret_pc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, ret_pc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0E975E */
    if (h_0E975E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                     /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                                       /* the caller pops the argument word */
    return 0;
}

int Bb_00CDBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                     /* 0x00CDBE addq.l #$2,a7 */
    if (h_a042(m, r, 6u, 0x0000CDC8u) < 0)             /* 0x00CDC0-0x00CDC4 move.w #$6,-(a7) ; dc.w $a042 */
        return -1;
    r->a[7] += 2u;                                     /* 0x00CDC8 addq.l #$2,a7 */

    push_long(m, r, 0x0000CDCEu);                      /* 0x00CDCA bsr.w $e9da */
    if (Bb_00E9DA(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDD2u);                      /* 0x00CDCE bsr.w $d486 */
    if (Bb_00D486(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDD6u);                      /* 0x00CDD2 bsr.w $d294 */
    if (Bb_00D294(m, r) < 0)
        return -1;
    push_word(m, r, 0x000Du);                          /* 0x00CDD6 move.w #$d,-(a7) */
    push_long(m, r, 0x0000CDE0u);                      /* 0x00CDDA jsr $1c78c */
    if (Bb_01C78C(m, r) < 0)
        return -1;
    r->a[7] += 2u;                                     /* 0x00CDE0 adda.w #$2,a7 */
    h_00385A(m);                                       /* 0x00CDE4 jsr $385a */
    push_long(m, r, 0x0000CDF0u);                      /* 0x00CDEA jsr $1b3e0 */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CDF6u);                      /* 0x00CDF0 jsr $6480 */
    if (Bb_006480(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000BD88u);                      /* 0x00CDF6 pea.l $bd88(pc) */
    push_long(m, r, 0x0000CE00u);                      /* 0x00CDFA jsr $17578 */
    if (Bb_017578(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00CE00 adda.w #$4,a7 */
    wr8(m, a5 + 0x1FAu, 1u);                           /* 0x00CE04 move.b #$1,$1fa(a5) */
    /* 0x00CE0A rts: the capture's post state is taken here. */
    r->pc = 0x0000CE0Au;
    return 0;
}
