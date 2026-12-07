/* ROM 0x158ABE: per-frame "another object is close by" check for the state at
 * 0x159F38. It asks the 16-slot object table for the nearest object's X offset
 * (0x0042A8), decrements the +0x56 grace counter while that offset is small,
 * and when the counter runs out switches the object to the 0x159F38 state
 * (0x0015A49E). Then it mirrors +0x46/+0x4A into +0xD8/+0xDC, runs the cull
 * helper 0x0014F316 and tail-jumps into the render step 0x003AAC.
 *
 *   158ABE  D0 = word +0x46, D1 = word +0x4A + 0x1E ; jsr 0x0042A8
 *   158AD0  no object (0x7FFF) or |offset| > 0x28: keep the counter
 *   158AEA  counter <= 0: 0x0015A49E, state = 0x159F38, +0x20 = +0x34
 *   158B0A  +0xD8 = long +0x46, +0xDC = long +0x4A, jsr 0x0014F316,
 *           jmp 0x003AAC (which pops this routine's return address) */
#include "ea_auto.h"

/* bftst (a0){d0:1} at 0x0BD538: the bit offset is the column in D0 (dynamic), counted from the MSB of (a0). */
#define EA_MAP_BIT(m, a0, col) (rd8((m), (a0) + ((uint32_t)(uint16_t)(col) >> 3)) & (0x80u >> ((uint16_t)(col) & 7u)))

/* asr.w #n on a 16-bit word: arithmetic (sign-preserving) shift. */
static uint16_t s_asr_w(uint16_t v, unsigned n)
{
    int16_t s = (int16_t)v;

    return s >= 0 ? (uint16_t)(s >> n) : (uint16_t)~((uint16_t)(~v) >> n);
}

/* Word operand sign-extended to a 32-bit delta. */
static uint32_t s_sx16(uint16_t v)
{
    return (uint32_t)(int32_t)(int16_t)v;
}

/* cmp2.w (ea),Dn: C set when the value is outside the word bounds {lo,hi}
 * at ea and ea+2 (reversed range when lo > hi, bounds themselves inside). */
