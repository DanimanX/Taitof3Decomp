/* ROM 0x0B961A: move the object tracked at A2 by the long velocity at A2+0x14
 * (position A2+4), then run the 0x0B965E collision/offscreen gate and the
 * 0x0A6976 player-box test. When the box test reports a hit (D0.w < 0) while
 * A2+0x10 is exactly 0x8000, request sound 0x2C (0x002F3A); finally hand A2
 * back to the free list through 0x0B94D2.
 *
 *   0B961A  move.l $14(a2),d0 ; 0B961E add.l d0,$4(a2)
 *   0B9622  bsr.w 0B965E ; 0B9626 tst.w d0 ; 0B9628 bne -> 0B9658
 *   0B962A  d0 = w[A2+4] ; 0B962E d1 = w[A2+8] ; 0B9632 d2 = l[A2+0x10]
 *   0B9636  jsr 0x0A6976 ; 0B963C tst.w d0 ; 0B963E bge -> 0B9658
 *   0B9640  cmpi.l #$8000,$10(a2) ; 0B9648 bne -> 0B9658
 *   0B964A  move.w #$2C,-(a7) ; 0B964E jsr 0x002F3A ; 0B9654 lea 2(a7),a7
 *   0B9658  bsr.w 0B94D2 ; 0B965C rts
 *
 * Every callee pops its own return address, so the entry SP only moves for the
 * word argument of 0x002F3A (dropped by the lea) and the final rts. */
#include "ea_auto.h"

/* cmp2.w <pair at addr>,v: true when v lies INSIDE the signed inclusive
 * window [w[addr], w[addr+2]].  (The EA base of these full-format CMP2
 * extension words is the displacement word itself: 0x0B967A + 0x0E =
 * 0x0B9688.) */
static int c2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t x = (int16_t)v;

    return x >= lo && x <= hi;
}

/* ROM 0x0BD516: hitmap probe. D0 = (D0w - w[A5+0x998]) >> 2 and
 * D1 = (D1w - w[A5+0x99A]) >> 1 are bounded by w[A5+0x99C] / w[A5+0x99E]
 * (unsigned; out of range -> D0 = 0); otherwise bit (D0 mod 32) of the
 * 32-bit MSB-first field at the A5+0x994 row table entry for D1 is tested and
 * returned as 0xFFFF / 0, with A0 = that entry's address on the hit path. */
static void s_bd516(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint16_t d0, d1;

    /* 0x0BD516 sub.w $998(a5),d0 ; 0x0BD51A asr.w #$2,d0 ;
     * 0x0BD51C cmp.w $99c(a5),d0 ; 0x0BD520 bcc.b $bd542 */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u));
    d0 = (uint16_t)((int16_t)d0 >> 2);
    r->d[0] = set_word(r->d[0], d0);
    if (d0 >= rd16(m, a5 + 0x099Cu))
        goto L_BD542;

    /* 0x0BD522 sub.w $99a(a5),d1 ; 0x0BD526 asr.w #$1,d1 ;
     * 0x0BD528 cmp.w $99e(a5),d1 ; 0x0BD52C bcc.b $bd542 */
    d1 = (uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au));
    d1 = (uint16_t)((int16_t)d1 >> 1);
    r->d[1] = set_word(r->d[1], d1);
    if (d1 >= rd16(m, a5 + 0x099Eu))
        goto L_BD542;

    /* 0x0BD52E ext.l d0 ; 0x0BD530 movea.l $994(a5),a0 ;
     * 0x0BD534 adda.w (a0,d1.w*2),a0 */
    r->d[0] = (uint32_t)(int32_t)(int16_t)d0;
    r->a[0] = rd32(m, a5 + 0x0994u);
    r->a[0] += (uint32_t)(int32_t)(int16_t)rd16(
        m, r->a[0] + (uint32_t)(int32_t)(int16_t)d1 * 2u);

    /* 0x0BD538 bftst (a0){D0:1}: the offset comes from D0 (hence the ext.l),
     * counted from the MSB of the big-endian field at A0.
     * 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
    {
        int32_t off = (int32_t)r->d[0];
        uint32_t byte = r->a[0] + (uint32_t)(off >> 3);

        r->d[0] = set_word(r->d[0],
                           (rd8(m, byte) & (uint8_t)(0x80u >> (off & 7))) != 0u
                               ? 0xFFFFu : 0x0000u);
    }
    r->a[7] += 4u;                                  /* 0x0BD540 rts */
    return;

