/* ROM 0x14672C: the title/intro sequence driver. 0x146E2E runs the shared
 * intro step; while A5+0x3726 is still non-zero the script A5-0x6070 selects one
 * of the six 0x14678A state handlers from the 0x14675A table, and 0x146FEA
 * then runs the eight per-frame sub-steps. Every register it touches is saved
 * and restored; only A5-side memory changes, and the final tst.w sets the
 * flags:
 *
 *   14672C  movem.l d0-d7/a0-a4,-(a7)
 *   146730  bsr 0x146E2E ; 0x146734 tst.w A5+0x3726 ; beq 0x146750
 *   14673C  A4 = A5-0x6070 ; D0 = w(A4) ; A0 = long[0x14675A+D0*4] ; jsr (A0)
 *   14674C  bsr 0x146FEA
 *   146750  movem.l (a7)+ ; tst.w A5+0x3726 ; rts
 *
 * States: 0 (0x14678A) one 8-step fade + timer 0x100, 1 (0x1467BA) wait for it,
 * 2 (0x1467C6) sound 0x1DB, eleven palette fades, five VRAM clears, 3
 * (0x146A96) short wait, 4 (0x146AA2) the first half of the descent, 5
 * (0x146AF6) the second half. */
#include "ea_auto.h"

/* .b/.w writes to a data register keep the upper bits. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* 0x000D9C: interpolate the 0x18-byte colour records of (A0) towards (A1) into
 * the 0x410000 buffer at D6, scaled by the shift in D6's caller. */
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

/* 0x000D54: take a free slot of the 32-entry 0x416180 fade table and start the
 * interpolation; D0/A0 come back as the slot pointer, or -1 when full. */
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
                ret = 0xFFFFFFFFu;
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

/* 0x000E0E: (src, dst, offset, count, shift) wrapper around 0x000D54. */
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

/* one 0x0E0E call: push count/shift/the offset and the two block pointers. */
static void fade(const f3mem_t *m, f3regs_t *r, uint32_t src, uint32_t dst,
                 uint32_t offset, uint32_t count, uint32_t shift, uint32_t ret)
{
    push_long(m, r, shift);
    push_long(m, r, count);
    push_long(m, r, offset);
    push_long(m, r, dst);
    push_long(m, r, src);
    push_long(m, r, ret);
    h_000e0e(m, r);
    r->a[7] += 20u;                              /* lea.l $14(a7),a7 */
}

/* 0x14700C: clamp A4+0x14 to 0x80 and look the A4+0x18 timer up in 0x14702C. */
static void h_14700c(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd16(m, a4 + 0x14u) > 0x0080u)           /* 0x14700C cmpi.w #$80 ; bls.w */
        wr16(m, a4 + 0x14u, 0x0080u);            /* 0x147016 */
    r->d[0] = wset(r->d[0], rd16(m, a4 + 0x14u));          /* 0x14701C */
    wr16(m, a4 + 0x18u, rd16(m, 0x0014702Cu             /* 0x147020 move.w table(pc,d0.w),$18(a4) */
                             + (uint16_t)r->d[0] * 2u));
    r->a[7] += 4u;                               /* 0x14702A rts */
}