static int s_outside(const f3mem_t *m, uint32_t ea, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, ea), hi = (int16_t)rd16(m, ea + 2u);
    int16_t s = (int16_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* ROM 0x0042A8: scan the 16 object slots at A5-0x6070 (0x100 bytes apart) for
 * the object whose +0x4A is at or below D1 (within 0x20) and whose +0x46 is
 * closest to D0, returning that signed offset in D0.w (0x7FFF when none).
 * D2-D7 are saved; A0 is left at the end of the table. */
static void s_42A8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2], d3 = r->d[3];
    uint32_t d4 = r->d[4], d5 = r->d[5], d6 = r->d[6], d7 = r->d[7];
    uint32_t a0;

    /* 0x0042A8 movem.l d2-d7,-(a7) */
    r->a[7] = sp - 24u;
    wr32(m, r->a[7] + 0u, d2);
    wr32(m, r->a[7] + 4u, d3);
    wr32(m, r->a[7] + 8u, d4);
    wr32(m, r->a[7] + 12u, d5);
    wr32(m, r->a[7] + 16u, d6);
    wr32(m, r->a[7] + 20u, d7);

    d2 = set_word(d2, 0x7FFFu);                        /* 0x0042AC move.w #$7fff,d2 */
    a0 = a5 - 0x6070u;                                 /* 0x0042B0 lea -$6070(a5),a0 */
    d7 = set_word(d7, 0x000Fu);                        /* 0x0042B4 move.w #$f,d7 */

    for (;;) {
        if (rd32(m, a0) != 0u) {                       /* 0x0042B8 tst.l (a0) ; beq */
            if ((int16_t)rd16(m, a0 + 0x56u) >= 0) {   /* 0x0042BC tst.w ; blt */
                d3 = set_word(d3, (uint16_t)((uint16_t)rd16(m, a0 + 0x4Au)
                                             - (uint16_t)d1)); /* 0x0042C2/0x0042C6 */
                if ((int16_t)d3 <= 0) {                /* 0x0042C8 bgt.b $42ea */
                    d3 = set_word(d3, (uint16_t)(0u - (uint16_t)d3)); /* 0x0042CA neg.w */
                    if ((int16_t)d3 <= 0x20) {         /* 0x0042CC cmpi.w #$20 ; bgt */
                        d3 = set_word(d3, (uint16_t)((uint16_t)rd16(m, a0 + 0x46u)
                                                     - (uint16_t)d0)); /* 0x0042D2/0x0042D6 */
                        d4 = set_word(d4, (uint16_t)d3);   /* 0x0042D8 move.w d3,d4 */
                        if ((int16_t)d3 < 0)               /* 0x0042DA bge.b $42de */
                            d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));
                        d5 = set_word(d5, (uint16_t)d2);   /* 0x0042DE move.w d2,d5 */
                        if ((int16_t)d2 < 0)               /* 0x0042E0 bge.b $42e4 */
                            d5 = set_word(d5, (uint16_t)(0u - (uint16_t)d5));
                        if ((int16_t)d4 < (int16_t)d5)     /* 0x0042E4 cmp.w d5,d4 ; bge */
                            d2 = set_word(d2, (uint16_t)d3); /* 0x0042E8 move.w d3,d2 */
                    }
                }
            }
        }
        a0 += 0x100u;                                  /* 0x0042EA lea.l $100(a0),a0 */
        d7 = set_word(d7, (uint16_t)((uint16_t)d7 - 1u)); /* 0x0042EE dbra d7,$42b8 */
        if ((uint16_t)d7 == 0xFFFFu)
            break;
    }

    d0 = set_word(d0, (uint16_t)d2);                   /* 0x0042F2 move.w d2,d0 */
    r->d[0] = d0;
    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0042F4 movem.l (a7)+,d2-d7 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->d[5] = rd32(m, r->a[7] + 12u);
    r->d[6] = rd32(m, r->a[7] + 16u);
    r->d[7] = rd32(m, r->a[7] + 20u);
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x0042F8 rts */
}

/* ROM 0x0014F392: keep the +0x5E flags in step with the on-screen test. With a
 * positive +0x8 frame record: the Y test allows
 *   -0xE8 <= (+0x4A - A5+0x1BC6)              and
 *   -0xE8 <= (+0x4A - A5+0x1BC6) + ((h+1)<<4) <= 0x1D0,
 * and the X test allows
 *   -0xE8 <= (+0x46 - A5+0x1BC4) - ((w+1)<<3) and
 *   -0xE8 <= (+0x46 - A5+0x1BC4) + ((w+1)<<3) <= 0x228.
 * Inside: clear flag bit {1:1} and set {2:1}; outside: set {1:1}. */
