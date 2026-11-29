/* ROM 0x15CD48: state step that picks the "player read" transition of the
 * object in A4: when the object exists, is active and has bit 4 or 6 of its
 * +0x10 flags set, it points the state handler at 0x150736 with the context
 * block A4+0x34 as its work area and D0 = 1; otherwise it just counts the
 * +0x56 timer down and leaves D0 = 0. Then it runs the common per-frame
 * helper 0x14F2E0 and tails into the render/step routine 0x3AAC:
 *
 *   15CD48  tst.w $96(a4) ; beq 15CD9A
 *   15CD50  a0 = *(a4+4) ; tst.l a0 ; beq 15CD9A
 *   15CD5A  tst.w $10(a0) ; beq 15CD9A
 *   15CD62  btst.b #4,$10(a0) / 15CD6C btst.b #6,$10(a0) -> 15CD7E
 *   15CD76  subq.w #1,$56(a4) ; moveq #0,D0 ; bra 15CD9A
 *   15CD7E  *(a4+0x1C) = 0x150736 ; *(a4+0x20) = a4+0x34 ; clr.w $44(a4)
 *           $56(a4) = 0 ; moveq #1,D0
 *   15CD9A  jsr 0x14F2E0 ; jmp 0x3AAC
 */
#include "ea_auto.h"

/* ---- 0x14F392: keep the object inside the A5 view-window flags --------- */

/* bit 1 of the memory bitfield at +0x5E is byte mask 0x40, bit 2 is 0x20. */
static void bf_set(const f3mem_t *m, uint32_t a, uint8_t mask)
{
    wr8(m, a, (uint8_t)(rd8(m, a) | mask));
}

static void bf_clr(const f3mem_t *m, uint32_t a, uint8_t mask)
{
    wr8(m, a, (uint8_t)(rd8(m, a) & (uint8_t)~mask));
}

/* word-only data-register writes keep the high half of the long. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x14F392: if the object has a "hit box" list (*(A4+8) > 0), test its
 * first box against the camera origin at A5+0x1BC4/0x1BC6 and toggle the
 * on-screen bits 1/2 of A4+0x5E. */
static void h_14F392(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, d1, a0;

    d0 = rd32(m, a4 + 0x08u);                   /* 0x14F392 move.l $8(a4),D0 */
    r->d[0] = d0;
    if ((int32_t)d0 <= 0) {                     /* 0x14F396 ble.w $14F3F6 */
        r->a[7] += 4u;
        return;
    }
    a0 = d0;                                    /* 0x14F39A movea.l D0,A0 */
    r->a[0] = a0;

    d0 = wset(d0, rd16(m, a4 + 0x004Au));       /* 0x14F39C move.w $4a(a4),D0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 -
                             rd16(m, a5 + 0x1BC6u))); /* 0x14F3A0 sub.w */
    d1 = wset(r->d[1], rd16(m, a0 + 0x0000u));  /* 0x14F3A4 move.w (a0),D1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3A6 addq.w #1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 << 4)); /* 0x14F3A8 asl.w #4 */
    r->d[0] = d0;
    r->d[1] = d1;

    if ((int16_t)d0 < -0x00E8)                  /* 0x14F3AA cmpi.w #$ff18 ; 0x14F3AE blt */
        goto offscreen;
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3B2 add.w */
    r->d[0] = d0;
    if ((int16_t)d0 > 0x01D0)                   /* 0x14F3B4 cmpi.w #$1d0 ; 0x14F3B8 bgt */
        goto offscreen;

    d0 = wset(d0, rd16(m, a4 + 0x0046u));       /* 0x14F3BC move.w $46(a4),D0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 -
                             rd16(m, a5 + 0x1BC4u))); /* 0x14F3C0 sub.w */
    d1 = wset(d1, rd16(m, a0 + 0x0002u));       /* 0x14F3C4 move.w $2(a0),D1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 + 1u)); /* 0x14F3C8 addq.w #1 */
    d1 = wset(d1, (uint16_t)((uint16_t)d1 << 3)); /* 0x14F3CA asl.w #3 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 - (uint16_t)d1)); /* 0x14F3CC sub.w */
    r->d[0] = d0;
    r->d[1] = d1;

    if ((int16_t)d0 < -0x00E8)                  /* 0x14F3CE cmpi.w #$ff18 ; 0x14F3D2 blt */
        goto offscreen;
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D6 add.w */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + (uint16_t)d1)); /* 0x14F3D8 add.w */
    r->d[0] = d0;
    if ((int16_t)d0 > 0x0228)                   /* 0x14F3DA cmpi.w #$228 ; 0x14F3DE bgt */
        goto offscreen;

    bf_clr(m, a4 + 0x005Eu, 0x40u);             /* 0x14F3E2 bfclr {1:1} */
    bf_set(m, a4 + 0x005Eu, 0x20u);             /* 0x14F3E8 bfset {2:1} */
    r->a[7] += 4u;
    return;

