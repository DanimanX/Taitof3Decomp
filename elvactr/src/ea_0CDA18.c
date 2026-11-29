/* ROM 0x0CDA18: run one step of the elevator-car object at A4: 0x0CDE96
 * snapshots the car state at A4+4, dispatches it through the three-way walker
 * 0x0CE028, then runs the car/tile collision and spawner 0x0CD892 and stores
 * the saved state in A4+0x4A, after which the object re-arms at 0x0CDA24.
 *
 *   0CDA18  bsr.w $cde96 ; move.l #$cda24,(a4) ; rts
 *
 * The callee graph below is inlined as static helpers, in ROM call order.
 * Helpers do not pop a return address (they are C calls); every real 68k
 * call pushes the next-instruction address and the translated callee pops it.
 */
#include "ea_auto.h"

/* CMP2.W: C is set when the value is outside [lo,hi]; when lo > hi the
 * range is reversed (same rule as the verified 0x0CE834 draft). */
static int h_cmp2_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* ---- 0x0BD642: walk the A5+0x988 tile table downwards from the cell
 * (D0.w,D1.w) and return the record in A0, its word tag in D0; out of grid
 * gives D0 = 0x7FFF and A0 = 0x0BD5AE.  D2 is save/restored by the ROM. */
static void h_BD642(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    int16_t x, y;
    uint32_t a0;
    uint16_t tag;

    /* 0x0BD644 sub.w $998(a5),d0 ; 0x0BD648 asr.w #2,d0 ; 0x0BD64A cmp.w */
    x = (int16_t)((int16_t)(uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x0998u)) >> 2);
    if ((uint16_t)x >= rd16(m, a5 + 0x099Cu))
        goto miss;                                  /* 0x0BD64E bcc.b $bd67c */
    /* 0x0BD650 sub.w $99a(a5),d2 ; 0x0BD656 asr.w #1,d2 ; 0x0BD658 cmp.w */
    y = (int16_t)((int16_t)(uint16_t)((uint16_t)r->d[1] - rd16(m, a5 + 0x099Au)) >> 1);
    if ((uint16_t)y >= rd16(m, a5 + 0x099Eu))
        goto miss;

    /* 0x0BD65E movea.l $988(a5),a0 ;
     * 0x0BD662 move.w (a0,d0.w*2),d0 ; 0x0BD666 neg.w d0 ;
     * 0x0BD668 adda.w -$2(a0,d0.w),a0 */
    a0 = rd32(m, a5 + 0x0988u);
    {
        int16_t off = (int16_t)rd16(m, a0 + (uint32_t)(int32_t)x * 2u);
        off = (int16_t)(-off);
        a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0 - 2u + (uint32_t)(int32_t)off);
    }

    /* 0x0BD66C subq.w #$4,a0 ; 0x0BD66E addq.w #$4,a0 ; 0x0BD670 cmp.w
     * (a0),d1 ; 0x0BD672 bgt.b $bd66e: the subq/addq pair cancels and the
     * first compare is at a0. */
    while ((int16_t)r->d[1] > (int16_t)rd16(m, a0))
        a0 += 4u;

    /* 0x0BD674 move.w (a0)+,d0 ; 0x0BD676 adda.w (a0),a0 */
    tag = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);
    r->d[0] = set_word(r->d[0], tag);
    r->a[0] = a0;
    return;

miss:
    /* 0x0BD67C move.w #$7fff,d0 ; 0x0BD680 movea.l #$bd5ae,a0 */
    r->d[0] = set_word(r->d[0], 0x7FFFu);
    r->a[0] = 0x000BD5AEu;
}

/* ---- 0x0CD73A: four directional tile probes for the elevator car at A4.
 * 0x0CD6EA first expands the A4+0x44 record pointer into the four probe
 * coordinates at A4+0x24/0x2C, 0x34/0x3C.  Each probe is tried at the two
 * neighbouring cells through 0x0BD516 and, when free, resolved through
 * 0x0BD642 into A4+0x24/0x28 (up), 0x34/0x38 (down), 0x26/0x2A (right) and
 * 0x36/0x3A (left). */
