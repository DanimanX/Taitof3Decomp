/* ROM 0x0CE834: floor/shaft guard of the elevator car at A4.  With A4+0x1A
 * clear it takes the car's x (A4+0x16 minus the scroll origin A5+0x1BCA) and
 * checks it against three cmp2 windows at 0x0CE828 (x 0..0xA8 when the car has
 * no speed, x 0x38..0xE0 going one way, x -0x38..0x70 the other); the tile
 * probes 0x0BD516 at A4+0xC / A4+0x10+0x3A or +0x10+7 then decide whether the
 * shaft mouth is free.  A car that lost its riding state (A4+0x1E < 0) and is
 * the player's own car and the near row (A5-0x842 / A5+0x9A) is empty probes
 * the row 0x0BD5D8 at A4+0xC / A4+0x10+8 to see whether the car is still over
 * its landing (within 0x38).  Failing any of that resets A4+0x16 to A4+0x10
 * and clears A4+0x1A/0x1E/0x22.  With a positive A4+0x8 speed the vertical
 * motion A5+0x1BDC/A5+0x1BE0 is set to {0x380000, 0x10000} and, unless the
 * A5+0x1BD4 direction bit for the car's side is set, to the downward
 * {-0x380000, -0x10000}. */
#include "ea_auto.h"

/* CMP2.W: C set when the value is outside [lo,hi] (range reversed when
 * lo > hi); Z set when it equals either bound. */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ---- 0x0BD516: solid-tile probe.  D0.w = x, D1.w = y; the cell indexes are
 * (x-A5+0x998)>>2 and (y-A5+0x99A)>>1, the row comes from the table at
 * A5+0x994 and the cell is the bftst bit D0 of that row.  D0.w becomes 0xFFFF
 * when the bit is set (solid) and 0 otherwise, A0 points at the row, and the
 * returned value is the Z flag (1 = "not solid", the caller's beq). */
static int h_BD516(const f3mem_t *m, f3regs_t *r, uint16_t d0w, uint16_t d1w)
{
    uint32_t a5 = r->a[5];
    int16_t x, y;
    uint32_t a0;
    unsigned bit;
    int set;

    /* 0x0BD516 sub.w $998(a5),d0 ; 0x0BD51A asr.w #2,d0 ; 0x0BD51C cmp.w */
    x = (int16_t)((int16_t)(uint16_t)(d0w - rd16(m, a5 + 0x998u)) >> 2);
    if ((uint16_t)x >= rd16(m, a5 + 0x99Cu))
        goto miss;                                  /* 0x0BD520 bcc.b $bd542 */
    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #1,d1 ; 0x0BD528 cmp.w */
    y = (int16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x99Au)) >> 1);
    if ((uint16_t)y >= rd16(m, a5 + 0x99Eu))
        goto miss;                                  /* 0x0BD52C bcc.b $bd542 */
    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 (brief EA 0x1200: D1.w, scale 2) */
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)y * 2u);
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){D0:1}: bit D0 counted from the MSB of (a0) */
    bit = (unsigned)(uint16_t)x;
    set = (rd8(m, a0 + (bit >> 3)) & (0x80u >> (bit & 7u))) != 0u;
    /* 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    r->d[0] = set_word((uint32_t)(int32_t)x, set ? 0xFFFFu : 0x0000u); /* ext.l d0 first */
    return !set;                                    /* Z = (D0.w == 0) */

miss:
    r->d[0] = 0u;                                    /* 0x0BD542 moveq #0,d0 */
    return 1;
}

/* ---- 0x0BD5D8 / 0x0BD5B6 family: pick the row of a strip table that covers
 * the point.  d0_first = 1 when D0.w is the depth (grid A5+0x99A/A5+0x99E,
 * shift 1) and the table index, 0 when D0.w is the position (grid
 * A5+0x998/A5+0x99C, shift 2).  D1.w is the value the row list is walked with:
 * hi = 1 keeps walking while D1.w < the row key (0x0BD5B6/0x0BD5D8, miss
 * 0x8000), hi = 0 while D1.w > it (0x0BD620/0x0BD642, miss 0x7FFF). */
