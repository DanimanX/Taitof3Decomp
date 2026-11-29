/* ROM 0x0045B2: pick a cursor/selection result for the object at A4.  Take the
 * word at A4+0x46 and the word at A4+0x4A (incremented), run the map lookup
 * 0x0BD546 and fold its signed result:
 *
 *   0045B2  d0 = w($46,A4) ; d1 = w($4A,A4)+1
 *   0045BC  jsr $bd546.l
 *   0045C2  blt  -> D0 = 0xFFFF
 *   0045C6  beq  -> D0 = 0
 *   0045CA  cmpi.w #2,D0 ; beq/bra -> rts     (GT: keep 1 or 2)
 *   0045E0  rts
 */
#include "ea_auto.h"

/* CMP2.W Rn,(ea): C is set exactly when Rn is below the lower bound word. */
static int below_word(uint16_t v, uint16_t lo)
{
    return (int16_t)v < (int16_t)lo;
}

/* 0x0BD516: convert (D0.w, D1.w) into a grid probe.  D0 = (D0 - w(A5+0x998))
 * >> 2 must stay below w(A5+0x99C), D1 = (D1 - w(A5+0x99A)) >> 1 below
 * w(A5+0x99E); outside either range it returns 0 (Z set).  Inside, it indexes
 * the word map at long(A5+0x994) by D1*2, adds that signed word to the base and
 * returns 0xFFFF when the map bit {0:1} of that byte (bit 7) is set, else 0.
 * Return value: 1 when the final word is zero (Z set), 0 when it is non-zero. */
static int s_bd516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)));
    uint32_t d1, a0;
    uint16_t w;

    d0 = set_word(d0, (uint16_t)((int16_t)(uint16_t)d0 >> 2)); /* 0x0BD51A asr.w #2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu)) {       /* 0x0BD51C cmp.w ; bcc */
        r->d[0] = 0u;                                  /* 0x0BD542 moveq #$0,d0 */
        r->a[7] += 4u;                                 /* 0x0BD544 rts */
        return 1;
    }

    d1 = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)));
    d1 = set_word(d1, (uint16_t)((int16_t)(uint16_t)d1 >> 1)); /* 0x0BD526 asr.w #1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu)) {       /* 0x0BD528 cmp.w ; bcc */
        r->d[0] = 0u;
        r->a[7] += 4u;                                 /* 0x0BD542/0x0BD544 rts */
        return 1;
    }

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                        /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += (uint32_t)((int32_t)(int16_t)(uint16_t)d1 * 2); /* 0x0BD534 adda.w (a0,d1.w*2) */
    /* 0x0BD538 bftst (a0){0:1}: bit 0 of the field counts from the MSB of the
     * byte, i.e. bit 7 -> mask 0x80. Z=1 when the bit is clear. */
    w = (uint16_t)(int16_t)(int8_t)(((rd8(m, a0) & 0x80u) != 0u) ? 0xFF : 0x00); /* sne.b + ext.w */

    r->d[0] = (d0 & 0xFFFF0000u) | w;                  /* 0x0BD53C/0x0BD53E */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x0BD540 rts */
    return (uint16_t)w == 0u;                          /* Z from 0x0BD53E */
}

/* 0x0BD546: probe the grid for (D0.w, D1.w).  When 0x0BD516 says the point is
 * off the map (or hits a set map bit) this returns the caller's D0 untouched
 * with the sign flag set (0x0BD550 bne -> rts).  Otherwise walk the D2 = word
 * list at 0x41B81C of records (A0): the outer box +0x34/+0x36 (X) with
 * +0x3C/+0x3E (Y) selects result 1, and when the long at +0x24 is non-zero the
 * inner box +0x24/+0x26 (X) with +0x2C/+0x2E (Y) selects result 2. No match in
 * any record gives 0.
 * Returns -1 for the sign-flag path, else 0, 1 or 2. */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d2, a1, a0;
    uint16_t d0w, d1w;
    int z;

    r->a[7] = sp - 4u;                                 /* 0x0BD546 movem.w d0-d1,-(a7) */
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);
    push_long(m, r, 0x0BD54Cu);                        /* 0x0BD54A bsr.b $bd516 */
    z = s_bd516(m, r);

    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[7] + 0u); /* 0x0BD54C movem.w (a7)+ */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    if (!z) {                                          /* 0x0BD550 bne.b $bd59c */
        r->a[7] += 4u;                                 /* 0x0BD59C rts */
        return -1;
    }

    if ((int16_t)rd16(m, 0x41B818u) < 0) {             /* 0x0BD552 tst.w / bmi */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->a[7] += 4u;
        return 0;
    }

    r->a[7] -= 8u;                                     /* 0x0BD55A movem.l d2/a1,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x41B818u));        /* 0x0BD55E move.w $41b818.l,d2 */
    r->d[2] = d2;
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        r->a[0] = a0;
        r->a[1] = a1;
        d0w = (uint16_t)r->d[0];
        d1w = (uint16_t)r->d[1];

        if (!below_word(d0w, rd16(m, a0 + 0x34u))) {   /* 0x0BD56C cmp2.w ; bcs */
            if (!below_word(d1w, rd16(m, a0 + 0x3Cu))) /* 0x0BD574 cmp2.w ; bcc */
                goto ret1;
        }
        if (rd32(m, a0 + 0x24u) == 0u)                 /* 0x0BD57C tst.l $24(a0) ; beq */
            goto next;
        if (below_word(d0w, rd16(m, a0 + 0x24u)))      /* 0x0BD582 cmp2.w ; bcs */
            goto next;
        if (!below_word(d1w, rd16(m, a0 + 0x2Cu)))     /* 0x0BD58A cmp2.w ; bcc */
            goto ret2;
    next:
        /* 0x0BD592 dbra d2,$bd56a */
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
        r->d[2] = d2;
        if ((uint16_t)d2 == 0xFFFFu)
            break;
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 0u;                                      /* 0x0BD59A moveq #$0,d0 */
    r->a[7] += 4u;                                     /* 0x0BD59C rts */
    return 0;

ret1:
    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD5A6 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 1u;                                      /* 0x0BD5AA moveq #$1,d0 */
    r->a[7] += 4u;                                     /* 0x0BD5AC rts */
    return 1;

ret2:
    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD59E movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 2u;                                      /* 0x0BD5A2 moveq #$2,d0 */
    r->a[7] += 4u;                                     /* 0x0BD5A4 rts */
    return 2;
}

int Ea_0045B2(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    int res;
    uint16_t w;

    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x0045B2 move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x0045B6 move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + 1u)); /* 0x0045BA addq.w #1,d1 */

    push_long(m, r, 0x0045C2u);                        /* 0x0045BC jsr $bd546.l */
    res = s_bd546(m, r);

    w = (uint16_t)r->d[0];
    if (res < 0) {                                     /* 0x0045C2 blt.w $45d6 */
        r->d[0] = set_word(r->d[0], 0xFFFFu);          /* 0x0045D6 move.w #$ffff,d0 */
    } else if (res == 0) {                             /* 0x0045C6 beq.w $45dc */
        r->d[0] = set_word(r->d[0], 0u);               /* 0x0045DC move.w #$0,d0 */
    } else if (w == 2u) {                              /* 0x0045CA cmpi.w #2,d0 ; beq */
        /* 0x0045D4 bra -> rts: keep 2 */
    } else {
        /* 0x0045D0 bra -> rts: keep 1 */
    }

    r->a[7] += 4u;                                     /* 0x0045E0 rts */
    return 0;
}
