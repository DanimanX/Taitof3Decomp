/* ROM 0x0AAE3C: slide an object's X word at A4+0x46 by its velocity long at
 * A4+0x64, but first ask the map probe 0xBD546 whether the step would enter a
 * blocked cell: probe result 2 freezes the object for this tick, 0/1 let it
 * move. After the move the X is clamped against the A4+0xC2 / A4+0xC0 limits
 * (gated by the flags at A4+0xC6 / A4+0xC4). The tail jmp ([$10,A4]) goes to
 * the object's +0x10 handler, which ends the call with its own rts. */
#include "ea_auto.h"

/* ROM 0x0BD546: probe the map cell at (D0.w, D1.w). Calls 0xBD516 (already
 * translated as Ea_0BD516, whose last op leaves Z = (D0.w == 0) and N = bit 15
 * of that word); a hit short-circuits to a 0 result. Otherwise, unless the
 * sign bit of the window at 0x41B818 is set, walk the object list at 0x41B81C
 * and CMP2-test each entry: rect 1 at +0x34/+0x3C returns 1, rect 2 at
 * +0x24/+0x2C (only when the long at +0x24 is nonzero) returns 2.
 * Returns the flags of the ROM's final moveq in *zn (bit0 = Z, bit1 = N). */
static void ea_0BD546(const f3mem_t *m, f3regs_t *r, int *zn)
{
    uint16_t d0w, d1w, lower, upper, count;
    uint32_t a0;
    int z, n;

    r->a[7] -= 4u;                                   /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);

    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr $bd516 */
    Ea_0BD516(m, r);

    z = ((uint16_t)r->d[0] == 0u);                   /* flags of Ea_0BD516's last op */
    n = ((uint16_t)r->d[0] & 0x8000u) != 0u;

    r->d[0] = (r->d[0] & 0xFFFF0000u)                /* 0x0BD54C movem.w (a7)+,d0-d1 */
              | rd16(m, r->a[7] + 0u);
    r->d[1] = (r->d[1] & 0xFFFF0000u)
              | rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;

    if (!z) {                                        /* 0x0BD550 bne $bd59c */
        *zn = (n << 1) | z;
        return;                                      /* rts with D0/D1 restored */
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {           /* 0x0BD552 tst.w ; 0x0BD558 bmi */
        r->d[0] = 0u;                                /* 0x0BD59A moveq #0,d0 */
        *zn = 1;
        return;
    }

    push_long(m, r, r->a[1]);                        /* 0x0BD55A movem.l d2/a1,-(a7) */
    push_long(m, r, r->d[2]);

    r->d[2] = (r->d[2] & 0xFFFF0000u)                /* 0x0BD55E move.w $41b818.l,d2 */
              | rd16(m, 0x41B818u);
    r->a[1] = 0x41B81Cu;                             /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, r->a[1]);                       /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[1] += 4u;
        r->a[0] = a0;

        d0w = (uint16_t)r->d[0];
        lower = rd16(m, a0 + 0x34u);                 /* 0x0BD56C cmp2.w $34(a0),d0 */
        upper = rd16(m, a0 + 0x36u);
        if (d0w >= lower && d0w <= upper) {
            d1w = (uint16_t)r->d[1];
            lower = rd16(m, a0 + 0x3Cu);             /* 0x0BD574 cmp2.w $3c(a0),d1 */
            upper = rd16(m, a0 + 0x3Eu);
            if (d1w >= lower && d1w <= upper) {      /* 0x0BD57A bcc $bd5a6 */
                r->d[2] = rd32(m, r->a[7] + 0u);     /* 0x0BD5A6 movem.l (a7)+,d2/a1 */
                r->a[1] = rd32(m, r->a[7] + 4u);
                r->a[7] += 8u;
                r->d[0] = 1u;                        /* 0x0BD5AA moveq #1,d0 */
                *zn = 0;
                return;
            }
        }

        /* 0x0BD57C */
        if (rd32(m, a0 + 0x24u) != 0u) {
            d0w = (uint16_t)r->d[0];
            lower = rd16(m, a0 + 0x24u);             /* 0x0BD582 cmp2.w $24(a0),d0 */
            upper = rd16(m, a0 + 0x26u);
            if (!(d0w < lower || d0w > upper)) {     /* 0x0BD588 bcs $bd592 */
                d1w = (uint16_t)r->d[1];
                lower = rd16(m, a0 + 0x2Cu);         /* 0x0BD58A cmp2.w $2c(a0),d1 */
                upper = rd16(m, a0 + 0x2Eu);
                if (!(d1w < lower || d1w > upper)) { /* 0x0BD590 bcc $bd59e */
                    r->d[2] = rd32(m, r->a[7] + 0u); /* 0x0BD59E movem.l (a7)+ */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] += 8u;
                    r->d[0] = 2u;                    /* 0x0BD5A2 moveq #2,d0 */
                    *zn = 0;
                    return;
                }
            }
        }

        count = (uint16_t)((uint16_t)r->d[2] - 1u);  /* 0x0BD592 dbra d2,$bd56a */
        r->d[2] = (r->d[2] & 0xFFFF0000u) | count;
        if (count == (uint16_t)0xFFFFu)
            break;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                 /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                    /* 0x0BD59A moveq #0,d0 */
    *zn = 1;
    return;
}