static void h_0CD73A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x0CD73A tst.w $4a(a4) ; bne $cd74a */
    if ((int16_t)rd16(m, a4 + 0x4Au) == 0) {
        /* 0x0CD742 tst.w $4(a4) ; beq $cd890 (rts) */
        if ((int16_t)rd16(m, a4 + 0x04u) == 0)
            return;
    }

    /* 0x0CD74A bsr.w $cd6ea */
    push_long(m, r, 0x0CD74Cu);
    Ea_0CD6EA(m, r);

    /* ---- up: A4+0x24 / A4+0x28 (0x0CD74C) ---- */
    if (rd32(m, a4 + 0x24u) != 0u) {
        /* 0x0CD754..0x0CD760 */
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
        push_long(m, r, 0x0CD766u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            /* 0x0CD768 move.w #$ffff,$28(a4) */
            wr16(m, a4 + 0x28u, 0xFFFFu);
        } else {
            /* 0x0CD770 clr.w $28(a4) ; 0x0CD774..0x0CD77E */
            wr16(m, a4 + 0x28u, 0u);
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
            push_long(m, r, 0x0CD784u);
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {
                /* 0x0CD786..0x0CD790 bsr.w $bd642 */
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x24u) - 1u));
                h_BD642(m, r);
                a0 = r->a[0];
                wr16(m, a4 + 0x24u, rd16(m, a0));       /* 0x0CD796 */
                wr16(m, a4 + 0x28u, rd16(m, a0 + 4u));  /* 0x0CD79A */
            }
        }
    }

    /* ---- down: A4+0x34 / A4+0x38 (0x0CD7A0) ---- */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x3Cu) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
    push_long(m, r, 0x0CD7B2u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x38u, 0xFFFFu);                   /* 0x0CD7B4 */
    } else {
        wr16(m, a4 + 0x38u, 0u);                        /* 0x0CD7BC */
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
        push_long(m, r, 0x0CD7D0u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x34u) - 1u));
            h_BD642(m, r);
            a0 = r->a[0];
            wr16(m, a4 + 0x34u, rd16(m, a0));           /* 0x0CD7E2 */
            wr16(m, a4 + 0x38u, rd16(m, a0 + 4u));      /* 0x0CD7E6 */
        }
    }

    /* ---- right: A4+0x26 / A4+0x2A (0x0CD7EC) ---- */
    if (rd32(m, a4 + 0x24u) != 0u) {
        r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x2Cu) - 1u));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
        push_long(m, r, 0x0CD806u);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] != 0u) {
            wr16(m, a4 + 0x2Au, 0xFFFFu);               /* 0x0CD808 */
        } else {
            wr16(m, a4 + 0x2Au, 0u);                    /* 0x0CD810 */
            r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
            r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
            push_long(m, r, 0x0CD824u);
            Ea_0BD516(m, r);
            if ((uint16_t)r->d[0] != 0u) {
                r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x2Cu));
                r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x26u) + 1u));
                h_BD642(m, r);
                a0 = r->a[0];
                wr16(m, a4 + 0x26u, rd16(m, a0 + 2u));  /* 0x0CD836 */
                wr16(m, a4 + 0x2Au, rd16(m, a0 + 6u));  /* 0x0CD83C */
            }
        }
    }

    /* ---- left: A4+0x36 / A4+0x3A (0x0CD842) ---- */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x3Cu) - 1u));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
    push_long(m, r, 0x0CD854u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x3Au, 0xFFFFu);                   /* 0x0CD856 */
        return;                                         /* 0x0CD85C bra $cd890 */
    }
    wr16(m, a4 + 0x3Au, 0u);                            /* 0x0CD85E */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
    push_long(m, r, 0x0CD872u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x3Cu));
        r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x36u) + 1u));
        h_BD642(m, r);
        a0 = r->a[0];
        wr16(m, a4 + 0x36u, rd16(m, a0 + 2u));          /* 0x0CD884 */
        wr16(m, a4 + 0x3Au, rd16(m, a0 + 6u));          /* 0x0CD88A */
    }
}

/* ---- 0x0CD892: screen-range test, two spawn-ring pushes and the car
 * collision step.  The A4+0x44 pointer names a record whose +4 words are
 * used as ring dimensions and whose -4/-8/-6 fields gate and offset the
 * second (particle) spawn. */