static void s_14F392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];

    d0 = rd32(m, a4 + 0x08u);                          /* 0x14F392 move.l $8(a4),d0 */
    if ((int32_t)d0 <= 0)                              /* 0x14F396 ble.w $14f3f6 */
        goto done;
    a0 = d0;                                           /* 0x14F39A movea.l d0,a0 */
    d0 = set_word(d0, (uint16_t)((uint16_t)rd16(m, a4 + 0x4Au)
                                 - rd16(m, a5 + 0x1BC6u))); /* 0x14F39C/0x14F3A0 */
    d1 = set_word(d1, (uint16_t)(rd16(m, a0) + 1u));   /* 0x14F3A4/0x14F3A6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 4));  /* 0x14F3A8 asl.w #$4,d1 */
    if ((int16_t)d0 < -0xE8)                           /* 0x14F3AA cmpi.w #$ff18 ; blt */
        goto flag_on;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3B2 add.w */
    if ((int16_t)d0 > 0x1D0)                           /* 0x14F3B4 cmpi.w #$1d0 ; bgt */
        goto flag_on;

    d0 = set_word(d0, (uint16_t)((uint16_t)rd16(m, a4 + 0x46u)
                                 - rd16(m, a5 + 0x1BC4u))); /* 0x14F3BC/0x14F3C0 */
    d1 = set_word(d1, (uint16_t)(rd16(m, a0 + 0x02u) + 1u)); /* 0x14F3C4/0x14F3C6 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 << 3));  /* 0x14F3CA asl.w #$3,d1 */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d1)); /* 0x14F3CC sub.w */
    if ((int16_t)d0 < -0xE8)                           /* 0x14F3CE */
        goto flag_on;
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D6 add.w */
    d0 = set_word(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D8 add.w */
    if ((int16_t)d0 > 0x228)                           /* 0x14F3DA cmpi.w #$228 ; bgt */
        goto flag_on;

    /* 0x14F3E2 bfclr $5e(a4){1:1} ; 0x14F3E8 bfset $5e(a4){2:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) & (uint8_t)~0x40u));
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x20u));
    goto done;

flag_on:
    /* 0x14F3F0 bfset $5e(a4){1:1} */
    wr8(m, a4 + 0x5Eu, (uint8_t)(rd8(m, a4 + 0x5Eu) | 0x40u));

done:
    r->d[0] = d0;
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[7] = r->a[7] + 4u;                            /* 0x14F3F6 rts */
}

/* ROM 0x0015073C: zero the long the +0xD6 pointer holds. */
static void s_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1], d2 = r->d[2];
    uint32_t a0 = r->a[0], a1 = r->a[1];

    /* 0x15073C movem.l d0-d2/a0-a1,-(a7) */
    r->a[7] = sp - 20u;
    wr32(m, r->a[7] + 0u, d0);
    wr32(m, r->a[7] + 4u, d1);
    wr32(m, r->a[7] + 8u, d2);
    wr32(m, r->a[7] + 12u, a0);
    wr32(m, r->a[7] + 16u, a1);

    if (rd32(m, a4 + 0xD6u) != 0u) {                   /* 0x150740 tst.l $d6(a4) ; beq */
        a0 = rd32(m, a4 + 0xD6u);                      /* 0x150748 movea.l $d6(a4),a0 */
        wr32(m, a0, 0u);                               /* 0x15074C clr.l (a0) */
    }

    r->d[0] = rd32(m, r->a[7] + 0u);                   /* 0x15074E movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[0] = rd32(m, r->a[7] + 12u);
    r->a[1] = rd32(m, r->a[7] + 16u);
    r->a[7] = sp + 4u;                                 /* 0x150752 rts */
}

/* ROM 0x0000A6954: return the object's sprite block (A4+4) to the A5-0xAE8
 * free list and clear +4. */
static void s_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t d0 = rd32(m, a4 + 0x04u);                 /* 0x0A6954 move.l $4(a4),d0 */
    uint32_t a0 = r->a[0], a1 = r->a[1];

    if (d0 != 0u) {                                    /* 0x0A6958 beq.b $a6974 */
        a1 = d0;                                       /* 0x0A695A movea.l d0,a1 */
        a0 = rd32(m, a5 - 0x0AE8u);                    /* 0x0A695C movea.l -$ae8(a5),a0 */
        a0 -= 4u;
        wr32(m, a0, a1);                               /* 0x0A6960 move.l a1,-(a0) */
        wr32(m, a5 - 0x0AE8u, a0);                     /* 0x0A6962 move.l a0,-$ae8(a5) */
        wr8(m, a1 + 0x13u, 0u);                        /* 0x0A6966 move.b #$0,$13(a1) */
        wr32(m, a4 + 0x04u, 0u);                       /* 0x0A696C move.l #$0,$4(a4) */
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[7] = r->a[7] + 4u;                            /* 0x0A6974 rts */
}

/* ROM 0x000039F0: unlink the object from the doubly linked list threaded
 * through +0x34/+0x38, push it on the A5-0x60EE list, release its sprite block
 * and decrement the A5-0x60F0 count. */
