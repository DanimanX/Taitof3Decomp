/* ROM 0x0B5CE8: (round-start task body prefix) stops the sound cue
 * (A5+0x20C8 = 0x9D + 0x045B5C) when the split-screen state allows it, runs
 * 0x01B3E0 and the stage loader 0x00CFE6 on the table 0x0004A4EC, arms the
 * A5+0x6DB8 timer (0x1E00), clears A5+0x6DC7, draws the count through
 * 0x00606A and then falls through into the 0x0B5D2C prefix, which ends at the
 * Line-A 0xA010 yield of 0x0B5DE8 - this routine never returns through an rts,
 * so the capture is a segment ending at that yield.
 * Fix: reproduce the callees' stack frames locally (0x0174FE, 0x00606A's
 * d0/d1, 0x0174B2's stale d0/d1) and keep the running A0/A2 in the registers. */
#include "bb_auto.h"

/* ROM 0x0EE0DC: Line-A 0xA03A handler — iterate (row, col, tile) triples from
 * *(A6+0xC) until row < 0, resolve each row/col via Line-A 0xA038 (Bb_0EE180),
 * and fill 0xE0 words at A0 and A0+0x800 stepping by +/-2. */
static int sub_0EE0DC(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t outer_a6 = r->a[6];
    uint32_t sv_d1 = r->d[1], sv_d2 = r->d[2], sv_a1 = r->a[1];
    uint32_t a1 = rd32(m, outer_a6 + 0x0Cu);           /* 0x0EE0E0 */
    uint32_t sp_entry = r->a[7];
    uint32_t sp_save;

    r->a[7] = sp_entry - 12u;                          /* 0x0EE0DC movem.l d1-d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d1);
    wr32(m, r->a[7] + 4u, sv_d2);
    wr32(m, r->a[7] + 8u, sv_a1);
    sp_save = r->a[7];

    for (;;) {
        uint16_t row, tile;
        uint32_t d0 = 0u;                              /* 0x0EE0E4 clr.l d0 */
        uint32_t a0, inner_a6;
        int16_t step;
        int i;

        row = rd16(m, a1);                             /* 0x0EE0E6 move.w (a1)+,d0 */
        a1 += 2u;
        if (row & 0x8000u)                             /* 0x0EE0E8 bmi */
            break;
        d0 = (uint16_t)(row << 8);                     /* 0x0EE0EA lsl.w #8,d0 */
        d0 |= rd16(m, a1);                             /* 0x0EE0EC or.w (a1)+,d0 */
        a1 += 2u;
        tile = rd16(m, a1);                            /* 0x0EE0EE move.w (a1)+,d1 */
        a1 += 2u;

        r->d[0] = d0;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | tile;
        r->a[1] = a1;
        r->a[7] = sp_save;
        push_long(m, r, d0);                           /* 0x0EE0F0 move.l d0,-(a7) */

        /* 0x0EE0F2 dc.w $a038 -> 0x0EA2BC Line-A handler -> Bb_0EE180 */
        r->a[7] -= 8u;                                 /* 68020 format-0 exception frame */
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x000EE0F6u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, r->a[6]);                      /* 0x0EA2BC link.w a6,#0 */
        inner_a6 = r->a[7];
        r->a[6] = inner_a6;
        r->a[7] -= 8u;                                 /* 0x0EA2C0 movem.l d0/a0,-(a7) */
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, r->a[0]);
        r->d[0] = 0x00000038u;                         /* 0x0EA2C8-0x0EA2D0 */
        push_long(m, r, 0x000EA2DAu);                  /* 0x0EA2D4 jsr */
        if (Bb_0EE180(m, r) < 0)
            return -1;
        r->d[0] = rd32(m, inner_a6 - 8u);              /* 0x0EA2DC movem.l (a7)+,d0/a0 */
        r->a[0] = rd32(m, inner_a6 - 4u);
        r->a[6] = rd32(m, inner_a6);                   /* 0x0EA2E0 unlk a6 ; rte */
        r->a[7] = sp_save;                             /* 0x0EE0F6 addq.l #4,a7 */

        a0 = r->d[0];                                  /* 0x0EE0F8 movea.l d0,a0 */
        step = (rd16(m, a5 - 0x8000u) == 0u) ? 2 : -2; /* 0x0EE0FA-0x0EE102 */
        for (i = 0; i < 0xE0; i++) {                   /* 0x0EE104-0x0EE110 dbra #$df */
            wr16(m, a0, tile);                         /* 0x0EE108 */
            wr16(m, a0 + 0x0800u, tile);               /* 0x0EE10A */
            a0 = (uint32_t)((int32_t)a0 + (int32_t)step); /* 0x0EE10E */
        }
        r->a[0] = a0;
    }

    r->d[1] = sv_d1;                                   /* 0x0EE116 movem.l (a7)+,d1-d2/a1 */
    r->d[2] = sv_d2;
    r->a[1] = sv_a1;
    r->a[7] = sp_entry + 4u;                           /* 0x0EE11A rts */
    return 0;
}

