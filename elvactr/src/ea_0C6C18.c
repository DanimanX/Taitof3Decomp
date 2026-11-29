/* ROM 0x0C6C18: per-frame driver of the "rectangle closing in" effect. A
 * counter at A5+0x1C1A counts down; while it is > 0 the routine queues up to
 * four corner records (the -x/-y corners pulled in by 0xF) into the
 * sprite queue with budget A5+0x1CF0 and write pointer A5+0x1D00, skipping a
 * corner outside the signed screen bounds at 0x0C6C10 (x: -16..0x150) /
 * 0x0C6C14 (y: -16..0xF8). When the counter reaches 0 it steps the script
 * list at *(A5+0x1C1C), a sequence of {long cell pointer, long sound id}
 * pairs: a positive sound id goes to 0x002F3A, and the cell's (h,w) sizes the
 * final rectangle; a non-positive cell pointer ends the effect
 * (A5+0x1C1A = -1, *(A5+0x1C1C) = 0).
 *
 *   0C6C18  tst.w A5+0x1C1A ; bmi -> rts (0x0C6DB0)
 *   0C6C20  subq.w #1,A5+0x1C1A ; beq 0x0C6DB2 (counter expired)
 *   0C6C28  corner (+x,+y): x = (n-1)*8 + A5+0x1C24 - A5+0x1BC4,
 *           y = (n-1)*4 + A5+0x1C26 - A5+0x1BC6, cmp2 bounds, queue.
 *   0C6C84  corner (+x,-y): y = -(n-1)*4 + ... then subi #$f,d1
 *   0C6CE6  corner (-x,+y): x = -(n-1)*8 + ... then subi #$f,d0
 *   0C6D48  corner (-x,-y): both negated, both subi #$f
 *   0C6DB2  expired: A5+0x1C1A = 1, a1 = *(A5+0x1C1C), d0 = (a1)+,
 *           d1 = (a1)+; d0<=0 ends the effect, d1>0 plays sound d1.w;
 *           *(A5+0x1C1C) = a1, a1 = d0 (cell), the cell dims are queued as the
 *           last rectangle tagged with the cell pointer.
 *
 * cmp2.w (d16,PC) here: the bounds pair sits at 0x0C6C10 (x) / 0x0C6C14 (y)
 * and bcs = the value is outside [lo, hi] (verified against unidasm and the
 * verified ea_003C8C.c convention). */
#include "ea_auto.h"