static void s_39F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t sp = r->a[7];
    uint32_t d0;
    uint32_t a0;
    uint32_t d1 = r->d[1];

    r->a[7] = sp - 4u;                                 /* 0x0039F0 movem.l d1,-(a7) */
    wr32(m, r->a[7], d1);

    d0 = rd32(m, a4 + 0x34u);                          /* 0x0039F4 move.l $34(a4),d0 */
    if (d0 != 0u) {                                    /* 0x0039F8 bne.b $3a0a */
        a0 = d0;                                       /* 0x003A0A movea.l d0,a0 */
        wr32(m, a0 + 0x38u, rd32(m, a4 + 0x38u));      /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x38u);                      /* 0x0039FA move.l $38(a4),d0 */
        wr32(m, a5 - 0x60E6u, d0);                     /* 0x0039FE move.l d0,-$60e6(a5) */
        if (d0 == 0u)                                  /* 0x003A02 bne.b $3a12 */
            wr32(m, a5 - 0x60E2u, 0u);                 /* 0x003A04 clr.l -$60e2(a5) */
    }

    d0 = rd32(m, a4 + 0x38u);                          /* 0x003A12 move.l $38(a4),d0 */
    if (d0 != 0u) {                                    /* 0x003A16 beq.b $3a22 */
        a0 = d0;
        wr32(m, a0 + 0x34u, rd32(m, a4 + 0x34u));      /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x34u));    /* 0x003A22 */
    }

    a0 = rd32(m, a5 - 0x60EEu);                        /* 0x003A28 movea.l -$60ee(a5),a0 */
    a0 -= 4u;
    wr32(m, a0, a4);                                   /* 0x003A2C move.l a4,-(a0) */
    wr32(m, a5 - 0x60EEu, a0);                         /* 0x003A2E move.l a0,-$60ee(a5) */

    if (rd32(m, a4 + 0x04u) != 0u) {                   /* 0x003A32 tst.l $4(a4) ; beq */
        push_long(m, r, 0x003A40u);                    /* 0x003A3A jsr $a6954.l */
        s_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u,                              /* 0x003A40 subq.w #1,-$60f0(a5) */
         (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u));

    r->d[1] = rd32(m, r->a[7]);                        /* 0x003A44 movem.l (a7)+ */
    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] = sp + 4u;                                 /* 0x003A48 rts */
}

/* ROM 0x0014FA3C: walk the +0x38 chain of the object at A4 and, for every
 * entry that points back at A4 (+0x3C), has a live sprite block (long at 0),
 * bit {14:1} of its +0x5E and was released through +0x40, run the despawn
 * 0x0014F41E on it. */
static void s_14F41E(const f3mem_t *m, f3regs_t *r);   /* mutually recursive */

static void s_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0];
    uint32_t a0;

    if (rd32(m, a4 + 0x40u) != 0u) {                   /* 0x14FA3C tst.l $40(a4) ; beq */
        push_long(m, r, 0x14FA48u);                    /* 0x14FA44 jsr $15073c(pc) */
        s_15073C(m, r);
    }
    a0 = rd32(m, a4 + 0x38u);                          /* 0x14FA4A movea.l $38(a4),a0 */

    for (;;) {
        if (a0 == 0u)                                  /* 0x14FA4E tst.l a0 ; beq */
            break;
        if (rd32(m, a0 + 0x3Cu) != a4)                 /* 0x14FA54 cmpa.l $3c(a0),a4 ; bne */
            break;
        if (rd32(m, a0) == 0u)                         /* 0x14FA5C tst.l (a0) ; beq */
            break;
        if ((rd8(m, a0 + 0x5Fu) & 0x02u) == 0u)        /* 0x14FA62 bftst $5e(a0){14:1} ; beq */
            break;

        /* 0x14FA6C movem.l d0/a0-a1,-(a7) */
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, d0);
        wr32(m, r->a[7] + 4u, a0);
        wr32(m, r->a[7] + 8u, r->a[1]);
        push_long(m, r, a0);                           /* 0x14FA70 move.l a0,-(a7) */
        push_long(m, r, 0x14FA76u);                    /* 0x14FA72 jsr $14f41e(pc) */
        s_14F41E(m, r);
        r->a[7] += 4u;                                 /* 0x14FA76 lea.l $4(a7),a7 */

        d0 = rd32(m, r->a[7] + 0u);                    /* 0x14FA7A movem.l (a7)+ */
        a0 = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[7] += 12u;
        a0 = rd32(m, a0 + 0x38u);                      /* 0x14FA7E movea.l $38(a0),a0 */
    }

    r->d[0] = d0;
    r->a[0] = a0;
    r->a[7] += 4u;                                     /* 0x14FA84 rts */
}

