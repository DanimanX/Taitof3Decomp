/* ROM 0x0B95A2: one animation step for an object tracked at A2 - add the long
 * velocity at A2+0x14 to the long position at A2+4, then
 *   0x0B965E  busy/offscreen test (A0BD546 collision probe plus a screen-x
 *             window): non-zero means give up;
 *   0x0A6976  player-box hit test against the two player boxes (writes the
 *             hit byte/flag into the box record when it overlaps);
 * A5-0x85E blocks, and A2+0xE < 0 blocks too. When everything passes the
 * sprite queue record at A5+0x1D04 gets an entry (0x0B974C) and the object
 * re-arms its handler to 0x0B95A2 (the 0x0B959A thunk); otherwise it is
 * released onto the A5-0xA6E free list (0x0B94D2). */
#include "ea_auto.h"

/* cmp2.w <pair at addr>,v: v is inside the signed window [word0, word1]. */
static int c2_in(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, addr), hi = (int16_t)rd16(m, addr + 2u);
    int16_t x = (int16_t)v;

    return x >= lo && x <= hi;
}

/* ROM 0x0BD516: tile/hitmap probe. D0 = (D0w - w[A5+0x998]) >> 2 and
 * D1 = (D1w - w[A5+0x99A]) >> 1 are bounded by w[A5+0x99C] / w[A5+0x99E]
 * (unsigned, out of range -> 0); otherwise the bit 7 of the byte the
 * A5+0x994 row table points at for (D1, D0) is returned as 0xFFFF / 0. */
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

    /* 0x0BD538 bftst (a0){D0:1}: the bit offset comes from D0 (why 0x0BD52E
     * does ext.l d0), counted from the MSB of the byte at A0 and running on
     * into the following bytes. 0x0BD53C sne.b d0 ; 0x0BD53E ext.w d0 */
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
    r->a[7] += 4u;                                  /* 0x0BD544 rts */
}

/* ROM 0x0BD546: collision probe, D0/D1 = world-ish x/y. Returns 1 or 2 when
 * the point falls in one of the two boxes of a live entry of the A5+0x41B81C
 * table (w[A5+0x41B818]+1 entries), and sets non-zero flags where the
 * hitmap probe above reported a bit. 0 = free. */
static int s_bd546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0;
    uint32_t d0, d1, d2;
    uint16_t count, d0w, d1w;
    int hit;

    /* 0x0BD546 movem.w d0-d1,-(a7) - word pushes, restored before the test */
    r->a[7] -= 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)r->d[0]);
    wr16(m, r->a[7] + 2u, (uint16_t)r->d[1]);

    push_long(m, r, 0x0BD54Cu);                      /* 0x0BD54A bsr.b $bd516 */
    s_bd516(m, r);
    hit = (uint16_t)r->d[0] != 0u;                   /* the callee's Z flag */

    /* 0x0BD54C movem.w (a7)+,d0-d1: MAME sign-extends the restored words */
    d0 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 0u);
    d1 = (uint32_t)(int32_t)(int16_t)rd16(m, r->a[7] + 2u);
    r->a[7] += 4u;
    r->d[0] = d0;
    r->d[1] = d1;
    if (hit)                                         /* 0x0BD550 bne.b $bd59c */
        return 1;

    if ((int16_t)rd16(m, 0x41B818u) < 0)             /* 0x0BD552 tst.w ; bmi */
        goto L_BD59A;

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] -= 8u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x41B818u));      /* 0x0BD55E */
    r->a[1] = 0x0041B81Cu;                           /* 0x0BD564 */
    d0w = (uint16_t)d0;
    d1w = (uint16_t)d1;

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
    r->d[0] = set_word(r->d[0], 0u);                 /* 0x0BD59A moveq #$0,d0 */
    r->a[7] += 4u;                                   /* 0x0BD59C rts */
    return 0;

L_BD59E:                                             /* 0x0BD59E */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = set_word(r->d[0], 2u);                 /* 0x0BD5A2 moveq #$2,d0 */
    r->a[7] += 4u;                                   /* 0x0BD5A4 rts */
    return 1;