/* ROM 0x01C760: pass the pointer at SP+4 to Line-A 0xA03A (0x0EE0DC), then
 * write 0x0800 to 0x626000 (normal) or 0x6261C2 (flipped). */
static int sub_01C760(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], sv_a6 = r->a[6];
    uint32_t arg = rd32(m, sp + 4u);
    uint32_t frame_a6;

    push_long(m, r, sv_a0);                            /* 0x01C760 move.l a0,-(a7) */
    r->a[0] = arg;                                     /* 0x01C762 movea.l $8(a7),a0 */
    push_long(m, r, arg);                              /* 0x01C766 pea.l (a0) */

    /* 0x01C768 dc.w $a03a -> 0x0EA2BC Line-A handler -> 0x0EE0DC */
    r->a[7] -= 8u;                                     /* 68020 format-0 exception frame */
    wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
    wr32(m, r->a[7] + 2u, 0x0001C76Cu);
    wr16(m, r->a[7] + 6u, 0x0028u);
    push_long(m, r, sv_a6);                            /* 0x0EA2BC link.w a6,#0 */
    frame_a6 = r->a[7];
    r->a[6] = frame_a6;
    r->a[7] -= 8u;                                     /* 0x0EA2C0 movem.l d0/a0,-(a7) */
    wr32(m, r->a[7] + 0u, sv_d0);
    wr32(m, r->a[7] + 4u, arg);
    r->d[0] = 0x0000003Au;                             /* 0x0EA2C8-0x0EA2D0 */
    push_long(m, r, 0x000EA2DAu);                      /* 0x0EA2D4 jsr */
    if (sub_0EE0DC(m, r) < 0)
        return -1;
    r->d[0] = sv_d0;                                   /* 0x0EA2DC movem.l (a7)+,d0/a0 */
    r->a[0] = arg;
    r->a[6] = rd32(m, frame_a6);                       /* 0x0EA2E0 unlk a6 ; rte */
    r->a[7] = sp - 4u;                                 /* 0x01C76C addq.l #4,a7 */

    if (rd16(m, a5 - 0x8000u) == 0u)                   /* 0x01C76E-0x01C772 */
        wr16(m, 0x00626000u, 0x0800u);                 /* 0x01C774 */
    else
        wr16(m, 0x006261C2u, 0x0800u);                 /* 0x01C780 (no capture reaches it yet, not counted) */

    r->a[0] = sv_a0;                                   /* 0x01C77C/0x01C788 movea.l (a7)+,a0 */
    r->a[7] = sp + 4u;                                 /* 0x01C77E/0x01C78A rts */
    return 0;
}

/* ROM 0x01B416: clear 0x800 longs (0x2000 bytes) at 0x616000. */
static void sub_01B416(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0;
    uint16_t d0;

    wr32(m, sp - 8u, r->d[0]);                 /* 0x01B416 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, r->a[0]);
    r->a[7] = sp - 8u;
    a0 = 0x00616000u;                          /* 0x01B41A lea.l $616000.l,a0 */
    d0 = 0x07FFu;                              /* 0x01B420 move.w #$7ff,d0 */
    do {                                       /* 0x01B424 move.l #0,(a0)+ */
        wr32(m, a0, 0u);
        a0 += 4u;
        d0 = (uint16_t)(d0 - 1u);              /* 0x01B42A dbra */
    } while (d0 != 0xFFFFu);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    r->a[0] = a0;
    r->d[0] = rd32(m, sp - 8u);                /* 0x01B42E movem.l (a7)+ */
    r->a[0] = rd32(m, sp - 4u);
    r->a[7] = sp + 4u;                         /* 0x01B432 rts */
}