static void h_0CD892(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1, ptr;
    uint32_t d0, d1;
    uint32_t d2;
    uint16_t d3w;

    /* 0x0CD892 bsr.w $cd73a */
    h_0CD73A(m, r);

    /* 0x0CD896..0x0CD8A2 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x0Cu) - rd16(m, a5 + 0x1BC4u)));
    d1 = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BC6u)));
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x0CD8A6 cmpi.w #$140,d0 ; 0x0CD8AA bge.w $cd952 */
    if ((int16_t)(uint16_t)d0 >= 0x140)
        return;
    /* 0x0CD8AE cmpi.w #$e8,d1 ; 0x0CD8B2 bge.w $cd952 */
    if ((int16_t)(uint16_t)d1 >= 0xE8)
        return;

    /* 0x0CD8B6 movea.l ([$44,a4],$4),a1 : memory-indirect through the
     * A4+0x44 pointer, outer displacement +4; A1 = the long stored there. */
    ptr = rd32(m, a4 + 0x44u);
    a1 = rd32(m, ptr + 4u);
    r->a[1] = a1;

    /* 0x0CD8BE..0x0CD8C8 */
    d2 = (uint16_t)(((uint16_t)rd16(m, a1 + 2u) + 1u) << 4);
    d2 = (uint16_t)(d2 + (uint16_t)d0);
    if ((int16_t)(uint16_t)d2 <= 0)
        return;                                     /* 0x0CD8C8 ble.w $cd952 */

    /* 0x0CD8CC..0x0CD8D4 */
    d2 = (uint16_t)(((uint16_t)rd16(m, a1) + 1u) << 4);
    d2 = (uint16_t)(d2 + (uint16_t)d1);
    if ((int16_t)(uint16_t)d2 <= 0)
        return;                                     /* 0x0CD8D4 ble.b $cd952 */

    /* ---- first ring push (0x0CD8D6) ---- */
    if (rd16(m, a5 + 0x1CFAu) != 0u) {
        a0 = rd32(m, a5 + 0x1D14u);
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8E0 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8E4 */
        a0 -= 2u; wr16(m, a0, rd16(m, a4 + 0x4Cu));   /* 0x0CD8E8 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);          /* 0x0CD8EC */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);          /* 0x0CD8EE */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8F0 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD8F4 */
        a0 -= 4u; wr32(m, a0, a1);                    /* 0x0CD8F8 move.l a1,-(a0) */
        wr16(m, a5 + 0x1CFAu, (uint16_t)(rd16(m, a5 + 0x1CFAu) - 1u));
        wr32(m, a5 + 0x1D14u, a0);                    /* 0x0CD8FE */
        r->a[0] = a0;                                 /* A0 stays at the ring slot */
    }

    /* 0x0CD902 move.l ([$44,a4],$fffc),d2 */
    ptr = rd32(m, a4 + 0x44u);
    d2 = rd32(m, ptr - 4u);
    r->d[2] = d2;
    if ((int16_t)d2 <= 0)
        return;                                     /* 0x0CD90A ble.b $cd952 */

    /* 0x0CD90C add.w ([$44,a4],$fff8),d0 ;
     * 0x0CD914 add.w ([$44,a4],$fffa),d1 */
    d0 = (d0 & 0xFFFF0000u) | (uint16_t)((uint16_t)d0 + rd16(m, ptr - 8u));
    d1 = (d1 & 0xFFFF0000u) | (uint16_t)((uint16_t)d1 + rd16(m, ptr - 6u));
    r->d[0] = d0;
    r->d[1] = d1;

    /* 0x0CD91C move.w -$6104(a5),d3 ;
     * 0x0CD920 move.w $cd954(pc,d3.w),d3 (PC = extension word 0x0CD922,
     * disp 0x32, index scale 2) */
    d3w = rd16(m, 0x0CD954u + (uint32_t)(int32_t)(int16_t)rd16(m, a5 - 0x6104u) * 2u);
    r->d[3] = set_word(r->d[3], d3w);

    /* ---- second ring push (0x0CD928) ---- */
    if (rd16(m, a5 + 0x1CF2u) != 0u) {
        a0 = rd32(m, a5 + 0x1D04u);
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD932 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD936 */
        a0 -= 2u; wr16(m, a0, d3w);                   /* 0x0CD93A */
        a0 -= 2u; wr16(m, a0, (uint16_t)d1);          /* 0x0CD93C */
        a0 -= 2u; wr16(m, a0, (uint16_t)d0);          /* 0x0CD93E */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD940 */
        a0 -= 2u; wr16(m, a0, 0u);                    /* 0x0CD944 */
        a0 -= 4u; wr32(m, a0, d2);                    /* 0x0CD948 move.l d2,-(a0) */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                    /* 0x0CD94E */
        r->a[0] = a0;                                 /* A0 stays at the ring slot */
    }
}