static uint16_t probe_row(const f3mem_t *m, f3regs_t *r, uint32_t tbl_off,
                          int d0_first, int hi, uint16_t d0w, uint16_t d1w,
                          uint16_t miss, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint16_t idx, other, key;
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);            /* move.w d2,-(a7) */
    if (d0_first) {
        /* 0x0BD5B6: depth index first, then the position range */
        idx = (uint16_t)((int16_t)(uint16_t)(d0w - rd16(m, a5 + 0x99Au)) >> 1);
        if (idx >= rd16(m, a5 + 0x99Eu))
            goto err;
        other = (uint16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x998u)) >> 2);
        if (other >= rd16(m, a5 + 0x99Cu))
            goto err;
    } else {
        /* 0x0BD5D8: position index first, then the depth range */
        idx = (uint16_t)((int16_t)(uint16_t)(d0w - rd16(m, a5 + 0x998u)) >> 2);
        if (idx >= rd16(m, a5 + 0x99Cu))
            goto err;
        other = (uint16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x99Au)) >> 1);
        if (other >= rd16(m, a5 + 0x99Eu))
            goto err;
    }
    a0 = rd32(m, a5 + tbl_off);
    /* move.w (a0,d0.w*2),d0 ; neg.w d0 ; adda.w -$2(a0,d0.w),a0 ;
     * subq.w #$4,a0 (the row directory) */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;
    if (hi) {
        do {                                        /* addq.w #$4,a0 ; cmp ; blt */
            a0 += 4u;
        } while ((int16_t)d1w < (int16_t)rd16(m, a0));
    } else {
        do {                                        /* addq.w #$4,a0 ; cmp ; bgt */
            a0 += 4u;
        } while ((int16_t)d1w > (int16_t)rd16(m, a0));
    }
    /* move.w (a0)+,d0 ; adda.w (a0),a0 ; move.w (a7)+,d2 */
    key = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    goto out;

err:
    /* move.w #$8000/$7fff,d0 ; movea.l #$bd5ae,a0 ; move.w (a7)+,d2 */
    key = miss;
    a0 = 0x000BD5AEu;

out:
    r->a[7] += 2u;
    *a0p = a0;
    return key;
}

int Ea_0CE834(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];

    /* 0x0CE834 tst.w $1a(a4) ; 0x0CE838 bne.w $ce93e */
    if (rd16(m, a4 + 0x1Au) != 0u)
        goto LCE93E;

    /* 0x0CE83C move.w $16(a4),d0 ; 0x0CE840 sub.w $1bca(a5),d0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x16u) - rd16(m, a5 + 0x1BCAu)));

    /* 0x0CE844 tst.w $8(a4) ; 0x0CE848 ble.b $ce88a */
    if ((int16_t)rd16(m, a4 + 8u) <= 0)
        goto LCE88A;

    /* 0x0CE84A tst.w $1e(a4) ; 0x0CE84E bmi.b $ce86e */
    if ((int16_t)rd16(m, a4 + 0x1Eu) < 0)
        goto LCE86E;

    /* 0x0CE850 cmp2.w (0x38,0xe0 at 0x0CE82C),d0 ; 0x0CE856 bcs.b $ce892 */
    if (cmp2_w_out((int16_t)(uint16_t)r->d[0], 0x0038, 0x00E0))
        goto LCE892;
    /* 0x0CE858 moveq #$3a,d1 ; 0x0CE85A move.w $c(a4),d0 ;
     * 0x0CE85E add.w $10(a4),d1 ; 0x0CE862 jsr $bd516.l */
    r->d[1] = 0x0000003Au;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x10u)));
    if (!h_BD516(m, r, (uint16_t)r->d[0], (uint16_t)r->d[1]))
        goto LCE892;                                /* 0x0CE868 bne.b $ce892 */
    goto LCE906;                                    /* 0x0CE86A bra.w $ce906 */

LCE86E:
    /* 0x0CE86E cmp2.w (0xffc8,0x70 at 0x0CE830),d0 ; 0x0CE874 bcs.b $ce892 */
    if (cmp2_w_out((int16_t)(uint16_t)r->d[0], (int16_t)0xFFC8, 0x0070))
        goto LCE892;
    /* 0x0CE876 moveq #$7,d1 ; 0x0CE878 move.w $c(a4),d0 ;
     * 0x0CE87C add.w $10(a4),d1 ; 0x0CE880 jsr $bd516.l */
    r->d[1] = 0x00000007u;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + rd16(m, a4 + 0x10u)));
    if (!h_BD516(m, r, (uint16_t)r->d[0], (uint16_t)r->d[1]))
        goto LCE892;                                /* 0x0CE886 bne.b $ce892 */
    goto LCE8A8;                                    /* 0x0CE888 bra.b $ce8a8 */

LCE88A:
    /* 0x0CE88A cmp2.w (0x0000,0xa8 at 0x0CE828),d0 ; 0x0CE890 bcc.b $ce8a8 */
    if (!cmp2_w_out((int16_t)(uint16_t)r->d[0], 0x0000, 0x00A8))
        goto LCE8A8;

LCE892:
    /* 0x0CE892 move.w $10(a4),$16(a4) ; 0x0CE898 clr.w $1a(a4) ;
     * 0x0CE89C clr.w $1e(a4) ; 0x0CE8A0 clr.w $22(a4) ; 0x0CE8A4 bra */
    wr16(m, a4 + 0x16u, rd16(m, a4 + 0x10u));
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x22u, 0u);
    goto LCE93E;