/* ROM 0x01B4A0: draw the (attr, src) block records at the pointer SP+4:
 * word count, then count+1 records of long/word/long, each through 0x01B434. */
static void sub_01B4A0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7], a0, sv_d0 = r->d[0], sv_a0 = r->a[0];
    uint16_t d0;

    wr32(m, sp - 8u, sv_d0);                   /* 0x01B4A0 movem.l d0/a0,-(a7) */
    wr32(m, sp - 4u, sv_a0);
    r->a[7] = sp - 8u;
    a0 = rd32(m, r->a[7] + 0x0Cu);             /* 0x01B4A4 movea.l $c(a7),a0 */
    d0 = rd16(m, a0);                          /* 0x01B4A8 move.w (a0)+,d0 */
    a0 += 2u;
    do {
        push_long(m, r, rd32(m, a0));          /* 0x01B4AA move.l (a0)+,-(a7) */
        a0 += 4u;
        push_word(m, r, rd16(m, a0));          /* 0x01B4AC move.w (a0)+,-(a7) */
        a0 += 2u;
        push_long(m, r, rd32(m, a0));          /* 0x01B4AE move.l (a0)+,-(a7) */
        a0 += 4u;
        r->a[0] = a0;                          /* the running list pointer, saved by 0x01B434 */
        push_long(m, r, 0x0001B4B4u);          /* 0x01B4B0 bsr.w 0x01B434 */
        Bb_01B434_copy(m, r);
        r->a[7] += 10u;                        /* 0x01B4B4 lea.l $a(a7),a7 */
        d0 = (uint16_t)(d0 - 1u);              /* 0x01B4B8 dbra */
    } while (d0 != 0xFFFFu);
    r->d[0] = sv_d0;                           /* 0x01B4BC movem.l (a7)+,d0/a0 */
    r->a[0] = sv_a0;
    r->a[7] = sp + 4u;                         /* 0x01B4C0 rts */
}

/* ROM 0x00CFE6: load the stage description at A0: reset the text planes
 * (0x01B3FE/0x01B40A/0x01B416), clear the six A5-0x7D64..0x7D80 cursors, take
 * the three pointers (0x150(a5), the 0xA03A descriptor, the tile block), copy
 * the tile block to palette RAM 0x440800 (count = (word+1) << 5, steps
 * 4/4/4), fill the four 0xA-byte A5+0x106 records, then draw the tail block
 * through 0x01B4A0. All 14 saved registers are restored. */