/* ---- 0x0CEA7A: move the A4+0x10 height by the A4+0x1A velocity, with the
 * two vertical tile probes 0x0BD516 (down 0x3A / up 7) and, on contact, the
 * state reset + snap window 0x0CEAFC..0x0CEB10. */
static void h_0CEA7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    /* 0x0CEA7A tst.w $4(a4) ; beq.w $ceadc */
    if ((int16_t)rd16(m, a4 + 0x04u) == 0)
        goto reset;

    /* 0x0CEA82..0x0CEA8E */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x22u) + rd16(m, a4 + 0x1Eu)));
    wr16(m, a4 + 0x22u, 0u);
    wr16(m, a4 + 0x1Au, (uint16_t)d0);
    if ((int16_t)(uint16_t)d0 < 0) {
        /* 0x0CEAAE moveq #$7,d1 ; 0x0CEAB0..0x0CEAB8 */
        r->d[1] = 7u;
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
        r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a4 + 0x10u)));
        push_long(m, r, 0x0CEABEu);
        Ea_0BD516(m, r);
        if ((uint16_t)r->d[0] == 0u)
            goto check;                             /* 0x0CEABE beq $ceac8 */
        wr16(m, a4 + 0x0Au, 0x0001u);               /* 0x0CEAC0 */
        goto reset;
    }

    /* 0x0CEA94 moveq #$3a,d1 ; 0x0CEA96..0x0CEA9E */
    r->d[1] = 0x3Au;
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0Cu));
    r->d[1] = set_word(r->d[1], (uint16_t)(r->d[1] + rd16(m, a4 + 0x10u)));
    push_long(m, r, 0x0CEAA4u);
    Ea_0BD516(m, r);
    if ((uint16_t)r->d[0] != 0u) {
        wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEAA6 */
        goto reset;                                 /* 0x0CEAAC bra $ceadc */
    }

check:
    /* 0x0CEAC8 move.w $10(a4),d0 ; 0x0CEACC cmp.w $16(a4),d0 ;
     * 0x0CEAD0 beq.b $ceadc */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x10u));
    if ((uint16_t)d0 == rd16(m, a4 + 0x16u))
        goto reset;
    /* 0x0CEAD2 move.w $1a(a4),d0 ; 0x0CEAD6 add.w d0,$10(a4) */
    d0 = set_word(r->d[0], rd16(m, a4 + 0x1Au));
    wr16(m, a4 + 0x10u, (uint16_t)(rd16(m, a4 + 0x10u) + (uint16_t)d0));
    return;                                         /* 0x0CEADA rts */

reset:
    /* 0x0CEADC..0x0CEAE8 */
    wr16(m, a4 + 0x1Eu, 0u);
    wr16(m, a4 + 0x1Au, 0u);
    wr16(m, a4 + 0x04u, 0u);
    wr16(m, a4 + 0x06u, 0x0080u);

    /* 0x0CEAEE move.w $10(a4),d0 ; 0x0CEAF2 sub.w $1bca(a5),d0 ;
     * 0x0CEAF6 cmp2.w [$ceb12,$ceb14],d0 ; 0x0CEAFC bcc.b $ceb10 */
    d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
    if (!h_cmp2_out((int16_t)(uint16_t)d0, (int16_t)0xFFFF, 0))
        return;                                     /* 0x0CEB10 rts */

    /* 0x0CEAFE move.w #$1,$a(a4) ; 0x0CEB04 cmp.w $ceb14(pc),d0 (0) ;
     * 0x0CEB08 blt.b $ceb10 */
    wr16(m, a4 + 0x0Au, 0x0001u);
    if ((int16_t)(uint16_t)d0 < 0)
        return;
    wr16(m, a4 + 0x0Au, 0xFFFFu);                   /* 0x0CEB0A */
}

