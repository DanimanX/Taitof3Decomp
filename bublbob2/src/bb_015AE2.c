/* ROM 0x015AE2: playfield collision of the object at A6 (hitbox A4) against
 * the tile map at A5-0xB22 (0x24 bytes per row), the variant that looks at
 * whole columns: horizontal check 0x015D36 (column test 0x016510) then the
 * vertical landing check 0x015E24 (needs a solid tile with free space above).
 * Fixed (Codewhale, stack check): the callee save frame gets the live D5/D6/D7/A0.
 */

#include "bb_auto.h"

#define MAP (-0x0B22)   /* $f4de(a5) */

static int16_t asr3(uint16_t w) { return (int16_t)((int16_t)w >> 3); }
static int nflag16(uint16_t a, uint16_t b) { return ((uint16_t)(a - b) & 0x8000u) != 0; }
static int nflag32(uint32_t a, uint32_t b) { return ((a - b) & 0x80000000u) != 0; }

static void save_regs(const f3mem_t *m, f3regs_t *r, const uint32_t *v, int n)
{
    int i;

    r->a[7] -= 4u * (uint32_t)n;
    for (i = 0; i < n; i++)
        wr32(m, r->a[7] + 4u * (uint32_t)i, v[i]);
}

/* ROM 0x016510: classify a map column: word count at SP+4, pointer at SP+6
 * (first cell); walks count+1 cells 0x24 apart and counts the free ones.
 * Writes the result over the count: 4 all free, 3 two or more free,
 * 0 none free, and for exactly one free cell 2 when the cell beyond it
 * (above the first / below the last, inside 0x407528..0x4078D0) is free too,
 * else 1. d0/d5-d7/a0-a3 are saved/restored. */
static void h_016510(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sv[8] = { r->d[0], r->d[5], r->d[6], r->d[7], r->a[0], r->a[1], r->a[2], r->a[3] };
    uint32_t a0, a1 = r->a[1], a3, sp, d7 = 0u;
    uint16_t d5, d6, res;

    save_regs(m, r, sv, 8);                     /* 0x016510 movem.l d0/d5-d7/a0-a3,-(a7) */
    sp = r->a[7];
    a0 = rd32(m, sp + 0x26u);                   /* 0x016516 */
    a3 = a0;                                    /* 0x01651A */
    d6 = rd16(m, sp + 0x24u);                   /* 0x01651C */
    d5 = (uint16_t)(d6 + 1u);                   /* 0x016520 ; 0x016522 */
    for (;;) {
        if (rd8(m, a0) == 0u) {                 /* 0x016524 tst.b (a0) ; bne */
            d7 += 1u;                           /* 0x016528 addq.l #1,d7 */
            a1 = a0;                            /* 0x01652A */
        }
        a0 += 0x24u;                            /* 0x01652C lea $24(a0),a0 */
        d6 = (uint16_t)(d6 - 1u);               /* 0x016530 dbra d6 */
        if (d6 == 0xFFFFu)
            break;
    }
    if ((uint16_t)d7 == d5) {                   /* 0x016534 cmp.w d5,d7 ; beq */
        res = 4u;                               /* 0x016578 */
    } else if (!nflag16((uint16_t)d7, 2u)) {    /* 0x016538 bpl */
        res = 3u;                               /* 0x016580 */
    } else if ((uint16_t)d7 != 1u) {            /* 0x01653E bne */
        res = 0u;                               /* 0x016588 */
    } else if (a1 == a3) {                      /* 0x016544 cmpa.l a1,a3 ; bne */
        a0 = a3 - 0x24u;                        /* 0x016548 */
        if (nflag32(a0, 0x00407528u) || rd8(m, a0) != 0u) /* 0x01654C bmi ; 0x016554 bne */
            res = 1u;
        else
            res = 2u;
    } else {
        if (!nflag32(a0, 0x004078D0u) || rd8(m, a0) != 0u) /* 0x01655A bpl ; 0x016562 bne */
            res = 1u;
        else
            res = 2u;
    }
    wr16(m, sp + 0x24u, res);                   /* 0x016568.. move.w #n,$24(a7) */
    r->a[7] += 32u;                             /* 0x01658E movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x016592 rts */
}

/* ROM 0x015D36: horizontal move of the object at A6 (X long at A6+6, old X
 * at A6+0x1A): leading-edge column past the walls -> clamp (0x130 right /
 * 8 left); else classify the column over the hitbox rows (A4+4..A4+6, rows
 * clamped to 4..0x1B) with 0x016510; when it is blocked, either restore the
 * old X (same column as before) or stop at the column edge. Sets bit1 and
 * bit2 (right) / bit3 (left) of A6+1. d4-d7/a0 saved/restored. */
