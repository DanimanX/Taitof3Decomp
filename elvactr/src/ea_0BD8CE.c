/* ROM 0x0BD8CE: map-row + object-box probe at (D0.w,D1.w) - off the map it
 * returns D0.w = 0x8000 / A0 = 0x0BD5AE, otherwise it walks the row table
 * *(A5+0x984) and then the 0x41B81C object pointer table (count at
 * 0x41B818), leaving the hit box word in D0.w and its address in A0. */
#include "ea_auto.h"

/* asr.w: arithmetic right shift of a 16-bit word. */
static uint16_t asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~v) >> n);
}

/* cmp2.w (ea),Dn: C set when the value is outside the word bounds {lo,hi}
 * stored at ea and ea+2 (the range is reversed when lo > hi, and a value
 * equal to either bound is inside). */
static int cmp2_w_out(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

int Ea_0BD8CE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3], d4 = r->d[4];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2];
    uint32_t fp;
    uint16_t row;
    int32_t idx;

    /* 0x0BD8CE movem.l d2-d4/a1-a2,-(a7) */
    fp = sp - 20u;
    r->a[7] = fp;
    wr32(m, fp + 0u, d2);
    wr32(m, fp + 4u, d3);
    wr32(m, fp + 8u, d4);
    wr32(m, fp + 12u, a1);
    wr32(m, fp + 16u, a2);

    d3 = 0xFFFFFFFFu;                                   /* 0x0BD8D2 moveq #$ff,d3 */
    d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu);           /* 0x0BD8D4 move.w d0,d2 */

    /* 0x0BD8D6..0x0BD8E2: row = (D1 - A5+0x99A) >> 1, off the map if >= A5+0x99E */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d1 & 0xFFFFu) - rd16(m, a5 + 0x099Au));
    d4 = (d4 & 0xFFFF0000u) | asr_w((uint16_t)d4, 1u);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Eu))
        goto oob;

    /* 0x0BD8E4..0x0BD8F0: col = (D0 - A5+0x998) >> 2, off the map if >= A5+0x99C */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)((d0 & 0xFFFFu) - rd16(m, a5 + 0x0998u));
    d4 = (d4 & 0xFFFF0000u) | asr_w((uint16_t)d4, 2u);
    if ((uint16_t)d4 >= rd16(m, a5 + 0x099Cu))
        goto oob;

    a0 = rd32(m, a5 + 0x0984u);                         /* 0x0BD8F2 movea.l $984(a5),a0 */

    /* 0x0BD8F6..0x0BD90A: index the row-offset table with the column, then
     * walk the 4-byte row entries until one's top word is >= D1. */
    idx = (int16_t)(uint16_t)d4;
    row = rd16(m, a0 + (uint32_t)idx * 2u);             /* 0x0BD8F6 move.w (a0,d4.w*2),d4 */
    d4 = (d4 & 0xFFFF0000u) | (uint16_t)(0u - row);     /* 0x0BD8FA neg.w d4 */
    idx = (int16_t)(uint16_t)d4;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)idx * 2u - 2u); /* 0x0BD8FC adda.w -2(a0,d4.w),a0 */
    a0 -= 4u;                                           /* 0x0BD900 subq.w #4,a0 */
    a0 += 4u;                                           /* 0x0BD902 addq.w #4,a0 */
    while ((int16_t)d1 < (int16_t)rd16(m, a0))          /* 0x0BD904 cmp.w (a0),d1 ; blt $bd902 */
        a0 += 4u;
    d0 = (d0 & 0xFFFF0000u) | rd16(m, a0);              /* 0x0BD908 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);      /* 0x0BD90A adda.w (a0),a0 */
    goto search;

oob:
    /* 0x0BD896..0x0BD8A0: off the map -> D0.w = 0x8000, A0 = 0x0BD5AE */
    d0 = (d0 & 0xFFFF0000u) | 0x8000u;
    a0 = 0x000BD5AEu;

