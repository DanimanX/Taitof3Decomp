/* ROM 0x00C83C: mid-body entry of 0x00C7A4 (the player-sprite loop): finish the
 * record of the player whose state byte is already 1 (tile from 0x00C9B2+0x10,
 * palette byte +0x13) and run the remaining player slots, then the effect
 * lists 0x00CA32 / 0x00C926[A5+0x6CED] / 0x00CC12 and the text block list
 * 0x00CC3C through 0x01B4C2.
 * Fixed (stack check): kept r->d[0]/r->a[0]/r->a[1] current across h_tail_C88C,
 * h_01B4C2, h_01C760, and h_00EE0DC so movem/Line-A frames save live values. */
#include "bb_auto.h"

/* ---- callee chain 0x01B4C2 -> 0x01C760 -> Line-A 0xA03A -> 0x00EE0DC ---- */

/* ROM 0x00EE0DC: Line-A 0xA03A service (dispatched from 0x0EA2BC): for each
 * (word < 0x8000, word, word) triple at A6+0xC, get the text RAM cell of the
 * first word from the 0xA038 service and fill 0xE0 words with the third word
 * at cell and cell+0x800, stepping +/-2 on the flipped screen (A5-0x8000). */
static int h_00EE0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], a6 = r->a[6];
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a1 = r->a[1];
    uint32_t a1 = rd32(m, a6 + 0x0Cu), y, frame;
    uint16_t d0, d1;

    r->a[7] = sp0 - 12u;                               /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, r->a[7], sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_a1);

    for (;;) {
        d0 = rd16(m, a1);                              /* 0x0EE0E6 move.w (a1)+,d0 */
        r->d[0] = d0;
        a1 += 2u;
        if ((d0 & 0x8000u) != 0u)                      /* 0x0EE0E8 bmi */
            break;
        d0 = (uint16_t)((uint16_t)(d0 << 8) | rd16(m, a1)); /* 0x0EE0EA-0x0EE0EC */
        a1 += 2u;
        r->d[0] = d0;
        d1 = rd16(m, a1);                              /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

        push_long(m, r, r->d[0]);                      /* 0x0EE0F0 move.l d0,-(a7) */
        y = r->a[7];
        r->a[7] -= 8u;                                 /* 0x0EE0F2 dc.w $a038 (0x0EA2BC) */
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x0000EE0F6u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, a6);                           /* 0x0EA2BC link.w a6,#0 */
        frame = r->a[7];
        r->a[6] = frame;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->a[0] = 0x0000EE0F6u;                        /* 0x0EA2C4-0x0EA2CC */
        r->d[0] = 0x00000038u;                         /* 0x0EA2D0 andi.w #$7f */
        push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr 0x0EE180 */
        if (Bb_0EE180(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, frame - 4u);
        r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
        r->a[7] = y + 4u;                              /* 0x0EE0F6 addq.l #$4,a7 */
        r->a[0] = r->d[0];                             /* 0x0EE0F8 movea.l d0,a0 */
        r->d[0] = 0x00000002u;                         /* 0x0EE0FA moveq #2,d0 */
        if (rd16(m, r->a[5] - 0x8000u) != 0u)          /* 0x0EE0FC tst.w -$8000(a5) */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFEu; /* 0x0EE102 neg.w d0 */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0x00DFu;   /* 0x0EE104 move.w #$df,d2 */
        {
            int16_t step = (int16_t)(uint16_t)r->d[0];
            uint32_t a0 = r->a[0];
            int k;
            for (k = 0; k < 0xE0; k++) {               /* 0x0EE108-0x0EE110 */
                wr16(m, a0, d1);
                wr16(m, a0 + 0x800u, d1);
                a0 = (uint32_t)(a0 + (uint32_t)(int32_t)step);
            }
            r->a[0] = a0;
        }
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;
    }
    r->d[1] = sv_d1;                                   /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = sv_d2;
    r->a[1] = sv_a1;
    r->a[7] = sp0 + 4u;                                /* 0x0EE11A rts */
    return 0;
}

/* ROM 0x01C760: set the text scroll base from the descriptor at SP+4 (Line-A
 * 0xA03A) and write 0x800 to 0x626000 (0x6261C2 when flipped). */
static int h_01C760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    r->a[7] = sp0 - 4u;                                /* 0x01C760 move.l a0,-(a7) */
    wr32(m, r->a[7], sv_a0);
    r->a[0] = rd32(m, r->a[7] + 8u);                   /* 0x01C762 movea.l $8(a7),a0 */
    push_long(m, r, r->a[0]);                          /* 0x01C766 pea.l (a0) */
    y = r->a[7];
    r->a[7] -= 8u;                                     /* 0x01C768 dc.w $a03a (0x0EA2BC) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0x0001C76Cu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->a[0]);
    r->a[0] = 0x0001C76Cu;                             /* 0x0EA2C4-0x0EA2CC */
    r->d[0] = 0x0000003Au;                             /* 0x0EA2D0 andi.w #$7f */
    push_long(m, r, 0x0000EA2DAu);                     /* 0x0EA2D4 jsr 0x0EE0DC */
    if (h_00EE0DC(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);                     /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);                          /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
    r->a[7] = y + 4u;                                  /* 0x01C76C addq.l #$4,a7 */
    if (rd16(m, r->a[5] - 0x8000u) != 0u)              /* 0x01C76E tst.w -$8000(a5) */
        wr16(m, 0x006261C2u, 0x0800u);                 /* 0x01C780 */
    else
        wr16(m, 0x00626000u, 0x0800u);                 /* 0x01C774 */
    r->a[0] = rd32(m, r->a[7]);                        /* 0x01C77C movea.l (a7)+,a0 */
    r->a[7] = sp0 + 4u;                                /* 0x01C77E rts */
    return 0;
}