/* ROM 0x0014F41E: run 0x0014FA3C on the object passed at 8(A6), then its
 * state clear (0x003B96) and unlink (0x0039F0). */
static void s_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t fp;

    /* 0x14F41E link.w a6,#$0 ; 0x14F422 move.l a4,-(a7) */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], r->a[6]);
    fp = r->a[7];
    r->a[6] = fp;
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->a[4]);
    r->a[4] = rd32(m, fp + 8u);                        /* 0x14F424 movea.l $8(a6),a4 */

    push_long(m, r, 0x14F42Cu);                        /* 0x14F428 jsr $14fa3c(pc) */
    s_14FA3C(m, r);
    push_long(m, r, 0x14F434u);                        /* 0x14F42E jsr $3b96.l */
    Ea_003B96(m, r);
    push_long(m, r, 0x14F43Au);                        /* 0x14F434 jsr $39f0.l */
    s_39F0(m, r);

    r->a[4] = rd32(m, r->a[7]);                        /* 0x14F43A movea.l (a7)+,a4 */
    r->a[7] = fp + 4u;
    r->a[6] = rd32(m, fp);                             /* 0x14F43C unlk a6 */
    r->a[7] = fp + 8u;                                 /* 0x14F43E rts */
}

/* ROM 0x0014F316: cull/state helper. Recompute the +0x5E visibility flags
 * (0x14F392); when both {1:1} and {2:1} are set (on screen) despawn the
 * +0x38 children and switch the object to the 0x003B96 state. */
static void s_14F316(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x14F31Au);                        /* 0x14F316 bsr.w $14f392 */
    s_14F392(m, r);

    if ((rd8(m, a4 + 0x5Eu) & 0x40u) == 0u)            /* 0x14F31A bftst {1:1} ; beq */
        goto done;
    if ((rd8(m, a4 + 0x5Eu) & 0x20u) == 0u)            /* 0x14F322 bftst {2:1} ; beq.w */
        goto done;

    push_long(m, r, 0x14F330u);                        /* 0x14F32C bsr.w $14fa3c */
    s_14FA3C(m, r);

    wr32(m, a4 + 0x0Cu, 0x00003B96u);                  /* 0x14F330 move.l #$3b96,$c(a4) */
    r->a[0] = a4 + 0x34u;                              /* 0x14F338 lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x14F33C move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 1u);                           /* 0x14F340 move.w #$1,$44(a4) */

done:
    r->a[7] += 4u;                                     /* 0x14F346 rts */
}

/* ROM 0x0000BD516: test bit 7 of the map cell at the (D0,D1) pixel. Returns 1
 * when the map bit is set (Z clear for the caller's bne). The block bounds are
 * the A5+0x998/0x99C (X >> 2) and A5+0x99A/0x99E (Y >> 1) ones. */