/* 0x1479B2: emit the next 0x20-byte sprite record of the A4+0x2444 ring. */
static void h_1479b2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d3, d4, a3;

    wr16(m, a4 + 0x3Au, (uint16_t)(rd16(m, a4 + 0x3Au) - 1u)); /* 0x1479B2 subq.w */
    if ((int16_t)rd16(m, a4 + 0x3Au) > 0) {      /* 0x1479B6 bgt.w */
        r->a[7] += 4u;
        return;
    }
    wr16(m, a4 + 0x3Au, 7u);                     /* 0x1479BA move.w #$7,$3a(a4) */
    a3 = rd32(m, a4 + 0x40u);                    /* 0x1479C0 movea.l $40(a4),a3 */
    wr32(m, a3, 0x00000020u);                    /* 0x1479C4 move.l #$20,(a3) */
    d3 = rd32(m, a4 + 0x22u) + 0x01200000u;      /* 0x1479CA/0x1479D2 */
    d4 = rd32(m, a4 + 0x26u) + 0x01500000u;      /* 0x1479CE/0x1479D8 */
    r->d[3] = d3;
    r->d[4] = d4;
    wr32(m, a3 + 0x04u, d3);                     /* 0x1479DE */
    wr32(m, a3 + 0x08u, d4);                     /* 0x1479E2 */
    wr32(m, a3 + 0x14u, 4u);                     /* 0x1479E6 */
    wr16(m, a3 + 0x18u, rd16(m, a4 + 0x3Cu));    /* 0x1479EE */
    wr32(m, a3 + 0x1Cu, 0u);                     /* 0x1479F4 */
    wr16(m, a4 + 0x3Cu, (uint16_t)(rd16(m, a4 + 0x3Cu) + 1u));  /* 0x1479FC */
    wr16(m, a4 + 0x3Cu, (uint16_t)(rd16(m, a4 + 0x3Cu) & 7u));  /* 0x147A00 */
    wr32(m, a4 + 0x40u, a3 + 0x20u);             /* 0x147A06 addi.l #$20,$40(a4) */
    wr16(m, a4 + 0x3Eu, (uint16_t)(rd16(m, a4 + 0x3Eu) - 1u));  /* 0x147A0E */
    if ((int16_t)rd16(m, a4 + 0x3Eu) < 0) {      /* 0x147A12 bpl.w */
        wr16(m, a4 + 0x3Eu, 0x001Fu);            /* 0x147A16 */
        wr32(m, a4 + 0x40u, a4 + 0x2444u);       /* 0x147A1C/0x147A20 */
    }
    r->a[3] = a3;
    r->a[7] += 4u;                               /* 0x147A24 rts */
}

/* 0x147398: step the script byte stream at A4+0x30 and draw its glyphs. */
static void h_147398(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    if (rd32(m, a4 + 0x30u) != 0u) {             /* 0x147398 tst.l ; beq.w */
        wr32(m, a4 + 0x2Cu, rd32(m, a4 + 0x2Cu) + 0x00000600u);  /* 0x1473A0 */
        if ((int16_t)rd16(m, a4 + 0x2Cu) > 0) {  /* 0x1473A8 tst.w ; ble.w */
            wr16(m, a4 + 0x2Cu, (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u)); /* 0x1473B0 */
            r->a[0] = rd32(m, a4 + 0x30u);       /* 0x1473B4 */
            r->d[0] = 0x007E0000u;               /* 0x1473B8 */
            r->d[1] = 0x01380000u;               /* 0x1473BE */
            for (;;) {
                uint16_t ch;

                r->d[2] = wset(r->d[2], 0u);     /* 0x1473C4 clr.w d2 */
                ch = rd8(m, r->a[0]);            /* 0x1473C6 move.b (a0)+,d2 */
                r->a[0] += 1u;
                r->d[2] = wset(r->d[2], ch);
                if (ch == 0u)                    /* 0x1473C8 beq.w */
                    break;
                push_long(m, r, 0x001473D0u);    /* 0x1473CC bsr.w $147620 */
                (void)Ea_147620(m, r);
            }
            wr32(m, a4 + 0x30u, r->a[0]);        /* 0x1473D2 */
            if (rd8(m, r->a[0]) == 0u)           /* 0x1473D6 tst.b ; bne.w */
                wr32(m, a4 + 0x30u, 0u);         /* 0x1473DC clr.l */
        }
    }
    push_long(m, r, 0x001473E4u);                /* 0x1473E0 bsr.w $1479b2 */
    h_1479b2(m, r);
    r->a[7] += 4u;                               /* 0x1473E4 rts */
}

