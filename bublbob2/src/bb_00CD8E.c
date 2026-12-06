/* ROM 0x00CD8E: tear down / restart the play field: if the pause flag
 * (A5+0x21C) is clear or A5-0x326B is not 2, raise the "clear" command word
 * A5+0x20C8 = 0xFFFF and call 0x045B5C; clear the text lines through
 * 0x01C93C, release the frame tasks 5 and 6 (Line-A 0xA042), then run
 * 0x00E9DA / 0x00D486 / 0x00D294, the 0x01C78C page clear, the 0x630000
 * wipe (0x00385A), 0x01B3E0 / 0x006480 and the object-table clear
 * 0x017578(0x00BD88); finally set the "level loaded" byte A5+0x1FA.
 * Stack fix: Line-A frame SR word; trap resume PC (= opcode+4); movem.l save at entry.
 * Fixed (stack compare): 0xA042 resume PCs 0xCDBE/0xCDC8 per call; A0 = a5-0x7FE4
 * in 0x0E975E; D0 high word kept by andi.w; D1 = task<<4 saved in 0x0E9784's movem.
 * 0x00CDC8 is the mid-body entry after the Line-A 0xA042 of task 6. */
#include "bb_auto.h"

/* ROM 0x00385A: clear the 0x630000 tile page (0x4000 longs). */
static void h_00385A(const f3mem_t *m)
{
    int i;

    for (i = 0; i < 0x4000; i++)                       /* 0x00386A move.l d1,(a0)+ ; dbra */
        wr32(m, 0x00630000u + (uint32_t)i * 4u, 0u);
}

/* Line-A 0xA038 (0x0EA2BC -> 0x0EE180): text RAM cell of the (word, word)
 * argument pair, as it reaches the caller in D0 (and at A6-8). */
static int h_a038(const f3mem_t *m, f3regs_t *r, uint16_t w1, uint16_t w2, uint32_t *pcell)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    push_word(m, r, w1);                               /* e.g. 0x01C948 move.w #$201,-(a7) */
    push_word(m, r, w2);                               /* 0x01C94C move.w d0,-(a7) */
    y = r->a[7];
    r->a[7] -= 8u;                                     /* dc.w $a038 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, 0x0000C950u);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = 0x00000038u;                             /* 0x0EA2D0 andi.w #$7f */
    r->a[0] = 0x0000C950u;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, 0x0000C950u - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0EE180 */
    if (Bb_0EE180(m, r) < 0)
        return -1;
    *pcell = rd32(m, frame - 8u);
    r->d[0] = *pcell;                                  /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y + 4u;                                  /* 0x01C952 adda.w #$4,a7 */
    return 0;
}

/* ROM 0x01C93C: clear the 0xE0 words of the two text lines selected by
 * A5-0x8000 (cells 0x201/0x202 of the 0x82E16 table). */
static int h_001C93C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], a5 = r->a[5], a0 = r->a[0], a1;
    uint16_t d0;
    int i;

    d0 = rd16(m, a5 - 0x8000u);                        /* 0x01C93C move.w -$8000(a5),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = rd16(m, a0 + 0x64D4u + (uint32_t)d0 * 2u);    /* 0x01C940 move.w $64d4(a0,d0.w*2),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (h_a038(m, r, 0x0201u, d0, &a0) < 0)            /* 0x01C948-0x01C956 */
        return -1;
    r->a[0] = a0;                                      /* 0x01C956 movea.l d0,a0 */
    d0 = rd16(m, a5 - 0x8000u);                        /* 0x01C958 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    d0 = rd16(m, a0 + 0x64D4u + (uint32_t)d0 * 2u);    /* 0x01C95C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (h_a038(m, r, 0x0202u, d0, &a1) < 0)            /* 0x01C964-0x01C972 */
        return -1;
    r->a[1] = a1;                                      /* 0x01C972 movea.l d0,a1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x00DFu;       /* 0x01C974 move.w #$df,d1 */
    for (i = 0; i < 0xE0; i++) {                       /* 0x01C978-0x01C980 */
        wr16(m, a0, 0xFFFFu);                          /* 0x01C978 move.w #$ffff,(a0)+ */
        a0 += 2u;
        wr16(m, a1, (uint16_t)(rd16(m, a1) & 0xFE00u)); /* 0x01C97C andi.w #$fe00,(a1)+ */
        a1 += 2u;
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0xFFFFu;       /* dbra ends with $FFFF */
    wr8(m, a5 + 0x344u, 0u);                           /* 0x01C984 clr.b $344(a5) */
    r->a[7] = sp0 + 4u;                                /* 0x01C988 rts */
    return 0;
}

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
    r->a[0] = a5 - 0x7FE4u;                            /* 0x0E9764 lea -$7fe4(a5),a0 */
    d1 = (uint16_t)(d0 << 4);                          /* 0x0E9768-0x0E976A move.w d0,d1 ; lsl.w #$4,d1 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    if ((rd8(m, a5 - 0x7FE4u + (uint32_t)d1) & 0x80u) != 0u) { /* 0x0E976C btst.b #$7 */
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
                r->d[0] = 0x00000042u;                 /* 0x0EA2D0 andi.w #$7f */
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
static int h_a042(const f3mem_t *m, f3regs_t *r, uint16_t task, uint32_t retpc)
{
    uint32_t sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    push_word(m, r, task);                             /* 0x00CDB6 move.w #id,-(a7) */
    y = r->a[7];
    r->a[7] -= 8u;                                     /* dc.w $a042 (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, 0x2700u);
    wr32(m, r->a[7] + 2u, retpc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0042u;      /* 0x0EA2D0 andi.w #$7f (high word kept) */
    r->a[0] = retpc;   /* 0x0EA2C4-0x0EA2CC movea/move.w/addq: a0 = opcode+4 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(rd16(m, retpc - 4u) & 0x007Fu); /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0E975E */
    if (h_0E975E(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                     /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y;                                       /* the caller pops the argument word */
    return 0;
}

int Bb_00CD8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    r->a[7] += 2u;                                     /* 0x00CD8E addq.l #$2,a7 */
    if (rd8(m, a5 + 0x21Cu) != 0u) {                   /* 0x00CD90 tst.b $21c(a5) */
        if (rd8(m, a5 - 0x326Bu) == 2u)                /* 0x00CD96 cmpi.b #$2,-$326b(a5) */
            goto skip_cmd;                             /* 0x00CD9C bne.b $cdaa */
    }
    wr16(m, a5 + 0x20C8u, 0xFFFFu);                    /* 0x00CD9E move.w #$ffff,$20c8(a5) */
    push_long(m, r, 0x0000CDAAu);                      /* 0x00CDA4 jsr $45b5c */
    if (Bb_045B5C(m, r) < 0)
        return -1;
skip_cmd:
    push_long(m, r, 0x0000CDB0u);                      /* 0x00CDAA jsr $1c93c */
    if (h_001C93C(m, r) < 0)
        return -1;
    wr8(m, a5 + 0x1FAu, 0u);                           /* 0x00CDB0 move.b #$0,$1fa(a5) */
    if (h_a042(m, r, 5u, 0x0000CDBEu) < 0)             /* 0x00CDB6-0x00CDBA Line-A 0xA042 */
        return -1;
    r->a[7] += 2u;                                     /* 0x00CDBE addq.l #$2,a7 */
    if (h_a042(m, r, 6u, 0x0000CDC8u) < 0)             /* 0x00CDC0-0x00CDC4 */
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
    r->a[7] += 4u;                                     /* 0x00CE0A rts */
    return 0;
}