L_BD542:
    r->d[0] = set_word(r->d[0], 0u);                 /* 0x0BD542 moveq #$0,d0 */
    r->a[7] += 4u;                                   /* 0x0BD544 rts */
}

/* ROM 0x0BD546: D0/D1 (x/y) solid-cell and box test. Returns 1 when the Z
 * flag is CLEAR at its rts (solid cell, or a 1/2 rectangle hit), 0 when Z is
 * set (free). D0/D1 are restored by the movem.w pair (sign-extended), D2/A1
 * by the movem.l pair; A0 is left at the last table entry examined. */
static int s_bd546(const f3mem_t *m, f3regs_t *r, uint16_t d0w, uint16_t d1w)
{
    uint32_t a0, d0, d1, d2;
    uint16_t count;
    int hit;

    /* 0x0BD546 movem.w d0-d1,-(a7) */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);

    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr.b $bd516 */
    s_bd516(m, r);
    hit = (uint16_t)r->d[0] != 0u;                   /* the callee's Z flag */

    /* 0x0BD54C movem.w (a7)+,d0-d1: MOVEM.W into Dn sign-extends the word */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    if (hit)                                         /* 0x0BD550 bne.b $bd59c */
        return 1;

    /* 0x0BD552 tst.w $41b818 ; 0x0BD558 bmi.b $bd59a */
    if ((int16_t)rd16(m, 0x0041B818u) < 0)
        goto L_BD59A;

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));    /* 0x0BD55E */
    r->a[1] = 0x0041B81Cu;                           /* 0x0BD564 lea */

    for (;;) {
        a0 = rd32(m, r->a[1]);                       /* 0x0BD56A movea.l (a1)+,a0 */
        r->a[1] += 4u;
        r->a[0] = a0;
        if (c2_in(m, a0 + 0x0034u, d0w)) {           /* 0x0BD56C bcs.b $bd57c */
            if (c2_in(m, a0 + 0x003Cu, d1w))         /* 0x0BD574 bcc.b $bd5a6 */
                goto L_BD5A6;
        }
        /* 0x0BD57C tst.l $24(a0) ; 0x0BD580 beq.b $bd592 */
        if (rd32(m, a0 + 0x0024u) != 0u) {
            if (c2_in(m, a0 + 0x0024u, d0w)) {       /* 0x0BD582 bcs */
                if (c2_in(m, a0 + 0x002Cu, d1w))     /* 0x0BD58A bcc */
                    goto L_BD59E;
            }
        }
        count = (uint16_t)d2;                        /* 0x0BD592 dbra d2 */
        d2 = set_word(d2, (uint16_t)(count - 1u));
        if (count == 0u)
            break;
    }
    /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
L_BD59A:
    r->d[0] = 0u;                                    /* 0x0BD59A moveq #$0,d0 */
    r->a[7] += 4u;                                   /* 0x0BD59C rts */
    return 0;

L_BD59E:                                             /* 0x0BD59E */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 2u;                                    /* 0x0BD5A2 moveq #$2,d0 */
    r->a[7] += 4u;                                   /* 0x0BD5A4 rts */
    return 1;

L_BD5A6:                                             /* 0x0BD5A6 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = 1u;                                    /* 0x0BD5AA moveq #$1,d0 */
    r->a[7] += 4u;                                   /* 0x0BD5AC rts */
    return 1;
}