static int sub_00CFE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7], a0 = r->a[0], a1, a2, d7;
    uint32_t sv[14];
    int i;
    uint16_t w;

    for (i = 0; i < 8; i++)                    /* 0x00CFE6 movem.l d0-d7/a0-a4/a6,-(a7) */
        sv[i] = r->d[i];
    sv[8] = r->a[0];
    sv[9] = r->a[1];
    sv[10] = r->a[2];
    sv[11] = r->a[3];
    sv[12] = r->a[4];
    sv[13] = r->a[6];
    r->a[7] = sp - 56u;
    for (i = 0; i < 14; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, sv[i]);

    push_long(m, r, 0x0000CFF0u);              /* 0x00CFEA jsr 0x01B3FE */
    if (Bb_01B3FE(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CFF6u);              /* 0x00CFF0 jsr 0x01B40A */
    if (Bb_01B40A(m, r) < 0)
        return -1;
    push_long(m, r, 0x0000CFFCu);              /* 0x00CFF6 jsr 0x01B416 */
    sub_01B416(m, r);

    wr32(m, a5 - 0x7D80u, 0u);                 /* 0x00CFFC */
    wr32(m, a5 - 0x7D6Cu, 0u);                 /* 0x00D004 */
    wr32(m, a5 - 0x7D7Cu, 0u);                 /* 0x00D00C */
    wr32(m, a5 - 0x7D68u, 0u);                 /* 0x00D014 */
    wr32(m, a5 - 0x7D78u, 0u);                 /* 0x00D01C */
    wr32(m, a5 - 0x7D64u, 0u);                 /* 0x00D024 */
    wr32(m, a5 + 0x0150u, rd32(m, a0));        /* 0x00D02C move.l (a0)+,$150(a5) */
    a0 += 4u;
    wr16(m, a5 + 0x01A8u, 0u);                 /* 0x00D030 */
    push_long(m, r, rd32(m, a0));              /* 0x00D036 move.l (a0)+,-(a7) */
    a0 += 4u;
    push_long(m, r, 0x0000D03Eu);              /* 0x00D038 jsr 0x01C760 */
    if (sub_01C760(m, r) < 0)
        return -1;
    r->a[7] += 4u;                             /* 0x00D03E adda.w #$4,a7 */

    a1 = rd32(m, a0);                          /* 0x00D042 movea.l (a0)+,a1 */
    a0 += 4u;
    r->a[0] = a0;
    r->a[1] = a1;
    w = rd16(m, a1);                           /* 0x00D044 move.w (a1)+,d7 */
    a1 += 2u;
    r->a[1] = a1;
    d7 = (r->d[7] & 0xFFFF0000u) | w;
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 + 1u) & 0xFFFFu); /* 0x00D046 addq.w #1,d7 */
    d7 = (d7 & 0xFFFF0000u) | (uint16_t)((d7 << 5) & 0xFFFFu); /* 0x00D048 lsl.w #5,d7 */
    r->d[7] = d7;
    push_long(m, r, a1);                       /* 0x00D04A pea.l (a1) */
    push_long(m, r, 0x00440800u);              /* 0x00D04C pea.l $440800 */
    push_word(m, r, (uint16_t)d7);             /* 0x00D052 move.w d7,-(a7) */
    push_word(m, r, 4u);                       /* 0x00D054 */
    push_word(m, r, 4u);                       /* 0x00D058 */
    push_word(m, r, 4u);                       /* 0x00D05C */
    /* 0x00D060 dc.w $a01f: queue the tile-block copy. */
    {
        uint32_t sv_d0 = r->d[0], sv_a0 = r->a[0], frame, sp0 = r->a[7];

        r->a[7] -= 8u;
        wr16(m, r->a[7] + 0u, (uint16_t)r->sr);
        wr32(m, r->a[7] + 2u, 0x0000D062u);
        wr16(m, r->a[7] + 6u, 0x0028u);
        push_long(m, r, r->a[6]);
        frame = r->a[7];
        r->a[6] = frame;
        r->a[7] -= 8u;
        wr32(m, r->a[7] + 0u, sv_d0);
        wr32(m, r->a[7] + 4u, sv_a0);
        r->d[0] = 0x0000001Fu;
        push_long(m, r, 0x0000EA2DAu);
        Bb_0ED85C(m, r);
        r->d[0] = rd32(m, frame - 8u);
        r->a[0] = rd32(m, frame - 4u);
        r->a[6] = rd32(m, frame);
        r->a[7] = sp0;
    }
    r->a[7] += 16u;                            /* 0x00D064 adda.w #$10,a7 */

    a2 = a5 + 0x0106u;                         /* 0x00D068 lea.l $106(a5),a2 */
    w = 3u;                                    /* 0x00D06C move.w #$3,d7 */
    a0 = r->a[0];
    for (;;) {
        a1 = rd32(m, a0);                      /* 0x00D070 movea.l (a0)+,a1 */
        a0 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        if (a1 == 0u) {                        /* 0x00D072 ; 0x00D078 beq $d09c */
            /* 0x00D09C: once a null pointer shows up the rest of the four
             * 0xA-byte records are zeroed, still counting D7 down. */
            do {
                wr32(m, a2, 0u);               /* 0x00D09C move.l #0,(a2) */
                a2 += 0x0Au;                   /* 0x00D0A2 adda.w #$a,a2 */
                w = (uint16_t)(w - 1u);        /* 0x00D0A6 dbra $d09c */
            } while (w != 0xFFFFu);
            goto tail;
        }
        wr32(m, a2, a1);                       /* 0x00D07A move.l a1,(a2) */
        wr16(m, a2 + 6u, rd16(m, a1));         /* 0x00D07C move.w (a1),$6(a2) */
        wr16(m, a2 + 4u, rd16(m, a2 + 6u));    /* 0x00D080 move.w $6(a2),$4(a2) */
        wr16(m, a2 + 4u, 0u);                  /* 0x00D086 move.w #0,$4(a2) */
        wr16(m, a2 + 8u, 0xFFFFu);             /* 0x00D08C move.w #$ffff,$8(a2) */
        a2 += 0x0Au;                           /* 0x00D092 adda.w #$a,a2 */
        w = (uint16_t)(w - 1u);                /* 0x00D096 dbra $d070 */
        if (w == 0xFFFFu)
            break;
    }
