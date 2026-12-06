/* ROM 0x00CFE6: (re)load a stage's sprite set from the descriptor at A0:
 * clear the playfield pages 0x612000/0x614000/0x616000, store the callback
 * long at A5+0x150, set the text scroll base through 0x01C760, queue the
 * palette DMA (Line-A 0xA01F -> 0x0ED85C), fill the four 10-byte slots at
 * A5+0x106 from the record pointers at A0+12 (0x00D064 is that same tail) and
 * draw the text block list that follows the null pointer through 0x01B4A0.
 * Fixed (stack check): added 00CFE6 movem.l, 01B416 return PC + movem.l, and
 * kept r->d[0]/r->a[0]/r->a[1]/r->a[2] current across callees and Line-A frames. */
#include "bb_auto.h"

/* ROM 0x01B416: clear the 0x616000 playfield page (0x800 longs). */
static void h_01B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0];
    int i;

    push_movem(m, r, 0x0101u);                         /* 0x01B416 movem.l d0/a0,-(a7) */
    for (i = 0; i < 0x800; i++)                        /* 0x01B420 move.l #0,(a0)+ ; dbra */
        wr32(m, 0x00616000u + (uint32_t)i * 4u, 0u);
    r->d[0] = sv_d0;                                   /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] += 8u;
    r->a[7] += 4u;                                     /* 0x01B432 rts */
}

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

