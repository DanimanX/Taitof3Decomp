/* ROM 0x139A26: per-frame update of one four-block prop object (A4). It walks
 * the four 0x18-byte particle blocks twice (0x13B80E draws the blocks whose
 * state word +4 is below 0x14, 0x13B26C draws the two body sprites, 0x13B12C
 * the five extra ones, 0x13B842 the blocks at/above state 0x14), ticks the
 * block timers (0x13AE6C) and integrates them (0x13AF58), steps the 3-frame
 * animation counter (0x13AB4C), queues a two-colour palette fade every 16
 * frames through 0x000E0E (0x13AB9A), and finally advances the Y position word
 * at A4+0x22 by the long at A4+0x2A and subtracts 0x1B8 from that velocity:
 *
 *   139A26  bsr 13B80E / 13B26C / 13B12C / 13AE6C / 13AF58 / 13AB4C / 13AB9A
 *   139A42  d0 = l[A4+0x2A] ; l[A4+0x22] += d0 ; l[A4+0x2A] -= 0x1B8
 *   139A52  rts
 *
 * The sprite queue is A5+0x1D1C (a byte pointer that grows downwards) guarded
 * by the free-slot counter A5+0x1CFE; each record is 18 bytes:
 *   +0 long sprite pointer, +4/+6 filler, +8 X, +0xA Y, +0xC command,
 *   +0xE/+0x10 filler. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x000D9C: interpolate the 0x18-byte colour records of (A0) towards (A1) into
 * the 0x410000 buffer at D6, shifted right by the shift in D6's caller. Only
 * the increment (destination - source) is scaled, the absolute colour stays in
 * +0/+4/+8. Pops its own return address. */
static void h_000d9c(const f3mem_t *m, uint32_t *pa0, uint32_t *pa1,
                     uint32_t shift, uint32_t count, uint32_t d6)
{
    uint32_t a2 = 0x00410000u + d6;              /* 0x000D9C lea.l $410000.l,a2 */
    uint32_t d7 = (uint16_t)(count - 1u);        /* 0x000DA6/0x000DA8 */
    uint32_t a0 = *pa0, a1 = *pa1;

    for (;;) {
        uint32_t d0 = rd32(m, a0), d1, d2, d3, d4, d5;

        a0 += 4u;                                /* 0x000DAA move.l (a0)+,d0 */
        d1 = d0;                                 /* 0x000DAC */
        d2 = d0;                                 /* 0x000DAE */
        d3 = rd32(m, a1);                        /* 0x000DB0 move.l (a1)+,d3 */
        a1 += 4u;
        d4 = d3;                                 /* 0x000DB2 */
        d5 = d3;                                 /* 0x000DB4 */
        d0 &= 0x00FF0000u;                       /* 0x000DB6 andi.l #$ff0000 */
        wr32(m, a2, d0);                         /* 0x000DBC */
        d3 &= 0x00FF0000u;                       /* 0x000DBE */
        d3 -= d0;                                /* 0x000DC4 sub.l */
        d3 = (uint32_t)((int32_t)d3 >> (shift & 0x3Fu)); /* 0x000DC6 asr.l */
        wr32(m, a2 + 0x0Cu, d3);                 /* 0x000DC8 */
        d1 &= 0x0000FF00u;                       /* 0x000DCC andi.l #$ff00 */
        d1 <<= 8;                                /* 0x000DD2 lsl.l #$8 */
        wr32(m, a2 + 0x04u, d1);                 /* 0x000DD4 */
        d4 &= 0x0000FF00u;                       /* 0x000DD8 */
        d4 <<= 8;                                /* 0x000DDE */
        d4 -= d1;                                /* 0x000DE0 */
        d4 = (uint32_t)((int32_t)d4 >> (shift & 0x3Fu)); /* 0x000DE2 asr.l */
        wr32(m, a2 + 0x10u, d4);                 /* 0x000DE4 */
        d2 &= 0x000000FFu;                       /* 0x000DE8 andi.l #$ff */
        d2 = (d2 << 16) | (d2 >> 16);            /* 0x000DEE swap d2 */
        wr32(m, a2 + 0x08u, d2);                 /* 0x000DF0 */
        d5 &= 0x000000FFu;                       /* 0x000DF4 */
        d5 = (d5 << 16) | (d5 >> 16);            /* 0x000DFA swap d5 */
        d5 -= d2;                                /* 0x000DFC */
        d5 = (uint32_t)((int32_t)d5 >> (shift & 0x3Fu)); /* 0x000DFE asr.l */
        wr32(m, a2 + 0x14u, d5);                 /* 0x000E00 */
        a2 += 0x18u;                             /* 0x000E04 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x000E08 dbra */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }
    *pa0 = a0;
    *pa1 = a1;
}

