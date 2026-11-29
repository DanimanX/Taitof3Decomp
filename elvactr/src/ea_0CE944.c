/* ROM 0x0CE944: landing check of the elevator-car object at A4.  With
 * A4+0x1A clear it takes the car's x (A4+0x16 minus the scroll origin
 * A5+0x1BCA) and sorts the car by state: standing (A4+0x8 <= 0) goes
 * straight to the 0x0CE828 window test; rising (A4+0x8 > 0, A4+0x1E >= 0)
 * uses the cmp2 window at 0x0CE940 (x 0x38..0xA8) plus the 0x0BD516
 * solid-tile probe at A4+0xC / A4+0x10+0x3A; descending (A4+0x1E < 0) uses
 * the 0x0CE830 window (x -0x38..0x70) plus two 0x0BD5D8 platform probes at
 * A4+0xC / A4+0x10+0x38 and A4+0xC-1 / A4+0x10+0x3E.  Failing any test (or
 * finding the car off its landing) re-seats A4+0x16 to A4+0x10 and clears
 * A4+0x1A/0x1E/0x22; otherwise, with a positive A4+0x8 speed, it arms the
 * vertical motion A5+0x1BDC/A5+0x1BE0 with {0x380000, 0x10000} and, unless
 * the A5+0x1BD4 side bit selected by the sign of A4+0x1E is set, with the
 * downward {-0x380000, -0x10000}. */
#include "ea_auto.h"

/* CMP2.W: C set when the value is outside [lo,hi] (Z set on either bound). */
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
    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #1,d1 ; 0x0BD528 cmp.w
     * (D1 is left holding the row index, also on the 0x0BD52C miss) */
    y = (int16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x99Au)) >> 1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)y;
    if ((uint16_t)y >= rd16(m, a5 + 0x99Eu))
        goto miss;                                  /* 0x0BD52C bcc.b $bd542 */
    /* 0x0BD52E ext.l d0 (D0 = sign-extended x, high word cleared) ;
     * 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 (brief EA 0x1200: D1.w, scale 2) */
    r->d[0] = (uint32_t)(int32_t)x;
    a0 = rd32(m, a5 + 0x994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)(int32_t)y * 2u);
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){D0:1}: bit D0 counted from the MSB of (a0) */
    bit = (unsigned)(uint16_t)x;
    set = (rd8(m, a0 + (bit >> 3)) & (0x80u >> (bit & 7u))) != 0u;
    /* 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (set ? 0xFFFFu : 0x0000u);
    return !set;                                    /* Z = (D0.w == 0) */

miss:
    r->d[0] = 0u;                                    /* 0x0BD542 moveq #0,d0 */
    return 1;
}

/* ---- 0x0BD5D8: pick the row of the A5+0x984 strip table that covers the
 * point (D0.w = x index over A5+0x998/A5+0x99C, D1.w = the value the row list
 * is walked with over A5+0x99A/A5+0x99E); D0.w = the row id, A0 = its
 * payload.  A miss returns D0.w = 0x8000 and A0 = 0x0BD5AE.  D2 is
 * preserved. */
static uint16_t probe_row_BD5D8(const f3mem_t *m, f3regs_t *r, uint16_t d0w,
                                uint16_t d1w, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint16_t idx, other, key;
    uint32_t a0;

    push_word(m, r, (uint16_t)r->d[2]);             /* 0x0BD5D8 move.w d2,-(a7) */
    /* 0x0BD5DA sub.w $998(a5),d0 ; 0x0BD5DE asr.w #2,d0 ; 0x0BD5E0 cmp.w */
    idx = (uint16_t)((int16_t)(uint16_t)(d0w - rd16(m, a5 + 0x998u)) >> 2);
    if (idx >= rd16(m, a5 + 0x99Cu))
        goto err;                                   /* 0x0BD5E4 bcc.b $bd612 */
    /* 0x0BD5E6 move.w d1,d2 ; 0x0BD5E8 sub.w $99a(a5),d2 ;
     * 0x0BD5EC asr.w #1,d2 ; 0x0BD5EE cmp.w */
    other = (uint16_t)((int16_t)(uint16_t)(d1w - rd16(m, a5 + 0x99Au)) >> 1);
    if (other >= rd16(m, a5 + 0x99Eu))
        goto err;                                   /* 0x0BD5F2 bcc.b $bd612 */
    a0 = rd32(m, a5 + 0x984u);                      /* 0x0BD5F4 movea.l $984(a5),a0 */
    /* 0x0BD5F8 move.w (a0,d0.w*2),d0 ; 0x0BD5FC neg.w d0 ;
     * 0x0BD5FE adda.w -$2(a0,d0.w),a0 */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;                                       /* 0x0BD602 subq.w #$4,a0 */
    do {                                            /* 0x0BD604..0x0BD608 */
        a0 += 4u;
    } while ((int16_t)d1w < (int16_t)rd16(m, a0));
    key = rd16(m, a0);                              /* 0x0BD60A move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);  /* 0x0BD60C adda.w (a0),a0 */
    goto out;

err:
    key = 0x8000u;                                  /* 0x0BD612 move.w #$8000,d0 */
    a0 = 0x000BD5AEu;                               /* 0x0BD616 movea.l #$bd5ae,a0 */

out:
    r->a[7] += 2u;                                  /* 0x0BD60E move.w (a7)+,d2 */
    *a0p = a0;
    return key;
}