/* ---- 0x0CED60: the state-machine variant used by the 0x68/0x70 dispatch
 * slots.  D0 = record pointer; A0 is the caller's floor object, A4 the car.
 * It fences A4+0x10 against the record limits (A1) and (A1+2) and rejoins the
 * shared 0x0CEC4E tail. */
static void h_0CED60(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0 = r->a[0];
    uint32_t a1 = r->d[0];                          /* 0x0CED60 movea.l d0,a1 */
    uint32_t d0;

    r->a[1] = a1;
    r->d[2] = set_word(r->d[2], rd16(m, a0 + 0x04u)); /* 0x0CED62 */

    /* 0x0CED66 tst.w $a(a4) ; 0x0CED6A bpl.b $ced8a */
    if ((int16_t)rd16(m, a4 + 0x0Au) < 0) {
        /* 0x0CED6C..0x0CED7C */
        wr16(m, a4 + 0x0Au, 0xFFFFu);
        d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)d0 > (int16_t)rd16(m, a1))
            goto tail;
        wr16(m, a4 + 0x0Au, 0x0001u);               /* 0x0CED80 */
    } else {
        /* 0x0CED8A..0x0CED9C */
        wr16(m, a4 + 0x0Au, 0x0001u);
        d0 = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x10u) - rd16(m, a5 + 0x1BCAu)));
        if ((int16_t)(uint16_t)d0 < (int16_t)rd16(m, a1 + 2u))
            goto tail;
        wr16(m, a4 + 0x0Au, 0xFFFFu);               /* 0x0CEDA0 */
    }

tail:
    /* 0x0CEDA6 bra $cec4e */
    push_long(m, r, 0x0CEC5Cu);
    Ea_0CEC4E(m, r);
}

/* ---- 0x0CEBD8: the zero-state handler.  Count A4+6 down; when it expires
 * call the floor-contact handler 0x0CEDF6 unless A4 is one of the two floor
 * objects (A5-0x842 / A5+0x9A), in which case 0x0CEC04 picks one of the
 * translated "arrive at floor" steps from their flags. */
static void h_0CEBD8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, a1;
    uint32_t g0, g1;
    uint32_t d1, target;

    /* 0x0CEBD8 subq.w #$1,$6(a4) ; 0x0CEBDC bgt.b $cec02 (rts) */
    wr16(m, a4 + 0x06u, (uint16_t)(rd16(m, a4 + 0x06u) - 1u));
    if ((int16_t)rd16(m, a4 + 0x06u) > 0)
        return;

    /* 0x0CEBDE lea -$842(a5),a0 ; 0x0CEBE2 lea $9a(a5),a1 */
    g0 = a5 - 0x842u;
    g1 = a5 + 0x9Au;
    r->a[0] = g0;
    r->a[1] = g1;

    /* 0x0CEBE6 cmpa.l $42(a0),a4 ; beq $cec04 ;
     * 0x0CEBEC cmpa.l $42(a1),a4 ; beq $cec04 */
    if (a4 != rd32(m, g0 + 0x42u) && a4 != rd32(m, g1 + 0x42u)) {
        /* 0x0CEBF2 move.w $a(a4),-(a7) ; 0x0CEBF6 move.w #$ffff,-(a7) ;
         * 0x0CEBFA movea.l a4,a0 ; 0x0CEBFC bsr.w $cedf6 ;
         * 0x0CEC00 addq.w #$4,a7 */
        push_word(m, r, rd16(m, a4 + 0x0Au));
        push_word(m, r, 0xFFFFu);
        r->a[0] = a4;
        push_long(m, r, 0x0CEC00u);
        Ea_0CEDF6(m, r);
        r->a[7] += 4u;
        return;
    }

    /* ---- 0x0CEC04: flag-select the floor step ---- */
    r->d[2] = 0xFFFFFFFFu;                          /* 0x0CEC04 moveq #$ff,d2 */
    d1 = 0u;                                        /* 0x0CEC06 moveq #0,d1 */
    r->d[1] = d1;

    /* 0x0CEC08 tst.w $2(a1) ; bpl.b $cec24 */
    if ((int16_t)rd16(m, g1 + 0x02u) < 0) {
        /* 0x0CEC0E cmpa.l $42(a1),a4 ; seq.b d0 ;
         * 0x0CEC14 andi.w #$40,d0 ; 0x0CEC18 or.w d0,d1 */
        if (a4 == rd32(m, g1 + 0x42u))
            d1 |= 0x40u;
        /* 0x0CEC1A move.w $46(a1),d0 ; andi.w #$10,d0 ; or.w d0,d1 */
        d1 |= rd16(m, g1 + 0x46u) & 0x10u;
    }
    /* 0x0CEC24 tst.w $2(a0) ; bpl.b $cec40 */
    if ((int16_t)rd16(m, g0 + 0x02u) < 0) {
        if (a4 == rd32(m, g0 + 0x42u))
            d1 |= 0x20u;
        d1 |= rd16(m, g0 + 0x46u) & 0x08u;
    }
    r->d[1] = set_word(r->d[1], (uint16_t)d1);

    /* 0x0CEC40 move.l #$cec5e,d0 ; 0x0CEC46 add.l d1,d0 ;
     * 0x0CEC48 jmp ([$4,d0.l]) : target = long at (0x0CEC5E+d1+4). */
    target = rd32(m, 0x0CEC5Eu + d1 + 4u);
    r->d[0] = 0x0CEC5Eu + d1;

    a0 = g0;
    a1 = g1;
    switch (target) {
    case 0x000CEC4Eu:                               /* 0x0CEC4E */
        r->d[2] = 0xFFFFFFFFu;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CEC4E(m, r);
        break;
    case 0x000CECE0u:                               /* 0x0CECE0 */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CECE0(m, r);
        break;
    case 0x000CECDEu:                               /* 0x0CECDE movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CECE0(m, r);
        break;
    case 0x000CEDACu:                               /* 0x0CEDAC */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CEDAC(m, r);
        break;
    case 0x000CEDAAu:                               /* 0x0CEDAA movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        Ea_0CEDAC(m, r);
        break;
    case 0x000CED60u:                               /* 0x0CED60 */
        r->a[0] = a0;
        push_long(m, r, 0x0CEC5Cu);
        h_0CED60(m, r);
        break;
    case 0x000CED5Eu:                               /* 0x0CED5E movea.l a1,a0 */
        r->a[0] = a1;
        push_long(m, r, 0x0CEC5Cu);
        h_0CED60(m, r);
        break;
    default:
        break;
    }
}

