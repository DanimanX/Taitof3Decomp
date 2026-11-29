/* ROM 0x0B0A92: "the player stands in this panel's reach strip and pressed the
 * call button" branch of the actor script.  It refreshes the actor's ground
 * box through 0x004466 (which also nudges A4+0x4A onto the surface), asks the
 * sector gate 0x0049F2 whether the actor is inside the reachable strip, and
 * probes the facing: for x >= the actor's own x the +x row probe 0x00443C /
 * 0x0BD620 must report a row, otherwise the -x probe 0x004412 / 0x0BD5B6 must.
 * If the actor's recorded limit A4+0xC4/A4+0xC6 no longer covers the row the
 * routine aborts, and a one-shot latch at A5-0x60B4 keeps it to one call.
 *
 * A live hit clears the A4+0x5E state bits, arms the A4+0xCC timer with 0x3C,
 * and picks the follow-up script: 0x0B10C6 when the x distance is <= 0x18,
 * otherwise 0x0B107E for a small distance, or a 1-of-6 ROM pointer from the
 * table at 0x0B0BC8 (index = the A5-0x60CE side * 2 plus the low bit of the
 * 0x001338 PRNG word) for a near one.  The pointer lands in A4+0x1C with the
 * A4+0x34 draw block in A4+0x20 and A4+0x44 cleared; picking 0x0B1024 also
 * sets state bit 5.  A facing mismatch clears the latch instead and installs
 * the plain "wrong button" script 0x0B0E4C.  Every exit ends in the shared
 * tail jump 0x003FE4 = jmp ([$18,A4]), the object's current step body. */
#include "ea_auto.h"

/* bfset/bfclr on the bitfield window at a4+0x5E: bit n counted from the MSB of
 * the first byte (offset 0 = 0x80). */
static void bfset_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

static void bfclr_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);

    wr8(m, a, (uint8_t)(rd8(m, a) & (uint8_t)~(0x80u >> (n & 7u))));
}

/* 0x004412: probe the row under (x = A4+0x46, y-2 = A4+0x4A-2) with 0x0BD5B6
 * and compare its key with the caller's D0.w.  D0-D2 are saved and restored by
 * the movem, so the answer only lives in the condition codes: Z survives when
 * D0.w > key (`clr.w d1`), and the caller's `bne` is not taken.  A0 keeps the
 * row record the probe found.  Returns that Z flag. */
static int h_4412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];               /* 0x004416 move.w d0,d2 */
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004418 move.w $46(a4),d0 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x00441C/0x004420 */
    uint16_t key;

    push_movem(m, r, 0x0007u);                     /* 0x004412 movem.l d0-d2 */
    /* 0x004422 exg.l d1,d0: the probe takes D0.w = depth, D1.w = position. */
    r->d[0] = set_word(r->d[0], y);
    r->d[1] = set_word(r->d[1], x);
    push_long(m, r, 0x00442Au);                    /* 0x004424 jsr $bd5b6 */
    (void)Ea_0BD5B6(m, r);
    key = (uint16_t)r->d[0];                       /* 0x00442A cmp.w d0,d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x004436 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x00443A rts */
    /* 0x00442C ble -> 0x004432 move.w #$ffff,d1 (Z clear); else 0x00442E
     * clr.w d1 (Z set). */
    return (int16_t)d2 > (int16_t)key;
}

/* 0x00443C: the same probe against the other row table (0x0BD620), with the
 * `bge` compare selecting the 0xffff answer.  Z survives when D0.w < key. */
static int h_443C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];               /* 0x004440 move.w d0,d2 */
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004442 move.w $46(a4),d0 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x004446/0x00444A */
    uint16_t key;

    push_movem(m, r, 0x0007u);                     /* 0x00443C movem.l d0-d2 */
    r->d[0] = set_word(r->d[0], y);                /* 0x00444C exg.l d1,d0 */
    r->d[1] = set_word(r->d[1], x);
    push_long(m, r, 0x004454u);                    /* 0x00444E jsr $bd620 */
    (void)Ea_0BD620(m, r);
    key = (uint16_t)r->d[0];                       /* 0x004454 cmp.w d0,d2 */
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x004460 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    r->a[7] += 4u;                                 /* 0x004464 rts */
    /* 0x004456 bge -> 0x00445C move.w #$ffff,d1 (Z clear); else 0x004458
     * clr.w d1 (Z set). */
    return (int16_t)d2 < (int16_t)key;
}