int Bb_00CFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp0 = r->a[7], a0 = r->a[0], a1, a2;
    uint32_t sv[15];
    uint16_t d7, d0;
    int i;

    /* 0x00CFE6 movem.l d0-d7/a0-a4/a6,-(a7) */
    for (i = 0; i < 8; i++)
        sv[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv[8 + i] = r->a[i];
    sv[13] = r->a[6];
    push_movem(m, r, 0x5FFFu);

    push_long(m, r, 0x0000CFEAu);                      /* 0x00CFEA jsr $1b3fe */
    if (Bb_01B3FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CFF0u);                      /* 0x00CFF0 jsr $1b40a */
    if (Bb_01B40A(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CFFCu);                      /* 0x00CFF6 jsr $1b416 */
    h_01B416(m, r);

    wr32(m, a5 - 0x7D80u, 0u);                         /* 0x00CFFC */
    wr32(m, a5 - 0x7D6Cu, 0u);                         /* 0x00D004 */
    wr32(m, a5 - 0x7D7Cu, 0u);                         /* 0x00D00C */
    wr32(m, a5 - 0x7D68u, 0u);                         /* 0x00D014 */
    wr32(m, a5 - 0x7D78u, 0u);                         /* 0x00D01C */
    wr32(m, a5 - 0x7D64u, 0u);                         /* 0x00D024 */
    wr32(m, a5 + 0x150u, rd32(m, a0));                 /* 0x00D02C move.l (a0)+,$150(a5) */
    a0 += 4u;
    wr16(m, a5 + 0x1A8u, 0u);                          /* 0x00D030 */
    push_long(m, r, rd32(m, a0));                      /* 0x00D036 move.l (a0)+,-(a7) */
    a0 += 4u;
    r->a[0] = a0;
    push_long(m, r, 0x0000D03Eu);                      /* 0x00D038 jsr $1c760 */
    if (h_01C760(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00D03E adda.w #$4,a7 */

    a1 = rd32(m, a0);                                  /* 0x00D042 movea.l (a0)+,a1 */
    a0 += 4u;
    d7 = rd16(m, a1);                                  /* 0x00D044 move.w (a1)+,d7 */
    a1 += 2u;
    d7 = (uint16_t)(d7 + 1u);                          /* 0x00D046 addq.w #$1,d7 */
    d7 = (uint16_t)(d7 << 5);                          /* 0x00D048 lsl.w #$5,d7 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;

    /* 0x00D04A-0x00D060: palette DMA through Line-A 0xA01F (0x0EA2BC) */
    push_long(m, r, a1);                               /* 0x00D04A pea.l (a1) */
    push_long(m, r, 0x00440800u);                      /* 0x00D04C pea.l $440800 */
    push_word(m, r, d7);                               /* 0x00D052 move.w d7,-(a7) */
    push_word(m, r, 4u);                               /* 0x00D054 */
    push_word(m, r, 4u);                               /* 0x00D058 */
    push_word(m, r, 4u);                               /* 0x00D05C */
    {
        uint32_t y = r->a[7], frame, sv_a6 = r->a[6];
        r->a[7] -= 8u;                                 /* 0x00D060 dc.w $a01f (0x0EA2BC) */
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x0000D062u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, sv_a6);                        /* 0x0EA2BC link.w a6,#0 */
        frame = r->a[7];
        r->a[6] = frame;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->a[0] = 0x0000D062u;                         /* 0x0EA2C4-0x0EA2CC */
        r->d[0] = 0x0000001Fu;                         /* 0x0EA2D0 andi.w #$7f */
        push_long(m, r, 0x0000EA2DAu);                 /* 0x0EA2D4 jsr 0x0ED85C */
        if (Bb_0ED85C(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, frame - 8u);                 /* 0x0EA2DC movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, frame - 4u);
        r->a[6] = rd32(m, frame);                      /* 0x0EA2E0 unlk a6 ; 0x0EA2E2 rte */
        r->a[7] = y;                                   /* rte leaves the pushed args */
    }

    /* 0x00D064: fill the four 10-byte slots at A5+0x106 from the record
     * pointers; a null pointer zeroes the rest of the array and ends the walk. */
    a2 = a5 + 0x106u;
    r->a[7] += 0x10u;                                  /* 0x00D064 adda.w #$10,a7 */
    d7 = 3u;                                           /* 0x00D06C move.w #$3,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {
        a1 = rd32(m, a0);                              /* 0x00D070 movea.l (a0)+,a1 */
        a0 += 4u;
        if (a1 == 0u) {                                /* 0x00D072 cmpa.l #0,a1 ; 0x00D078 beq */
            for (;;) {
                wr32(m, a2, 0u);                       /* 0x00D09C move.l #$0,(a2) */
                a2 += 0x0Au;                           /* 0x00D0A2 adda.w #$a,a2 */
                d7 = (uint16_t)(d7 - 1u);              /* 0x00D0A6 dbra d7,$d09c */
                r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
                if (d7 == 0xFFFFu)
                    break;
            }
            break;
        }
        wr32(m, a2, a1);                               /* 0x00D07A move.l a1,(a2) */
        d0 = rd16(m, a1);                              /* 0x00D07C move.w (a1),$6(a2) */
        wr16(m, a2 + 0x06u, d0);
        wr16(m, a2 + 0x04u, rd16(m, a2 + 0x06u));      /* 0x00D080 */
        wr16(m, a2 + 0x04u, 0u);                       /* 0x00D086 */
        wr16(m, a2 + 0x08u, 0xFFFFu);                  /* 0x00D08C */
        a2 += 0x0Au;                                   /* 0x00D092 adda.w #$a,a2 */
        d7 = (uint16_t)(d7 - 1u);                      /* 0x00D096 dbra d7,$d070 */
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)
            break;                                     /* 0x00D09A bra.b $d0aa */
    }
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;

    push_long(m, r, a0);                               /* 0x00D0AA pea.l (a0) */
    push_long(m, r, 0x0000D0B2u);                      /* 0x00D0AC jsr $1b4a0 */
    if (Bb_01B4A0(m, r) < 0)
        return -1;
    r->a[7] += 4u;                                     /* 0x00D0B2 adda.w #$4,a7 */

    /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6 */
    for (i = 0; i < 8; i++)
        r->d[i] = sv[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv[8 + i];
    r->a[6] = sv[13];
    r->a[7] = sp0 + 4u;                                /* 0x00D0BA rts */
    return 0;
}