static void h_015D36(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4], a5 = r->a[5];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint32_t x, a0, d4l, sv_d5, sv_d6, sv_d7, sv_a0;
    uint16_t d4, d5, d6, d7;
    int neg;

    save_regs(m, r, sv, 5);                     /* 0x015D36 movem.l d4-d7/a0,-(a7) */
    x = rd32(m, a6 + 6u);                       /* 0x015D3A */
    if (x == rd32(m, a6 + 0x1Au))               /* 0x015D3E cmp.l ; beq out */
        goto out;
    neg = nflag32(x, rd32(m, a6 + 0x1Au));      /* 0x015D46 smi d6 ; ext.w */
    d7 = (uint16_t)(x >> 16);                   /* 0x015D4A swap d7 */
    d7 = (uint16_t)(d7 + rd16(m, a4 + (neg ? 0u : 2u))); /* 0x015D4C */
    d7 = (uint16_t)asr3(d7);                    /* 0x015D50 */
    if (!nflag16(d7, 0x26u)) {                  /* 0x015D52 bpl 0x015DEA */
        d7 = 0x0130u;
        goto right;
    }
    if (nflag16(d7, 2u)) {                      /* 0x015D5A bmi 0x015E06 */
        d7 = 8u;
        goto left;
    }
    d4 = (uint16_t)asr3((uint16_t)(rd16(m, a4 + 4u) + rd16(m, a6 + 0x0Au))); /* 0x015D62-0x015D6A */
    if (!nflag16(d4, 0x1Cu)) {                  /* 0x015D6C bmi 0x015D78 */
        d4 = 0x1Bu;                             /* 0x015D72 */
    } else if (nflag16(d4, 4u)) {               /* 0x015D78 bmi out */
        goto out;
    }
    d5 = (uint16_t)asr3((uint16_t)(rd16(m, a4 + 6u) + rd16(m, a6 + 0x0Au))); /* 0x015D80-0x015D88 */
    if (nflag16(d5, 4u))                        /* 0x015D8A bmi out */
        goto out;
    if (!nflag16(d5, 0x1Cu))                    /* 0x015D92 bmi */
        d5 = 0x1Bu;                             /* 0x015D98 */
    d5 = (uint16_t)(d5 - d4);                   /* 0x015D9C sub.w d4,d5 */
    d4l = (uint32_t)d4 * 0x24u;                 /* 0x015D9E mulu.w #$24,d4 */
    d4 = (uint16_t)((uint16_t)d4l + d7);        /* 0x015DA2 add.w d7,d4 */
    a0 = a5 + (uint32_t)MAP + (uint32_t)(int32_t)(int16_t)d4; /* 0x015DA4 */
    /* 0x016510 saves the live D5/D7/A0: D7 keeps the swapped-in high word
     * (swap d7), D5 the moved word, A0 the map pointer. */
    sv_d5 = r->d[5];
    sv_d6 = r->d[6];
    sv_d7 = r->d[7];
    sv_a0 = r->a[0];
    r->d[7] = ((uint32_t)(x & 0xFFFFu) << 16) | d7;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | d5;
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (neg ? 0xFFFFu : 0u); /* 0x015D46 smi/ext */
    r->a[0] = a0;
    r->a[7] -= 4u;                              /* 0x015DAA pea (a0) */
    wr32(m, r->a[7], a0);
    r->a[7] -= 2u;                              /* 0x015DAC move.w d5,-(a7) */
    wr16(m, r->a[7], d5);
    push_long(m, r, 0x00015DB2u);               /* 0x015DAE bsr.w 0x016510 */
    h_016510(m, r);
    d5 = rd16(m, r->a[7]);                      /* 0x015DB2 move.w (a7),d5 */
    r->a[7] += 6u;                              /* 0x015DB4 adda.w #6,a7 */
    r->d[5] = sv_d5;                            /* the caller's save frame holds */
    r->d[6] = sv_d6;                            /* the values from 0x015D36's entry */
    r->d[7] = sv_d7;
    r->a[0] = sv_a0;
    if (d5 == 0u)                               /* 0x015DB8 tst.w ; beq out */
        goto out;
    {
        uint32_t ox = rd32(m, a6 + 0x1Au);      /* 0x015DBC */
        int pl = !nflag32(ox, rd32(m, a6 + 6u)); /* 0x015DC0 cmp.l ; spl d5 ; ext.w */
        d6 = (uint16_t)(ox >> 16);              /* 0x015DC8 swap d6 */
        d6 = (uint16_t)(d6 + rd16(m, a4 + (pl ? 0u : 2u))); /* 0x015DCA */
        d6 = (uint16_t)asr3(d6);                /* 0x015DCE */
    }
    if (d6 == d7) {                             /* 0x015DD0 cmp.w ; bne */
        wr32(m, a6 + 6u, rd32(m, a6 + 0x1Au));  /* 0x015DD4 */
        goto out;
    }
    d7 = (uint16_t)(d7 << 3);                   /* 0x015DDC asl.w #3 */
    if (nflag32(rd32(m, a6 + 6u), rd32(m, a6 + 0x1Au))) /* 0x015DDE-0x015DE6 bmi */
        goto left;
right:
    d7 = (uint16_t)(d7 - 1u - rd16(m, a4 + 2u)); /* 0x015DEE ; 0x015DF0 */
    wr16(m, a6 + 6u, d7);                       /* 0x015DF4 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x04u)); /* 0x015DF8 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x015DFE */
    goto out;
