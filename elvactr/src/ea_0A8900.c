/* ROM 0x0A8900: state-table entry (D7.w = 0x10) into the actor's floor-follow
 * step: probe the ground under the actor (0x04512/0x04540), and when the step
 * is at least 8 units, refresh the ground box (0x04466) and nudge A4+0x46 by
 * the actor's vertical speed towards the surface, clamped with the box limits.
 * The step then tail-jumps through the object's handler slot
 * (0x03FDE -> *A4+0x14, 0x03FE4 -> *A4+0x18). */
#include "ea_auto.h"

/* 0x00456E: hand (x, y-0x28..y-2) to the 0x0BDB38 range lookup, then pop the
 * answer key into D0.w and the answer record pointer into A0. */
static void h_456E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x00456E */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004572 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x004578 subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00457C subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x00457E */
    push_word(m, r, lo);                           /* 0x004580 */
    push_word(m, r, x);                            /* 0x004582 */
    push_long(m, r, 0x00458Au);                    /* 0x004584 jsr $bdb38 */
    (void)Ea_0BDB38(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x00458A move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x00458C movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x00458E rts */
    r->a[7] += 4u;
}

/* 0x004590: the same lookup through 0x0BDD0E. */
static void h_4590(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004590 */
    uint16_t y = rd16(m, a4 + 0x4Au);              /* 0x004594 */
    uint16_t lo = (uint16_t)(y - 0x28u);           /* 0x00459A subi.w #$28,d1 */
    uint16_t hi = (uint16_t)(y - 2u);              /* 0x00459E subq.w #$2,d2 */

    push_word(m, r, hi);                           /* 0x0045A0 */
    push_word(m, r, lo);                           /* 0x0045A2 */
    push_word(m, r, x);                            /* 0x0045A4 */
    push_long(m, r, 0x0045ACu);                    /* 0x0045A6 jsr $bdd0e */
    (void)Ea_0BDD0E(m, r);
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));  /* 0x0045AC move.w (a7)+,d0 */
    r->a[7] += 2u;
    r->a[0] = rd32(m, r->a[7]);                    /* 0x0045AE movea.l (a7)+,a0 */
    r->a[7] += 4u;                                 /* 0x0045B0 rts */
    r->a[7] += 4u;
}

/* 0x004466: refresh the actor's ground box. Probe 8 units above the actor,
 * store the surface at A4+0xBE and the record's four words at A4+0xC0..0xC6,
 * walk A4+0x4A by +0x18000 / -0x10000 (long) towards the surface, then widen
 * the A4+0xC0 / A4+0xC2 limits with the 0x0BDB38 / 0x0BDD0E answers. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x004466 move.w $46(a4),d0 ; 0x00446A move.w $4a(a4),d1 ;
     * 0x00446E addi.w #$0,d0 ; 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u));
    push_long(m, r, 0x00447Cu);                    /* 0x004476 jsr $bd9f2 */
    (void)Ea_0BD9F2(m, r);
    /* 0x00447C move.w d0,$be(a4) ; 0x004480..0x004490 the record words */
    wr16(m, a4 + 0xBEu, (uint16_t)r->d[0]);
    wr16(m, a4 + 0xC0u, rd16(m, r->a[0]));
    wr16(m, a4 + 0xC2u, rd16(m, r->a[0] + 2u));
    wr16(m, a4 + 0xC4u, rd16(m, r->a[0] + 4u));
    wr16(m, a4 + 0xC6u, rd16(m, r->a[0] + 6u));
    /* 0x004496 cmp.w $4a(a4),d0 ; beq ; blt -> down, else up */
    if ((int16_t)(uint16_t)r->d[0] != (int16_t)rd16(m, a4 + 0x4Au)) {
        if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x4Au))
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) - 0x00010000u); /* 0x0044A8 */
        else
            wr32(m, a4 + 0x4Au, rd32(m, a4 + 0x4Au) + 0x00018000u); /* 0x00449E */
    }
    /* 0x0044B0 movem.l d0,-(a7) ; 0x0044B4 bsr.w $456e */
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x0044B8u);
    h_456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    /* 0x0044C2 bsr.w $4590 */
    push_long(m, r, 0x0044C6u);
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* 0x004512: probe the map cell D0.w/D1.w above the actor through 0x0BD8A4 and
 * return the height difference of the record's first two words in D0.w
 * (0..0x7FFF). D2/D3 are saved; the caller's D0/D1 words ride along in the
 * EXG.L swap. */
static void h_4512(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t t;

    r->a[7] = sp - 8u;                                /* 0x004512 movem.l d2-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);   /* 0x004516 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);   /* 0x004518 move.w d1,d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u)); /* 0x00451A */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au)); /* 0x00451E */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x004522 subq.w */
    t = r->d[0];                                      /* 0x004524 exg.l d1,d0 */
    r->d[0] = r->d[1];
    r->d[1] = t;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2])); /* 0x004526 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3])); /* 0x004528 */
    push_long(m, r, 0x004530u);                       /* 0x00452A jsr $bd8a4 */
    (void)Ea_0BD8A4(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0] + 2u) - rd16(m, r->a[0]))); /* 0x004530..0x004534 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x7FFFu));              /* 0x004536 */
    r->d[2] = rd32(m, r->a[7] + 0u);                  /* 0x00453A movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                    /* 0x00453E rts */
}

