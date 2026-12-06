/* ROM 0x0E977A: stop every task whose record byte +1 equals D0.b — calls
 * 0x0E9784 (walking the 16 task records at A5-0x7FE4) and then reloads D1
 * from the long the caller pushed above the word argument.
 * Fix: the Line-A frame keeps the CPU's SR (0x2000 in this context) and the
 * stacked PC is the trap opcode + 4, and 0x0E9784 now keeps A0/D1 live while
 * its dbra loop walks the records (they are saved by the nested 0xA042 frame). */
#include "bb_auto.h"

/* ROM 0x0EA2BC: Line-A dispatcher frame for one service (see bb_0004BA.c). */
static int line_a(const f3mem_t *m, f3regs_t *r, uint32_t opc_pc, uint16_t opc,
                  int (*handler)(const f3mem_t *, f3regs_t *))
{
    const uint32_t sv_a6 = r->a[6];
    uint32_t frame;
    int rc;

    r->a[7] -= 8u;                              /* 0x0EA2BC exception frame */
    wr16(m, r->a[7] + 0u, 0x2000u);             /* SR: supervisor, IPL 0 (normal task context) */
    wr32(m, r->a[7] + 2u, opc_pc + 4u);         /* stacked PC = trap opcode + 4 */
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                     /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                              /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(opc & 0x007Fu); /* 0x0EA2D0 andi.w #$7f */
    r->a[0] = opc_pc + 4u;                      /* 0x0EA2C8/0x0EA2CA: A0 = new stacked PC */
    push_long(m, r, 0x000EA2DAu);               /* 0x0EA2D4 jsr ([$ea2e4,pc,d0.w*4]) */
    rc = handler(m, r);
    if (rc < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                   /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = frame + 12u;
    return 0;
}

static int h_0E9784(const f3mem_t *m, f3regs_t *r);

/* ROM 0x0E975E: Line-A 0xA042 handler (copied from bb_0004BA.c). Stop task
 * slot A6+0xC: if its record has bit 7 set, deactivate it through 0xA013
 * (0x0E96A2) and then stop its children (0x0E9784). */
static int h_0E975E(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x7FE4u;                 /* 0x0E9764 lea -$7fe4(a5),a0 */
    uint16_t d0;

    push_long(m, r, r->d[1]);                   /* 0x0E975E move.l d1,-(a7) */
    r->a[0] = a0;
    d0 = rd16(m, r->a[6] + 0x0Cu);              /* 0x0E9760 move.w $c(a6),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(uint16_t)(d0 << 4); /* 0x0E9768/0x0E976A */
    if ((rd8(m, a0 + (uint16_t)(uint16_t)(d0 << 4)) & 0x80u) != 0u) { /* 0x0E976C btst #7 */
        push_word(m, r, d0);                    /* 0x0E9774 move.w d0,-(a7) */
        if (line_a(m, r, 0x000E9776u, 0xA013u, Bb_0E96A2) < 0) /* 0x0E9776 dc.w $a013 */
            return -1;
        r->a[7] += 2u;                          /* 0x0E977A addq.l #2,a7 */
        push_long(m, r, 0x000E9780u);           /* 0x0E977C bsr.w $e9784 */
        if (h_0E9784(m, r) < 0)
            return -1;
    }
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0E9782 rts */
    return 0;
}

/* ROM 0x0E9784: stop every task whose parent slot (byte +1 of its 0x10-byte
 * record) equals D0, walking the 16 records at A5-0x7FE4 with D2 as the slot
 * index (each match re-enters 0xA042).  D1/D2 are saved; A0 walks past the
 * table. */
static int h_0E9784(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0];
    uint8_t d2 = 0;
    uint16_t d1 = 0x000Fu;

    r->a[7] -= 8u;                              /* 0x0E9784 movem.l d1-d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[1]);
    wr32(m, r->a[7] + 4u, r->d[2]);
    r->d[2] = 0u;                               /* 0x0E9788 moveq #$0,d2 */
    r->d[1] = 0x0000000Fu;                      /* 0x0E978A moveq #$f,d1 */
    for (unsigned i = 0; i < 16u; ++i) {
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1; /* dbra counter is live in D1 */
        r->a[0] = a0;                           /* A0 is live: the 0xA042 frame saves it */
        if ((uint8_t)d0 == rd8(m, a0 + 1u)) {   /* 0x0E978C cmp.b $1(a0),d0 */
            push_word(m, r, d2);                /* 0x0E9792 move.w d2,-(a7) */
            if (line_a(m, r, 0x000E9794u, 0xA042u, h_0E975E) < 0) /* 0x0E9794 */
                return -1;
            r->a[7] += 2u;                      /* 0x0E9798 addq.l #2,a7 */
        }
        d2++;                                   /* 0x0E979A addq.b #1,d2 */
        r->d[2] = (r->d[2] & 0xFFFFFF00u) | d2;
        a0 += 0x10u;                            /* 0x0E979C adda.w #$10,a0 */
        d1--;                                   /* 0x0E97A0 dbra d1 */
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu; /* 0x0E97A0 dbra d1 */
    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 4u);            /* 0x0E97A4 movem.l (a7)+,d1-d2 */
    r->d[1] = rd32(m, r->a[7] + 0u);
    r->a[7] += 8u;
    r->a[7] += 4u;                              /* 0x0E97A8 rts */
    return 0;
}

int Bb_0E977A(const f3mem_t *m, f3regs_t *r)
{
    r->a[7] += 2u;                              /* 0x0E977A addq.l #2,a7 */
    push_long(m, r, 0x000E9780u);               /* 0x0E977C bsr.w $e9784 */
    if (h_0E9784(m, r) < 0)
        return -1;
    r->d[1] = rd32(m, r->a[7]);                 /* 0x0E9780 move.l (a7)+,d1 */
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x0E9782 rts */
    return 0;
}