/* 0x000D54: take a free slot of the 32-entry 0x416180 fade table (6 bytes
 * each), store the duration in D2, the D1 bit mask and the D0 offset, and start
 * the interpolation; D0/A0 come back as the slot pointer, or -1 when full. */
static uint32_t h_000d54(const f3mem_t *m, f3regs_t *r)
{
    /* 0x000D58 movem.l d0-d7/a1-a3: every one of them comes back unchanged */
    uint32_t sv[11];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d5, d6 = 0u, d7 = 0x1Fu;
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint32_t a3 = 0x00416180u;                   /* 0x000D5C lea.l $416180.l,a3 */
    uint32_t ret;
    int k;

    for (k = 0; k < 8; k++)
        sv[k] = r->d[k];
    sv[8] = r->a[1];
    sv[9] = r->a[2];
    sv[10] = r->a[3];

    for (;;) {
        if (rd16(m, a3) == 0u) {                 /* 0x000D66 tst.w (a3) ; bne */
            wr16(m, a3, (uint16_t)d2);           /* 0x000D6A */
            if ((uint16_t)d2 == 0u) {            /* 0x000D6C beq.b */
                ret = 0xFFFFFFFFu;               /* 0x000D8E suba.l a0,a0 ; subq */
                break;
            }
            d5 = (uint16_t)(1u << (d1 & 0x1Fu)); /* 0x000D6E/0x000D70 lsl.w d1,d5 */
            wr16(m, a3 + 2u, (uint16_t)d5);      /* 0x000D72 */
            wr16(m, a3 + 4u, (uint16_t)d0);      /* 0x000D76 */
            h_000d9c(m, &a0, &a1, d1, d2, d6);   /* 0x000D7A jsr $d9c(pc) */
            ret = a3;                            /* 0x000D7E movea.l a3,a0 */
            break;
        }
        d6 = (uint16_t)(d6 + 0x300u);            /* 0x000D82 addi.w #$300,d6 */
        a3 += 6u;                                /* 0x000D86 lea.l $6(a3),a3 */
        d7 = (uint16_t)(d7 - 1u);                /* 0x000D8A dbra d7 */
        if ((uint16_t)d7 == 0xFFFFu) {
            ret = 0xFFFFFFFFu;                   /* 0x000D8E/0x000D90 */
            break;
        }
    }
    for (k = 0; k < 8; k++)                      /* 0x000D92 movem.l (a7)+,d0-d7/a1-a3 */
        r->d[k] = sv[k];
    r->a[1] = sv[8];
    r->a[2] = sv[9];
    r->a[3] = sv[10];
    return ret;
}

/* 0x000E0E: (src, dst, offset, count, shift) wrapper around 0x000D54; the slot
 * pointer collapses into D0, D1/D2/A0/A1 survive and the return address is
 * popped from the stack. */
