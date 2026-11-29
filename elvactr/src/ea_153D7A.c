/* ROM 0x153D7A: one pass of the 0x153A10 object state step - probe the object
 * (0x150302), play its entry/exit sound through 0x393C, run the 0x150B26 gate,
 * pick a sound variant from a 0x2F3A table index (0x0BDE8C), slide A4+0x64 by
 * 0x500, then publish the +0xBA flip word to A5+0x3794 and hand the object to
 * the render step 0x0A66EC / 0x14F316, tail-jumping into 0x003AAC.
 *
 *   153D7A  move.l $64(a4),d0 ; cmp2.l $153fa8(pc),d0 ; bcs.w $153d8e
 *   153D88  move.w #0,$56(a4)
 *   153D8E  jsr $150302.l ; beq.w $153db6
 *   153D98..0x153DB2  clear +0x56, arm handler 0x153A10 at +0x1C, +0x20 = A4+0x34,
 *                     clr.w +0x44 ; bra.w $153f38
 *   153DB6..0x153E08  (D0 == 0) +0x96 gate, object +0x10 bits 4/6 -> re-arm at
 *                     0x153DEC (D0 = 1) or dec.w +0x56 (D0 = 0) ; bne.w $153f40
 *   153E0C..0x153EBE  object +0x11/bit0, +0x10/bit7 -> sound 0x159/0x15a, then
 *                     0x150B26 and the 0x2F3A call with table 0x153EA6 + 3
 *   153EC0..0x153F0E  same block with table 0x153EFA + 0x14
 *   153F12..0x153F30  clear object +0x10, +0x96, then +0x64 +=/-= 0x500 by +0xBA
 *   153F38..0x153F6A  while w(+0x56) > 0: clear +0x64, re-arm 0x153A10, 0x0A6954,
 *                     clear the object pointer +0x04
 *   153F6A..0x153FA4  A5+0x3795 = ~w(+0xBA), 0x0A66EC, clear obj +0x10, 0x14F316
 *   153FA4  jmp $3aac.l
 *
 * A4 is never written; A5 is read-only. Every path ends in the tail jump, so
 * the callee's rts pops the caller's return address (A7 = entry SP + 4). */
#include "ea_auto.h"

/* cmp2.l (ea),Dn: C is set when Dn lies outside the long bounds {lo,hi} read
 * at ea and ea+4; the range is wrapped when lo > hi and a value equal to
 * either bound is inside. The 68k core (m68k_in.c chk2cmp2) compares the
 * bounds as signed 32-bit values. (Same shape as cmp2_w_out in ea_150302.c.) */
static int cmp2_l_out(const f3mem_t *m, uint32_t ea, uint32_t v)
{
    int32_t lo = (int32_t)rd32(m, ea), hi = (int32_t)rd32(m, ea + 4u);
    int32_t s = (int32_t)v;

    return (lo <= hi) ? !(s >= lo && s <= hi) : !(s > hi || s < lo);
}

/* 0x00393C ends by picking the per-id initialiser from the 0xA6352 pointer
 * table at ((id-1)&0xFF) and calling it through A1 (D0 is saved around the
 * call). Ea_00393C's dispatch knows five of those entries but not the two this
 * routine stages: id 0x159 -> 0x15DA8A and id 0x15A -> 0x15DA7C. Both are
 * translated, so finish the dispatch here with the ROM's jsr frame (the
 * initialiser tail-jumps into 0x003A4A, whose rts pops 0x0039B2).
 *
 * A successful creation is the only case that reaches the initialiser: 0x00393C
 * links the new block at the head of the A5-0x60E2 list, so a head that moved
 * means one was built. Its movem.l epilogue restores d1/d2/a0-a2/a4 but not A6,
 * so A6 keeps whatever the initialiser leaves (0x3A7A, from 0x003A4A). */
static void s_obj_init_393c(const f3mem_t *m, f3regs_t *r, uint32_t obj,
                            uint32_t entry)
{
    uint32_t d0 = r->d[0], d1 = r->d[1];
    uint32_t a0 = r->a[0], a1 = r->a[1], a2 = r->a[2], a4 = r->a[4];

    r->a[4] = obj;
    push_long(m, r, 0x0039B2u);                    /* 0x0039B0 jsr (a1) */
    if (entry == 0x0015DA7Cu)
        (void)Ea_15DA7C(m, r);
    else
        (void)Ea_15DA8A(m, r);
    r->d[0] = d0;                                  /* 0x0039B2 movem.l (a7)+,d0 */
    r->d[1] = d1;
    r->a[0] = a0;
    r->a[1] = a1;
    r->a[2] = a2;
    r->a[4] = a4;
}

