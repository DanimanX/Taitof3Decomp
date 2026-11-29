/* ROM 0x0C231E: when the object's A4+0x80 flag is set, probe four points
 * around its centre (A4+0xE6/+0xE8 halved plus A4+0xA0, and A4+0xEA plus
 * A4+0xA4, offset down by 0, +6, -4 and +0xC) with the collision probe
 * 0x0BD546. A probe that answers 1 mirrors A4+0x1E into the object's +0x22
 * word, doubled and negated. */
#include "ea_auto.h"

/* Capture: elvactr/work/recipes/0C231E.env - A4 alternates over six synthetic
 * records; the last two separate the {D0:1} bit offset / row-word lookup from a
 * simpler (wrong) test, so this routine's helper is really exercised. */

/* 0x0BD516: hitmap probe at (D0.w, D1.w). D0 = (D0w - w[A5+0x998]) >> 2 and
 * D1 = (D1w - w[A5+0x99A]) >> 1 are bounded by w[A5+0x99C] / w[A5+0x99E]
 * (unsigned; out of range -> 0); otherwise the A5+0x994 row table is indexed
 * with D1, the row word is added to the base, and bit D0 (D0 counted from the
 * MSB of the byte at that address, running on into the next bytes) is the
 * answer: 0xFFFF when set, 0 when clear. */
static int s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0;
    uint8_t b;

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2));  /* 0x0BD51A asr.w #$2 */
    r->d[0] = d0;
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) goto l_542;      /* 0x0BD51C cmp.w ; bcc */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1));  /* 0x0BD526 asr.w #$1 */
    r->d[1] = d1;
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) goto l_542;      /* 0x0BD528 cmp.w ; bcc */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;              /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                                 /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)(int32_t)(int16_t)rd16(                      /* 0x0BD534 adda.w (a0,d1.w*2),a0 */
        m, a0 + (uint32_t)(int32_t)(int16_t)(uint16_t)d1 * 2u);
    r->a[0] = a0;                                               /* A0 points at the map row */
    {
        /* 0x0BD538 bftst (a0){D0:1}: the field offset is the D0 register
         * (hence the ext.l at 0x0BD52E), counted from the MSB of the byte at
         * (a0) and running on into the following bytes. */
        int32_t off = (int32_t)(int16_t)(uint16_t)d0;

        b = rd8(m, a0 + (uint32_t)(off >> 3));
        d0 = (d0 & 0xFFFFFF00u) | ((b & (uint8_t)(0x80u >> (off & 7)))
                                        ? 0x000000FFu : 0u);
    }
    d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)(uint8_t)d0);  /* 0x0BD53E ext.w d0 */
    r->d[0] = d0;
    r->a[7] += 4u;                                              /* 0x0BD540 rts */
    return (uint16_t)d0 != 0u;

l_542:
    r->d[0] = 0u;                                               /* 0x0BD542 moveq #$0,d0 */
    r->a[7] += 4u;                                              /* 0x0BD544 rts */
    return 0;
}

