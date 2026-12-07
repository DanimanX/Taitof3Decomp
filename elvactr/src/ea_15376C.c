/* ROM 0x15376C: arm the object at A4 as an elevator-car/platform: set its
 * timing and size words, probe the map point (word +0x46, +0x4A) through
 * 0x14F550 (0x0BD9F2 surface key + 0x0BD546 solid/box test, storing the box
 * corners in +0xBE..+0xC4 and the found record in +0xC6), then tail-jump to
 * 0x3A4A which installs the handler pointers +0x0C..+0x18, +0x20 and (A4). */
#include "ea_auto.h"

/* cmp2.w (ea),Dn: true when v lies outside the signed inclusive bounds
 * {w[ea], w[ea+2]}. */
static int outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);

    return (int16_t)v < lo || (int16_t)v > hi;
}

/* ROM 0x0BD516: solid-bit probe of the 0x994 column map cell at (D0.w,D1.w).
 * Returns 0xFFFF when the cell's high bit is set, 0 when the coordinates are
 * out of bounds or the bit is clear.  D0/D1 hold what the ROM leaves there
 * (D0 high word = ext.l of the cell index on the in-bounds path), A0 is the
 * probed cell on the hit path and untouched out of bounds.  The returned word
 * also carries the flags the caller tests (Z=1 for the 0 case).
 * The cell bit test at 0x0BD538 is `bftst (a0){D0:1}`: the ext word 0x0801 has
 * the Do bit (11) set, so the bit number is D0 itself, counted MSB-first from
 * a0 (same idiom as Terrain_TestPoint / 0x0C6632). */
static uint16_t s_BD516(const f3mem_t *m, f3regs_t *r, uint32_t *a0_out)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint16_t d0 = (uint16_t)r->d[0], d1 = (uint16_t)r->d[1];

    /* 0x0BD516 sub.w $998(a5),d0 ; 0x0BD51A asr.w #2,d0 */
    d0 = (uint16_t)((int16_t)(uint16_t)(d0 - rd16(m, a5 + 0x0998u)) >> 2);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    /* 0x0BD51C cmp.w $99c(a5),d0 ; 0x0BD520 bcc.b 0x0BD542 */
    if (d0 >= rd16(m, a5 + 0x099Cu)) {
        r->d[0] = 0u;                            /* 0x0BD542 moveq #0,d0 */
        *a0_out = a0;
        return 0u;
    }
    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #1,d1 */
    d1 = (uint16_t)((int16_t)(uint16_t)(d1 - rd16(m, a5 + 0x099Au)) >> 1);
    r->d[1] = (r->d[1] & 0xFFFF0000u) | d1;
    /* 0x0BD528 cmp.w $99e(a5),d1 ; 0x0BD52C bcc.b 0x0BD542 */
    if (d1 >= rd16(m, a5 + 0x099Eu)) {
        r->d[0] = 0u;
        *a0_out = a0;
        return 0u;
    }
    /* 0x0BD52E ext.l d0: the high word of D0 survives to the rts */
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;
    /* 0x0BD530 movea.l $994(a5),a0 ; 0x0BD534 adda.w (a0,d1.w*2),a0 */
    a0 = rd32(m, a5 + 0x0994u);
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 + (uint32_t)((int32_t)(int16_t)d1 * 2));
    r->a[0] = a0;
    /* 0x0BD538 bftst (a0){D0:1} ; 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    if ((rd8(m, a0 + (r->d[0] >> 3)) & (0x80u >> (r->d[0] & 7u))) != 0u) {
        r->d[0] = (r->d[0] & 0xFFFF0000u) | 0xFFFFu;  /* solid, Z=0 */
        *a0_out = a0;
        return 0xFFFFu;
    }
    r->d[0] = (r->d[0] & 0xFFFF0000u) | 0x0000u;      /* clear, Z=1 */
    *a0_out = a0;
    return 0u;
}

/* ROM 0x0BD546: probe (D0.w,D1.w).  Solid cell or exhausted scan -> D0.w=0,
 * a box start hit -> D0=1, a box edge hit -> D0=2.  The movem.w pair restores
 * D0/D1 words (not the flags), movem.l restores D2/A1; A0 is the hit address.
 * Returns the branch class the caller's `ble` sees: 1 (N=1, solid), 2 (Z=1,
 * D0.w=0) or 0 (N=Z=0, D0=1/2). */