/* ROM 0x0B965E: gate for the object at A2. Returns 0xFFFF in D0.w when the
 * 0x0BD546 probe reports anything (solid cell / box hit) or when the screen-x
 * distance (w[A2+4] - w[A5+0x1BC4]) falls outside the -0x0A..0x14A window at
 * 0x0B9688; 0 otherwise. */
static void s_b965e(const f3mem_t *m, f3regs_t *r)
{
    uint16_t d0;

    /* 0x0B965E move.w $4(a2),d0 ; 0x0B9662 move.w $8(a2),d1 ;
     * 0x0B9666 jsr $bd546.l ; 0x0B966C bne.b $b9682 */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x0004u));
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x0008u));
    push_long(m, r, 0x0B966Cu);
    if (s_bd546(m, r, (uint16_t)r->d[0], (uint16_t)r->d[1]) != 0)
        goto L_B9682;

    /* 0x0B966E move.w $4(a2),d0 ; 0x0B9672 sub.w $1bc4(a5),d0 ;
     * 0x0B9676 cmp2.w $b9688(pc),d0 ; 0x0B967C bcs.b $b9682 */
    d0 = (uint16_t)(rd16(m, r->a[2] + 0x0004u) - rd16(m, r->a[5] + 0x1BC4u));
    r->d[0] = set_word(r->d[0], d0);
    if (!c2_in(m, 0x000B9688u, d0))
        goto L_B9682;

    r->d[0] = set_word(r->d[0], 0u);                 /* 0x0B967E clr.w d0 */
    r->a[7] += 4u;                                   /* 0x0B9680 rts */
    return;

L_B9682:
    r->d[0] = set_word(r->d[0], 0xFFFFu);            /* 0x0B9682 move.w #$ffff,d0 */
    r->a[7] += 4u;                                   /* 0x0B9686 rts */
}

int Ea_0B961A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d0;

    /* 0x0B961A move.l $14(a2),d0 ; 0x0B961E add.l d0,$4(a2) */
    d0 = rd32(m, r->a[2] + 0x0014u);
    wr32(m, r->a[2] + 0x0004u, rd32(m, r->a[2] + 0x0004u) + d0);
    r->d[0] = d0;

    /* 0x0B9622 bsr.w $b965e ; 0x0B9626 tst.w d0 ; 0x0B9628 bne.b $b9658 */
    push_long(m, r, 0x0B9626u);
    s_b965e(m, r);
    if ((uint16_t)r->d[0] != 0u)
        goto L_B9658;

    /* 0x0B962A move.w $4(a2),d0 ; 0x0B962E move.w $8(a2),d1 ;
     * 0x0B9632 move.l $10(a2),d2 ; 0x0B9636 jsr $a6976.l */
    r->d[0] = set_word(r->d[0], rd16(m, r->a[2] + 0x0004u));
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 0x0008u));
    r->d[2] = rd32(m, r->a[2] + 0x0010u);
    push_long(m, r, 0x0B963Cu);
    Ea_0A6976(m, r);

    /* 0x0B963C tst.w d0 ; 0x0B963E bge.b $b9658 */
    if ((int16_t)r->d[0] >= 0)
        goto L_B9658;

    /* 0x0B9640 cmpi.l #$8000,$10(a2) ; 0x0B9648 bne.b $b9658 */
    if (rd32(m, r->a[2] + 0x0010u) != 0x00008000u)
        goto L_B9658;

    /* 0x0B964A move.w #$2c,-(a7) ; 0x0B964E jsr $2f3a.l ;
     * 0x0B9654 lea.l $2(a7),a7 */
    push_word(m, r, 0x002Cu);
    push_long(m, r, 0x0B9654u);
    Ea_002F3A(m, r);
    r->a[7] += 2u;

L_B9658:
    /* 0x0B9658 bsr.w $b94d2 ; 0x0B965C rts */
    push_long(m, r, 0x0B965Cu);
    Ea_0B94D2(m, r);
    r->a[7] += 4u;
    return 0;
}
