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
    Ea_0042A8(m, r);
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
    Ea_15A49E(m, r);
    wr32(m, a4 + 0x1Cu, 0x00159F38u);                  /* 0x158AF6 move.l #$159f38,$1c(a4) */
    r->a[0] = a4 + 0x34u;                              /* 0x158AFE lea.l $34(a4),a0 */
    wr32(m, a4 + 0x20u, r->a[0]);                      /* 0x158B02 move.l a0,$20(a4) */
    wr16(m, a4 + 0x44u, 0u);                           /* 0x158B06 clr.w $44(a4) */

tail:
    wr32(m, a4 + 0xD8u, rd32(m, a4 + 0x46u));          /* 0x158B0A move.l $46(a4),$d8(a4) */
    wr32(m, a4 + 0xDCu, rd32(m, a4 + 0x4Au));          /* 0x158B10 move.l $4a(a4),$dc(a4) */
    push_long(m, r, 0x158B1Cu);                        /* 0x158B16 jsr $14f316.l */
    if (Ea_14F316(m, r) != 0) return -1;

    /* 0x158B1C jmp $3aac.l: a tail jump, so 0x003AAC's rts returns to our
     * caller and 0x003AAC's registers are the routine's result. */
    Ea_003AAC(m, r);
    return 0;
}