/* ---- 0x0CEA66: positive-state walker: floor guard then the vertical
 * step. */
static void h_0CEA66(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0CEA66 bsr.w $ce834 */
    push_long(m, r, 0x0CEA6Au);
    Ea_0CE834(m, r);
    /* 0x0CEA6A bsr.w $cea7a */
    h_0CEA7A(m, r);
}

/* ---- 0x0CE028: three-way state dispatcher on A4+4 (zero / negative /
 * positive). */
static void h_0CE028(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t st = rd16(m, a4 + 0x04u);

    if (st == 0u) {                                 /* 0x0CE02C beq.w $cebd8 */
        h_0CEBD8(m, r);
    } else if ((int16_t)st < 0) {                   /* 0x0CE030 bmi.w $cea7a */
        h_0CEA7A(m, r);
    } else {                                        /* 0x0CE034 bra.w $cea66 */
        h_0CEA66(m, r);
    }
}

/* ---- 0x0CDE96: save A4+4, run the state walker and the collision step,
 * then restore the saved state into A4+0x4A and re-arm A4 at 0x0CDEAE. */
static void h_0CDE96(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0CDE96 move.w $4(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x04u));
    /* 0x0CDE9A bsr.w $ce028 */
    h_0CE028(m, r);
    /* 0x0CDE9E bsr.w $cd892 */
    h_0CD892(m, r);
    /* 0x0CDEA2 move.w (a7)+,$4a(a4) */
    wr16(m, a4 + 0x4Au, rd16(m, r->a[7]));
    r->a[7] += 2u;
    /* 0x0CDEA6 move.l #$cdeae,(a4) */
    wr32(m, a4, 0x000CDEAEu);
}

int Ea_0CDA18(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = r->a[4];

    /* 0x0CDA18 bsr.w $cde96 */
    h_0CDE96(m, r);

    /* 0x0CDA1C move.l #$cda24,(a4) ; 0x0CDA22 rts */
    wr32(m, a4, 0x000CDA24u);
    r->a[7] = sp + 4u;
    return 0;
}