static int s_0BD516(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0];

    d0 = set_word(d0, (uint16_t)((uint16_t)d0 - rd16(m, a5 + 0x0998u))); /* 0x0BD516 */
    d0 = set_word(d0, s_asr_w((uint16_t)d0, 2u));      /* 0x0BD51A asr.w #$2 */
    if ((uint16_t)d0 >= rd16(m, a5 + 0x099Cu))         /* 0x0BD51C cmp.w ; bcc */
        goto zero;
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 - rd16(m, a5 + 0x099Au))); /* 0x0BD522 */
    d1 = set_word(d1, s_asr_w((uint16_t)d1, 1u));      /* 0x0BD526 asr.w #$1 */
    if ((uint16_t)d1 >= rd16(m, a5 + 0x099Eu))         /* 0x0BD528 cmp.w ; bcc */
        goto zero;

    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)d0;     /* 0x0BD52E ext.l d0 */
    a0 = rd32(m, a5 + 0x0994u);                        /* 0x0BD530 movea.l $994(a5),a0 */
    a0 += s_sx16(rd16(m, a0 + (uint32_t)(int16_t)(uint16_t)d1 * 2u)); /* 0x0BD534 */
    {
        int bit = (EA_MAP_BIT(m, a0, d0)) != 0u;       /* 0x0BD538 bftst (a0){d0:1} */
        uint8_t lo = bit ? 0xFFu : 0x00u;              /* 0x0BD53C sne.b d0 */

        d0 = (d0 & 0xFFFFFF00u) | lo;
        d0 = set_word(d0, (uint16_t)(int16_t)(int8_t)lo); /* 0x0BD53E ext.w d0 */
        r->d[0] = d0;
        r->d[1] = d1;
        r->a[0] = a0;
        return bit;
    }

zero:
    r->d[0] = 0u;                                      /* 0x0BD542 moveq #$0,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    return 0;
}

/* ROM 0x0000BD546: classify the point (D0,D1) against the map cell and the
 * object boxes: 1 when it sits in the {0x34/0x3C} box, 2 in the live
 * {0x24/0x2C} box, else 0. A0 ends on the record (when one matched, or the map
 * cell pointer the map test left). D0/D1 words are restored before returning. */