LCE8A8:
    /* 0x0CE8A8 tst.w $1e(a4) ; 0x0CE8AC bpl.w $ce93e */
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0)
        goto LCE93E;
    /* 0x0CE8B0 cmpa.l -$800(a5),a4 ; 0x0CE8B4 bne.b $ce906 */
    if (rd32(m, a5 - 0x800u) != a4)
        goto LCE906;
    /* 0x0CE8B6 cmpa.l $dc(a5),a4 ; 0x0CE8BA bne.b $ce906 */
    if (rd32(m, a5 + 0x0DCu) != a4)
        goto LCE906;
    {
        /* 0x0CE8BC lea.l -$842(a5),a0 ; 0x0CE8C0 lea.l $9a(a5),a1 */
        uint32_t a0 = a5 - 0x842u;
        uint32_t a1 = a5 + 0x9Au;

        /* 0x0CE8C4 tst.w $46(a0) ; 0x0CE8C8 bne.b $ce8cc ;
         * 0x0CE8CA exg.l a0,a1 */
        if (rd16(m, a0 + 0x46u) == 0u) {
            uint32_t t = a0;

            a0 = a1;
            a1 = t;
        }
        r->a[0] = a0;
        r->a[1] = a1;
        /* 0x0CE8CC tst.w $46(a1) ; 0x0CE8D0 bne.b $ce906 */
        if (rd16(m, a1 + 0x46u) != 0u)
            goto LCE906;

        /* 0x0CE8D2 move.w $c(a4),d0 ; 0x0CE8D6 move.w $10(a4),d1 ;
         * 0x0CE8DA move.w d1,d2 ; 0x0CE8DC move.w d1,d3 ;
         * 0x0CE8DE addq.w #$8,d1 ; 0x0CE8E0 jsr $bd5d8.l */
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x10u));
        r->d[2] = set_word(r->d[2], (uint16_t)r->d[1]);
        r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);
        r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 8u));
        r->d[0] = set_word(r->d[0], probe_row(m, r, 0x984u, 0, 1,
                                             (uint16_t)r->d[0], (uint16_t)r->d[1],
                                             0x8000u, &r->a[0]));
        /* 0x0CE8E6 subq.w #$7,d0 ; 0x0CE8E8 sub.w d0,d2 ;
         * 0x0CE8EA cmpi.w #$38,d2 ; 0x0CE8EE ble.b $ce892 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - 7u));
        r->d[2] = set_word(r->d[2], (uint16_t)((uint16_t)r->d[2] - (uint16_t)r->d[0]));
        if ((int16_t)(uint16_t)r->d[2] <= 0x0038)
            goto LCE892;
        /* 0x0CE8F0 sub.w $1bca(a5),d3 ; 0x0CE8F4 cmpi.w #$38,d3 ;
         * 0x0CE8F8 bgt.b $ce906 */
        r->d[3] = set_word(r->d[3], (uint16_t)((uint16_t)r->d[3] - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)r->d[3] > 0x0038)
            goto LCE906;
        /* 0x0CE8FA tst.w $8(a4) ; 0x0CE8FE bgt.b $ce906 */
        if ((int16_t)rd16(m, a4 + 8u) > 0)
            goto LCE906;
        /* 0x0CE900 sub.w $1bca(a5),d0 ; 0x0CE904 blt.b $ce892 */
        r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)r->d[0] < 0)
            goto LCE892;
    }

LCE906:
    /* 0x0CE906 tst.w $8(a4) ; 0x0CE90A ble.b $ce93e */
    if ((int16_t)rd16(m, a4 + 8u) <= 0)
        goto LCE93E;
    /* 0x0CE90C move.l #$380000,$1bdc(a5) ;
     * 0x0CE914 move.l #$10000,$1be0(a5) */
    wr32(m, a5 + 0x1BDCu, 0x00380000u);
    wr32(m, a5 + 0x1BE0u, 0x00010000u);
    /* 0x0CE91C tst.w $1e(a4) ; 0x0CE920 spl.b d0 ; 0x0CE922 andi.w #$1,d0 */
    r->d[0] = set_word(r->d[0], ((int16_t)rd16(m, a4 + 0x1Eu) >= 0) ? 1u : 0u); /* spl: 0xFF when plus */
    /* 0x0CE926 move.w $1bd4(a5),d1 ; 0x0CE92A btst.l d0,d1 ;
     * 0x0CE92C bne.b $ce93e */
    r->d[1] = set_word(r->d[1], rd16(m, a5 + 0x1BD4u));
    if ((r->d[1] >> (r->d[0] & 31u)) & 1u)
        goto LCE93E;
    /* 0x0CE92E move.l #$ffc80000,$1bdc(a5) ;
     * 0x0CE936 move.l #$ffff0000,$1be0(a5) */
    wr32(m, a5 + 0x1BDCu, 0xFFC80000u);
    wr32(m, a5 + 0x1BE0u, 0xFFFF0000u);

LCE93E:
    r->a[7] += 4u;                                  /* 0x0CE93E rts */
    return 0;
}