static void h_000e0e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t src = rd32(m, sp + 4u), dst = rd32(m, sp + 8u);
    uint32_t a0s = r->a[0], a1s = r->a[1];      /* 0x000E12 movem.l d1-d2/a0-a1 */
    uint32_t d1s = r->d[1], d2s = r->d[2];

    r->a[0] = src;                               /* 0x000E16 movea.l $8(a6),a0 */
    r->a[1] = dst;                               /* 0x000E1A movea.l $c(a6),a1 */
    r->d[0] = rd32(m, sp + 12u);                 /* 0x000E1E */
    r->d[1] = rd32(m, sp + 16u);                 /* 0x000E22 */
    r->d[2] = rd32(m, sp + 20u);                 /* 0x000E26 */
    r->a[0] = h_000d54(m, r);                    /* 0x000E2A jsr $d54.w */
    r->d[0] = r->a[0];                           /* 0x000E2E move.l a0,d0 */
    r->d[1] = d1s;                               /* 0x000E30 movem.l (a7)+ */
    r->d[2] = d2s;
    r->a[0] = a0s;
    r->a[1] = a1s;
    r->a[7] = sp + 4u;                           /* unlk a6 ; rts */
}

/* queue one 18-byte record at A5+0x1D1C (predecrement) when A5+0x1CFE says a
 * slot is free; A0 ends on the new record. */
static void q_sprite(const f3mem_t *m, f3regs_t *r, uint32_t ptr, uint16_t f04,
                     uint16_t f06, uint16_t x, uint16_t y, uint16_t cmd,
                     uint16_t f14, uint16_t f16)
{
    uint32_t a5 = r->a[5];
    uint32_t p;

    if (rd16(m, a5 + 0x1CFEu) == 0u)             /* tst.w $1cfe(a5) ; beq */
        return;
    p = rd32(m, a5 + 0x1D1Cu) - 18u;             /* movea.l $1d1c(a5),a0 ; 7 words + 1 long */
    wr32(m, p, ptr);
    wr16(m, p + 0x04u, f04);
    wr16(m, p + 0x06u, f06);
    wr16(m, p + 0x08u, x);
    wr16(m, p + 0x0Au, y);
    wr16(m, p + 0x0Cu, cmd);
    wr16(m, p + 0x0Eu, f14);
    wr16(m, p + 0x10u, f16);
    wr16(m, a5 + 0x1CFEu, (uint16_t)(rd16(m, a5 + 0x1CFEu) - 1u));
    wr32(m, a5 + 0x1D1Cu, p);
    r->a[0] = p;
}

/* 0x13B876: screen position of this object into D0/D1 (minus the camera origin
 * at A5+0x1BC4/0x1BC6), the two draw tables into A1/A2, and A4 onto the first
 * of the four 0x18-byte sub-blocks. */
static void h_13b876(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];

    r->d[0] = wset(r->d[0], (uint16_t)(rd16(m, a4 + 0x1Eu) - rd16(m, a5 + 0x1BC4u)));
    r->d[1] = wset(r->d[1], (uint16_t)(rd16(m, a4 + 0x22u) - rd16(m, a5 + 0x1BC6u)));
    r->a[1] = 0x0013B8FCu;                       /* 0x13B886 lea.l $13b8fc(pc),a1 */
    r->a[2] = 0x0013B904u;                       /* 0x13B88A lea.l $13b904(pc),a2 */
    r->a[4] = a4 + 0x5Eu;                        /* 0x13B88E lea.l $5e(a4),a4 */
    r->a[7] += 4u;                               /* 0x13B892 rts */
}

/* 0x13B894: queue the sprite of the sub-block at A4. Its +4 word indexes the
 * 8-byte 0x13B904 descriptors (sprite pointer, two signed offsets), its +2 word
 * picks the 4-byte 0x13B8FC pair (a frame-dependent extra offset) and is copied
 * into the record; when +2 is non-zero the descriptor pointer's +2 word scaled
 * by 16 is subtracted from the descriptor's X offset. */