static int s_BD546(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0w = (uint16_t)r->d[0], d1w = (uint16_t)r->d[1];
    uint32_t a0 = r->a[0];
    uint32_t a1;
    uint16_t probe, d2w;

    /* 0x0BD546 movem.w d0-d1,-(a7) ; 0x0BD54A bsr.b 0x0BD516 */
    push_word(m, r, d1w);
    push_word(m, r, d0w);
    push_long(m, r, 0x000BD54Cu);
    probe = s_BD516(m, r, &a0);
    r->a[7] += 4u;                                   /* 0x0BD540 rts */

    /* 0x0BD54C movem.w (a7)+,d0-d1 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 0u));
    r->d[1] = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 2u));
    r->a[7] += 4u;
    r->a[0] = a0;

    /* 0x0BD550 bne.b 0x0BD59C: solid cell -> rts, D0.w back to the probe x */
    if (probe != 0u) {
        r->a[7] += 4u;
        return 1;
    }

    /* 0x0BD552 tst.w $41B818 ; 0x0BD558 bmi.b 0x0BD59A */
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {
        r->d[0] = 0u;                                /* 0x0BD59A moveq #0,d0 */
        r->a[7] += 4u;
        return 2;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7): A1 lands above D2 in the frame */
    push_long(m, r, r->a[1]);
    push_long(m, r, r->d[2]);
    d2w = rd16(m, 0x0041B818u);                      /* 0x0BD55E */
    a1 = 0x0041B81Cu;                                /* 0x0BD564 lea */
    for (;;) {
        a0 = rd32(m, a1);                            /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b 0x0BD57C */
        if (!outside(m, a0 + 0x0034u, d0w)) {
            /* 0x0BD574 cmp2.w $3c(a0),d1 ; 0x0BD57A bcc.b 0x0BD5A6 */
            if (!outside(m, a0 + 0x003Cu, d1w)) {
                r->d[2] = rd32(m, r->a[7] + 0u);     /* 0x0BD5A6 movem.l (a7)+ */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                        /* moveq #1,d0 */
                r->a[0] = a0;
                return 0;
            }
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b 0x0BD592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            /* 0x0BD582 cmp2.w $24(a0),d0 ; 0x0BD588 bcs.b 0x0BD592 */
            if (!outside(m, a0 + 0x0024u, d0w)) {
                /* 0x0BD58A cmp2.w $2c(a0),d1 ; 0x0BD590 bcc.b 0x0BD59E */
                if (!outside(m, a0 + 0x002Cu, d1w)) {
                    r->d[2] = rd32(m, r->a[7] + 0u); /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                    /* moveq #2,d0 */
                    r->a[0] = a0;
                    return 0;
                }
            }
        }
        d2w = (uint16_t)(d2w - 1u);                  /* 0x0BD592 dbra d2 */
        if (d2w == 0xFFFFu)
            break;
    }

    /* 0x0BD596 movem.l (a7)+,d2/a1 ; 0x0BD59A moveq #0,d0 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;
    r->a[0] = a0;
    return 2;
}

/* ROM 0x14F550: refresh the object's standing surface.  D1 = word +0x4A,
 * D0 = word +0x46 -> 0x0BD9F2 key (stored +0xBC) and record (corners into
 * +0xBE..+0xC4); then 0x0BD546 with D1 = key and D0 = word +0x46 picks the
 * surface record for +0xC6 (zero when the cell is solid / nothing found).
 * Pops its own return address like rts. */
static int s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int cls;

    /* 0x14F550 move.w $4a(a4),d1 ; 0x14F554 move.w $46(a4),d0.  The verified
     * 0x14F550 model (ea_14F78E.c) leaves these two loads zero-extended, and
     * this routine's capture (post D1 = 0x000001C0) demands it too. */
    r->d[1] = rd16(m, a4 + 0x004Au);
    r->d[0] = rd16(m, a4 + 0x0046u);
    push_long(m, r, 0x0014F55Eu);                    /* 0x14F558 jsr 0x0BD9F2 */
    Ea_0BD9F2(m, r);

    /* 0x14F55E move.w d0,$bc(a4) ; 0x14F562..0x14F572 move.w (a0)+,$be..$c4 */
    wr16(m, a4 + 0x00BCu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0x00BEu, rd16(m, r->a[0] + 0u));
    wr16(m, a4 + 0x00C0u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0x00C2u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0x00C4u, rd16(m, r->a[0] + 6u));

    /* 0x14F578 move.w d0,d1 ; 0x14F57A move.w $46(a4),d0 ; 0x14F57E jsr */
    r->d[1] = r->d[0] & 0xFFFFu;
    r->d[0] = rd16(m, a4 + 0x0046u);
    push_long(m, r, 0x0014F584u);
    cls = s_BD546(m, r);

    /* 0x14F584 ble.w 0x14F58E ; 0x14F588 move.l a0,$c6(a4) / 0x14F58E zero */
    if (cls == 0)
        wr32(m, a4 + 0x00C6u, r->a[0]);
    else
        wr32(m, a4 + 0x00C6u, 0u);

    r->a[7] += 4u;                                   /* 0x14F596 rts */
    return 0;
}