L_BD5A6:                                             /* 0x0BD5A6 */
    r->d[2] = rd32(m, r->a[7] + 0u);
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->d[0] = set_word(r->d[0], 1u);                 /* 0x0BD5AA moveq #$1,d0 */
    r->a[7] += 4u;                                   /* 0x0BD5AC rts */
    return 1;
}

/* ROM 0x0B965E: 0 when the object may step - the collision probe A0BD546
 * reports nothing and the screen-x distance (w[A2+4] - w[A5+0x1BC4]) is
 * inside the -0x0A..0x14A window at 0x0B9688 - and 0xFFFF otherwise. */
static void s_b965e(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2];
    uint16_t d0;

    /* 0x0B965E move.w $4(a2),d0 ; 0x0B9662 move.w $8(a2),d1 ;
     * 0x0B9666 jsr $bd546.l ; 0x0B966C bne.b $b9682 */
    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0004u));
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0008u));
    push_long(m, r, 0x0B966Cu);
    if (s_bd546(m, r) != 0)
        goto L_B9682;

    /* 0x0B966E move.w $4(a2),d0 ; 0x0B9672 sub.w $1bc4(a5),d0 ;
     * 0x0B9676 cmp2.w $b9688(pc),d0 ; 0x0B967C bcs.b $b9682 */
    d0 = (uint16_t)(rd16(m, a2 + 0x0004u) - rd16(m, r->a[5] + 0x1BC4u));
    r->d[0] = set_word(r->d[0], d0);
    if (!c2_in(m, 0x000B9688u, d0))
        goto L_B9682;

    r->d[0] = set_word(r->d[0], 0u);                 /* 0x0B967E clr.w d0 */
    r->a[7] += 4u;                                   /* 0x0B9680 rts */
    return;

L_B9682:
    r->d[0] = set_word(r->d[0], 0xFFFFu);            /* 0x0B9682 move.w #$ffff */
    r->a[7] += 4u;                                   /* 0x0B9686 rts */
}

/* ROM 0x0A69A8: test the point (D0,D1) against the two word windows of the
 * box record A0 (x/y at +0x816/+0x81A, second pair at +0x81E/+0x822, marker
 * bounds at +0x34/+0x3C and +0x24/+0x2C). On a hit it stores the sign of
 * A2+0x14 at A0+0x827, 1 (first window) or -1 (second) at A0+0x826 and D2 at
 * A0+0x5A, and sets D3 = 0xFFFF; no hit leaves D3 = 0. */
static void s_a69a8(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a0 = r->a[0], a2 = r->a[2];
    uint32_t d0;
    uint16_t x = (uint16_t)r->d[0], y = (uint16_t)r->d[1];

    if (c2_in(m, a0 + 0x0816u, x) &&                     /* 0x0A69A8/0x0A69AE */
        c2_in(m, a0 + 0x081Au, y)) {
        /* 0x0A69B8 tst.w $14(a2) ; 0x0A69BC slt.b d0 */
        d0 = set_word(r->d[0], (rd16(m, a2 + 0x0014u) & 0x8000u) ? 0x00FFu : 0x0000u);
        r->d[0] = d0;
        wr8(m, a0 + 0x0827u, (uint8_t)d0);               /* 0x0A69BE */
        wr8(m, a0 + 0x0826u, 0x01u);                     /* 0x0A69C2 */
        wr32(m, a0 + 0x005Au, r->d[2]);                  /* 0x0A69C8 */
        goto L_A69F8;
    }

    if (!c2_in(m, a0 + 0x081Eu, x) ||                    /* 0x0A69CE/0x0A69D4 */
        !c2_in(m, a0 + 0x0822u, y))                      /* 0x0A69D6/0x0A69DC */
        goto L_A69F4;

    d0 = set_word(r->d[0], (rd16(m, a2 + 0x0014u) & 0x8000u) ? 0x00FFu : 0x0000u);
    r->d[0] = d0;
    wr8(m, a0 + 0x0827u, (uint8_t)d0);                   /* 0x0A69E4 */
    wr8(m, a0 + 0x0826u, 0xFFu);                         /* 0x0A69E8 */
    wr32(m, a0 + 0x005Au, r->d[2]);                      /* 0x0A69EE */

L_A69F8:
    r->d[3] = set_word(r->d[3], 0xFFFFu);                /* 0x0A69F8 */
    r->a[7] += 4u;                                       /* 0x0A69FC rts */
    return;

L_A69F4:
    r->d[3] = set_word(r->d[3], 0u);                     /* 0x0A69F4 clr.w d3 */
    r->a[7] += 4u;                                       /* 0x0A69F6 rts */
}