left:
    d7 = (uint16_t)(d7 + 8u - rd16(m, a4));     /* 0x015E0A ; 0x015E0C */
    wr16(m, a6 + 6u, d7);                       /* 0x015E0E */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x08u)); /* 0x015E12 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x02u)); /* 0x015E18 */
out:
    r->a[7] += 20u;                             /* 0x015E1E movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x015E22 rts */
}

/* ROM 0x015E24: vertical landing: new row (A6+0xA, +3) differs from the old
 * one and lies in rows 4..0x1B; scan the hitbox's columns (clamped 2..0x25):
 * a free cell whose upper neighbour is free too aborts, and the object lands
 * only when at least one free cell had a solid cell above it. Snaps A6+0xA
 * and sets bit1(A6+2), bit0(A6+1). d4-d7/a0 saved; A1 is left past the scan. */
static void h_015E24(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a6 = r->a[6], a4 = r->a[4], a5 = r->a[5];
    uint32_t sv[5] = { r->d[4], r->d[5], r->d[6], r->d[7], r->a[0] };
    uint16_t d4, d5, d6, d7;
    uint32_t a0, a1;
    int hit = 0;

    save_regs(m, r, sv, 5);                     /* 0x015E24 movem.l d4-d7/a0,-(a7) */
    d7 = (uint16_t)asr3((uint16_t)(rd16(m, a6 + 0x0Au) + 3u + rd16(m, a4 + 6u))); /* 0x015E28-0x015E32 */
    d6 = (uint16_t)asr3((uint16_t)(rd16(m, a6 + 0x1Eu) + 2u + rd16(m, a4 + 6u))); /* 0x015E34-0x015E3E */
    if (d6 == d7)                               /* 0x015E40 beq out */
        goto out;
    if (!nflag16(d7, 0x1Cu))                    /* 0x015E44 bpl out */
        goto out;
    if (nflag16(d7, 4u))                        /* 0x015E4A bmi out */
        goto out;
    d4 = (uint16_t)asr3((uint16_t)(rd16(m, a4) + rd16(m, a6 + 6u))); /* 0x015E50-0x015E56 */
    if (nflag16(d4, 2u))                        /* 0x015E58 bpl */
        d4 = 2u;
    d5 = (uint16_t)asr3((uint16_t)(rd16(m, a4 + 2u) + rd16(m, a6 + 6u))); /* 0x015E62-0x015E6A */
    if (!nflag16(d5, 0x26u))                    /* 0x015E6C bmi */
        d5 = 0x25u;
    d5 = (uint16_t)(d5 - d4);                   /* 0x015E76 sub.w ; bmi out */
    if (d5 & 0x8000u)
        goto out;
    d6 = (uint16_t)((uint16_t)((uint32_t)d7 * 0x24u) + d4); /* 0x015E7A-0x015E80 */
    a0 = a5 + (uint32_t)MAP + (uint32_t)(int32_t)(int16_t)d6; /* 0x015E82 */
    a1 = a0 - 0x24u;                            /* 0x015E88 lea -$24(a0),a1 */
    for (;;) {                                  /* 0x015E8C moveq #0,d6 */
        uint8_t t = rd8(m, a0);                 /* 0x015E8E tst.b (a0)+ */
        a0 += 1u;
        if (t == 0u) {                          /* 0x015E90 bne 0x015E98 */
            if (rd8(m, a1) == 0u) {             /* 0x015E92 tst.b (a1) ; beq out */
                r->a[1] = a1;
                goto out;
            }
            hit = 1;                            /* 0x015E96 moveq #1,d6 */
        }
        a1 += 1u;                               /* 0x015E98 adda.w #1,a1 */
        d5 = (uint16_t)(d5 - 1u);               /* 0x015E9C dbra d5 */
        if (d5 == 0xFFFFu)
            break;
    }
    r->a[1] = a1;
    if (!hit)                                   /* 0x015EA0 tst.b d6 ; beq out */
        goto out;
    d7 = (uint16_t)((uint16_t)(d7 << 3) - 3u - rd16(m, a4 + 6u)); /* 0x015EA4-0x015EA8 */
    wr16(m, a6 + 0x0Au, d7);                    /* 0x015EAC */
    wr8(m, a6 + 2u, (uint8_t)(rd8(m, a6 + 2u) | 0x02u)); /* 0x015EB0 */
    wr8(m, a6 + 1u, (uint8_t)(rd8(m, a6 + 1u) | 0x01u)); /* 0x015EB6 */
out:
    r->a[7] += 20u;                             /* 0x015EBC movem.l (a7)+ restores */
    r->a[7] += 4u;                              /* 0x015EC0 rts */
}

int Bb_015AE2(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x00015AE6u);               /* 0x015AE2 bsr.w 0x015D36 */
    h_015D36(m, r);
    push_long(m, r, 0x00015AEAu);               /* 0x015AE6 bsr.w 0x015E24 */
    h_015E24(m, r);
    r->a[7] += 4u;                              /* 0x015AEA rts */
    return 0;
}