offscreen:
    bf_set(m, a4 + 0x005Eu, 0x40u);             /* 0x14F3F0 bfset {1:1} */
    r->a[7] += 4u;                              /* 0x14F3F6 rts */
}

/* ROM 0x14F3F8: while the "freeze" byte A5+0x1BD9 is clear, re-mark the
 * object visible when its +0xD2 word is still right of the camera edge. */
static void h_14F3F8(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0;

    if (rd8(m, a5 + 0x1BD9u) != 0u) {           /* 0x14F3F8 tst.b ; 0x14F3FC bne */
        r->a[7] += 4u;
        return;
    }
    d0 = wset(r->d[0], rd16(m, a4 + 0x00D2u));  /* 0x14F400 move.w $d2(a4),D0 */
    d0 = wset(d0, (uint16_t)((uint16_t)d0 + 0x0200u)); /* 0x14F404 addi.w #$200 */
    r->d[0] = d0;
    if ((int16_t)d0 >= (int16_t)rd16(m, a5 + 0x1BACu)) { /* 0x14F408 cmp.w ; 0x14F40C bge */
        r->a[7] += 4u;
        return;
    }
    bf_set(m, a4 + 0x005Eu, 0x40u);             /* 0x14F410 bfset {1:1} */
    bf_set(m, a4 + 0x005Eu, 0x20u);             /* 0x14F416 bfset {2:1} */
    r->a[7] += 4u;                              /* 0x14F41C rts */
}

/* ROM 0x15073C: release the object's "entry" record when it has one. */
static void h_15073C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a0 = rd32(m, r->a[4] + 0x00D6u);   /* 0x150740 tst.l $d6(a4) */

    if (a0 != 0u)                               /* 0x150744 beq */
        wr32(m, a0, 0u);                        /* 0x15074C clr.l (a0) */
    r->a[7] += 4u;                              /* 0x150752 rts */
}

/* ROM 0x0A6954: give the object's +0x4 link back to the pool at A5-0xAE8. */
static void h_0A6954(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t d0 = rd32(m, a4 + 0x04u);          /* 0x0A6954 move.l $4(a4),D0 */
    uint32_t a0, a1;

    r->d[0] = d0;
    if (d0 == 0u) {                             /* 0x0A6958 beq */
        r->a[7] += 4u;
        return;
    }
    a1 = d0;                                    /* 0x0A695A movea.l D0,A1 */
    a0 = rd32(m, r->a[5] - 0x0AE8u) - 4u;       /* 0x0A695C/0x0A6960 move.l A1,-(A0) */
    wr32(m, a0, a1);
    r->a[0] = a0;
    r->a[1] = a1;
    wr32(m, r->a[5] - 0x0AE8u, a0);             /* 0x0A6962 */
    wr8(m, a1 + 0x0013u, 0u);                   /* 0x0A6966 */
    wr32(m, a4 + 0x04u, 0u);                    /* 0x0A696C move.l #0,$4(a4) */
    r->a[7] += 4u;                              /* 0x0A6974 rts */
}

/* ROM 0x0039F0: unlink the object in A4 from the live list and hand its
 * +0x4 block back to the pool (translated here because it is not in
 * ea_auto.h; its +0x4 release path is 0x0A6954). */