/* ROM 0x01B4C2: set the scroll base from the first long of the block list at
 * SP+4, then draw every (long source, word attr, long text-RAM dest) record
 * through 0x01B434. */
static int h_01B4C2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint32_t a0;
    uint16_t d0;

    r->a[7] = sp0 - 8u;                                /* 0x01B4C2 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7], sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    a0 = rd32(m, r->a[7] + 0x0Cu);                     /* 0x01B4C6 movea.l $c(a7),a0 */
    push_long(m, r, rd32(m, a0));                      /* 0x01B4CA move.l (a0)+,-(a7) */
    a0 += 4u;
    r->a[0] = a0;
    push_long(m, r, 0x0001B4D2u);                      /* 0x01B4CC jsr $1c760 */
    if (h_01C760(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x01B4D2 adda.w #$4,a7 */
    for (;;) {
        d0 = rd16(m, a0);                              /* 0x01B4D6 move.w (a0)+,d0 */
        a0 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        push_long(m, r, rd32(m, a0));                  /* 0x01B4D8 move.l (a0)+,-(a7) */
        a0 += 4u;
        push_word(m, r, rd16(m, a0));                  /* 0x01B4DA move.w (a0)+,-(a7) */
        a0 += 2u;
        push_long(m, r, rd32(m, a0));                  /* 0x01B4DC move.l (a0)+,-(a7) */
        a0 += 4u;
        r->a[0] = a0;
        push_long(m, r, 0x0001B4E2u);                  /* 0x01B4DE bsr.w $1b434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                                /* 0x01B4E2 lea $a(a7),a7 */
        d0 = (uint16_t)(d0 - 1u);                      /* 0x01B4E6 dbra d0,$1b4d8 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)
            break;
    }
    r->d[0] = sv_d0;                                   /* 0x01B4EA movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] = sp0 + 4u;                                /* 0x01B4EE rts */
    return 0;
}

/* 0x00C85C-0x00C88A: emit the 10-byte records of the list at A1 into 0x20-byte
 * records at A0 until the 0xFFFF terminator. */
static void h_list_CA32(const f3mem_t *m, f3regs_t *r, uint32_t *pa0, uint32_t *pa1)
{
    uint32_t a0 = *pa0, a1 = *pa1;
    uint16_t d0;

    for (;;) {
        d0 = rd16(m, a1);                              /* 0x00C85C move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                             /* 0x00C85E cmpi.w #$ffff,d0 */
            break;
        wr8(m, a0, 0x84u);                             /* 0x00C864 */
        wr16(m, a0 + 0x10u, 0u);                       /* 0x00C868 */
        wr16(m, a0 + 0x06u, d0);                       /* 0x00C86E */
        wr16(m, a0 + 0x0Au, rd16(m, a1));              /* 0x00C872 */
        a1 += 2u;
        wr16(m, a0 + 0x04u, rd16(m, a1));              /* 0x00C876 */
        a1 += 2u;
        a1 += 1u;                                      /* 0x00C87A */
        wr8(m, a0 + 0x0Eu, rd8(m, a1));                /* 0x00C87E */
        a1 += 1u;
        wr16(m, a0 + 0x12u, rd16(m, a1));              /* 0x00C882 */
        a1 += 2u;
        a0 += 0x20u;                                   /* 0x00C886 */
        /* 0x00C88A bra.b $c85c */
    }
    *pa0 = a0;
    *pa1 = a1;
}

/* 0x00C88C-0x00C914: the A5+0x6CED-selected list, the 0x00CC12 list and the
 * 0x00CC3C text block list. */
static int h_tail_C88C(const f3mem_t *m, f3regs_t *r, uint32_t a0, uint32_t a1)
{
    uint32_t a5 = r->a[5];
    uint16_t d0;

    d0 = (rd8(m, a5 + 0x6CEDu) == 0u) ? 0xFFFFu : 0x0000u; /* 0x00C890 seq.b ; 0x00C892 ext.w */
    d0 = (uint16_t)(d0 << 2);                          /* 0x00C894 asl.w #$2,d0 */
    d0 = (uint16_t)(d0 + rd16(m, 0x000FFFFEu));        /* 0x00C896 add.w $ffffe.l,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    a1 = rd32(m, 0x0000C926u + (uint32_t)(int32_t)(int16_t)d0 * 4u); /* 0x00C89C */
    for (;;) {
        d0 = rd16(m, a1);                              /* 0x00C8A2 move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                             /* 0x00C8A4 */
            break;
        wr8(m, a0, 0x84u);                             /* 0x00C8AA */
        wr16(m, a0 + 0x10u, 0u);                       /* 0x00C8AE */
        wr16(m, a0 + 0x06u, d0);                       /* 0x00C8B4 */
        wr16(m, a0 + 0x0Au, rd16(m, a1));              /* 0x00C8B8 */
        a1 += 2u;
        wr16(m, a0 + 0x04u, rd16(m, a1));              /* 0x00C8BC */
        a1 += 2u;
        a1 += 1u;                                      /* 0x00C8C0 */
        wr8(m, a0 + 0x0Eu, rd8(m, a1));                /* 0x00C8C4 */
        a1 += 1u;
        wr16(m, a0 + 0x12u, rd16(m, a1));              /* 0x00C8C8 */
        a1 += 2u;
        a0 += 0x20u;                                   /* 0x00C8CC */
        /* 0x00C8D0 bra.b $c8a2 */
    }

    a1 = 0x0000CC12u;                                  /* 0x00C8D2 lea $cc12(pc),a1 */
    for (;;) {
        d0 = rd16(m, a1);                              /* 0x00C8D6 move.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
        if (d0 == 0xFFFFu)                             /* 0x00C8D8 */
            break;
        wr8(m, a0, 0x84u);                             /* 0x00C8DE */
        wr16(m, a0 + 0x10u, 0u);                       /* 0x00C8E2 */
        wr16(m, a0 + 0x06u, d0);                       /* 0x00C8E8 */
        wr16(m, a0 + 0x0Au, rd16(m, a1));              /* 0x00C8EC */
        a1 += 2u;
        wr16(m, a0 + 0x04u, rd16(m, a1));              /* 0x00C8F0 */
        a1 += 2u;
        a1 += 1u;                                      /* 0x00C8F4 */
        wr8(m, a0 + 0x0Eu, rd8(m, a1));                /* 0x00C8F8 */
        a1 += 1u;
        wr16(m, a0 + 0x12u, rd16(m, a1));              /* 0x00C8FC */
        a1 += 2u;
        a0 += 0x20u;                                   /* 0x00C900 */
        /* 0x00C904 bra.b $c8d6 */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    push_long(m, r, 0x0000CC3Cu);                      /* 0x00C906 pea.l $cc3c(pc) */
    push_long(m, r, 0x0000C910u);                      /* 0x00C90A jsr $1b4c2 */
    if (h_01B4C2(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00C910 adda.w #$4,a7 */
    r->a[7] += 4u;                                     /* 0x00C914 rts */
    return 0;
}

int Bb_00C83C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint16_t d7 = (uint16_t)r->d[7];

    wr16(m, a0 + 0x04u, rd16(m, a1 + 0x10u));          /* 0x00C83C move.w $10(a1),$4(a0) */
    wr8(m, a0 + 0x0Eu, rd8(m, a1 + 0x13u));            /* 0x00C842 move.b $13(a1),$e(a0) */
    a1 += 0x20u;                                       /* 0x00C848 adda.w #$20,a1 */
    a0 += 0x20u;                                       /* 0x00C84C adda.w #$20,a0 */
    d7 = (uint16_t)(d7 - 1u);                          /* 0x00C850 dbra d7,$c81c */
    while (d7 != 0xFFFFu) {
        uint8_t live = rd8(m, a2);                     /* 0x00C81C cmpi.b #$1,(a2)+ */
        a2 += 1u;
        if (live == 1u) {                              /* 0x00C820 bne.b $c848 */
            wr8(m, a0, 0x84u);                         /* 0x00C822 */
            wr16(m, a0 + 0x10u, 0u);                   /* 0x00C826 */
            wr16(m, a0 + 0x12u, 0u);                   /* 0x00C82C */
            wr16(m, a0 + 0x06u, rd16(m, a1));          /* 0x00C832 */
            wr16(m, a0 + 0x0Au, rd16(m, a1 + 2u));     /* 0x00C836 */
            wr16(m, a0 + 0x04u, rd16(m, a1 + 0x10u));  /* 0x00C83C */
            wr8(m, a0 + 0x0Eu, rd8(m, a1 + 0x13u));    /* 0x00C842 */
        }
        a1 += 0x20u;                                   /* 0x00C848 */
        a0 += 0x20u;                                   /* 0x00C84C */
        d7 = (uint16_t)(d7 - 1u);                      /* 0x00C850 dbra d7,$c81c */
    }
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    a1 = 0x0000CA32u;                                  /* 0x00C854 lea $ca32(pc),a1 */
    a0 = a5 - 0x6AB8u;                                 /* 0x00C858 lea -$6ab8(a5),a0 */
    h_list_CA32(m, r, &a0, &a1);
    r->a[2] = a2;
    return h_tail_C88C(m, r, a0, a1);
}