search:
    a2 = 0x0041B81Cu;                                   /* 0x0BD90C lea.l $41b81c.l,a2 */

    /* 0x0BD912 tst.w d3 ; 0x0BD914 bne.w $bd96a. D3 was loaded with 0xFF
     * above, so the 0x0BD916 variant below is only reachable from the
     * 0x0BD8A4 entry (which loads D3 = 0 and falls into 0x0BD8F6). */
    if ((uint16_t)d3 != 0u)
        goto variant_2e;

    /* 0x0BD916..0x0BD960: boxes {x 0x2C/0x2E, y 0x26} and {x 0x3C/0x3E, y 0x36} */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);     /* 0x0BD916 move.w $41b818.l,d3 */
    if ((int16_t)d3 < 0)                                /* 0x0BD91C bmi.w $bd9b6 */
        goto done;
    for (;;) {
        a1 = rd32(m, a2);                               /* 0x0BD920 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x0024u) != 0u) {              /* 0x0BD922 tst.l $24(a1) */
            if (!cmp2_w_out(m, a1 + 0x002Cu, (uint16_t)d2)) {          /* 0x0BD928 bcs $bd944 */
                if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x0026u)) {    /* 0x0BD930 bge $bd944 */
                    if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x0026u)) { /* 0x0BD936 blt */
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x0026u); /* 0x0BD93C */
                        a0 = a1 + 0x002Cu;                 /* 0x0BD940 lea.l $2c(a1),a0 */
                    }
                }
            }
        }
        if (!cmp2_w_out(m, a1 + 0x003Cu, (uint16_t)d2)) {              /* 0x0BD944 bcs $bd960 */
            if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x0036u)) {        /* 0x0BD94C bge */
                if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x0036u)) {   /* 0x0BD952 blt */
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x0036u);   /* 0x0BD958 */
                    a0 = a1 + 0x003Cu;                     /* 0x0BD95C lea.l $3c(a1),a0 */
                }
            }
        }
        if ((uint16_t)d3 == 0u)                         /* 0x0BD960 dbra d3,$bd920 */
            break;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
    }
    goto done;

variant_2e:
    /* 0x0BD96A..0x0BD9B2: boxes {x 0x24/0x26, y 0x2E} and {x 0x34/0x36, y 0x3E} */
    d3 = (d3 & 0xFFFF0000u) | rd16(m, 0x0041B818u);     /* 0x0BD96A move.w $41b818.l,d3 */
    if ((int16_t)d3 < 0)                                /* 0x0BD970 bmi.b $bd9b6 */
        goto done;
    for (;;) {
        a1 = rd32(m, a2);                               /* 0x0BD972 movea.l (a2)+,a1 */
        a2 += 4u;
        if (rd32(m, a1 + 0x0024u) != 0u) {              /* 0x0BD974 tst.l $24(a1) */
            if (!cmp2_w_out(m, a1 + 0x0024u, (uint16_t)d2)) {          /* 0x0BD97A bcs $bd996 */
                if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x002Eu)) {    /* 0x0BD982 bge $bd996 */
                    if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x002Eu)) { /* 0x0BD988 blt */
                        d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x002Eu); /* 0x0BD98E */
                        a0 = a1 + 0x0024u;                 /* 0x0BD992 lea.l $24(a1),a0 */
                    }
                }
            }
        }
        if (!cmp2_w_out(m, a1 + 0x0034u, (uint16_t)d2)) {              /* 0x0BD996 bcs $bd9b2 */
            if ((int16_t)d0 < (int16_t)rd16(m, a1 + 0x003Eu)) {        /* 0x0BD99E bge */
                if ((int16_t)d1 >= (int16_t)rd16(m, a1 + 0x003Eu)) {   /* 0x0BD9A4 blt */
                    d0 = (d0 & 0xFFFF0000u) | rd16(m, a1 + 0x003Eu);   /* 0x0BD9AA */
                    a0 = a1 + 0x0034u;                     /* 0x0BD9AE lea.l $34(a1),a0 */
                }
            }
        }
        if ((uint16_t)d3 == 0u)                         /* 0x0BD9B2 dbra d3,$bd972 */
            break;
        d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 - 1u);
    }

done:
    /* 0x0BD9B6 / 0x0BD964 movem.l (a7)+,d2-d4/a1-a2 ; rts */
    d2 = rd32(m, fp + 0u);
    d3 = rd32(m, fp + 4u);
    d4 = rd32(m, fp + 8u);
    a1 = rd32(m, fp + 12u);
    a2 = rd32(m, fp + 16u);

    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->d[4] = d4;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[7] = sp + 4u;
    return 0;
}