/* 0x146FEA: the eight per-frame sub-steps of the intro. */
static void h_146fea(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00146FEEu);                /* 0x146FEA bsr.w $14700c */
    h_14700c(m, r);
    push_long(m, r, 0x00146FF2u);                /* 0x146FEE bsr.w $14712e */
    (void)Ea_14712E(m, r);
    push_long(m, r, 0x00146FF6u);                /* 0x146FF2 bsr.w $14719a */
    (void)Ea_14719A(m, r);
    push_long(m, r, 0x00146FFAu);                /* 0x146FF6 bsr.w $1472b2 */
    (void)Ea_1472B2(m, r);
    push_long(m, r, 0x00146FFEu);                /* 0x146FFA bsr.w $147332 */
    (void)Ea_147332(m, r);
    push_long(m, r, 0x00147002u);                /* 0x146FFE bsr.w $147398 */
    h_147398(m, r);
    push_long(m, r, 0x00147006u);                /* 0x147002 bsr.w $1473fa */
    (void)Ea_1473FA(m, r);
    push_long(m, r, 0x0014700Au);                /* 0x147006 bsr.w $1476b4 */
    (void)Ea_1476B4(m, r);
    r->a[7] += 4u;                               /* 0x14700A rts */
}

/* 0x1467BA / 0x146A96: wait A4+0x1C frames, then step the script. */
static void h_1467ba(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) - 1u)); /* 0x1467BA subq.w */
    if ((int16_t)rd16(m, a4 + 0x1Cu) <= 0)       /* 0x1467BE bgt.w */
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));  /* 0x1467C2 addq.w #$1,(a4) */
    r->a[7] += 4u;                               /* 0x1467C4 rts */
}

/* 0x146A96 is 0x1467BA's twin: it starts by decrementing the timer again. */
static void h_146a96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) - 1u)); /* 0x146A96 subq.w */
    if ((int16_t)rd16(m, a4 + 0x1Cu) <= 0)       /* 0x146A9A bgt.w */
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));  /* 0x146A9E addq.w #$1,(a4) */
    r->a[7] += 4u;                               /* 0x146AA0 rts */
}

/* the six one-word VRAM clears of state 2 (D0 = 0, so the dbra writes once). */
static void vram_clear(const f3mem_t *m, f3regs_t *r, uint32_t base, uint16_t value,
                       int predec)
{
    uint16_t d0 = 0u;
    uint32_t a0 = base;

    for (;;) {
        if (predec) {
            a0 -= 2u;
            wr16(m, a0, value);
        } else {
            wr16(m, a0, value);
            a0 += 2u;
        }
        d0 = (uint16_t)(d0 - 1u);                /* dbra d0 */
        if (d0 == 0xFFFFu)
            break;
    }
    r->a[0] = a0;
    r->d[0] = wset(r->d[0], d0);
    r->d[1] = wset(r->d[1], value);
}

/* 0x1467C6: state 2 -- play 0x1DB, start the eleven palette fades and clear the
 * five tile strips (two pages each, picked by A5-0x7EC2), then arm 0x80. */
