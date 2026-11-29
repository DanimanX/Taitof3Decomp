/* ROM 0x1515A4: shading ramp over a run of indexed columns.
 *
 * Biases both output base pointers by the signed word at A5-0x7EC0, seeds the
 * 16.16 accumulator at A5+0x48CC (arg5) and the divisor byte at A5+0x48D4
 * (arg8), then for each column from arg3 to arg4 (step +1, or -1 when
 * arg3 > arg4) writes a shaded word to arg1[col] and a scale byte to
 * arg2[col], advancing the accumulator by arg6 plus arg7 every column.
 *
 *   1515A4  link.w a6,#$0 ; movem.l d0-d7/a1,-(a7)          (mask $FF40)
 *   1515AC  A0 = arg1.l + (se)w[A5-0x7EC0] ; A1 = arg2.l + (se)w[A5-0x7EC0]
 *   1515BC  d7.w = arg3 ; d6.w = arg4
 *   1515C4  l[A5+0x48CC] = arg5 ; d5 = arg6 ; d3 = arg7 ; w[A5+0x48D4] = arg8
 *   1515D8  d4 = +1, negated to -1 when arg3 > arg4
 *   1515E4  per column:
 *             d2 = w[A5+0x48CC]                      (high word of accumulator)
 *             d0 = 0xFFFF6000 / (0xA0 + d2.w)        (divs.w, 32/16)
 *             d2.w = d0.w        (dead: rewritten at 1515FE)
 *             d0.w += 0x100
 *             d2 = (0x24 - w[A5+0x48D4]) * (se)d0.w  (muls.w, 32-bit result)
 *             d2 = (d2 << 6) / 0x32                  (asl.l / divs.w #$32)
 *             d2.w ^= 0x3F ; w[A0 + d7.w*2] = d2.w ; b[A1 + d7.w*2] = d0.b
 *             d5 += d3 ; l[A5+0x48CC] += d5 ; d7.w += d4
 *           until d7 steps past the last column
 *   151634  movem.l (a7)+,d0-d7/a1 (mask $02FF) ; unlk a6 ; rts
 *
 * A0 is not in the movem list, so it keeps arg1 + scroll bias on return; A1 is
 * saved with D0-D7. Both write EAs are brief-format indexed, extension word
 * $7200 = D7.w (sign-extended), scale 2, displacement 0. No yield: the whole
 * routine is one segment that ends at the rts at 0x15163A. */
#include "ea_auto.h"

/* divs.w: signed 32-bit dividend / signed 16-bit divisor -> quotient in the low
 * word, remainder in the high word (the remainder keeps the dividend's sign).
 * A zero divisor traps on the 68000; a quotient that does not fit in 16 bits
 * leaves Dn unchanged (overflow). */
static uint32_t divs_w(uint32_t dn, uint16_t divisor)
{
    int32_t n = (int32_t)dn;
    int16_t dv = (int16_t)divisor;
    int32_t q;

    if (dv == 0)
        return dn;
    q = n / dv;
    if (q < -32768 || q > 32767)
        return dn;
    return ((uint32_t)((n % dv) & 0xFFFF) << 16) | ((uint32_t)q & 0xFFFF);
}