int Ea_0AAE3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t t;
    int zn;

    t = rd16(m, a4 + 0x46u);                         /* 0x0AAE3C move.w $46(a4),d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
    t = (uint16_t)(rd16(m, a4 + 0x4Au) + 2u);        /* 0x0AAE40/44 move.w $4a(a4),d1 ; addq.w #2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | t;

    t = (uint16_t)r->d[0];
    if ((int16_t)rd16(m, a4 + 0x64u) < 0)            /* 0x0AAE46 tst.w ; 0x0AAE4A blt */
        t = (uint16_t)(t + 0xFFF4u);                 /* 0x0AAE52 addi.w #$fff4 */
    else
        t = (uint16_t)(t + 0xCu);                    /* 0x0AAE4C addi.w #$c */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | t;           /* 0x0AAE56 jsr $bd546 */

    ea_0BD546(m, r, &zn);

    if ((zn & 3) == 0) {                             /* 0x0AAE5C ble $aae64 (Z or N) */
        if ((uint16_t)r->d[0] == 2u)                 /* 0x0AAE5E cmpi.w #2 ; 0x0AAE62 beq */
            goto done;
    }

    /* 0x0AAE64 */
    {
        uint32_t v = rd32(m, a4 + 0x64u);            /* move.l $64(a4),d0 */
        r->d[0] = v;
        wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + v);/* 0x0AAE68 add.l d0,$46(a4) */
    }

    if ((int16_t)rd16(m, a4 + 0x64u) < 0)            /* 0x0AAE6C tst.w ; 0x0AAE70 blt */
        goto left;

    if (rd16(m, a4 + 0xC6u) == 0u)                   /* 0x0AAE72 tst.w $c6(a4) ; beq */
        goto done;

    t = (uint16_t)(rd16(m, a4 + 0xC2u) - 0x10u);     /* 0x0AAE78/0x0AAE7C */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
    if ((int16_t)t >= (int16_t)rd16(m, a4 + 0x46u))  /* 0x0AAE80 cmp.w $46(a4),d0 ; bge */
        goto done;
    wr16(m, a4 + 0x46u, t);                          /* 0x0AAE86 move.w d0,$46(a4) */
    goto done;

left:
    if (rd16(m, a4 + 0xC4u) == 0u)                   /* 0x0AAE8C tst.w $c4(a4) ; beq */
        goto done;

    t = (uint16_t)(rd16(m, a4 + 0xC0u) + 0x10u);     /* 0x0AAE92/0x0AAE96 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | t;
    if ((int16_t)t <= (int16_t)rd16(m, a4 + 0x46u))  /* 0x0AAE9A cmp.w $46(a4),d0 ; ble */
        goto done;
    wr16(m, a4 + 0x46u, t);                          /* 0x0AAEA0 move.w d0,$46(a4) */

done:
    /* 0x0AAEA4 jmp $3fd8.w is jmp ([$10,a4]): the object's +0x10 handler
     * (0x0AB258 for this capture) runs its own chain and its final rts pops
     * the return address, so it is a tail call: push nothing. */
    return Ea_0AB258(m, r);
}