static void h_1467c6(const f3mem_t *m, f3regs_t *r)
{
    static const uint32_t src[11] = {
        0x00152A72u, 0x00133A72u, 0x00147B28u, 0x00147B28u, 0x00147C28u,
        0x00147CA8u, 0x001BA72u, 0x001BAF2u, 0x001BAF2u, 0x001CC72u,
        0x001D7F2u
    };
    static const uint32_t ret[11] = {
        0x001467F6u, 0x0014681Eu, 0x00146846u, 0x0014686Eu, 0x00146896u,
        0x001468BEu, 0x001468E6u, 0x0014690Eu, 0x00146936u, 0x0014695Eu,
        0x00146986u
    };
    static const uint16_t off[11] = {
        0x6000u, 0x6080u, 0x6100u, 0x6280u, 0x6300u, 0x6380u,
        0x3400u, 0x3480u, 0x3500u, 0x3000u, 0x3080u
    };
    uint32_t a4 = r->a[4], a5 = r->a[5];
    int i;

    push_word(m, r, 0x01DBu);                    /* 0x1467C6 move.w #$1db,-(a7) */
    push_long(m, r, 0x001467D0u);                /* 0x1467CA jsr $2f3a.l */
    (void)Ea_002F3A(m, r);
    r->a[7] += 2u;                               /* 0x1467D0 addq.l #$2,a7 */

    /* 0x1467D2..0x146980: eleven 7-record fades into 0x147A28 */
    for (i = 0; i < 11; i++)
        fade(m, r, src[i], 0x00147A28u, off[i], 7u, 0x20u, ret[i]);

    /* 0x14698A..0x146A8A: five strip clears, forward on page 0 / backward on 1 */
    vram_clear(m, r, rd16(m, a5 - 0x7EC2u) == 0u ? 0x00627430u : 0x006275D0u,
               0x0300u, rd16(m, a5 - 0x7EC2u) != 0u);        /* 0x14698A */
    vram_clear(m, r, rd16(m, a5 - 0x7EC2u) == 0u ? 0x0062B030u : 0x0062B1D0u,
               0x3002u, rd16(m, a5 - 0x7EC2u) != 0u);        /* 0x1469BE */
    vram_clear(m, r, rd16(m, a5 - 0x7EC2u) == 0u ? 0x0062B230u : 0x0062B3D0u,
               0x7004u, rd16(m, a5 - 0x7EC2u) != 0u);        /* 0x1469F2 */
    vram_clear(m, r, rd16(m, a5 - 0x7EC2u) == 0u ? 0x0062B430u : 0x0062B5D0u,
               0x3008u, rd16(m, a5 - 0x7EC2u) != 0u);        /* 0x146A26 */
    vram_clear(m, r, rd16(m, a5 - 0x7EC2u) == 0u ? 0x0062B630u : 0x0062B7D0u,
               0x300Cu, rd16(m, a5 - 0x7EC2u) != 0u);        /* 0x146A5A */

    wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));    /* 0x146A8E addq.w #$1,(a4) */
    wr16(m, a4 + 0x1Cu, 0x0080u);                /* 0x146A90 move.w #$80,$1c(a4) */
    /* 0x146A96 falls straight into the state-3 timer, which immediately takes
     * the reloaded 0x80 down to 0x7F. */
    h_146a96(m, r);
}

/* 0x146AA2: state 4 -- the first half of the descent; when the script pointer
 * A4+0x30 is already clear the state runs on two at a time with a 0xC0 wait. */
static void h_146aa2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t v;

    if (rd32(m, a4 + 0x30u) == 0u) {             /* 0x146AA4 tst.l ; bne.w */
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 2u));          /* 0x146AAC addq.w #$2 */
        wr16(m, a4 + 0x1Cu, 0x00C0u);                       /* 0x146AAE */
    }
    wr32(m, a4 + 0x04u, rd32(m, a4 + 0x04u) - 0x00010000u);  /* 0x146AB4 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + 0x00001000u);  /* 0x146ABC */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - 0x00010000u);  /* 0x146AC4 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x00001000u);  /* 0x146ACC */
    wr32(m, a4 + 0x22u, rd32(m, a4 + 0x22u) - 0x00010000u);  /* 0x146AD4 */
    wr32(m, a4 + 0x26u, rd32(m, a4 + 0x26u) + 0x00001000u);  /* 0x146ADC */
    v = rd32(m, a4 + 0x14u);                                 /* 0x146AE4 subi.l #$600 */
    wr32(m, a4 + 0x14u, v - 0x00000600u);
    if (v < 0x00000600u)                         /* 0x146AEC bcc.w: borrow -> clear */
        wr32(m, a4 + 0x14u, 0u);                 /* 0x146AF0 clr.l $14(a4) */
    r->a[7] += 4u;                               /* 0x146AF4 rts */
}

