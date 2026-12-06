/* ROM 0x0A4F2C: (re)start the credit/title screen: reset the video layers and
 * script pointers through 0x00CFE6 (descriptor 0x04B658), then clear the
 * credit-list cursors A5+0x68F0/0x68F2/0x6982/0x6986/0x698B/0x698C and arm
 * the scroll positions A5-0x7D64, A5-0x7D6C and A5-0x7D7C.
 * Fixed (stack check): add 0x00CFE6 movem.l, 0x01B416 movem.l/return PCs,
 * and keep r->d[0]/r->a[0..2]/Line-A 0xA01F/0xA03A/0xA038 return PCs current.
 */
#include "bb_auto.h"

/* ROM 0x01B416: clear 8 KiB of video RAM at 0x616000 (0x800 longs); D0/A0 are
 * saved and restored. */
static void h_01B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv0 = r->d[0], sva0 = r->a[0];
    uint32_t a0 = 0x00616000u;
    int i;

    push_movem(m, r, 0x0101u);                 /* 0x01B416 movem.l d0/a0,-(a7) */
    for (i = 0; i < 0x800; i++, a0 += 4u)     /* 0x01B420 move.w #$7ff,d0 ; dbra */
        wr32(m, a0, 0u);                       /* 0x01B424 move.l #0,(a0)+ */
    r->d[0] = sv0; r->a[0] = sva0;             /* 0x01B42E movem.l (a7)+,d0/a0 */
    r->a[7] += 8u;
    r->a[7] += 4u;                             /* 0x01B432 rts */
}

/* ROM 0x00EE0DC: Line-A 0xA03A service (0x0EA2BC dispatches here): for each
 * (word < 0x8000, word, word) triple of the list at A6+0xC, convert the first
 * word through the 0xA038 service (-> text RAM cell) and fill 0xE0 words with
 * the third word at cell and cell+0x800, stepping +/-2 when the screen is
 * flipped (A5-0x8000). */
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
        d0 = rd16(m, a1);                              /* 0x0EE0E4 clr.l d0 ; 0x0EE0E6 move.w (a1)+,d0 */
        r->d[0] = d0;
        a1 += 2u;
        if ((d0 & 0x8000u) != 0u)                      /* 0x0EE0E8 bmi.b $ee116 */
            break;
        d0 = (uint16_t)((uint16_t)(d0 << 8) | rd16(m, a1)); /* 0x0EE0EA lsl.w #8,d0 ; 0x0EE0EC or.w (a1)+,d0 */
        a1 += 2u;
        r->d[0] = d0;
        d1 = rd16(m, a1);                              /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;

        push_long(m, r, r->d[0]);                      /* 0x0EE0F0 move.l d0,-(a7) */
        y = r->a[7];
        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC Line-A handler -> 0x0EE180 */
        r->a[7] -= 8u;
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
            for (k = 0; k < 0xE0; k++) {               /* 0x0EE108-0x0EE110 dbra d2 */
                wr16(m, a0, d1);                       /* 0x0EE108 move.w d1,(a0) */
                wr16(m, a0 + 0x800u, d1);              /* 0x0EE10A move.w d1,$800(a0) */
                a0 = (uint32_t)(a0 + (uint32_t)(int32_t)step); /* 0x0EE10E adda.w d0,a0 */
            }
            r->a[0] = a0;
        }
        r->d[2] = (r->d[2] & 0xFFFF0000u) | 0xFFFFu;   /* dbra ends with $FFFF */
    }
    r->d[1] = sv_d1;                                   /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = sv_d2;
    r->a[1] = sv_a1;
    r->a[7] = sp0 + 4u;                                /* 0x0EE11A rts */
    return 0;
}

/* ROM 0x01C760: set the text scroll base from the descriptor at SP+4 (Line-A
 * 0xA03A -> 0x0EE0DC) and write 0x800 to the scroll register 0x626000
 * (0x6261C2 on the flipped screen). */
static int h_01C760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp0 = r->a[7], sv_a0 = r->a[0], sv_a6 = r->a[6], y, frame;

    r->a[7] = sp0 - 4u;                                /* 0x01C760 move.l a0,-(a7) */
    wr32(m, r->a[7], sv_a0);
    r->a[0] = rd32(m, r->a[7] + 8u);                   /* 0x01C762 movea.l $8(a7),a0 */
    push_long(m, r, r->a[0]);                          /* 0x01C766 pea.l (a0) */
    /* 0x01C768 dc.w $a03a -> 0x0EA2BC Line-A handler */
    y = r->a[7];
    r->a[7] -= 8u;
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

