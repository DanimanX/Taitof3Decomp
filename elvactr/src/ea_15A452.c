/* ROM 0x15A452: publish the collision box of the object described by A2 into
 * the 0x60-slot probe table at A5+0x3794, then run the free-slot scan with the
 * object's box corner and the A4+0xCC mask:
 *
 *   15A452  a0 = a2 ; a2 = A5+0x3794
 *   15A458  d0 = 0 ; tst.w $18(a0) ; smi.b d0 ; move.b d0,$1(a2)
 *   15A464  d0.w = w[a0+2] ; d1.w = w[a0+6] ; d4.w = w[A4+0xCC]
 *   15A470  jsr 0x0A66EC (d3 = long[A4+4] ; scan the 0x60 slots at A5-0x1568)
 *   15A476  rts
 *
 * The box test picks the first slot whose $10 flag byte accepts the point; the
 * scan then stores the point at slot+0x14/+0x16 and stops. */
#include "ea_auto.h"

static void s_a67cc(const f3mem_t *m, f3regs_t *r);

/* cmp2.w <ea>,Dn leaves the carry clear only while Dn sits inside the two
 * bounds at <ea>/<ea>+2, so the `bcs` after each test means "outside": the
 * point is rejected when it falls below the lower bound OR above the upper. */
static int s_inside(uint16_t v, uint16_t lo, uint16_t hi)
{
    return v >= lo && v <= hi;
}

/* ROM 0x0A67CC: test the point (D0.w, D1.w) against the two collision boxes of
 * the slot at A0 (bounds x/y at +0/+4 and +8/+0xC, upper bounds at +2/+6 and
 * +A/+E) and set the slot's $10 flag bits plus A2+0x1C on a hit. D2.w = -1 on a
 * hit. */
static void s_a67cc(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = r->a[0], a2 = r->a[2];
    uint16_t d0 = (uint16_t)r->d[0];
    uint16_t d1 = (uint16_t)r->d[1];
    uint8_t f;

    r->d[2] = set_word(r->d[2], 0u);                    /* 0x0A67CC clr.w d2 */

    /* 0x0A67CE cmp2.w (a0),d0 ; bcs $a6810  (carry = d0 outside the bounds) */
    if (s_inside(d0, rd16(m, a0 + 0x0u), rd16(m, a0 + 0x2u))) {
        /* 0x0A67D4 cmp2.w $4(a0),d1 ; bcs $a6810 */
        if (s_inside(d1, rd16(m, a0 + 0x4u), rd16(m, a0 + 0x6u))) {
            f = rd8(m, a0 + 0x10u);                     /* 0x0A67DC */
            f = (uint8_t)((f | 0x04u) & ~0x01u);        /* bset #2 ; bclr #0 */
            f = (uint8_t)(f & ~0x02u);                  /* 0x0A67E8 bclr #1 */
            if ((uint16_t)r->d[4] != 0u)                /* 0x0A67EE tst.w d4 */
                f = (uint8_t)(f | 0x08u);               /* 0x0A67F2 bset #3 */
            wr8(m, a0 + 0x10u, f);
            wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));     /* 0x0A67F8 */
            r->d[2] = set_word(r->d[2], 0xFFFFu);       /* 0x0A67FE */
            if (rd8(m, a2 + 0x01u) != 0u) {             /* 0x0A6802 tst.b 1(a2) */
                wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u)); /* 0x0A6808 */
            }
            r->a[7] += 4u;                              /* 0x0A680E rts */
            return;
        }
    }

    /* 0x0A6810 cmp2.w $8(a0),d0 ; bcs $a6852 */
    if (!s_inside(d0, rd16(m, a0 + 0x8u), rd16(m, a0 + 0xAu))) {
        r->a[7] += 4u;                                  /* 0x0A6852 rts */
        return;
    }
    /* 0x0A6818 cmp2.w $c(a0),d1 ; bcs $a6852 */
    if (!s_inside(d1, rd16(m, a0 + 0xCu), rd16(m, a0 + 0xEu))) {
        r->a[7] += 4u;
        return;
    }
    f = rd8(m, a0 + 0x10u);                             /* 0x0A6820 */
    f = (uint8_t)(f | 0x04u);                           /* bset #2 */
    f = (uint8_t)(f | 0x01u);                           /* 0x0A6826 bset #0 */
    f = (uint8_t)(f & ~0x02u);                          /* 0x0A682C bclr #1 */
    if ((uint16_t)r->d[4] != 0u)                        /* 0x0A6832 tst.w d4 */
        f = (uint8_t)(f | 0x08u);                       /* 0x0A6836 bset #3 */
    wr8(m, a0 + 0x10u, f);
    wr8(m, a2 + 0x1Cu, rd8(m, a0 + 0x12u));             /* 0x0A683C */
    r->d[2] = set_word(r->d[2], 0xFFFFu);               /* 0x0A6842 */
    if (rd8(m, a2 + 0x01u) != 0u) {                     /* 0x0A6846 tst.b 1(a2) */
        wr8(m, a0 + 0x10u, (uint8_t)(rd8(m, a0 + 0x10u) | 0x02u)); /* 0x0A684C */
    }
    r->a[7] += 4u;                                      /* 0x0A6852 rts */
}