static void s_0BD546(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t d2;
    uint32_t a0;
    uint32_t a1;
    int bit;

    /* 0x0BD546 movem.w d0-d1,-(a7) */
    r->a[7] = sp - 4u;
    wr16(m, r->a[7] + 0u, (uint16_t)d0);
    wr16(m, r->a[7] + 2u, (uint16_t)d1);

    push_long(m, r, 0x0BD54Cu);                        /* 0x0BD54A bsr.b $bd516 */
    bit = s_0BD516(m, r);
    a0 = r->a[0];

    /* 0x0BD54C movem.w (a7)+,d0-d1 */
    d0 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 0u));
    d1 = (uint32_t)(int32_t)(int16_t)(uint16_t)(rd16(m, r->a[7] + 2u));
    r->a[7] = sp;
    r->d[0] = d0;
    r->d[1] = d1;

    if (bit) {                                         /* 0x0BD550 bne.b $bd59c */
        r->d[0] = d0;
        r->a[0] = a0;
        r->a[7] = sp + 4u;
        return;
    }
    if ((int16_t)rd16(m, 0x0041B818u) < 0) {           /* 0x0BD552 tst.w ; bmi */
        r->d[0] = 0u;                                  /* 0x0BD59A moveq #$0,d0 */
        r->a[0] = a0;
        r->a[7] = sp + 4u;
        return;
    }

    /* 0x0BD55A movem.l d2/a1,-(a7) */
    r->a[7] = sp - 8u;
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->a[1]);
    d2 = set_word(r->d[2], rd16(m, 0x0041B818u));      /* 0x0BD55E move.w $41b818.l,d2 */
    a1 = 0x0041B81Cu;                                  /* 0x0BD564 lea.l $41b81c.l,a1 */

    for (;;) {
        a0 = rd32(m, a1);                              /* 0x0BD56A movea.l (a1)+,a0 */
        a1 += 4u;
        if (!s_outside(m, a0 + 0x34u, (uint16_t)d0)) { /* 0x0BD56C cmp2.w $34(a0) ; bcs */
            if (s_outside(m, a0 + 0x3Cu, (uint16_t)d1)) { /* 0x0BD574 ; bcc 0xbd5a6 */
                r->d[0] = set_word(d0, 1u);            /* 0x0BD5AA moveq #$1,d0 */
                break;
            }
        }
        if (rd32(m, a0 + 0x24u) != 0u) {               /* 0x0BD57C tst.l $24(a0) ; beq */
            if (!s_outside(m, a0 + 0x24u, (uint16_t)d0)) {    /* 0x0BD582 ; bcs */
                if (!s_outside(m, a0 + 0x2Cu, (uint16_t)d1)) { /* 0x0BD58A ; bcc 0xbd59e */
                    r->d[2] = rd32(m, r->a[7] + 0u);   /* 0x0BD59E movem.l (a7)+,d2/a1 */
                    r->a[1] = rd32(m, r->a[7] + 4u);
                    r->a[7] = sp;
                    r->d[0] = set_word(d0, 2u);        /* 0x0BD5A2 moveq #$2,d0 */
                    r->a[0] = a0;
                    r->a[7] = sp + 4u;
                    return;
                }
            }
        }
        if ((uint16_t)d2 == 0u)                        /* 0x0BD592 dbra d2,$bd56a */
            break;
        d2 = (d2 & 0xFFFF0000u) | (uint16_t)((uint16_t)d2 - 1u);
    }

    r->d[2] = rd32(m, r->a[7] + 0u);                   /* 0x0BD596 movem.l (a7)+,d2/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] = sp;
    r->a[0] = a0;
    r->a[7] = sp + 4u;
}

/* ROM 0x0014F550: refresh the object's collision snapshot: 0x0BD9F2 at
 * (+0x46,+0x4A) gives the key (+0xBC) and the box (+0xBE..+0xC4); then
 * 0x0BD546 at (+0x46,key) gives the box class and, when positive, the record
 * pointer at +0xC6 (0 when not). (0x0BD9F2 is the accepted draft; its off-map
 * sentinel is 0x8000 where the ROM at 0x0BD9BC has 0x7FFF.) */
static void s_14F550(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d1 = set_word(d1, rd16(m, a4 + 0x4Au));            /* 0x14F550 move.w $4a(a4),d1 */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));            /* 0x14F554 move.w $46(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F55Eu);                        /* 0x14F558 jsr $bd9f2.l */
    Ea_0BD9F2(m, r);
    d0 = r->d[0];
    d1 = r->d[1];

    wr16(m, a4 + 0xBCu, (uint16_t)d0);                 /* 0x14F55E move.w d0,$bc(a4) */
    wr16(m, a4 + 0xBEu, rd16(m, r->a[0] + 0x00u));     /* 0x14F562 */
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0] + 0x02u));     /* 0x14F566 */
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 0x04u));     /* 0x14F56C */
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 0x06u));     /* 0x14F572 */

    d1 = set_word(d1, (uint16_t)d0);                   /* 0x14F578 move.w d0,d1 */
    d0 = set_word(d0, rd16(m, a4 + 0x46u));            /* 0x14F57A move.w $46(a4),d0 */
    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x14F584u);                        /* 0x14F57E jsr $bd546.l */
    s_0BD546(m, r);
    d0 = r->d[0];
    d1 = r->d[1];

    if ((int16_t)d0 <= 0) {                            /* 0x14F584 ble.w $14f58e */
        wr32(m, a4 + 0xC6u, 0u);                       /* 0x14F58E move.l #$0,$c6(a4) */
    } else {
        wr32(m, a4 + 0xC6u, r->a[0]);                  /* 0x14F588 move.l a0,$c6(a4) */
    }

    r->d[0] = d0;
    r->d[1] = d1;
    r->a[7] += 4u;                                     /* 0x14F596 rts */
}