/* Queue one copy job through Line-A 0xA01F (0x0EA2BC -> 0x0ED85C); the 16
 * argument bytes (src, dst, count, src step, dst step, mode) are already
 * pushed. */
static int queue_copy(const f3mem_t *m, f3regs_t *r, uint32_t ret_pc)
{
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

    r->a[7] -= 8u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, ret_pc);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, r->a[6]);
    frame = r->a[7];
    r->a[6] = frame;
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, sv_a0);
    r->a[0] = ret_pc;
    r->d[0] = 0x0000001Fu;                     /* 0x0EA2D0 andi.w #$7f,d0 */
    push_long(m, r, 0x000EA2DAu);
    if (Bb_0ED85C(m, r) < 0)
        return -1;
    r->d[0] = rd32(m, frame - 8u);
    r->a[0] = rd32(m, frame - 4u);
    r->a[6] = rd32(m, frame);
    r->a[7] = sp0;                             /* rte */
    return 0;
}

/* ROM 0x00CFE6: reset the video RAM banks (0x01B3FE/0x01B40A/0x01B416), clear
 * the scroll/sprite state fields, take the three text/script pointers out of
 * the descriptor at A0 (text scroll base, the blob copied to 0x440800, the
 * four 10-byte script slots A5+0x106..0x12D) and draw the block list that
 * follows. The descriptor ends with the block list pointer for 0x01B4A0. */
static int h_00CFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a0 = r->a[0], sp0 = r->a[7];
    uint32_t sd[8], sa[5], sa6, a2, a1;
    uint16_t d7, d0;
    int i;

    for (i = 0; i < 8; i++) sd[i] = r->d[i];
    for (i = 0; i < 5; i++) sa[i] = r->a[i];
    sa6 = r->a[6];
    push_movem(m, r, 0x5FFFu);                 /* 0x00CFE6 movem.l d0-d7/a0-a4/a6,-(a7) */

    push_long(m, r, 0x0000CFF0u);              /* 0x00CFEA jsr 0x01B3FE */
    if (Bb_01B3FE(m, r) < 0) return -1;
    push_long(m, r, 0x0000CFF6u);              /* 0x00CFF0 jsr 0x01B40A */
    if (Bb_01B40A(m, r) < 0) return -1;
    push_long(m, r, 0x0000CFFCu);              /* 0x00CFF6 jsr 0x01B416 */
    h_01B416(m, r);

    wr32(m, a5 - 0x7D80u, 0u);                 /* 0x00CFFC */
    wr32(m, a5 - 0x7D6Cu, 0u);                 /* 0x00D004 */
    wr32(m, a5 - 0x7D7Cu, 0u);                 /* 0x00D00C */
    wr32(m, a5 - 0x7D68u, 0u);                 /* 0x00D014 */
    wr32(m, a5 - 0x7D78u, 0u);                 /* 0x00D01C */
    wr32(m, a5 - 0x7D64u, 0u);                 /* 0x00D024 */
    wr32(m, a5 + 0x150u, rd32(m, a0));         /* 0x00D02C move.l (a0)+,$150(a5) */
    a0 += 4u;
    wr16(m, a5 + 0x1A8u, 0u);                  /* 0x00D030 move.w #0,$1a8(a5) */
    push_long(m, r, rd32(m, a0));              /* 0x00D036 move.l (a0)+,-(a7) */
    a0 += 4u;
    r->a[0] = a0;
    push_long(m, r, 0x0000D03Eu);              /* 0x00D038 jsr 0x01C760 */
    if (h_01C760(m, r) < 0) return -1;
    r->a[7] += 4u;                             /* 0x00D03E adda.w #$4,a7 */

    a1 = rd32(m, a0);                          /* 0x00D042 movea.l (a0)+,a1 */
    a0 += 4u;
    d7 = rd16(m, a1);                          /* 0x00D044 move.w (a1)+,d7 */
    a1 += 2u;
    d7 = (uint16_t)(d7 + 1u);                  /* 0x00D046 addq.w #1,d7 */
    d7 = (uint16_t)(d7 << 5);                  /* 0x00D048 lsl.w #$5,d7 */
    r->a[0] = a0;
    r->a[1] = a1;
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    push_long(m, r, a1);                       /* 0x00D04A pea.l (a1) */
    push_long(m, r, 0x00440800u);              /* 0x00D04C pea.l $440800 */
    push_word(m, r, d7);                       /* 0x00D052 move.w d7,-(a7) */
    push_word(m, r, 4u);                       /* 0x00D054 */
    push_word(m, r, 4u);                       /* 0x00D058 */
    push_word(m, r, 4u);                       /* 0x00D05C */
    {
        uint32_t sp_args = r->a[7];

        if (queue_copy(m, r, 0x0000D062u) < 0) /* 0x00D060 dc.w $a01f */
            return -1;
        r->a[7] = sp_args + 0x10u;             /* 0x00D064 adda.w #$10,a7 */
    }

    a2 = a5 + 0x106u;                          /* 0x00D068 lea $106(a5),a2 */
    d7 = 3u;                                   /* 0x00D06C move.w #$3,d7 */
    r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
    for (;;) {
        a1 = rd32(m, a0);                      /* 0x00D070 movea.l (a0)+,a1 */
        a0 += 4u;
        if (a1 == 0u)                          /* 0x00D072 cmpa.l #0,a1 ; beq */
            break;
        wr32(m, a2, a1);                       /* 0x00D07A move.l a1,(a2) */
        d0 = rd16(m, a1);                      /* 0x00D07C move.w (a1),$6(a2) */
        wr16(m, a2 + 6u, d0);
        wr16(m, a2 + 4u, rd16(m, a2 + 6u));    /* 0x00D080 move.w $6(a2),$4(a2) */
        wr16(m, a2 + 4u, 0u);                  /* 0x00D086 move.w #$0,$4(a2) */
        wr16(m, a2 + 8u, 0xFFFFu);             /* 0x00D08C move.w #$ffff,$8(a2) */
        a2 += 0x0Au;                           /* 0x00D092 adda.w #$a,a2 */
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)                     /* 0x00D096 dbra d7,$d070 */
            goto blocks;
    }
    for (;;) {                                 /* 0x00D09C */
        wr32(m, a2, 0u);
        a2 += 0x0Au;                           /* 0x00D0A2 */
        d7 = (uint16_t)(d7 - 1u);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | d7;
        if (d7 == 0xFFFFu)                     /* 0x00D0A6 dbra d7,$d09c */
            break;
    }