/* ROM 0x0A6746: walk the 0x60 slots at A5-0x1568 (stride 0x18), skipping empty
 * ones and the slot A0 == D3, and store the point in D0/D1 at +0x14/+0x16 of the
 * first slot 0x0A67CC accepts (D2.w < 0). */
static void s_a6746(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0 = a5 - 0x1568u;
    int32_t d7 = 0x5F;

    r->a[0] = a0;
    r->d[7] = set_word(r->d[7], 0x005Fu);               /* 0x0A674A moveq #$5f,d7 */
    for (;;) {
        /* 0x0A674C tst.b $13(a0) ; 0x0A6750 beq -> next
         * 0x0A6754 cmp.l a0,d3 ; 0x0A6756 beq -> next */
        if (rd8(m, a0 + 0x13u) != 0u && r->d[3] != a0) {
            push_long(m, r, 0x0A675Eu);                 /* 0x0A675A bsr.w $a67cc */
            s_a67cc(m, r);
            if ((int16_t)(uint16_t)r->d[2] < 0) {       /* 0x0A675E tst.w d2 ; 0x0A6760 blt */
                wr16(m, a0 + 0x14u, (uint16_t)r->d[0]); /* 0x0A676C */
                wr16(m, a0 + 0x16u, (uint16_t)r->d[1]); /* 0x0A6770 */
                r->a[7] += 4u;                          /* 0x0A6774 rts */
                return;
            }
        }
        a0 += 0x18u;                                    /* 0x0A6762 lea $18(a0),a0 */
        r->a[0] = a0;
        d7 = (int16_t)(uint16_t)(d7 - 1);               /* 0x0A6766 dbra d7 */
        r->d[7] = set_word(r->d[7], (uint16_t)d7);
        if (d7 < 0) {
            r->a[7] += 4u;                              /* 0x0A676A rts */
            return;
        }
    }
}

/* ROM 0x0A66EC: save D2/D3/D7, hand the long at A4+4 in D3 to the 0x0A6746
 * slot scan, restore and rts. D0, D1 and D4 pass through untouched. */
static void s_a66ec(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2 = r->d[2], d3 = r->d[3], d7 = r->d[7];

    r->a[7] = sp - 12u;                                 /* 0x0A66EC movem.l d2-d3/d7,-(a7) */
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d7);

    r->d[3] = rd32(m, r->a[4] + 0x04u);                 /* 0x0A66F0 move.l $4(a4),d3 */
    push_long(m, r, 0x0A66F8u);                         /* 0x0A66F4 bsr.w $a6746 */
    s_a6746(m, r);

    r->d[2] = rd32(m, r->a[7] + 0u);                    /* 0x0A66F8 movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[7] = rd32(m, r->a[7] + 8u);
    r->a[7] = sp + 4u;                                  /* 0x0A66FC rts */
}

/* ROM 0x15A452 */
int Ea_15A452(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t a0 = r->a[2];

    r->a[0] = a0;                               /* 0x15A452 movea.l a2,a0 */
    r->a[2] = a5 + 0x3794u;                     /* 0x15A454 lea.l $3794(a5),a2 */

    r->d[0] = 0u;                               /* 0x15A458 moveq #$0,d0 */
    /* 0x15A45A tst.w $18(a0) ; 0x15A45E smi.b d0 */
    if ((int16_t)rd16(m, a0 + 0x18u) < 0)
        r->d[0] = set_word(r->d[0], 0x00FFu);
    wr8(m, r->a[2] + 0x01u, (uint8_t)r->d[0]);  /* 0x15A460 move.b d0,$1(a2) */

    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x02u));  /* 0x15A464 */
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x06u));  /* 0x15A468 */
    r->d[4] = set_word(r->d[4], rd16(m, r->a[4] + 0xCCu)); /* 0x15A46C */

    push_long(m, r, 0x15A476u);                 /* 0x15A470 jsr $a66ec.l */
    s_a66ec(m, r);

    r->a[7] = sp + 4u;                          /* 0x15A476 rts */
    return 0;
}