/* ROM 0x0A6976: test both player boxes (A5-0x842 when bit 0 of the byte at
 * A5-0x6105 is set, A5+0x9A when bit 1 is) and return D3 in D0. */
static void s_a6976(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5];
    uint8_t flags;
    uint32_t sp;

    /* 0x0A6976 movem.l d3-d4,-(a7) ; 0x0A697A clr.w d3 */
    sp = r->a[7];
    r->a[7] = sp - 8u;
    wr32(m, sp - 8u, r->d[3]);
    wr32(m, sp - 4u, r->d[4]);
    r->d[3] = set_word(r->d[3], 0u);

    flags = rd8(m, a5 - 0x6105u);
    if ((flags & 0x01u) != 0u) {                         /* 0x0A697C btst.b #0 */
        r->a[0] = a5 - 0x0842u;                          /* 0x0A6984 */
        push_long(m, r, 0x0A698Cu);                      /* 0x0A6988 bsr.w */
        s_a69a8(m, r);
        if ((uint16_t)r->d[3] != 0u)                     /* 0x0A698C/0x0A698E */
            goto L_A69A0;
    }
    if ((flags & 0x02u) == 0u)                           /* 0x0A6990 btst.b #1 */
        goto L_A69A0;
    r->a[0] = a5 + 0x009Au;                              /* 0x0A6998 */
    push_long(m, r, 0x0A69A2u);                          /* 0x0A699C bsr.w */
    s_a69a8(m, r);

L_A69A0:
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[3]);      /* 0x0A69A0 */
    r->d[3] = rd32(m, sp - 8u);                          /* 0x0A69A2 movem.l */
    r->d[4] = rd32(m, sp - 4u);
    r->a[7] = sp;
    r->a[7] += 4u;                                       /* 0x0A69A6 rts */
}

/* ROM 0x0B94D2: clear A2's handler and push A2 onto the A5-0xA6E list. */
static void s_b94d2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2], a5 = r->a[5];

    wr32(m, a2, 0u);                                     /* 0x0B94D2 clr.l (a2) */
    r->a[0] = rd32(m, a5 - 0x0A6Eu);                     /* 0x0B94D4 */
    r->a[0] -= 4u;                                       /* 0x0B94D8 move.l a2,-(a0) */
    wr32(m, r->a[0], a2);
    wr32(m, a5 - 0x0A6Eu, r->a[0]);                      /* 0x0B94DA */
    r->a[7] += 4u;                                       /* 0x0B94DE rts */
}

/* ROM 0x0B974C: queue a 20-byte sprite record (0x40B2E, 0,0, x, y, 0x44,
 * sign, 0) on the A5+0x1D04 list while A5+0x1CF2 has room. */