int Ea_153D7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];
    uint32_t a0, head, obj, entry;
    int32_t idx;

    /* 0x153D7A move.l $64(a4),d0 ; 0x153D7E cmp2.l $153fa8(pc),d0 ; bcs.w $153d8e.
     * CMP2's PC-relative base is the displacement word at 0x153D82, so the
     * bounds sit at 0x153D82+0x228 = 0x153FAA: {0xFFFF7FFF, 0x00008000}. */
    r->d[0] = rd32(m, a4 + 0x0064u);
    if (!cmp2_l_out(m, 0x153D82u + 0x228u, r->d[0]))
        wr16(m, a4 + 0x0056u, 0u);                 /* 0x153D88 move.w #0,$56(a4) */

    /* 0x153D8E jsr $150302.l ; 0x153D94 beq.w $153db6 */
    push_long(m, r, 0x153D94u);
    if (Ea_150302(m, r) < 0)
        return -1;
    if (r->d[0] != 0u) {
        /* 0x153D98 re-arm the state at 0x153A10 */
        wr16(m, a4 + 0x0056u, 0u);                 /* 0x153D98 move.w #0,$56(a4) */
        wr32(m, a4 + 0x001Cu, 0x00153A10u);        /* 0x153D9E move.l #$153a10,$1c(a4) */
        a0 = a4 + 0x0034u;                         /* 0x153DA6 lea $34(a4),a0 */
        r->a[0] = a0;
        wr32(m, a4 + 0x0020u, a0);                 /* 0x153DAA move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x153DAE clr.w $44(a4) */
        goto L_153F38;                             /* 0x153DB2 bra.w $153f38 */
    }

    /* 0x153DB6 tst.w $96(a4) ; beq.w $153e08 */
    if (rd16(m, a4 + 0x0096u) == 0u)
        goto L_153E08;
    a0 = rd32(m, a4 + 0x0004u);                    /* 0x153DBE movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (a0 == 0u)                                  /* 0x153DC2 tst.l a0 ; beq.w */
        goto L_153E08;
    if (rd16(m, a0 + 0x0010u) == 0u)                /* 0x153DC8 tst.w $10(a0) ; beq.w */
        goto L_153E08;
    if ((rd8(m, a0 + 0x0010u) & 0x10u) != 0u)      /* 0x153DD0 btst.b #4,$10(a0) */
        goto L_153DEC;                             /* 0x153DD6 bne.w $153dec */
    if ((rd8(m, a0 + 0x0010u) & 0x40u) != 0u)      /* 0x153DDA btst.b #6,$10(a0) */
        goto L_153DEC;                             /* 0x153DE0 bne.w $153dec */
    wr16(m, a4 + 0x0056u,                          /* 0x153DE4 subq.w #1,$56(a4) */
         (uint16_t)(rd16(m, a4 + 0x0056u) - 1u));
    r->d[0] = 0u;                                  /* 0x153DE8 moveq #0,d0 */
    goto L_153E08;                                 /* 0x153DEA bra.b $153e08 */

L_153DEC:
    /* 0x153DEC re-arm the state at 0x153A10 */
    wr32(m, a4 + 0x001Cu, 0x00153A10u);            /* 0x153DEC move.l #$153a10,$1c(a4) */
    a0 = a4 + 0x0034u;                             /* 0x153DF4 lea $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                     /* 0x153DF8 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                     /* 0x153DFC clr.w $44(a4) */
    wr16(m, a4 + 0x0056u, 0u);                     /* 0x153E00 move.w #0,$56(a4) */
    r->d[0] = 1u;                                  /* 0x153E06 moveq #1,d0 */