static void h_13b894(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a1 = r->a[1], a2 = r->a[2];
    uint16_t x, y, d6, o4, o5;
    uint32_t a3, adesc;
    int16_t state = (int16_t)rd16(m, a4 + 4u);

    if (state < 0) {                             /* 0x13B894 tst.w ; bmi.w */
        r->a[7] += 4u;
        return;
    }
    x = (uint16_t)(rd16(m, a4 + 8u) + (uint16_t)r->d[0]);   /* 0x13B89C..0x13B8A4 */
    y = (uint16_t)(rd16(m, a4 + 0x0Cu) + (uint16_t)r->d[1]);
    adesc = a2 + (uint32_t)(uint16_t)state * 8u; /* 0x13B8A8/0x13B8AC lea (a2,d4.w*8) */
    a3 = rd32(m, adesc);                         /* 0x13B8B0 movea.l (a0)+,a3 */
    o4 = rd16(m, adesc + 4u);                    /* 0x13B8B2 move.w (a0)+,d4 */
    o5 = rd16(m, adesc + 6u);                    /* 0x13B8B4 move.w (a0)+,d5 */
    d6 = rd16(m, a4 + 2u);                       /* 0x13B8B6 move.w $2(a4),d6 */
    if (d6 != 0u) {                              /* 0x13B8BA beq.w */
        uint16_t d7 = (uint16_t)(rd16(m, a3 + 2u) + 1u);    /* 0x13B8BE/0x13B8C2 */
        d7 = (uint16_t)(d7 << 4);                            /* 0x13B8C4 lsl.w #$4 */
        o4 = (uint16_t)(o4 + d7);                            /* 0x13B8C6 */
        o4 = (uint16_t)(0u - o4);                            /* 0x13B8C8 neg.w */
    }
    {
        uint32_t idx = a1 + (uint32_t)(int32_t)(int16_t)d6 * 4u;  /* (a1,d6.w*4) */
        o4 = (uint16_t)(o4 + rd16(m, idx));      /* 0x13B8CA */
        o5 = (uint16_t)(o5 + rd16(m, idx + 2u)); /* 0x13B8CE */
    }
    x = (uint16_t)(x + o4);                      /* 0x13B8D2 */
    y = (uint16_t)(y + o5);                      /* 0x13B8D4 */
    q_sprite(m, r, a3, 0u, 0u, x, y, 0x008Cu, d6, 0u);  /* 0x13B8DC..0x13B8F6 */
    r->a[7] += 4u;                               /* 0x13B8FA rts */
}

/* 0x13B80E: draw the sub-blocks whose state word +4 is below 0x14. */
static void h_13b80e(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d[8], sv_a[5];
    uint16_t cnt;
    int i;

    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {      /* 0x13B80E tst.w ; beq */
        r->a[7] += 4u;                           /* 0x13B816 rts */
        return;
    }
    for (i = 0; i < 8; i++)                      /* 0x13B818 movem.l d0-d7/a0-a4 */
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];

    push_long(m, r, 0x0013B820u);                /* 0x13B81C bsr.w $13b876 */
    h_13b876(m, r);
    push_word(m, r, 3u);                         /* 0x13B820 move.w #$3,-(a7) */
    cnt = 3u;
    for (;;) {
        if ((uint16_t)rd16(m, r->a[4] + 4u) <= 0x13u) {  /* 0x13B824 cmpi.w ; bhi */
            push_long(m, r, 0x0013B832u);        /* 0x13B82E bsr.w $13b894 */
            h_13b894(m, r);
        }
        r->a[4] += 0x18u;                        /* 0x13B832 lea.l $18(a4),a4 */
        cnt = (uint16_t)(cnt - 1u);              /* 0x13B836 subq.w #$1,(a7) */
        if ((int16_t)cnt < 0)                    /* 0x13B838 bpl.b */
            break;
    }
    r->a[7] += 2u;                               /* 0x13B83A addq.w #$2,a7 */

    for (i = 0; i < 8; i++)                      /* 0x13B83C movem.l (a7)+ */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    r->a[7] += 4u;                               /* 0x13B840 rts */
}

/* 0x13B842: the same four-block walk, but for the blocks whose state word +4 is
 * at/above 0x14. */