int Ea_1515A4(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    const uint32_t sp0 = r->a[7];
    const uint32_t a6 = sp0 - 4u;               /* 0x1515A4 link.w a6,#$0 */
    const uint32_t frame = a6 - 36u;            /* 0x1515A8 movem.l d0-d7/a1 */
    uint32_t d0, d1, d2 = r->d[2], d3, d4, d5, d6, d7, a0, a1;
    int32_t s6, s7;

    wr32(m, a6, r->a[6]);                       /* link pushes the old A6 */
    /* 0x1515A8 movem.l d0-d7/a1,-(a7): lowest-numbered register at the lowest
     * address (D0 at frame+0 ... D7 at frame+28, A1 at frame+32). */
    wr32(m, frame + 32u, r->a[1]);
    wr32(m, frame + 28u, r->d[7]);
    wr32(m, frame + 24u, r->d[6]);
    wr32(m, frame + 20u, r->d[5]);
    wr32(m, frame + 16u, r->d[4]);
    wr32(m, frame + 12u, r->d[3]);
    wr32(m, frame + 8u, r->d[2]);
    wr32(m, frame + 4u, r->d[1]);
    wr32(m, frame + 0u, r->d[0]);

    a0 = rd32(m, a6 + 0x08u);                   /* 0x1515AC movea.l $8(a6),a0 */
    a1 = rd32(m, a6 + 0x0Cu);                   /* 0x1515B0 movea.l $c(a6),a1 */
    {   /* 0x1515B4 adda.w -$7ec0(a5),a0: the word is sign-extended */
        uint32_t bias = (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x7EC0u);
        a0 += bias;
        a1 += bias;                             /* 0x1515B8 */
    }

    d7 = (r->d[7] & 0xFFFF0000u) | rd16(m, a6 + 0x10u); /* 0x1515BC */
    d6 = (r->d[6] & 0xFFFF0000u) | rd16(m, a6 + 0x12u); /* 0x1515C0 */
    wr32(m, a5 + 0x48CCu, rd32(m, a6 + 0x14u)); /* 0x1515C4 */
    d5 = rd32(m, a6 + 0x18u);                   /* 0x1515CA */
    d3 = rd32(m, a6 + 0x1Cu);                   /* 0x1515CE */
    wr16(m, a5 + 0x48D4u, rd16(m, a6 + 0x20u)); /* 0x1515D2 */

    d4 = 0x00000001u;                           /* 0x1515D8 move.w #$1,d4 */
    s6 = (int32_t)(int16_t)(uint16_t)d6;
    s7 = (int32_t)(int16_t)(uint16_t)d7;
    if (s7 > s6)                                /* 0x1515DC cmp.w d6,d7 ; ble */
        d4 = 0x0000FFFFu;                       /* 0x1515E2 neg.w d4 */

    for (;;) {                                  /* 0x1515E4 loop head */
        d2 = (d2 & 0xFFFF0000u) | rd16(m, a5 + 0x48CCu); /* 0x1515E4 */
        d0 = 0xFFFF6000u;                       /* 0x1515E8 move.l #$ffff6000,d0 */
        d1 = 0x000000A0u;                       /* 0x1515EE move.l #$a0,d1 */
        d1 = (d1 & 0xFFFF0000u) | (uint16_t)(d1 + d2); /* 0x1515F4 add.w d2,d1 */
        d0 = divs_w(d0, (uint16_t)d1);          /* 0x1515F6 divs.w d1,d0 */
        d2 = (d2 & 0xFFFF0000u) | (d0 & 0xFFFFu); /* 0x1515F8 move.w d0,d2 */
        d0 = (d0 & 0xFFFF0000u) | (uint16_t)(d0 + 0x0100u); /* 0x1515FA */
        d2 = (d2 & 0xFFFF0000u) | 0x0024u;      /* 0x1515FE move.w #$24,d2 */
        d2 = (d2 & 0xFFFF0000u) |
             (uint16_t)(d2 - rd16(m, a5 + 0x48D4u)); /* 0x151602 sub.w */
        d2 = (uint32_t)((int32_t)(int16_t)(uint16_t)d2 *
                        (int32_t)(int16_t)(uint16_t)d0); /* 0x151606 muls.w */
        d2 <<= 6;                               /* 0x151608 asl.l #$6,d2 */
        d2 = divs_w(d2, 0x0032u);               /* 0x15160A divs.w #$32,d2 */
        d2 = (d2 & 0xFFFF0000u) |
             ((d2 & 0xFFFFu) ^ 0x003Fu);        /* 0x15160E eori.w #$3f,d2 */

        s7 = (int32_t)(int16_t)(uint16_t)d7;
        wr16(m, a0 + (uint32_t)(s7 * 2), (uint16_t)d2); /* 0x151612 */
        wr8(m, a1 + (uint32_t)(s7 * 2), (uint8_t)d0);   /* 0x151616 */

        d5 += d3;                               /* 0x15161A add.l d3,d5 */
        wr32(m, a5 + 0x48CCu, rd32(m, a5 + 0x48CCu) + d5); /* 0x15161C */
        d7 = (d7 & 0xFFFF0000u) | (uint16_t)(d7 + d4); /* 0x151620 add.w d4,d7 */

        s6 = (int32_t)(int16_t)(uint16_t)d6;
        s7 = (int32_t)(int16_t)(uint16_t)d7;
        if ((int16_t)(uint16_t)d4 >= 0) {       /* 0x151622 tst.w d4 */
            if (s7 > s6)                        /* 0x151630 cmp.w d6,d7 */
                break;                          /* 0x151632 ble -> loop else rts */
        } else {
            if (s6 > s7)                        /* 0x151628 cmp.w d7,d6 */
                break;                          /* 0x15162A ble -> loop else rts */
        }
    }

    /* 0x151634 movem.l (a7)+,d0-d7/a1 (mask $02FF) */
    for (unsigned i = 0; i < 8u; i++)
        r->d[i] = rd32(m, frame + i * 4u);
    r->a[1] = rd32(m, frame + 32u);
    r->a[6] = rd32(m, a6);                      /* 0x151638 unlk a6 */
    r->a[0] = a0;                               /* A0 was never saved */
    r->pc = rd32(m, a6 + 4u);                   /* 0x15163A rts pops the PC */
    r->a[7] = a6 + 8u;
    return 0;
}