blocks:
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    push_long(m, r, a0);                       /* 0x00D0AA pea.l (a0) */
    push_long(m, r, 0x0000D0B2u);              /* 0x00D0AC jsr 0x01B4A0 */
    if (Bb_01B4A0(m, r) < 0) return -1;
    r->a[7] += 4u;                             /* 0x00D0B2 adda.w #$4,a7 */

    for (i = 0; i < 8; i++) r->d[i] = sd[i];   /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6 */
    for (i = 0; i < 5; i++) r->a[i] = sa[i];
    r->a[6] = sa6;
    r->a[7] = sp0 + 4u;                        /* 0x00D0BA rts */
    return 0;
}

int Bb_0A4F2C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], sp = r->a[7];

    r->a[0] = 0x0004B658u;                     /* 0x0A4F2C lea.l $4b658.l,a0 */
    push_long(m, r, 0x0000A4F38u);             /* 0x0A4F32 jsr 0x00CFE6 */
    if (h_00CFE6(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x68F0u, 0u);                 /* 0x0A4F38 clr.w $68f0(a5) */
    wr16(m, a5 + 0x68F2u, 0u);                 /* 0x0A4F3C clr.w $68f2(a5) */
    wr16(m, a5 - 0x7D64u, 0xFF90u);            /* 0x0A4F40 move.w #$ff90,-$7d64(a5) */
    wr16(m, a5 - 0x7D6Cu, 0xFFE0u);            /* 0x0A4F46 move.w #$ffe0,-$7d6c(a5) */
    wr16(m, a5 + 0x6982u, 0u);                 /* 0x0A4F4C clr.w $6982(a5) */
    wr16(m, a5 + 0x6986u, 0u);                 /* 0x0A4F50 clr.w $6986(a5) */
    wr8(m, a5 + 0x698Bu, 0u);                  /* 0x0A4F54 clr.b $698b(a5) */
    wr8(m, a5 + 0x698Cu, 0u);                  /* 0x0A4F58 clr.b $698c(a5) */
    wr16(m, a5 - 0x7D7Cu, 0x0040u);            /* 0x0A4F5C move.w #$40,-$7d7c(a5) */
    r->a[7] = sp + 4u;                         /* 0x0A4F62 rts */
    return 0;
}