/* 0x0BD546: reject the point when it lands on a solid tile, else walk the
 * A5-independent object list (count at 0x41B818, pointers at 0x41B81C) and
 * answer 1 when the point is inside an object's +0x34/+0x3C box, 2 when it is
 * inside its optional +0x24/+0x2C box, 0 otherwise. Returns -1 for the solid
 * tile (D0 keeps the caller's value, as the ROM restores it). */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0, d1, d2;
    uint32_t a0, a1;
    int blocked;

    r->a[7] -= 4u;                                     /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    push_long(m, r, 0x0BD54Cu);                        /* 0x0BD54A bsr.b $bd516 */
    blocked = s_bd516(m, r);
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u); /* 0x0BD54C movem.w (a7)+,d0-d1
                                                        * (MAME sign-extends the words) */
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    if (blocked) {                                     /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;
        return -1;
    }

    if ((int16_t)rd16(m, 0x0041B818u) < 0) {           /* 0x0BD552 tst.w ; bmi.b */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                     /* 0x0BD55A movem.l d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));      /* 0x0BD55E move.w $41b818,d2 */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        /* 0x0BD56C cmp2.w $34(a0),d0 ; 0x0BD572 bcs.b ; 0x0BD574 cmp2.w $3c(a0),d1
         * ; 0x0BD57A bcc.b */
        if ((uint16_t)d0 >= rd16(m, a0 + 0x0034u) &&
            (uint16_t)d0 <= rd16(m, a0 + 0x0036u) &&
            (uint16_t)d1 >= rd16(m, a0 + 0x003Cu) &&
            (uint16_t)d1 <= rd16(m, a0 + 0x003Eu)) {
            r->d[2] = rd32(m, r->a[7] + 0u);           /* 0x0BD5A6 movem.l (a7)+,d2/a1 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[0] = 1u;                              /* 0x0BD5AA moveq #$1,d0 */
            r->a[7] += 4u;                             /* 0x0BD5AC rts */
            return 1;
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b ; 0x0BD582 cmp2.w $24(a0),d0
         * ; 0x0BD588 bcs.b ; 0x0BD58A cmp2.w $2c(a0),d1 ; 0x0BD590 bcc.b */
        if (rd32(m, a0 + 0x0024u) != 0u &&
            (uint16_t)d0 >= rd16(m, a0 + 0x0024u) &&
            (uint16_t)d0 <= rd16(m, a0 + 0x0026u) &&
            (uint16_t)d1 >= rd16(m, a0 + 0x002Cu) &&
            (uint16_t)d1 <= rd16(m, a0 + 0x002Eu)) {
            r->d[2] = rd32(m, r->a[7] + 0u);           /* 0x0BD59E movem.l (a7)+,d2/a1 */
            r->a[1] = rd32(m, r->a[7] + 4u);
            r->a[7] += 8u;
            r->d[0] = 2u;                              /* 0x0BD5A2 moveq #$2,d0 */
            r->a[7] += 4u;                             /* 0x0BD5A4 rts */
            return 2;
        }
        d2 = set_word(d2, (uint16_t)((uint16_t)d2 - 1u)); /* 0x0BD592 dbra d2,$bd56a */
        if ((uint16_t)d2 == 0xFFFFu) break;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                      /* 0x0BD59A moveq #$0,d0 */
    r->a[7] += 4u;                                     /* 0x0BD59C rts */
    return 0;
}

int Ea_0C231E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0, d2, d3;
    int st;

    if (rd16(m, a4 + 0x0080u) == 0u) goto l_8e;        /* 0x0C231E tst.w ; beq.b */

    d2 = set_word(r->d[2], rd16(m, a4 + 0x00E6u));     /* 0x0C2324 move.w $e6(a4),d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x00E8u))); /* 0x0C2328 */
    d2 = set_word(d2, (uint16_t)((int16_t)(uint16_t)d2 >> 1)); /* 0x0C232C asr.w #$1 */
    d3 = set_word(r->d[3], rd16(m, a4 + 0x00EAu));     /* 0x0C232E move.w $ea(a4),d3 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + rd16(m, a4 + 0x00A0u))); /* 0x0C2332 */
    d3 = set_word(d3, (uint16_t)((uint16_t)d3 + rd16(m, a4 + 0x00A4u))); /* 0x0C2336 */
    r->d[2] = d2;
    r->d[3] = d3;

    /* 0x0C233A move.w d3,d1 ; 0x0C233C move.w d2,d0 ; 0x0C233E jsr $bd546.l */
    r->d[1] = set_word(r->d[1], (uint16_t)d3);
    r->d[0] = set_word(r->d[0], (uint16_t)d2);
    push_long(m, r, 0x0C2344u);
    st = s_bd546(m, r);
    d0 = r->d[0];
    if (st <= 0) goto l_34a;                           /* 0x0C2344 ble.b */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* 0x0C2346 subq.w #$1,d0 */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u) goto l_382;                /* 0x0C2348 beq.b */

l_34a:
    /* 0x0C234A..0x0C2356: the same probe at y+6 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)d3 + 6u));
    r->d[0] = set_word(r->d[0], (uint16_t)d2);
    push_long(m, r, 0x0C2356u);
    st = s_bd546(m, r);
    d0 = r->d[0];
    if (st <= 0) goto l_35c;                           /* 0x0C2356 ble.b */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* 0x0C2358 */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u) goto l_382;                /* 0x0C235A beq.b */

l_35c:
    /* 0x0C235C..0x0C2368: the same probe at y-4 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)d3 - 4u));
    r->d[0] = set_word(r->d[0], (uint16_t)d2);
    push_long(m, r, 0x0C2368u);
    st = s_bd546(m, r);
    d0 = r->d[0];
    if (st <= 0) goto l_36e;                           /* 0x0C2368 ble.b */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* 0x0C236A */
    r->d[0] = d0;
    if ((uint16_t)d0 == 0u) goto l_382;                /* 0x0C236C beq.b */

l_36e:
    /* 0x0C236E..0x0C237C: the same probe at y+0xC */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)d3 + 0x000Cu));
    r->d[0] = set_word(r->d[0], (uint16_t)d2);
    push_long(m, r, 0x0C237Cu);
    st = s_bd546(m, r);
    d0 = r->d[0];
    if (st <= 0) goto l_8e;                            /* 0x0C237C ble.b */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - 1u));  /* 0x0C237E */
    r->d[0] = d0;
    if ((uint16_t)d0 != 0u) goto l_8e;                 /* 0x0C2380 bne.b */

l_382:
    /* 0x0C2382 move.w $1e(a0),d0 ; neg.w d0 ; add.w d0,d0 ; move.w d0,$22(a0) */
    d0 = set_word(r->d[0], rd16(m, r->a[0] + 0x001Eu));
    d0 = set_word(d0, (uint16_t)(0u - (uint16_t)d0));
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d0));
    r->d[0] = d0;
    wr16(m, r->a[0] + 0x0022u, (uint16_t)d0);

l_8e:
    r->a[7] += 4u;                                     /* 0x0C238E rts */
    return 0;
}