int Ea_15376C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];

    wr16(m, a4 + 0x005Eu, 0x0000u);                  /* 0x15376C */
    wr16(m, a4 + 0x004Eu, 0x0002u);                  /* 0x153772 */
    wr32(m, a4 + 0x0064u, 0u);                       /* 0x153778 */
    wr32(m, a4 + 0x0068u, 0u);                       /* 0x153780 */
    wr32(m, a4 + 0x0090u, 0x00005C00u);              /* 0x153788 */
    wr16(m, a4 + 0x0052u, 0x0000u);                  /* 0x153790 */
    wr16(m, a4 + 0x0054u, 0x0003u);                  /* 0x153796 */
    wr16(m, a4 + 0x0056u, 0x0001u);                  /* 0x15379C */
    wr16(m, a4 + 0x0096u, 0x0046u);                  /* 0x1537A2 */

    /* 0x1537A8 move.w $4a(a4),-(a7) ; 0x1537AC move.w $46(a4),-(a7) */
    r->a[7] = sp - 2u;
    wr16(m, r->a[7], rd16(m, a4 + 0x004Au));
    r->a[7] = sp - 4u;
    wr16(m, r->a[7], rd16(m, a4 + 0x0046u));

    push_long(m, r, 0x001537B6u);                    /* 0x1537B0 jsr 0x14F550 */
    s_14F550(m, r);
    r->a[7] += 4u;                                   /* 0x1537B6 addq.w #4,a7 */

    wr16(m, a4 + 0x004Au, rd16(m, a4 + 0x00BCu));    /* 0x1537B8 */
    wr32(m, a4 + 0x001Cu, 0x00153840u);              /* 0x1537BE */
    r->a[0] = a4 + 0x0034u;                          /* 0x1537C6 lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                  /* 0x1537CA */
    wr16(m, a4 + 0x0044u, 0u);                       /* 0x1537CE clr.w $44(a4) */

    /* 0x1537D2 jmp 0x3A4A: install the four handlers and the (A4) entry point,
     * then that routine's rts returns to our caller (nothing was pushed). */
    wr32(m, a4 + 0x000Cu, 0x00003A9Au);              /* 0x003A4A */
    wr32(m, a4 + 0x0010u, 0x00003AA0u);              /* 0x003A52 */
    wr32(m, a4 + 0x0014u, 0x00003AA6u);              /* 0x003A5A */
    wr32(m, a4 + 0x0018u, 0x00003AACu);              /* 0x003A62 */
    r->a[0] = a4 + 0x0034u;                          /* 0x003A6A lea $34(a4),a0 */
    wr32(m, a4 + 0x0020u, r->a[0]);                  /* 0x003A6E */
    r->a[6] = 0x00003A7Au;                           /* 0x003A72 lea $3a7a(pc),a6 */
    wr32(m, a4, r->a[6]);                            /* 0x003A76 move.l a6,(a4) */

    r->a[7] = sp + 4u;                               /* 0x003A78 rts */
    return 0;
}