static void h_13b842(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d[8], sv_a[5];
    uint16_t cnt;
    int i;

    if (rd16(m, r->a[5] + 0x34FEu) != 0u) {      /* 0x13B842 tst.w ; beq */
        r->a[7] += 4u;                           /* 0x13B84A rts */
        return;
    }
    for (i = 0; i < 8; i++)                      /* 0x13B84C movem.l */
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];

    push_long(m, r, 0x0013B854u);                /* 0x13B850 bsr.w $13b876 */
    h_13b876(m, r);
    push_word(m, r, 3u);                         /* 0x13B854 move.w #$3,-(a7) */
    cnt = 3u;
    for (;;) {
        if ((uint16_t)rd16(m, r->a[4] + 4u) >= 0x14u) {  /* 0x13B858 cmpi.w ; bcs */
            push_long(m, r, 0x0013B866u);        /* 0x13B862 bsr.w $13b894 */
            h_13b894(m, r);
        }
        r->a[4] += 0x18u;                        /* 0x13B866 */
        cnt = (uint16_t)(cnt - 1u);              /* 0x13B86A */
        if ((int16_t)cnt < 0)                    /* 0x13B86C bpl.b */
            break;
    }
    r->a[7] += 2u;                               /* 0x13B86E addq.w #$2,a7 */

    for (i = 0; i < 8; i++)                      /* 0x13B870 movem.l (a7)+ */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    r->a[7] += 4u;                               /* 0x13B874 rts */
}

/* 0x13B26C: the two body sprites at (D0+0x40/0x60, D1+0x30), the X of each
 * shifted by the (word, word) entry d4 of the 0x13B310 / 0x13B330 offset
 * tables: the first word adds to X (and A1 ends past it), the second goes into
 * the record's +6 field. */
static void h_13b26c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d2, d3;
    uint32_t d4, a1;

    if (rd16(m, a5 + 0x34FEu) != 0u) {           /* 0x13B26C tst.w ; beq */
        r->a[7] += 4u;                           /* 0x13B274 rts */
        return;
    }
    d0 = (uint16_t)(rd16(m, a4 + 0x1Eu) - rd16(m, a5 + 0x1BC4u));  /* 0x13B276..0x13B27E */
    d1 = (uint16_t)(rd16(m, a4 + 0x22u) - rd16(m, a5 + 0x1BC6u));  /* 0x13B27A..0x13B282 */
    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);

    /* first sprite */
    d2 = (uint16_t)(d0 + 0x40u);                 /* 0x13B286/0x13B28A */
    d3 = (uint16_t)(d1 + 0x30u);                 /* 0x13B288/0x13B28E */
    d4 = (uint16_t)rd16(m, a4 + 0x36u);          /* 0x13B292 */
    a1 = 0x0013B310u + d4 * 4u;                  /* 0x13B296 lea.l pc,d4.w*4 */
    d2 = (uint16_t)(d2 + rd16(m, a1));           /* 0x13B29E add.w (a1)+,d2 */
    q_sprite(m, r, 0x00042CE2u, 0u, rd16(m, a1 + 2u), d2, d3,
             0x0090u, 0u, 0u);                  /* 0x13B2A6..0x13B2C6 */

    /* second sprite */
    d2 = (uint16_t)(d0 + 0x60u);                 /* 0x13B2CA/0x13B2CE */
    d3 = (uint16_t)(d1 + 0x30u);                 /* 0x13B2CC/0x13B2D2 */
    d4 = (uint16_t)rd16(m, a4 + 0x36u);          /* 0x13B2D6 */
    a1 = 0x0013B330u + d4 * 4u;                  /* 0x13B2DA */
    d2 = (uint16_t)(d2 + rd16(m, a1));           /* 0x13B2E2 */
    q_sprite(m, r, 0x00042CE2u, 1u, rd16(m, a1 + 2u), d2, d3,
             0x0090u, 0u, 0u);                  /* 0x13B2EA..0x13B30A */

    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);
    r->d[2] = wset(r->d[2], d2);
    r->d[3] = wset(r->d[3], d3);
    r->d[4] = wset(r->d[4], (uint16_t)d4);
    r->a[1] = a1 + 2u;                           /* (a1)+ left A1 past the first word */
    r->a[7] += 4u;                               /* 0x13B30E rts */
}