int Ea_0CE944(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint16_t d0w = (uint16_t)d0, d1w = (uint16_t)d1;

    /* 0x0CE944 tst.w $1a(a4) ; 0x0CE948 bne.w $cea64 */
    if (rd16(m, a4 + 0x1Au) != 0u)
        goto end;

    /* 0x0CE94C move.w $16(a4),d0 ; 0x0CE950 sub.w $1bca(a5),d0 */
    d0w = (uint16_t)(rd16(m, a4 + 0x16u) - rd16(m, a5 + 0x1BCAu));

    /* 0x0CE954 tst.w $8(a4) ; 0x0CE958 ble.b $ce9c2 */
    if ((int16_t)rd16(m, a4 + 8u) <= 0)
        goto LCE9C2;

    /* 0x0CE95A tst.w $1e(a4) ; 0x0CE95E bmi.b $ce97e */
    if ((int16_t)rd16(m, a4 + 0x1Eu) < 0)
        goto LCE97E;

    /* 0x0CE960 cmp2.w (0x38,0xa8 at 0x0CE940),d0 ; 0x0CE966 bcs.b $ce9ca */
    if (cmp2_w_out((int16_t)d0w, 0x0038, 0x00A8))
        goto LCE9CA;
    /* 0x0CE968 moveq #$3a,d1 ; 0x0CE96A move.w $c(a4),d0 ;
     * 0x0CE96E add.w $10(a4),d1 ; 0x0CE972 jsr $bd516.l */
    d1 = 0x0000003Au;                               /* moveq writes the long */
    d1w = 0x003Au;
    d0w = rd16(m, a4 + 0x0Cu);
    d1w = (uint16_t)(d1w + rd16(m, a4 + 0x10u));
    r->d[1] = d1 = (d1 & 0xFFFF0000u) | d1w;        /* add.w keeps the high word */
    {
        int not_solid = h_BD516(m, r, d0w, d1w);

        d0 = r->d[0];
        d0w = (uint16_t)d0;
        d1 = r->d[1];
        d1w = (uint16_t)d1;
        if (!not_solid)
            goto LCE9CA;                            /* 0x0CE978 bne.b $ce9ca */
    }
    goto LCEA2C;                                    /* 0x0CE97A bra.w $cea2c */

LCE97E:
    /* 0x0CE97E cmp2.w (0xffc8,0x70 at 0x0CE830),d0 ; 0x0CE984 bcs.b $ce9ca */
    if (cmp2_w_out((int16_t)d0w, (int16_t)0xFFC8, 0x0070))
        goto LCE9CA;
    /* 0x0CE986 move.w $10(a4),d1 ; 0x0CE98A move.w $c(a4),d0 ;
     * 0x0CE98E addi.w #$38,d1 ; 0x0CE992 jsr $bd5d8.l */
    d1w = rd16(m, a4 + 0x10u);
    d0w = rd16(m, a4 + 0x0Cu);
    d1w = (uint16_t)(d1w + 0x0038u);
    d0w = probe_row_BD5D8(m, r, d0w, d1w, &r->a[0]);
    /* 0x0CE998 cmpi.w #$8000,d0 ; 0x0CE99C bne.b $ce9ba */
    if (d0w != 0x8000u)
        goto LCE9BA;
    /* 0x0CE99E move.w $10(a4),d1 ; 0x0CE9A2 move.w $c(a4),d0 ;
     * 0x0CE9A6 subq.w #$1,d0 ; 0x0CE9A8 addi.w #$3e,d1 ;
     * 0x0CE9AC jsr $bd5d8.l */
    d1w = rd16(m, a4 + 0x10u);
    d0w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);
    d1w = (uint16_t)(d1w + 0x003Eu);
    d0w = probe_row_BD5D8(m, r, d0w, d1w, &r->a[0]);
    /* 0x0CE9B2 cmpi.w #$8000,d0 ; 0x0CE9B6 beq.b $ce9ca */
    if (d0w == 0x8000u)
        goto LCE9CA;
    goto LCE9C2;                                    /* 0x0CE9B8 bra.b $ce9c2 */

LCE9BA:
    /* 0x0CE9BA subq.w #$7,d0 ; 0x0CE9BC cmp.w $10(a4),d0 ;
     * 0x0CE9C0 beq.b $ce9ca */
    d0w = (uint16_t)(d0w - 7u);
    if (d0w == rd16(m, a4 + 0x10u))
        goto LCE9CA;