/* 0x004466: refresh the actor's ground box.  Probe 8 units above the actor,
 * store the surface at A4+0xBE and the hit record's four words at
 * A4+0xC0..0xC6, walk A4+0x4A (+0x18000 / -0x10000 as a long) until it reaches
 * the surface, then widen the A4+0xC0 / A4+0xC2 limits with the 0x00456E /
 * 0x004590 answers around the new position.  D0 comes back restored by the
 * `movem.l d0,-(a7) / movem.l (a7)+,d0` pair. */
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
    (void)Ea_00456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    push_long(m, r, 0x0044C6u);                    /* 0x0044C2 bsr.w $4590 */
    (void)Ea_004590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
    r->a[7] += 4u;                                 /* the rts pops our return PC */
}

/* 0x003FE4: jmp ([$18,A4]) -- tail call into the object's current step body.
 * No return address is pushed: the target's rts pops our own caller's PC. */
static int tail_3FE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fn = rd32(m, r->a[4] + 0x18u);

    if (fn == 0x000B0BE0u)
        return Ea_0B0BE0(m, r);
    return -1;
}

int Ea_0B0A92(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    push_long(m, r, 0x0B0A96u);                    /* 0x0B0A92 jsr $4466.w */
    h_4466(m, r);
    push_long(m, r, 0x0B0A9Au);                    /* 0x0B0A96 jsr $49f2.w */
    (void)Ea_0049F2(m, r);
    if ((uint16_t)r->d[0] != 0u)                   /* 0x0B0A9A tst.w / bne */
        goto L_0BA2;
    if ((int16_t)(uint16_t)r->d[1] < 0x0020)       /* 0x0B0AA0 cmpi/blt */
        goto L_0BA2;
    if ((int16_t)(uint16_t)r->d[1] > 0x012C)       /* 0x0B0AA8 cmpi/bgt */
        goto L_0BA2;
    if (rd16(m, a4 + 0xCCu) != 0u)                 /* 0x0B0AB0 tst.w $cc / bne */
        goto L_0BA2;
    push_long(m, r, 0x0B0ABCu);                    /* 0x0B0AB8 jsr $471a.w */
    (void)Ea_00471A(m, r);
    {                                              /* 0x0B0ABC sub.w $4a(a4),d1 */
        uint16_t t = (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au));

        if ((int16_t)t < 0)                        /* 0x0B0AC0 bge / neg.w d1 */
            t = (uint16_t)(0u - t);
        r->d[1] = set_word(r->d[1], t);
    }
    if ((int16_t)(uint16_t)r->d[1] > 0x0010)       /* 0x0B0AC4 cmpi/bgt */
        goto L_0BA2;

    r->d[2] = set_word(r->d[2], 0u);               /* 0x0B0ACC clr.w d2 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x46u)) /* 0x0B0ACE */
        goto L_0AF0;
    r->d[2] ^= 1u;                                 /* 0x0B0AD4 bchg.b #$0,d2 */
    push_long(m, r, 0x0B0ADCu);                    /* 0x0B0AD8 jsr $443c.w */
    if (!h_443C(m, r))                             /* 0x0B0ADC bne.w */
        goto L_0BA2;
    if ((int16_t)rd16(m, a4 + 0xC6u) >= 0)         /* 0x0B0AE0 tst.w $c6 / bge */
        goto L_0B06;
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC2u)) /* 0x0B0AE6 */
        goto L_0BA2;
    goto L_0B06;                                   /* 0x0B0AEE bra.b */

L_0AF0:
    push_long(m, r, 0x0B0AF4u);                    /* 0x0B0AF0 jsr $4412.w */
    if (!h_4412(m, r))                             /* 0x0B0AF4 bne.w */
        goto L_0BA2;
    if ((int16_t)rd16(m, a4 + 0xC4u) >= 0)         /* 0x0B0AF8 tst.w $c4 / bge */
        goto L_0B06;
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC0u)) /* 0x0B0AFE */
        goto L_0BA2;

