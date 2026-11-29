/* ROM 0x155630: register one actor's cell in the A5+0x4A68 grid.
 *
 *   155630  d0/d2 = (A4+0xDA, A4+0xDC) - camera word A5+0x1BC6
 *   155640  d3 = 0; bits 1..3 of A5+0x376A add A5+0x376C/0x376E/0x3770
 *   15566A  both coords += d3, then d0 -= 2, d2 += 4
 *   155672  A0 = A5+0x4A68 (cell grid)
 *   155676  clamp d0 to the signed bounds {-128,360} (pool at 0x1556EC)
 *   15568E  clamp d2 the same way
 *   1556A6  push A0,d0,d2 and the 0xBBBB marker, call 0x1503C6
 *   1556BE  restore d0/d2; if (A0 + d0.w*2) still reads 0xBBBB, call
 *           0x150DF0 with 0x626200 instead, then dec.w A5+0x3792.
 *
 * The second callee runs on every captured pair, so the post d0/d2/A0 values
 * are the ones it leaves behind, not the clamped words. */
#include "ea_auto.h"

/* CMP2.w: BCC at 0x15567C/0x155694 means "inside" the SIGNED inclusive bounds
 * {ea.w, ea.w+2}; carry is set when the value is below the low or above the
 * high bound. */
static int cmp2_155630_outside(int16_t v, int16_t lo, int16_t hi)
{
    return v < lo || v > hi;
}

int Ea_155630(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0w, d2w, d3w;
    uint32_t slot;
    int32_t idx;

    d0w = (uint16_t)(rd16(m, a4 + 0x00DAu) - rd16(m, a5 + 0x1BC6u)); /* 0x155630..0x155638 */
    d2w = (uint16_t)(rd16(m, a4 + 0x00DCu) - rd16(m, a5 + 0x1BC6u)); /* 0x155634..0x15563C */

    /* 0x155640 moveq #0,d3 ; 0x155642 move.w $376a(a5),d1 ;
     * then bits 1,2,3 of d1 gate the offsets at $376c/$376e/$3770. */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, a5 + 0x376Au);
    d3w = 0u;
    if (r->d[1] & 0x00000002u)                                        /* 0x155646/0x15564A */
        d3w = rd16(m, a5 + 0x376Cu);                                  /* 0x15564E */
    if (r->d[1] & 0x00000004u)                                        /* 0x155652/0x155656 */
        d3w = (uint16_t)(d3w + rd16(m, a5 + 0x376Eu));                /* 0x15565A */
    if (r->d[1] & 0x00000008u)                                        /* 0x15565E/0x155662 */
        d3w = (uint16_t)(d3w + rd16(m, a5 + 0x3770u));                /* 0x155666 */
    r->d[3] = d3w;                            /* moveq cleared the whole register */

    d0w = (uint16_t)(d0w + d3w);                                      /* 0x15566A add.w d3,d0 */
    d2w = (uint16_t)(d2w + d3w);                                      /* 0x15566C add.w d3,d2 */
    d0w = (uint16_t)(d0w - 2u);                                       /* 0x15566E subq.w #2,d0 */
    d2w = (uint16_t)(d2w + 4u);                                       /* 0x155670 addq.w #4,d2 */

    r->a[0] = a5 + 0x4A68u;                                           /* 0x155672 lea.l $4a68(a5),a0 */

    /* 0x155676 cmp2.w {-128,360},d0 ; 0x15567C bcc.b 0x15568E */
    if (cmp2_155630_outside((int16_t)d0w, (int16_t)rd16(m, 0x1556ECu),
                            (int16_t)rd16(m, 0x1556EEu))) {
        if ((int16_t)d0w > (int16_t)rd16(m, 0x1556ECu))               /* 0x15567E/0x155682 */
            d0w = rd16(m, 0x1556EEu);                                 /* 0x15568A */
        else
            d0w = rd16(m, 0x1556ECu);                                 /* 0x155684 */
    }

    /* 0x15568E cmp2.w {-128,360},d2 ; 0x155694 bcc.b 0x1556A6 */
    if (cmp2_155630_outside((int16_t)d2w, (int16_t)rd16(m, 0x1556ECu),
                            (int16_t)rd16(m, 0x1556EEu))) {
        if ((int16_t)d2w > (int16_t)rd16(m, 0x1556ECu))               /* 0x155696/0x15569A */
            d2w = rd16(m, 0x1556EEu);                                 /* 0x1556A2 */
        else
            d2w = rd16(m, 0x1556ECu);                                 /* 0x15569C */
    }

    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0w;
    r->d[2] = (r->d[2] & 0xFFFF0000u) | d2w;

    r->a[7] -= 8u;                          /* 0x1556A6 movem.l d0/d2,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[2]);

    push_word(m, r, 0xBBBBu);                                         /* 0x1556AA */
    push_word(m, r, (uint16_t)r->d[2]);                               /* 0x1556AE */
    push_word(m, r, (uint16_t)r->d[0]);                               /* 0x1556B0 */
    push_long(m, r, r->a[0]);                                         /* 0x1556B2 */
    push_long(m, r, 0x001556BAu);                                     /* 0x1556B4 jsr $1503c6 */
    Ea_1503C6(m, r);
    r->a[7] += 10u;                                                   /* 0x1556BA lea.l $a(a7),a7 */

    r->d[0] = rd32(m, r->a[7] + 0u);                                  /* 0x1556BE movem.l (a7)+,d0/d2 */
    r->d[2] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;

    /* 0x1556C2 cmpi.w #$bbbb,(a0,d0.w*2) ; 0x1556C8 bne.w 0x1556E4 */
    idx = (int16_t)(uint16_t)r->d[0];
    slot = r->a[0] + (uint32_t)(idx * 2);
    if (rd16(m, slot) == 0xBBBBu) {
        push_word(m, r, 0xBBBBu);                                     /* 0x1556CC */
        push_word(m, r, (uint16_t)r->d[2]);                           /* 0x1556D0 */
        push_word(m, r, (uint16_t)r->d[0]);                           /* 0x1556D2 */
        push_long(m, r, 0x00626200u);                                 /* 0x1556D4 pea.l $626200.l */
        push_long(m, r, 0x001556E0u);                                 /* 0x1556DA jsr $150df0 */
        Ea_150DF0(m, r);
        r->a[7] += 10u;                                               /* 0x1556E0 lea.l $a(a7),a7 */
    }

    /* 0x1556E4 subi.w #1,$3792(a5) */
    wr16(m, a5 + 0x3792u, (uint16_t)(rd16(m, a5 + 0x3792u) - 1u));

    r->a[7] += 4u;                                                    /* 0x1556EA rts */
    return 0;
}