/* 0x13B12C: the five extra sprites of the object -- two 2-frame body pieces from
 * the 0x13B25C/0x13B264 pointer pair selected by (w[A4+0x30] & 1), a centre
 * piece, the 0x9A overlay and, after the state-0x14 sub-block pass, the
 * 0x42C16 piece. */
static void h_13b12c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0, d1, d2, d3;
    uint32_t d4;

    if (rd16(m, a5 + 0x34FEu) != 0u) {           /* 0x13B12C tst.w ; beq.w */
        r->a[7] += 4u;                           /* 0x13B134 rts */
        return;
    }
    d0 = (uint16_t)(rd16(m, a4 + 0x1Eu) - rd16(m, a5 + 0x1BC4u));  /* 0x13B136..0x13B13E */
    d1 = (uint16_t)(rd16(m, a4 + 0x22u) - rd16(m, a5 + 0x1BC6u));  /* 0x13B13A..0x13B142 */
    d4 = (uint16_t)(rd16(m, a4 + 0x30u) & 1u);   /* 0x13B152/0x13B156 */

    /* 0x13B146..0x13B180: first body piece */
    d2 = (uint16_t)(d0 - 0x50u);                 /* 0x13B14A addi.w #$ffb0 */
    d3 = (uint16_t)(d1 + 0x10u);                 /* 0x13B14E */
    q_sprite(m, r, rd32(m, 0x0013B25Cu + d4 * 4u), 0u, 0u, d2, d3, 0x0090u, 0u, 0u);
    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);

    /* 0x13B184..0x13B1BE: second body piece */
    d2 = (uint16_t)(d0 + 0x88u);                 /* 0x13B188 */
    d3 = (uint16_t)(d1 - 8u);                    /* 0x13B18C addi.w #$fff8 */
    q_sprite(m, r, rd32(m, 0x0013B264u + d4 * 4u), 0u, 0u, d2, d3, 0x0090u, 0u, 0u);
    r->d[2] = wset(r->d[2], d2);
    r->d[3] = wset(r->d[3], d3);

    /* 0x13B1C2..0x13B1EA: centre piece */
    d2 = d0;
    d3 = d1;
    q_sprite(m, r, 0x00042756u, 0u, 0u, d2, d3, 0x0090u, 0u, 0u);

    /* 0x13B1EE..0x13B21E: overlay piece */
    d2 = (uint16_t)(d0 + 0x50u);                 /* 0x13B1F2 */
    d3 = (uint16_t)(d1 + 0x48u);                 /* 0x13B1F6 */
    q_sprite(m, r, 0x0004365Au, 0u, 0u, d2, d3, 0x009Au, 0u, 0u);
    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], d1);
    r->d[2] = wset(r->d[2], d2);
    r->d[3] = wset(r->d[3], d3);
    r->d[4] = wset(r->d[4], (uint16_t)d4);
    r->a[4] = a4;

    push_long(m, r, 0x0013B226u);                /* 0x13B222 bsr.w $13b842 */
    h_13b842(m, r);

    /* 0x13B226..0x13B256: the last piece, offset (0x20, 0x30) */
    d2 = (uint16_t)(d0 + 0x20u);                 /* 0x13B22A */
    d3 = (uint16_t)(d1 + 0x30u);                 /* 0x13B22E */
    q_sprite(m, r, 0x00042C16u, 0u, 0u, d2, d3, 0x0090u, 0u, 0u);
    r->d[2] = wset(r->d[2], d2);
    r->d[3] = wset(r->d[3], d3);
    r->a[7] += 4u;                               /* 0x13B25A rts */
}

/* 0x13AB4C: reload the 2-frame animation counter A4+0x2E and advance the frame
 * bit A4+0x30 when it expires. */