static void h_0039F0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t d0, a0;

    d0 = rd32(m, a4 + 0x0034u);                 /* 0x0039F4 move.l $34(a4),D0 */
    if (d0 != 0u) {                             /* 0x0039F8 bne */
        a0 = d0;                                /* 0x003A0A movea.l D0,A0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x0038u, rd32(m, a4 + 0x0038u)); /* 0x003A0C */
    } else {
        d0 = rd32(m, a4 + 0x0038u);             /* 0x0039FA move.l $38(a4),D0 */
        wr32(m, a5 - 0x60E6u, d0);              /* 0x0039FE */
        if (d0 == 0u)                           /* 0x003A02 bne */
            wr32(m, a5 - 0x60E2u, 0u);          /* 0x003A04 clr.l */
    }
    r->d[0] = d0;

    d0 = rd32(m, a4 + 0x0038u);                 /* 0x003A12 move.l $38(a4),D0 */
    if (d0 != 0u) {                             /* 0x003A16 beq */
        a0 = d0;                                /* 0x003A18 movea.l D0,A0 */
        r->a[0] = a0;
        wr32(m, a0 + 0x0034u, rd32(m, a4 + 0x0034u)); /* 0x003A1A */
    } else {
        wr32(m, a5 - 0x60E2u, rd32(m, a4 + 0x0034u)); /* 0x003A22 */
    }
    r->d[0] = d0;

    a0 = rd32(m, a5 - 0x60EEu) - 4u;            /* 0x003A28/0x003A2C move.l A4,-(A0) */
    wr32(m, a0, a4);
    r->a[0] = a0;
    wr32(m, a5 - 0x60EEu, a0);                  /* 0x003A2E */

    if (rd32(m, a4 + 0x0004u) != 0u) {          /* 0x003A32 tst.l $4(a4) ; 0x003A36 beq */
        push_long(m, r, 0x00003A40u);           /* 0x003A3A jsr 0x0A6954 */
        h_0A6954(m, r);
    }
    wr16(m, a5 - 0x60F0u, (uint16_t)(rd16(m, a5 - 0x60F0u) - 1u)); /* 0x003A40 subq.w */
    r->a[7] += 4u;                              /* 0x003A48 rts (D1 was saved) */
}

static void sub_14FA3C(const f3mem_t *m, f3regs_t *r); /* 0x14FA3C, below */

/* ROM 0x14F41E: release one object (the A4 passed on the stack) and clear its
 * +0x34 long in the tail 0x3B96. */
static void h_14F41E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a4 = rd32(m, sp + 4u);             /* 0x14F424 movea.l $8(a6),A4 */
    uint32_t a6 = r->a[6];

    r->a[6] = sp;                               /* 0x14F41E link a6,#0 */
    r->a[7] = sp - 4u;
    wr32(m, r->a[7], a6);
    r->a[4] = a4;                               /* 0x14F422 movem.l A4,-(A7) */
    r->a[7] -= 4u;
    wr32(m, r->a[7], a4);

    push_long(m, r, 0x0014F42Cu);               /* 0x14F428 jsr $14fa3c(pc) */
    {
        /* 0x14FA3C is the chain walk below; forward declaration is avoided by
         * inlining the call through a prototype at the top of this file. */
        sub_14FA3C(m, r);
    }

    push_long(m, r, 0x0014F434u);               /* 0x14F42E jsr 0x003B96 */
    Ea_003B96(m, r);

    push_long(m, r, 0x0014F43Au);               /* 0x14F434 jsr 0x0039F0 */
    h_0039F0(m, r);

    r->a[4] = rd32(m, r->a[7]);                 /* 0x14F43A movea.l (A7)+,A4 */
    r->a[7] += 4u;
    a6 = rd32(m, r->a[7]);                      /* 0x14F43C unlk A6 */
    r->a[6] = a6;
    r->a[7] += 4u;
    r->a[7] += 4u;                              /* 0x14F43E rts */
}

/* ROM 0x14FA3C: walk the A4+0x38 chain and release every linked object that
 * still points back at A4 and has the {14:1} bit at +0x5E set. */
static void sub_14FA3C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    if (rd32(m, a4 + 0x0040u) != 0u) {          /* 0x14FA3C tst.l $40(a4) ; 0x14FA40 beq */
        push_long(m, r, 0x0014FA4Au);           /* 0x14FA44 jsr $15073c(pc) */
        h_15073C(m, r);
    }

    for (;;) {
        a0 = rd32(m, a4 + 0x0038u);             /* 0x14FA4A movea.l $38(a4),A0 */
        r->a[0] = a0;
        if (a0 == 0u)                           /* 0x14FA4E tst.l A0 ; 0x14FA50 beq */
            break;
        if (rd32(m, a0 + 0x003Cu) != a4)        /* 0x14FA54 cmpa.l $3c(a0),A4 ; bne */
            break;
        if (rd32(m, a0 + 0x0000u) == 0u)        /* 0x14FA5C tst.l (A0) ; 0x14FA5E beq */
            break;
        if ((rd8(m, a0 + 0x005Fu) & 0x02u) == 0u) /* 0x14FA62 bftst {14:1} ; beq */
            break;

        /* 0x14FA6C movem.l D0/A0-A1,-(A7) ... 0x14FA7A restores them */
        r->a[7] -= 12u;
        wr32(m, r->a[7] + 0u, r->d[0]);
        wr32(m, r->a[7] + 4u, a0);
        wr32(m, r->a[7] + 8u, r->a[1]);

        r->a[7] -= 4u;                          /* 0x14FA70 move.l A0,-(A7) */
        wr32(m, r->a[7], a0);
        push_long(m, r, 0x0014FA76u);           /* 0x14FA72 jsr $14f41e(pc) */
        h_14F41E(m, r);
        r->a[7] += 4u;                          /* 0x14FA76 lea 4(A7),A7 */

        r->d[0] = rd32(m, r->a[7] + 0u);        /* 0x14FA7A movem.l (A7)+ */
        a0 = rd32(m, r->a[7] + 4u);
        r->a[1] = rd32(m, r->a[7] + 8u);
        r->a[0] = a0;
        r->a[7] += 12u;

        r->a[0] = rd32(m, a0 + 0x0038u);        /* 0x14FA7E movea.l $38(a0),A0 */
    }
    r->a[7] += 4u;                              /* 0x14FA84 rts */
}