tail:
    a0 = r->a[0];
    r->a[2] = a2;                              /* 0x00D068..0x00D0A6: the running record base */
    push_long(m, r, a0);                       /* 0x00D0AA pea.l (a0) */
    push_long(m, r, 0x0000D0B2u);              /* 0x00D0AC jsr 0x01B4A0 */
    sub_01B4A0(m, r);
    r->a[7] += 4u;                             /* 0x00D0B2 adda.w #$4,a7 */

    for (i = 0; i < 8; i++)                    /* 0x00D0B6 movem.l (a7)+,d0-d7/a0-a4/a6 */
        r->d[i] = rd32(m, sp - 56u + 4u * (uint32_t)i);
    r->a[0] = rd32(m, sp - 56u + 32u);
    r->a[1] = rd32(m, sp - 56u + 36u);
    r->a[2] = rd32(m, sp - 56u + 40u);
    r->a[3] = rd32(m, sp - 56u + 44u);
    r->a[4] = rd32(m, sp - 56u + 48u);
    r->a[6] = rd32(m, sp - 56u + 52u);
    r->a[7] = sp + 4u;                         /* 0x00D0BA rts */
    return 0;
}

int Bb_0B5CE8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];

    if (rd8(m, a5 + 0x021Cu) != 0u) {          /* 0x0B5CE8 tst.b $21c(a5) */
        if (rd8(m, a5 - 0x326Bu) != 2u)        /* 0x0B5CEE cmpi.b #2 ; bne */
            goto skip;
    }
    wr16(m, a5 + 0x20C8u, 0x009Du);            /* 0x0B5CF6 move.w #$9d,$20c8(a5) */
    push_long(m, r, 0x000B5D02u);              /* 0x0B5CFC jsr 0x045B5C */
    if (Bb_045B5C(m, r) < 0)
        return -1;
skip:
    push_long(m, r, 0x000B5D08u);              /* 0x0B5D02 jsr 0x01B3E0 */
    if (Bb_01B3E0(m, r) < 0)
        return -1;
    r->a[0] = 0x0004A4ECu;                     /* 0x0B5D08 lea.l $4a4ec.l,a0 */
    push_long(m, r, 0x000B5D14u);              /* 0x0B5D0E jsr 0x00CFE6 */
    if (sub_00CFE6(m, r) < 0)
        return -1;
    wr16(m, a5 + 0x6DB8u, 0x1E00u);            /* 0x0B5D14 */
    wr8(m, a5 + 0x6DC7u, 0u);                  /* 0x0B5D1A clr.b $6dc7(a5) */
    push_word(m, r, 0x001Eu);                  /* 0x0B5D1E move.w #$1e,-(a7) */
    push_word(m, r, 8u);                       /* 0x0B5D22 move.w #$8,-(a7) */
    push_long(m, r, 0x000B5D2Cu);              /* 0x0B5D26 jsr 0x00606A */
    /* 0x00606E move.w $10(a7),d0 and 0x00618E moveq #0,d1 ; move.w $12(a7),d1:
     * Bb_00606A's translation keeps them in locals, so set the values its
     * callees save, then restore the entry values (its movem.l restores). */
    {
        uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 8u;
        r->d[1] = 0x0000001Eu;
        if (Bb_00606A(m, r) < 0)
            return -1;
        r->d[0] = sv_d0;
        r->d[1] = sv_d1;
    }
    /* 0x0B5D2C: falls through into the 0x0B5D2C prefix (adda.w #4,a7 pops the
     * two words above), which ends at the Line-A 0xA010 yield 0x0B5DE8. */
    {
        /* Bb_0B5D2C keeps the loop d0/d1 in locals, so the 0x0174B2 movem save
         * of its last 0x0AFC24 call holds the stale entry registers. Reproduce
         * the ROM's save there: d0 = loop end 0, d1 = (entry high) | (table
         * 0x0B5E06[0] + 0x30), d2/a0 already correct. */
        uint32_t sv_d0 = r->d[0], sv_d1 = r->d[1];
        int rc = Bb_0B5D2C(m, r);

        wr32(m, r->a[7] - 0x28u, sv_d0 & 0xFFFF0000u);
        wr32(m, r->a[7] - 0x24u,
             (sv_d1 & 0xFFFF0000u) | ((uint32_t)rd16(m, 0x000B5E06u) + 0x30u));
        return rc;
    }
}