/* cmp2.w (bounds,PC),Dn: C set when the value is outside [lo,hi]. */
static int cmp2_w_out(const f3mem_t *m, uint32_t bounds, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, bounds);
    int16_t hi = (int16_t)rd16(m, bounds + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x0C6C5A/0x0C6CBC/0x0C6D1E/0x0C6D86/0x0C6E04: predecrement one 18-byte
 * sprite record onto the queue at A5+0x1D00 and drop its budget. */
static uint32_t queue_record(const f3mem_t *m, uint32_t a5, uint16_t tag_hi,
                             uint16_t tag_lo, uint16_t x, uint16_t y,
                             uint32_t last)
{
    uint32_t a0 = rd32(m, a5 + 0x1D00u);

    a0 -= 2u; wr16(m, a0, tag_hi);              /* move.w #$0/#$1,-(a0) */
    a0 -= 2u; wr16(m, a0, tag_lo);              /* move.w #$0/#$1,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x000Au);             /* move.w #$a,-(a0) */
    a0 -= 2u; wr16(m, a0, y);                   /* move.w d1,-(a0) */
    a0 -= 2u; wr16(m, a0, x);                   /* move.w d0,-(a0) */
    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 2u; wr16(m, a0, 0x0000u);
    a0 -= 4u; wr32(m, a0, last);                /* move.l #$3fe0a/a1,-(a0) */
    wr16(m, a5 + 0x1CF0u, (uint16_t)(rd16(m, a5 + 0x1CF0u) - 1u));
    wr32(m, a5 + 0x1D00u, a0);                  /* move.l a0,$1d00(a5) */
    return a0;
}

int Ea_0C6C18(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t a0 = r->a[0], a1 = r->a[1];
    uint16_t n, dx, dy;

    /* 0x0C6C18 tst.w $1c1a(a5) ; bmi.w 0x0C6DB0 (rts) */
    if ((int16_t)rd16(m, a5 + 0x1C1Au) < 0) {
        r->a[7] = sp + 4u;
        return 0;
    }

    /* 0x0C6C20/0x0C6C24: drop the counter; 0 goes to the script step */
    n = (uint16_t)(rd16(m, a5 + 0x1C1Au) - 1u);
    wr16(m, a5 + 0x1C1Au, n);
    if (n != 0u) {
        uint16_t m1 = (uint16_t)(n - 1u);

        /* 0x0C6C28..0x0C6C40: corner (+x, +y) */
        dx = (uint16_t)(m1 << 3);
        dy = (uint16_t)(m1 << 2);
        dx = (uint16_t)(dx + rd16(m, a5 + 0x1C24u));
        dy = (uint16_t)(dy + rd16(m, a5 + 0x1C26u));
        dx = (uint16_t)(dx - rd16(m, a5 + 0x1BC4u));
        dy = (uint16_t)(dy - rd16(m, a5 + 0x1BC6u));
        d0 = (d0 & 0xFFFF0000u) | dx;
        d1 = (d1 & 0xFFFF0000u) | dy;
        /* 0x0C6C44 cmp2.w 0x0C6C10(pc),d0 ; bcs 0x0C6C84
         * 0x0C6C4C cmp2.w 0x0C6C14(pc),d1 ; bcs 0x0C6C84
         * 0x0C6C54 tst.w $1cf0(a5) ; beq 0x0C6C84 */
        if (!cmp2_w_out(m, 0x000C6C10u, dx) &&
            !cmp2_w_out(m, 0x000C6C14u, dy) &&
            rd16(m, a5 + 0x1CF0u) != 0u) {
            a0 = queue_record(m, a5, 0x0000u, 0x0000u, dx, dy, 0x0003FE0Au);
        }

        /* 0x0C6C84..0x0C6C9E: corner (+x, -y) */
        dx = (uint16_t)(m1 << 3);
        dy = (uint16_t)(m1 << 2);
        dx = (uint16_t)(dx + rd16(m, a5 + 0x1C24u));
        dy = (uint16_t)(0u - dy);                /* 0x0C6C92 neg.w d1 */
        dy = (uint16_t)(dy + rd16(m, a5 + 0x1C26u));
        dx = (uint16_t)(dx - rd16(m, a5 + 0x1BC4u));
        dy = (uint16_t)(dy - rd16(m, a5 + 0x1BC6u));
        d0 = (d0 & 0xFFFF0000u) | dx;
        d1 = (d1 & 0xFFFF0000u) | dy;
        /* 0x0C6CA2/0x0C6CAA cmp2.w ; bcs 0x0C6CE6 ; 0x0C6CB2 subi.w #$f,d1 */
        if (!cmp2_w_out(m, 0x000C6C10u, dx) &&
            !cmp2_w_out(m, 0x000C6C14u, dy)) {
            dy = (uint16_t)(dy - 0x000Fu);
            d1 = (d1 & 0xFFFF0000u) | dy;
            /* 0x0C6CB6 tst.w $1cf0(a5) ; beq 0x0C6CE6 */
            if (rd16(m, a5 + 0x1CF0u) != 0u) {
                a0 = queue_record(m, a5, 0x0001u, 0x0000u, dx, dy, 0x0003FE0Au);
            }
        }

        /* 0x0C6CE6..0x0C6D00: corner (-x, +y) */
        dx = (uint16_t)(m1 << 3);
        dy = (uint16_t)(m1 << 2);
        dx = (uint16_t)(0u - dx);                /* 0x0C6CEE neg.w d0 */
        dx = (uint16_t)(dx + rd16(m, a5 + 0x1C24u));
        dy = (uint16_t)(dy + rd16(m, a5 + 0x1C26u));
        dx = (uint16_t)(dx - rd16(m, a5 + 0x1BC4u));
        dy = (uint16_t)(dy - rd16(m, a5 + 0x1BC6u));
        d0 = (d0 & 0xFFFF0000u) | dx;
        d1 = (d1 & 0xFFFF0000u) | dy;
        /* 0x0C6D04/0x0C6D0C cmp2.w ; bcs 0x0C6D48 ; 0x0C6D14 subi.w #$f,d0 */
        if (!cmp2_w_out(m, 0x000C6C10u, dx) &&
            !cmp2_w_out(m, 0x000C6C14u, dy)) {
            dx = (uint16_t)(dx - 0x000Fu);
            d0 = (d0 & 0xFFFF0000u) | dx;
            /* 0x0C6D18 tst.w $1cf0(a5) ; beq 0x0C6D48 */
            if (rd16(m, a5 + 0x1CF0u) != 0u) {
                a0 = queue_record(m, a5, 0x0000u, 0x0001u, dx, dy, 0x0003FE0Au);
            }
        }

        /* 0x0C6D48..0x0C6D64: corner (-x, -y) */
        dx = (uint16_t)(m1 << 3);
        dy = (uint16_t)(m1 << 2);
        dx = (uint16_t)(0u - dx);                /* 0x0C6D50 neg.w d0 */
        dy = (uint16_t)(0u - dy);                /* 0x0C6D58 neg.w d1 */
        dx = (uint16_t)(dx + rd16(m, a5 + 0x1C24u));
        dy = (uint16_t)(dy + rd16(m, a5 + 0x1C26u));
        dx = (uint16_t)(dx - rd16(m, a5 + 0x1BC4u));
        dy = (uint16_t)(dy - rd16(m, a5 + 0x1BC6u));
        d0 = (d0 & 0xFFFF0000u) | dx;
        d1 = (d1 & 0xFFFF0000u) | dy;
        /* 0x0C6D68/0x0C6D70 cmp2.w ; bcs 0x0C6DB0 (rts)
         * 0x0C6D78/0x0C6D7C subi.w #$f on both axes */
        if (!cmp2_w_out(m, 0x000C6C10u, dx) &&
            !cmp2_w_out(m, 0x000C6C14u, dy)) {
            dx = (uint16_t)(dx - 0x000Fu);
            dy = (uint16_t)(dy - 0x000Fu);
            d0 = (d0 & 0xFFFF0000u) | dx;
            d1 = (d1 & 0xFFFF0000u) | dy;
            /* 0x0C6D80 tst.w $1cf0(a5) ; beq 0x0C6DB0 */
            if (rd16(m, a5 + 0x1CF0u) != 0u) {
                a0 = queue_record(m, a5, 0x0001u, 0x0001u, dx, dy, 0x0003FE0Au);
            }
        }
        goto done;                               /* 0x0C6DB0 rts */
    }

    /* 0x0C6DB2: the counter expired -- step the script list */
    wr16(m, a5 + 0x1C1Au, 0x0001u);
    a1 = rd32(m, a5 + 0x1C1Cu);
    d0 = rd32(m, a1);
    a1 += 4u;                                    /* move.l (a1)+,d0 */
    if ((int32_t)d0 <= 0) {                      /* 0x0C6DBE ble.w 0x0C6E2C */
        wr16(m, a5 + 0x1C1Au, 0xFFFFu);
        wr32(m, a5 + 0x1C1Cu, 0u);
        goto done;
    }
    d1 = rd32(m, a1);
    a1 += 4u;                                    /* move.l (a1)+,d1 */
    if ((int32_t)d1 > 0) {                       /* 0x0C6DC2 ble.b 0x0C6DD6 */
        /* 0x0C6DC4 movem.l d0/a1,-(a7): A1 at the higher address */
        r->a[7] = sp - 8u;
        wr32(m, sp - 8u, d0);
        wr32(m, sp - 4u, a1);
        push_word(m, r, (uint16_t)d1);           /* 0x0C6DC8 move.w d1,-(a7) */
        push_long(m, r, 0x000C6DD0u);            /* 0x0C6DCA jsr $2f3a.l */
        Ea_002F3A(m, r);
        r->a[7] += 2u;                           /* 0x0C6DD0 addq.l #2,a7 */
        d0 = rd32(m, sp - 8u);                   /* 0x0C6DD2 movem.l (a7)+,d0/a1 */
        a1 = rd32(m, sp - 4u);
        r->a[7] = sp;
    }
    wr32(m, a5 + 0x1C1Cu, a1);                   /* 0x0C6DD6 move.l a1,$1c1c(a5) */
    a1 = d0;                                     /* 0x0C6DDA movea.l d0,a1 */
    /* 0x0C6DDC..0x0C6DE8: rectangle origin */
    dx = (uint16_t)(rd16(m, a5 + 0x1C24u) - rd16(m, a5 + 0x1BC4u));
    dy = (uint16_t)(rd16(m, a5 + 0x1C26u) - rd16(m, a5 + 0x1BC6u));
    d0 = (d0 & 0xFFFF0000u) | dx;
    d1 = (d1 & 0xFFFF0000u) | dy;
    /* 0x0C6DEC..0x0C6DFC: shrink by the cell size (+1, *8); (a1) is the
     * height (D3) and 2(a1) the width (D2) */
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1) + 1u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)(rd16(m, a1 + 2u) + 1u);
    d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 << 3);
    d3 = (d3 & 0xFFFF0000u) | (uint16_t)((uint16_t)d3 << 3);
    dx = (uint16_t)(dx - (uint16_t)d2);
    dy = (uint16_t)(dy - (uint16_t)d3);
    d0 = (d0 & 0xFFFF0000u) | dx;
    d1 = (d1 & 0xFFFF0000u) | dy;
    /* 0x0C6DFE tst.w $1cf0(a5) ; beq 0x0C6E2A (rts) */
    if (rd16(m, a5 + 0x1CF0u) != 0u) {
        a0 = queue_record(m, a5, 0x0000u, 0x0000u, dx, dy, a1);
    }

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->d[2] = d2;
    r->d[3] = d3;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = sp + 4u;                           /* 0x0C6E2A/0x0C6DB0 rts */
    return 0;
}