L_0B06:
    /* 0x0B0B06 cmpi.w #$1,-$60b4(a5) ; bge.w $b0ba2 */
    if ((int16_t)rd16(m, a5 - 0x60B4u) >= 1)
        goto L_0BA2;
    wr16(m, a5 - 0x60B4u, (uint16_t)(rd16(m, a5 - 0x60B4u) + 1u)); /* 0x0B0B10 */
    bfclr_5e(m, a4, 6u);                           /* 0x0B0B14 */
    bfclr_5e(m, a4, 7u);                           /* 0x0B0B1A */
    bfclr_5e(m, a4, 2u);                           /* 0x0B0B20 */
    bfset_5e(m, a4, 13u);                          /* 0x0B0B26 */
    bfclr_5e(m, a4, 5u);                           /* 0x0B0B2C */
    wr16(m, a4 + 0xCCu, 0x003Cu);                  /* 0x0B0B32 move.w #$3c */
    {                                              /* 0x0B0B38 sub.w $46(a4),d0 */
        uint16_t t = (uint16_t)((uint16_t)r->d[0] - rd16(m, a4 + 0x46u));

        if ((int16_t)t < 0)                        /* 0x0B0B3C bge / neg.w d0 */
            t = (uint16_t)(0u - t);
        r->d[0] = set_word(r->d[0], t);
    }
    /* 0x0B0B40 cmpi.w #$18,d0 ; bgt.b $b0b52 */
    if ((int16_t)(uint16_t)r->d[0] <= 0x0018) {
        wr16(m, a4 + 0xACu, (uint16_t)r->d[2]);    /* 0x0B0B46 move.w d2,$ac */
        r->d[0] = 0x000B10C6u;                     /* 0x0B0B4A move.l #$b10c6 */
        goto L_0B80;                               /* 0x0B0B50 bra.b */
    }
    /* 0x0B0B52 cmp.w $ac(a4),d2 ; bne.b $b0ba6 */
    if ((uint16_t)r->d[2] != rd16(m, a4 + 0xACu))
        goto L_0BA6;
    /* 0x0B0B58 cmpi.w #$30,d0 ; bgt.b $b0b66 */
    if ((int16_t)(uint16_t)r->d[0] <= 0x0030) {
        r->d[0] = 0x000B107Eu;                     /* 0x0B0B5E move.l #$b107e */
        goto L_0B80;                               /* 0x0B0B64 bra.b */
    }
    /* 0x0B0B66 move.w -$60ce(a5),d1 ; 0x0B0B6A lsl.w #$1,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 - 0x60CEu) << 1));
    push_long(m, r, 0x0B0B72u);                    /* 0x0B0B6C jsr $1338.l */
    (void)Ea_001338(m, r);
    /* 0x0B0B72 andi.w #$1,d0 ; 0x0B0B76 add.w d1,d0 ;
     * 0x0B0B78 move.l $b0bc8(pc,d0.w),d0 (scale 4, table at 0x0B0BC8). */
    {
        uint16_t idx = (uint16_t)(((uint16_t)r->d[0] & 1u) + (uint16_t)r->d[1]);

        r->d[0] = rd32(m, 0x000B0BC8u + (uint32_t)(int32_t)(int16_t)idx * 4u);
    }

L_0B80:
    /* 0x0B0B80 move.l d0,$1c(a4) ; 0x0B0B84 lea.l $34(a4),a0 ;
     * 0x0B0B88 move.l a0,$20(a4) ; 0x0B0B8C clr.w $44(a4) */
    wr32(m, a4 + 0x1Cu, r->d[0]);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    /* 0x0B0B90 cmpi.l #$b1024,d0 ; bne.b $b0ba2 */
    if (r->d[0] != 0x000B1024u)
        goto L_0BA2;
    bfset_5e(m, a4, 5u);                           /* 0x0B0B98 */
    goto L_0BA2;                                   /* 0x0B0B9E jmp $3fe4.w */

L_0BA6:
    /* 0x0B0BA6 clr.w -$60b4(a5) ; 0x0B0BAA bfclr $5e(a4){13:1} ;
     * 0x0B0BB0 move.l #$b0e4c,$1c(a4) ; 0x0B0BB8 lea.l $34(a4),a0 ;
     * 0x0B0BBC move.l a0,$20(a4) ; 0x0B0BC0 clr.w $44(a4) */
    wr16(m, a5 - 0x60B4u, 0u);
    bfclr_5e(m, a4, 13u);
    wr32(m, a4 + 0x1Cu, 0x000B0E4Cu);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    /* 0x0B0BC4 jmp $3fe4.w */

L_0BA2:
    /* 0x0B0BA2 jmp $3fe4.w */
    return tail_3FE4(m, r);
}