L_153E08:
    /* 0x153E08 bne.w $153f40 - Z is the one left by the last D0 producer
     * (0x150302's return, moveq #0 or moveq #1 above), so test D0 itself. */
    if (r->d[0] != 0u)
        goto L_153F40;

    a0 = rd32(m, a4 + 0x0004u);                    /* 0x153E0C movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0010u) == 0u)               /* 0x153E10 tst.w $10(a0) ; beq.w */
        goto L_153F38;                             /* 0x153E14 beq.w $153f38 */
    if ((rd8(m, a0 + 0x0011u) & 0x01u) != 0u)      /* 0x153E18 btst.b #0,$11(a0) */
        goto L_153EC0;                             /* 0x153E1E bne.w $153ec0 */
    if ((rd8(m, a0 + 0x0010u) & 0x80u) == 0u)      /* 0x153E22 btst.b #7,$10(a0) */
        goto L_153EC0;                             /* 0x153E28 beq.w $153ec0 */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0x0016u)); /* 0x153E2C move.w $16(a0),d0 */
    /* 0x153E30 addi.w #0,d0 sets only flags, which the next btst overwrites. */
    if ((rd8(m, a0 + 0x0010u) & 0x02u) != 0u) {    /* 0x153E34 btst.b #1,$10(a0) */
        /* 0x153E3E: effect block 0x159 at A5-0x60C6/A5-0x60C4/A5-0x60C2 */
        wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x0014u));        /* 0x153E3E */
        wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);            /* 0x153E44 */
        wr16(m, a5 - 0x60C2u, 0x0159u);                      /* 0x153E48 */
        head = rd32(m, a5 - 0x60E2u);
        push_long(m, r, 0x153E54u);
        if (Ea_00393C(m, r) < 0)                             /* 0x153E4E jsr $393c */
            return -1;
        obj = rd32(m, a5 - 0x60E2u);
        if (obj != head) {
            entry = rd32(m, 0x000A6352u +
                (uint32_t)(((rd16(m, a5 - 0x60C2u) - 1u) & 0x00FFu) * 4u));
            if (entry == 0x0015DA7Cu || entry == 0x0015DA8Au)
                s_obj_init_393c(m, r, obj, entry);
        }
        goto L_153E6C;                                       /* 0x153E54 bra.b */
    }

    wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x0014u));  /* 0x153E56 */
    wr16(m, a5 - 0x60C4u, (uint16_t)r->d[0]);      /* 0x153E5C */
    wr16(m, a5 - 0x60C2u, 0x015Au);                /* 0x153E60 move.w #$15a */
    head = rd32(m, a5 - 0x60E2u);
    push_long(m, r, 0x153E6Cu);
    if (Ea_00393C(m, r) < 0)                       /* 0x153E66 jsr $393c */
        return -1;
    obj = rd32(m, a5 - 0x60E2u);
    if (obj != head) {
        entry = rd32(m, 0x000A6352u +
            (uint32_t)(((rd16(m, a5 - 0x60C2u) - 1u) & 0x00FFu) * 4u));
        if (entry == 0x0015DA7Cu || entry == 0x0015DA8Au)
            s_obj_init_393c(m, r, obj, entry);
    }

L_153E6C:
    /* 0x153E6C movem.l d0-d1/a0,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    push_long(m, r, 0x153E76u);
    if (Ea_150B26(m, r) < 0)                       /* 0x153E70 jsr $150b26 */
        return -1;
    if (r->d[0] != 0u)                             /* 0x153E76 bne.w $153eb6 */
        goto L_153EB6;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x153E7A move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x153E7E move.w $46(a4),d0 */
    push_long(m, r, 0x153E88u);
    if (Ea_0BDE8C(m, r) < 0)                       /* 0x153E82 jsr $0bde8c */
        return -1;
    r->d[1] = set_word(r->d[1], 0x0003u);          /* 0x153E88 move.w #3,d1 */
    r->a[0] = 0x153EA6u;                           /* 0x153E8C lea $153ea6(pc),a0 */
    /* 0x153E90 nop ; 0x153E92 move.w (a0,d0.w*2),d0 (word index, scale 2) */
    idx = (int16_t)(uint16_t)r->d[0];
    r->d[0] = set_word(r->d[0], rd16(m, (uint32_t)(0x153EA6 + idx * 2)));
    r->d[1] = set_word(r->d[1],                     /* 0x153E96 add.w d0,d1 */
                       (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0]));
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x153E98 move.w d1,-(a7) */
    push_long(m, r, 0x153EA0u);
    if (Ea_002F3A(m, r) < 0)                        /* 0x153E9A jsr $2f3a */
        return -1;
    r->a[7] += 2u;                                  /* 0x153EA0 lea 2(a7),a7 */
    goto L_153EBA;                                  /* 0x153EA4 bra.b $153eba */

L_153EB6:
    /* 0x153EB6 tst.w #3 changes only flags, and the movem/bra ignore them. */

L_153EBA:
    /* 0x153EBA movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    goto L_153F12;                                  /* 0x153EBE bra.b $153f12 */

L_153EC0:
    /* 0x153EC0 movem.l d0-d1/a0,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    push_long(m, r, 0x153ECAu);
    if (Ea_150B26(m, r) < 0)                        /* 0x153EC4 jsr $150b26 */
        return -1;
    if (r->d[0] != 0u)                              /* 0x153ECA bne.w $153f0a */
        goto L_153F0A;

    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x153ECE move.w $4a(a4),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x153ED2 move.w $46(a4),d0 */
    push_long(m, r, 0x153EDCu);
    if (Ea_0BDE8C(m, r) < 0)                        /* 0x153ED6 jsr $0bde8c */
        return -1;
    r->d[1] = set_word(r->d[1], 0x0014u);           /* 0x153EDC move.w #$14,d1 */
    r->a[0] = 0x153EFAu;                            /* 0x153EE0 lea $153efa(pc),a0 */
    idx = (int16_t)(uint16_t)r->d[0];               /* 0x153EE6 move.w (a0,d0.w*2),d0 */
    r->d[0] = set_word(r->d[0], rd16(m, (uint32_t)(0x153EFA + idx * 2)));
    r->d[1] = set_word(r->d[1],                     /* 0x153EEA add.w d0,d1 */
                       (uint16_t)((uint16_t)r->d[1] + (uint16_t)r->d[0]));
    push_word(m, r, (uint16_t)r->d[1]);             /* 0x153EEC move.w d1,-(a7) */
    push_long(m, r, 0x153EF4u);
    if (Ea_002F3A(m, r) < 0)                        /* 0x153EEE jsr $2f3a */
        return -1;
    r->a[7] += 2u;                                  /* 0x153EF4 lea 2(a7),a7 */
    goto L_153F0E;                                  /* 0x153EF8 bra.b $153f0e */