/* ROM 0x14F2E0: per-frame housekeeping for the object in A4 (arena test plus
 * the "leaving" transition). */
static void h_14F2E0(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    push_long(m, r, 0x0014F2E4u);               /* 0x14F2E0 bsr $14f392 */
    h_14F392(m, r);
    push_long(m, r, 0x0014F2E8u);               /* 0x14F2E4 bsr $14f3f8 */
    h_14F3F8(m, r);

    if ((rd8(m, a4 + 0x005Eu) & 0x40u) == 0u) { /* 0x14F2E8 bftst {1:1} ; beq */
        r->a[7] += 4u;
        return;
    }
    if ((rd8(m, a4 + 0x005Eu) & 0x20u) == 0u) { /* 0x14F2F0 bftst {2:1} ; beq */
        r->a[7] += 4u;
        return;
    }
    push_long(m, r, 0x0014F2FEu);               /* 0x14F2FA bsr $14fa3c */
    sub_14FA3C(m, r);
    wr32(m, a4 + 0x000Cu, 0x00003B96u);         /* 0x14F2FE move.l #$3b96,$c(a4) */
    r->a[0] = a4 + 0x0034u;                     /* 0x14F306 lea $34(a4),A0 */
    wr32(m, a4 + 0x0020u, r->a[0]);             /* 0x14F30A move.l A0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0x0001u);             /* 0x14F30E move.w #1,$44(a4) */
    r->a[7] += 4u;                              /* 0x14F314 rts */
}

int Ea_15CD48(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a0;

    /* 0x15CD48..0x15CD7C: decide D0 and (maybe) the next state handler. */
    if (rd16(m, a4 + 0x0096u) != 0u) {          /* 0x15CD48 tst.w ; 0x15CD4C beq */
        a0 = rd32(m, a4 + 0x0004u);             /* 0x15CD50 movea.l $4(a4),A0 */
        r->a[0] = a0;
        if (a0 != 0u) {                         /* 0x15CD54 tst.l A0 ; 0x15CD56 beq */
            if (rd16(m, a0 + 0x0010u) != 0u) {  /* 0x15CD5A tst.w $10(a0) ; 0x15CD5E beq */
                uint8_t flags = rd8(m, a0 + 0x0010u);

                if ((flags & 0x10u) != 0u ||    /* 0x15CD62 btst.b #4 ; 0x15CD68 bne */
                    (flags & 0x40u) != 0u) {    /* 0x15CD6C btst.b #6 ; 0x15CD72 bne */
                    /* 0x15CD7E */
                    wr32(m, a4 + 0x001Cu, 0x00150736u);
                    a0 = a4 + 0x0034u;          /* 0x15CD86 lea $34(a4),A0 */
                    wr32(m, a4 + 0x0020u, a0);  /* 0x15CD8A move.l A0,$20(a4) */
                    r->a[0] = a0;
                    wr16(m, a4 + 0x0044u, 0u);  /* 0x15CD8E clr.w $44(a4) */
                    wr16(m, a4 + 0x0056u, 0u);  /* 0x15CD92 move.w #0,$56(a4) */
                    r->d[0] = 1u;               /* 0x15CD98 moveq #1,D0 */
                } else {
                    /* 0x15CD76 subq.w #1,$56(a4) ; 0x15CD7A moveq #0,D0 */
                    wr16(m, a4 + 0x0056u,
                         (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
                    r->d[0] = 0u;
                }
            }
        }
    }

    push_long(m, r, 0x0015CDA0u);               /* 0x15CD9A jsr $14f2e0.l */
    h_14F2E0(m, r);

    return Ea_003AAC(m, r);                     /* 0x15CDA0 jmp $3aac.l */
}