static void s_b974c(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a5 = r->a[5], a2 = r->a[2];
    uint32_t a0, d0, d2, d4, d5;

    d4 = set_word(r->d[4], rd16(m, a2 + 0x0004u));       /* 0x0B974C */
    d5 = set_word(r->d[5], rd16(m, a2 + 0x0008u));       /* 0x0B9750 */
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 - rd16(m, a5 + 0x1BC4u)));
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 - rd16(m, a5 + 0x1BC6u)));
    d5 = set_word(d5, (uint16_t)((uint16_t)d5 - 8u));    /* 0x0B975C */
    d0 = set_word(r->d[0], 0xFFF8u);                     /* 0x0B975E */
    d2 = r->d[2];
    if ((int16_t)rd16(m, a2 + 0x0014u) < 0) {            /* 0x0B9762 blt */
        d2 = set_word(d2, 0xFFFFu);                      /* 0x0B9772 */
    } else {
        d0 = set_word(d0, (uint16_t)(0u - 0xFFF8u));     /* 0x0B9768 neg.w */
        d4 = set_word(d4, (uint16_t)((uint16_t)d4 - 0x10u)); /* 0x0B976A */
        d2 = set_word(d2, 0u);                           /* 0x0B976E clr.w d2 */
    }
    d4 = set_word(d4, (uint16_t)((uint16_t)d4 + (uint16_t)d0)); /* 0x0B9776 */

    if (rd16(m, a5 + 0x1CF2u) != 0u) {                   /* 0x0B9778 */
        a0 = rd32(m, a5 + 0x1D04u);                      /* 0x0B977E */
        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0B9782 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d2);             /* 0x0B9786 */
        a0 -= 2u; wr16(m, a0, 0x0044u);                  /* 0x0B9788 */
        a0 -= 2u; wr16(m, a0, (uint16_t)d5);             /* 0x0B978C */
        a0 -= 2u; wr16(m, a0, (uint16_t)d4);             /* 0x0B978E */
        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0B9790 */
        a0 -= 2u; wr16(m, a0, 0u);                       /* 0x0B9794 */
        a0 -= 4u; wr32(m, a0, 0x00040B2Eu);              /* 0x0B9798 */
        wr16(m, a5 + 0x1CF2u, (uint16_t)(rd16(m, a5 + 0x1CF2u) - 1u));
        wr32(m, a5 + 0x1D04u, a0);                       /* 0x0B97A2 */
        r->a[0] = a0;
    }
    r->d[0] = d0;
    r->d[2] = d2;
    r->d[4] = d4;
    r->d[5] = d5;
    r->a[7] += 4u;                                       /* 0x0B97A6 rts */
}

int Ea_0B95A2(const f3mem_t *m, f3regs_t *r)
{
    const uint32_t a2 = r->a[2], a5 = r->a[5];
    uint32_t d0;

    d0 = rd32(m, a2 + 0x0014u);                          /* 0x0B95A2 */
    wr32(m, a2 + 0x0004u, rd32(m, a2 + 0x0004u) + d0);   /* 0x0B95A6 */
    r->d[0] = d0;

    push_long(m, r, 0x0B95AEu);                          /* 0x0B95AA bsr.w */
    s_b965e(m, r);
    if ((uint16_t)r->d[0] != 0u)                         /* 0x0B95AE/0x0B95B0 */
        goto L_B95DA;
    if (rd16(m, a5 - 0x085Eu) != 0u)                     /* 0x0B95B2/0x0B95B6 */
        goto L_B95DA;

    r->d[0] = set_word(r->d[0], rd16(m, a2 + 0x0004u));  /* 0x0B95B8 */
    r->d[1] = set_word(r->d[1], rd16(m, a2 + 0x0008u));  /* 0x0B95BC */
    r->d[2] = rd32(m, a2 + 0x0010u);                     /* 0x0B95C0 */
    push_long(m, r, 0x0B95CAu);                          /* 0x0B95C4 jsr */
    s_a6976(m, r);
    if ((int16_t)r->d[0] < 0)                            /* 0x0B95CA/0x0B95CC */
        goto L_B95DA;
    if ((int16_t)rd16(m, a2 + 0x000Eu) < 0)              /* 0x0B95CE/0x0B95D2 */
        goto L_B95DA;

    push_long(m, r, 0x0B95D8u);                          /* 0x0B95D4 bsr.w */
    s_b974c(m, r);

    /* 0x0B95D8 bra.b $b959a: lea.l $b95a2(pc),a6 ; move.l a6,(a2) ; rts */
    r->a[6] = 0x000B95A2u;
    wr32(m, a2, 0x000B95A2u);
    r->a[7] += 4u;
    return 0;

L_B95DA:
    push_long(m, r, 0x0B95DEu);                          /* 0x0B95DA bsr.w */
    s_b94d2(m, r);
    r->a[7] += 4u;                                       /* 0x0B95DE rts */
    return 0;
}