/* 0x004540: the same probe through 0x0BD9C8 (the cell one row lower). */
static void h_4540(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t sp = r->a[7];
    uint32_t t;

    r->a[7] = sp - 8u;                                /* 0x004540 movem.l d2-d3,-(a7) */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    r->d[2] = set_word(r->d[2], (uint16_t)r->d[0]);   /* 0x004544 move.w d0,d2 */
    r->d[3] = set_word(r->d[3], (uint16_t)r->d[1]);   /* 0x004546 move.w d1,d3 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u)); /* 0x004548 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x4Au)); /* 0x00454C */
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] - 1u)); /* 0x004550 subq.w */
    t = r->d[0];                                      /* 0x004552 exg.l d1,d0 */
    r->d[0] = r->d[1];
    r->d[1] = t;
    r->d[1] = set_word(r->d[1], (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[2])); /* 0x004554 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[3])); /* 0x004556 */
    push_long(m, r, 0x00455Eu);                       /* 0x004558 jsr $bd9c8 */
    (void)Ea_0BD9C8(m, r);
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, r->a[0] + 2u) - rd16(m, r->a[0]))); /* 0x00455E..0x004562 */
    r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] & 0x7FFFu));              /* 0x004564 */
    r->d[2] = rd32(m, r->a[7] + 0u);                  /* 0x004568 movem.l (a7)+,d2-d3 */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[7] += 4u;                                    /* 0x00456C rts */
}

int Ea_0A8900(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x0A8900 move.w #$10,d7 ; 0x0A8904 bra.b $a8918 */
    r->d[7] = set_word(r->d[7], 0x0010u);

    /* 0x0A8918 moveq #$0,d0 ; 0x0A891A moveq #$0,d1 */
    r->d[0] = 0u;
    r->d[1] = 0u;

    /* 0x0A891C tst.w $ac(a4) ; 0x0A8920 beq.b $a8928 (facing)
     * 0x0A8922 jsr $4512.w / 0x0A8928 jsr $4540.w */
    if ((int16_t)rd16(m, a4 + 0xACu) != 0) {
        push_long(m, r, 0x000A8926u);
        h_4512(m, r);
    } else {
        push_long(m, r, 0x000A892Cu);
        h_4540(m, r);
    }

    /* 0x0A892C cmpi.w #$8,d0 ; 0x0A8930 blt.b $a897a: under 8 units of drop
     * the actor only dispatches. */
    if ((int16_t)(uint16_t)r->d[0] >= 8) {
        /* 0x0A8932 jsr $4466.w: refresh the ground box */
        push_long(m, r, 0x000A8936u);
        h_4466(m, r);

        /* 0x0A8936 move.l $64(a4),d0 ; 0x0A893A tst.w $ac(a4) ;
         * 0x0A893E beq.b $a8942 ; 0x0A8940 neg.l d0 */
        r->d[0] = rd32(m, a4 + 0x64u);
        if ((int16_t)rd16(m, a4 + 0xACu) != 0)
            r->d[0] = (uint32_t)(-(int32_t)r->d[0]);

        /* 0x0A8942 add.l d0,$46(a4) ; 0x0A8946 move.w $46(a4),d0 */
        wr32(m, a4 + 0x46u, rd32(m, a4 + 0x46u) + r->d[0]);
        r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));

        /* 0x0A894A tst.w $ac(a4) ; 0x0A894E beq.b $a8968 */
        if ((int16_t)rd16(m, a4 + 0xACu) == 0) {
            /* 0x0A8968 tst.w $c6(a4) ; 0x0A896C bge.b $a897a */
            if ((int16_t)rd16(m, a4 + 0xC6u) < 0) {
                /* 0x0A896E add.w d7,d0 ; 0x0A8970 sub.w $c2(a4),d0 ;
                 * 0x0A8974 ble.b $a897a */
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC2u)));
                if ((int16_t)(uint16_t)r->d[0] > 0)
                    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) - (uint16_t)r->d[0])); /* 0x0A8976 */
            }
        } else {
            /* 0x0A8950 tst.w $c4(a4) ; 0x0A8954 bge.b $a897a */
            if ((int16_t)rd16(m, a4 + 0xC4u) < 0) {
                /* 0x0A8956 neg.w d7 ; 0x0A8958 add.w d7,d0 ;
                 * 0x0A895A sub.w $c0(a4),d0 ; 0x0A895E bge.b $a897a */
                r->d[7] = set_word(r->d[7], (uint16_t)(0u - (uint16_t)r->d[7]));
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->d[7]));
                r->d[0] = set_word(r->d[0], (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0xC0u)));
                if ((int16_t)(uint16_t)r->d[0] < 0) {
                    uint16_t v = (uint16_t)(0u - (uint16_t)r->d[0]);
                    r->d[0] = set_word(r->d[0], v);    /* 0x0A8960 neg.w d0 */
                    wr16(m, a4 + 0x46u, (uint16_t)(rd16(m, a4 + 0x46u) + v)); /* 0x0A8962 */
                }
            }
        }
    }

    /* 0x0A897A jmp $3fde.w: 0x03FDE jmp ([$14,a4]), and 0x03FE4 (the handler
     * slot's trampoline) jmp ([$18,a4]). A tail jump pushes no return address,
     * so the callee's rts pops ours. */
    {
        uint32_t target = rd32(m, a4 + 0x14u);
        for (unsigned hop = 0; hop < 4u && target == 0x00003FE4u; ++hop)
            target = rd32(m, a4 + 0x18u);
        if (target != 0x000A8BA4u)
            return -1;                             /* handler not decompiled */
        return Ea_0A8BA4(m, r);
    }
}