LCE9C2:
    /* 0x0CE9C2 cmp2.w (0x0000,0xa8 at 0x0CE828),d0 ; 0x0CE9C8 bcc.b $ce9e0 */
    if (!cmp2_w_out((int16_t)d0w, 0x0000, 0x00A8))
        goto LCE9E0;

LCE9CA:
    /* 0x0CE9CA move.w $10(a4),$16(a4) ; 0x0CE9D0 clr.w $1a(a4) ;
     * 0x0CE9D4 clr.w $1e(a4) ; 0x0CE9D8 clr.w $22(a4) */
    wr16(m, a4 + 0x16u, rd16(m, a4 + 0x10u));
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x22u, 0u);
    goto end;                                       /* 0x0CE9DC bra.w $cea64 */

LCE9E0:
    /* 0x0CE9E0 tst.w $1e(a4) ; 0x0CE9E4 bpl.w $cea64 */
    if ((int16_t)rd16(m, a4 + 0x1Eu) >= 0)
        goto end;
    /* 0x0CE9E8 cmp2.w (0xffc8,0x70 at 0x0CE830),d0 ; 0x0CE9EE bcs.b $ce9ca */
    if (cmp2_w_out((int16_t)d0w, (int16_t)0xFFC8, 0x0070))
        goto LCE9CA;
    /* 0x0CE9F0 move.w $10(a4),d1 ; 0x0CE9F4 move.w $c(a4),d0 ;
     * 0x0CE9F8 addi.w #$38,d1 ; 0x0CE9FC jsr $bd5d8.l */
    d1w = rd16(m, a4 + 0x10u);
    d0w = rd16(m, a4 + 0x0Cu);
    d1w = (uint16_t)(d1w + 0x0038u);
    d0w = probe_row_BD5D8(m, r, d0w, d1w, &r->a[0]);
    /* 0x0CEA02 cmpi.w #$8000,d0 ; 0x0CEA06 bne.b $cea24 */
    if (d0w != 0x8000u)
        goto LCEA24;
    /* 0x0CEA08 move.w $10(a4),d1 ; 0x0CEA0C move.w $c(a4),d0 ;
     * 0x0CEA10 subq.w #$1,d0 ; 0x0CEA12 addi.w #$3e,d1 ;
     * 0x0CEA16 jsr $bd5d8.l */
    d1w = rd16(m, a4 + 0x10u);
    d0w = (uint16_t)(rd16(m, a4 + 0x0Cu) - 1u);
    d1w = (uint16_t)(d1w + 0x003Eu);
    d0w = probe_row_BD5D8(m, r, d0w, d1w, &r->a[0]);
    /* 0x0CEA1C cmpi.w #$8000,d0 ; 0x0CEA20 beq.b $ce9ca */
    if (d0w == 0x8000u)
        goto LCE9CA;
    goto LCEA2C;                                    /* 0x0CEA22 bra.b $cea2c */

LCEA24:
    /* 0x0CEA24 subq.w #$7,d0 ; 0x0CEA26 cmp.w $10(a4),d0 ;
     * 0x0CEA2A beq.b $ce9ca */
    d0w = (uint16_t)(d0w - 7u);
    if (d0w == rd16(m, a4 + 0x10u))
        goto LCE9CA;

LCEA2C:
    /* 0x0CEA2C tst.w $8(a4) ; 0x0CEA30 ble.b $cea64 */
    if ((int16_t)rd16(m, a4 + 8u) <= 0)
        goto end;
    /* 0x0CEA32 move.l #$380000,$1bdc(a5) ;
     * 0x0CEA3A move.l #$10000,$1be0(a5) */
    wr32(m, a5 + 0x1BDCu, 0x00380000u);
    wr32(m, a5 + 0x1BE0u, 0x00010000u);
    /* 0x0CEA42 tst.w $1e(a4) ; 0x0CEA46 spl.b d0 (0xFF when N=0) ;
     * 0x0CEA48 andi.w #$1,d0 */
    d0w = ((int16_t)rd16(m, a4 + 0x1Eu) < 0) ? 0u : 1u;
    /* 0x0CEA4C move.w $1bd4(a5),d1 ; 0x0CEA50 btst.l d0,d1 ;
     * 0x0CEA52 bne.b $cea64 */
    d1w = rd16(m, a5 + 0x1BD4u);
    if ((d1w >> (d0w & 31u)) & 1u)
        goto end;
    /* 0x0CEA54 move.l #$ffc80000,$1bdc(a5) ;
     * 0x0CEA5C move.l #$ffff0000,$1be0(a5) */
    wr32(m, a5 + 0x1BDCu, 0xFFC80000u);
    wr32(m, a5 + 0x1BE0u, 0xFFFF0000u);

end:
    r->d[0] = (d0 & 0xFFFF0000u) | d0w;
    r->d[1] = (d1 & 0xFFFF0000u) | d1w;
    r->a[7] += 4u;                                  /* 0x0CEA64 rts */
    return 0;
}