L_153F0A:
    /* 0x153F0A tst.w #$14 changes only flags, and the movem ignores them. */

L_153F0E:
    /* 0x153F0E movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

L_153F12:
    wr16(m, r->a[0] + 0x0010u, 0u);                 /* 0x153F12 move.w #0,$10(a0) */
    wr16(m, a4 + 0x0096u, 0u);                      /* 0x153F18 move.w #0,$96(a4) */
    if (rd16(m, a4 + 0x00BAu) == 0u)                /* 0x153F1E tst.w $ba(a4) */
        goto L_153F30;                              /* 0x153F22 beq.w $153f30 */
    wr32(m, a4 + 0x0064u,                           /* 0x153F26 subi.l #$500,$64(a4) */
         rd32(m, a4 + 0x0064u) - 0x0500u);
    goto L_153F38;                                  /* 0x153F2E bra.b $153f38 */

L_153F30:
    wr32(m, a4 + 0x0064u,                           /* 0x153F30 addi.l #$500,$64(a4) */
         rd32(m, a4 + 0x0064u) + 0x0500u);

L_153F38:
    /* 0x153F38 tst.w $56(a4) ; 0x153F3C bgt.w $153f6a (signed) */
    if ((int16_t)rd16(m, a4 + 0x0056u) > 0)
        goto L_153F6A;

L_153F40:
    wr32(m, a4 + 0x0064u, 0u);                      /* 0x153F40 move.l #0,$64(a4) */
    wr32(m, a4 + 0x001Cu, 0x00153A10u);             /* 0x153F48 move.l #$153a10,$1c(a4) */
    a0 = a4 + 0x0034u;                              /* 0x153F50 lea $34(a4),a0 */
    r->a[0] = a0;
    wr32(m, a4 + 0x0020u, a0);                      /* 0x153F54 move.l a0,$20(a4) */
    wr16(m, a4 + 0x0044u, 0u);                      /* 0x153F58 clr.w $44(a4) */
    push_long(m, r, 0x153F62u);
    if (Ea_0A6954(m, r) < 0)                        /* 0x153F5C jsr $0a6954 */
        return -1;
    wr32(m, a4 + 0x0004u, 0u);                      /* 0x153F62 move.l #0,$4(a4) */

L_153F6A:
    r->a[2] = a5 + 0x3794u;                         /* 0x153F6A lea $3794(a5),a2 */
    /* 0x153F6E move.w $ba(a4),d0 ; 0x153F72 eori.w #$ffff,d0 ;
     * 0x153F76 move.w d0,$1(a2) */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a4 + 0x00BAu) ^ 0xFFFFu));
    wr16(m, r->a[2] + 1u, (uint16_t)r->d[0]);
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x0046u)); /* 0x153F7A move.w $46(a4),d0 */
    r->d[1] = set_word(r->d[1], rd16(m, a4 + 0x004Au)); /* 0x153F7E move.w $4a(a4),d1 */
    r->d[1] = set_word(r->d[1],                      /* 0x153F82 subq.w #2,d1 */
                       (uint16_t)((uint16_t)r->d[1] - 2u));
    r->d[4] = set_word(r->d[4], rd16(m, a4 + 0x00CCu)); /* 0x153F84 move.w $cc(a4),d4 */
    push_long(m, r, 0x153F8Eu);
    if (Ea_0A66EC(m, r) < 0)                        /* 0x153F88 jsr $0a66ec */
        return -1;

    a0 = rd32(m, a4 + 0x0004u);                     /* 0x153F8E movea.l $4(a4),a0 */
    r->a[0] = a0;
    if (a0 != 0u)                                   /* 0x153F92 tst.l a0 ; beq.w */
        wr16(m, a0 + 0x0010u, 0u);                  /* 0x153F98 move.w #0,$10(a0) */
    push_long(m, r, 0x153FA4u);
    if (Ea_14F316(m, r) < 0)                        /* 0x153F9E jsr $14f316 */
        return -1;
    return Ea_003AAC(m, r);                         /* 0x153FA4 jmp $3aac.l */
}