static void h_13ab4c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x2Eu, (uint16_t)(rd16(m, a4 + 0x2Eu) - 1u));  /* 0x13AB4C */
    if ((int16_t)rd16(m, a4 + 0x2Eu) > 0) {      /* 0x13AB50 bgt.b */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a4 + 0x2Eu, 2u);                     /* 0x13AB52 */
    wr16(m, a4 + 0x30u, (uint16_t)(rd16(m, a4 + 0x30u) + 1u));  /* 0x13AB58 */
    wr16(m, a4 + 0x30u, (uint16_t)(rd16(m, a4 + 0x30u) & 1u));  /* 0x13AB5C */
    r->a[7] += 4u;                               /* 0x13AB62 rts */
}

/* 0x13AB9A: every 16 frames queue a one-line fade from the 0x00880000 or
 * 0x00F80000 colour to its partner, through 0x000E0E (offset 0x647C). */
static void h_13ab9a(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    wr16(m, a4 + 0x38u, (uint16_t)(rd16(m, a4 + 0x38u) - 1u));  /* 0x13AB9A */
    if ((int16_t)rd16(m, a4 + 0x38u) > 0) {      /* 0x13AB9E bgt.w */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a4 + 0x38u, 0x0010u);                /* 0x13ABA2 */
    d0 = rd16(m, a4 + 0x3Au);                    /* 0x13ABA8 move.w $3a(a4),d0 */
    wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) + 1u));  /* 0x13ABAC */
    d0 &= 1u;                                    /* 0x13ABB0 andi.w #$1 */
    r->d[0] = wset(r->d[0], (uint16_t)d0);
    r->a[0] = 0x0013ABE6u + d0 * 4u;             /* 0x13ABB4 lea.l $13abe6(pc,d0.w*4) */
    r->a[1] = 0x0013ABEAu + d0 * 4u;             /* 0x13ABBC lea.l $13abea(pc,d0.w*4) */
    push_long(m, r, 1u);                         /* 0x13ABC4 move.l #$1,-(a7) */
    push_long(m, r, 4u);                         /* 0x13ABCA move.l #$4,-(a7) */
    push_long(m, r, 0x0000647Cu);                /* 0x13ABD0 move.l #$647c,-(a7) */
    push_long(m, r, r->a[1]);                    /* 0x13ABD6 move.l a1,-(a7) */
    push_long(m, r, r->a[0]);                    /* 0x13ABD8 move.l a0,-(a7) */
    push_long(m, r, 0x0013ABE0u);                /* 0x13ABDA jsr $e0e.l */
    h_000e0e(m, r);
    r->a[7] += 20u;                              /* 0x13ABE0 lea.l $14(a7),a7 */
    r->a[7] += 4u;                               /* 0x13ABE4 rts */
}

int Ea_139A26(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0;

    push_long(m, r, 0x00139A2Au);                /* 0x139A26 bsr.w $13b80e */
    h_13b80e(m, r);
    push_long(m, r, 0x00139A2Eu);                /* 0x139A2A bsr.w $13b26c */
    h_13b26c(m, r);
    push_long(m, r, 0x00139A32u);                /* 0x139A2E bsr.w $13b12c */
    h_13b12c(m, r);
    push_long(m, r, 0x00139A36u);                /* 0x139A32 bsr.w $13ae6c */
    (void)Ea_13AE6C(m, r);
    push_long(m, r, 0x00139A3Au);                /* 0x139A36 bsr.w $13af58 */
    (void)Ea_13AF58(m, r);
    push_long(m, r, 0x00139A3Eu);                /* 0x139A3A bsr.w $13ab4c */
    h_13ab4c(m, r);
    push_long(m, r, 0x00139A42u);                /* 0x139A3E bsr.w $13ab9a */
    h_13ab9a(m, r);

    d0 = rd32(m, a4 + 0x2Au);                    /* 0x139A42 move.l $2a(a4),d0 */
    r->d[0] = d0;
    wr32(m, a4 + 0x22u, rd32(m, a4 + 0x22u) + d0);          /* 0x139A46 add.l d0,$22(a4) */
    wr32(m, a4 + 0x2Au, rd32(m, a4 + 0x2Au) + 0xFFFFFE48u); /* 0x139A4A addi.l */
    r->a[7] += 4u;                               /* 0x139A52 rts */
    return 0;
}