/* ROM 0x0015A49E: enter the 0x159F38 state: clear +0x64/+0x68, set the +0x90
 * timer, install the 0x14F78E step and refresh the collision snapshot. */
static void s_15A49E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    wr32(m, a4 + 0x64u, 0u);                           /* 0x15A49E clr.l $64(a4) */
    wr32(m, a4 + 0x68u, 0u);                           /* 0x15A4A2 clr.l $68(a4) */
    wr32(m, a4 + 0x90u, 0x00003100u);                  /* 0x15A4A6 move.l #$3100,$90(a4) */
    wr32(m, a4 + 0x0Cu, 0x0014F78Eu);                  /* 0x15A4AE move.l #$14f78e,$c(a4) */

    push_word(m, r, rd16(m, a4 + 0x4Au));              /* 0x15A4B6 move.w $4a(a4),-(a7) */
    push_word(m, r, rd16(m, a4 + 0x46u));              /* 0x15A4BA move.w $46(a4),-(a7) */
    push_long(m, r, 0x15A4C4u);                        /* 0x15A4BE jsr $14f550.l */
    s_14F550(m, r);
    r->a[7] += 4u;                                     /* 0x15A4C4 addq.w #$4,a7 */
    r->a[7] += 4u;                                     /* 0x15A4C6 rts */
}

int Ea_158ABE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = r->d[0], d1 = r->d[1];

    d0 = set_word(d0, rd16(m, a4 + 0x46u));            /* 0x158ABE move.w $46(a4),d0 */
    d1 = set_word(d1, rd16(m, a4 + 0x4Au));            /* 0x158AC2 move.w $4a(a4),d1 */
    d1 = set_word(d1, (uint16_t)((uint16_t)d1 + 0x1Eu)); /* 0x158AC6 addi.w #$1e,d1 */

    r->d[0] = d0;
    r->d[1] = d1;
    push_long(m, r, 0x158AD0u);                        /* 0x158ACA jsr $42a8.l */
    s_42A8(m, r);
    d0 = r->d[0];
    d1 = r->d[1];

    if ((uint16_t)d0 == 0x7FFFu)                       /* 0x158AD0 cmpi.w #$7fff ; beq */
        goto counter;
    d1 = set_word(d1, (uint16_t)d0);                   /* 0x158AD8 move.w d0,d1 */
    if ((int16_t)d1 < 0)                               /* 0x158ADA tst.w d1 ; bge */
        d1 = set_word(d1, (uint16_t)(0u - (uint16_t)d1)); /* 0x158ADE neg.w d1 */
    if ((int16_t)d1 > 0x28)                            /* 0x158AE0 cmpi.w #$28 ; bgt */
        goto counter;
    wr16(m, a4 + 0x56u,                                /* 0x158AE6 subq.w #$1,$56(a4) */
         (uint16_t)(rd16(m, a4 + 0x56u) - 1u));

counter:
    if ((int16_t)rd16(m, a4 + 0x56u) > 0)              /* 0x158AEA tst.w ; bgt.w $158b0a */
        goto tail;

    push_long(m, r, 0x158AF6u);                        /* 0x158AF2 bsr.w $15a49e */
    s_15A49E(m, r);
    wr32(m, a4 + 0x1Cu, 0x00159F38u);                  /* 0x158AF6 move.l #$159f38,$1c(a4) */
    r->a[0] = a4 + 0x34u;                              /* 0x158AFE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x158B02 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x158B06 clr.w $44(a4) */

tail:
    wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x46u));          /* 0x158B0A move.l $46(a4),$d8(a4) */
    wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x4Au));          /* 0x158B10 move.l $4a(a4),$dc(a4) */
    push_long(m, r, 0x158B1Cu);                        /* 0x158B16 jsr $14f316.l */
    s_14F316(m, r);

    /* 0x158B1C jmp $3aac.l: a tail jump, so 0x003AAC's rts returns to our
     * caller and 0x003AAC's registers are the routine's result. */
    Ea_003AAC(m, r);
    return 0;
}