/* 0x146AF6: state 5 -- the second half of the descent, no timer. */
static void h_146af6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr16(m, a4 + 0x1Cu, (uint16_t)(rd16(m, a4 + 0x1Cu) - 1u)); /* 0x146AF6 subq.w */
    if ((int16_t)rd16(m, a4 + 0x1Cu) <= 0)       /* 0x146AFA bgt.w */
        wr16(m, a4, (uint16_t)(rd16(m, a4) + 1u));  /* 0x146AFE addq.w #$1,(a4) */
    wr32(m, a4 + 0x04u, rd32(m, a4 + 0x04u) - 0x00008000u);  /* 0x146B00 */
    wr32(m, a4 + 0x08u, rd32(m, a4 + 0x08u) + 0x00000800u);  /* 0x146B08 */
    wr32(m, a4 + 0x0Cu, rd32(m, a4 + 0x0Cu) - 0x00008000u);  /* 0x146B10 */
    wr32(m, a4 + 0x10u, rd32(m, a4 + 0x10u) + 0x00000800u);  /* 0x146B18 */
    wr32(m, a4 + 0x22u, rd32(m, a4 + 0x22u) - 0x00010000u);  /* 0x146B20 */
    wr32(m, a4 + 0x26u, rd32(m, a4 + 0x26u) + 0x00001000u);  /* 0x146B28 */
    r->a[7] += 4u;                               /* 0x146B30 rts */
}

int Ea_14672C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv_d[8], sv_a[5];
    uint32_t a5 = r->a[5];
    uint32_t d0, fn;
    int i;

    for (i = 0; i < 8; i++)                      /* 0x14672C movem.l d0-d7/a0-a4 */
        sv_d[i] = r->d[i];
    for (i = 0; i < 5; i++)
        sv_a[i] = r->a[i];

    push_long(m, r, 0x00146734u);                /* 0x146730 bsr.w $146e2e */
    (void)Ea_146E2E(m, r);

    if (rd16(m, a5 + 0x3726u) != 0u) {           /* 0x146734 tst.w ; beq.w */
        r->a[4] = a5 - 0x6070u;                  /* 0x14673C lea.l -$6070(a5),a4 */
        r->d[0] = wset(r->d[0], rd16(m, r->a[4]));          /* 0x146740 move.w (a4),d0 */
        fn = rd32(m, 0x0014675Au                 /* 0x146742 movea.l $14675a(pc,d0.w),a0 */
                  + (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 4u);
        r->a[0] = fn;
        switch (fn) {                            /* 0x14674A jsr (a0) */
        case 0x0014678Au:
            push_long(m, r, 0x0014674Cu);
            fade(m, r, 0x00147AA8u, 0x00147A28u, 0u, 8u, 1u, 0x001467AEu);
            wr16(m, r->a[4], (uint16_t)(rd16(m, r->a[4]) + 1u));      /* 0x1467B2 */
            wr16(m, r->a[4] + 0x1Cu, 0x0100u);                        /* 0x1467B4 */
            r->a[7] += 4u;
            break;
        case 0x001467BAu:
            push_long(m, r, 0x0014674Cu);
            h_1467ba(m, r);
            break;
        case 0x001467C6u:
            push_long(m, r, 0x0014674Cu);
            h_1467c6(m, r);
            break;
        case 0x00146A96u:
            push_long(m, r, 0x0014674Cu);
            h_146a96(m, r);
            break;
        case 0x00146AA2u:
            push_long(m, r, 0x0014674Cu);
            h_146aa2(m, r);
            break;
        case 0x00146AF6u:
            push_long(m, r, 0x0014674Cu);
            h_146af6(m, r);
            break;
        default:
            return -1;
        }
        push_long(m, r, 0x00146750u);            /* 0x14674C bsr.w $146fea */
        h_146fea(m, r);
    }

    for (i = 0; i < 8; i++)                      /* 0x146750 movem.l (a7)+ */
        r->d[i] = sv_d[i];
    for (i = 0; i < 5; i++)
        r->a[i] = sv_a[i];
    d0 = rd16(m, a5 + 0x3726u);                  /* 0x146754 tst.w $3726(a5) */
    (void)d0;
    r->a[7] += 4u;                               /* 0x146758 rts */
    return 0;
}
