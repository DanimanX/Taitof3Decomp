/* ROM 0x157CE6: one state step of the "exit / elevator" object at A4+4.
 * First refresh the object (0x157E1A), then consume the event word the object
 * wrote into +0x10: at +0x56 == 4 without the 0x200 flag a -1 is left in
 * A4+0xBA, the event is cleared, and a 0x1000 event ends the step. Otherwise
 * play sound 0x15A/0x159 at the object origin, and - if the object is still on
 * screen (0x150B26 returns 0) - play the terrain sound 3 or 0xE3 picked by the
 * map cell under the object. Then either re-arm the object with 0x157E9C /
 * 0x157ED6 (by A4+0xBA) and release its anim block, or skip straight to the
 * visibility update; finally 0x14F2E0 and the tail step 0x003AAC.
 *
 *   157CE6  bsr.w $157E1A ; A0 = *(A4+4)
 *   157CEE  if (word A0+0x10 == 0) goto 157DBA
 *   157CF6  D0.w = A0+0x10 ; A4+0x56 -= 1
 *   157CFE  if (A4+0x56 == 4 && !(D0 & 0x200)) A4+0xBA = -1
 *   157D16  D0.w = A0+0x10 ; A0+0x10 = 0 ; if (D0 & 0x1000) goto 157DBA
 *   157D28  A5-0x60C6/0x60C4 = A0+0x14/0x16, A5-0x60C2 = 0x15A|0x159, jsr 0x393C
 *   157D62  A4+0x96 = 0 ; save D0 D1 A0 ; jsr 0x150B26
 *   157D72  if (D0 != 0) goto 157DB2          (off screen: no terrain sound)
 *   157D76  jsr 0x0BDE8C(A4+0x46, A4+0x4A)    (map cell nibble)
 *   157D84  D1.w = 3 + word[0x157DA2 + D0.w*2] ; jsr 0x002F3A(D1.w)
 *   157DB2  tst.w #3 (flags only, overwritten) ; restore D0 D1 A0
 *   157DBA  if (A4+0x56 != 0) goto 157E0E
 *   157DC2  A4+0x1C = (A4+0xBA ? 0x157E9C : 0x157ED6) ; A4+0x20 = A4+0x34
 *   157DE0  A4+0x44 = 0 ; jsr 0x15033C ; jsr 0x0A6954 ; *(A4+4) = 0
 *   157E0E  jsr 0x14F2E0 ; jmp 0x003AAC
 *
 * 0x157DA2 is a word table of 8 entries (0,0,0xE0,0xE0,0,0,0xE0,0xE0), so the
 * terrain sound is 3 or 0xE3. The bytes at 0x157DB2 are `tst.w #$3`, which
 * only sets condition codes that 0x157DBA re-tests before any use, so the
 * "off screen" arm reaches 0x157DB6 with no observable effect. */
#include "ea_auto.h"

/* A .w write to a data register keeps the upper half. */
static uint32_t wset(uint32_t reg, uint16_t word)
{
    return (reg & 0xFFFF0000u) | word;
}

/* ROM 0x15039A: is the cell at A5+0x4A68 + (D0.w - word A5+0x1BC6)*2 either
 * 0xBBBB or 0x0B0B? D0 = 0 (and the Z flag set) if so, D0 = -1 otherwise;
 * also -1 when the A5+0x3790 pause word is set. Entered by bsr, pops its own
 * return address. */
static int Sub_15039A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a0;
    uint16_t d0;

    if (rd16(m, a5 + 0x3790u) != 0u) {             /* 0x15039A tst.w ; bne */
        r->d[0] = 0xFFFFFFFFu;                     /* 0x1503BE moveq #$ff */
        r->a[7] += 4u;                             /* 0x1503C0 rts */
        return -1;
    }
    a0 = a5 + 0x4A68u;                             /* 0x1503A2 lea $4a68(a5),a0 */
    d0 = (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x1BC6u)); /* 0x1503A6 sub.w */
    r->d[0] = wset(r->d[0], d0);                   /* 0x1503A8 move.w d0,d0 */
    a0 += (uint32_t)((int32_t)(int16_t)d0 * 2);    /* (a0,d0.w*2) */
    if (rd16(m, a0) == 0xBBBBu || rd16(m, a0) == 0x0B0Bu) { /* 0x1503AA/0x1503B4 */
        r->d[0] = 0u;                              /* 0x1503C2 moveq #$0 */
        r->a[7] += 4u;                             /* 0x1503C4 rts */
        return 0;
    }
    r->d[0] = 0xFFFFFFFFu;                         /* 0x1503BE moveq #$ff */
    r->a[7] += 4u;                                 /* 0x1503C0 rts */
    return -1;
}

/* ROM 0x15033C: add the object's terrain speed to the long at A5-0x842+0x62
 * (or A5+0x9A+0x62 when bit 3 of A0+0x10 is set), unless bit 5 of that byte
 * ends the step early. D1 = long from the 0x783C table indexed by A4+0x5A,
 * doubled when 0x15039A found the target cell and again when bit 7 of
 * A0+0x10 is set. Saves D0/A1; leaves A0 = 0x783C (or the object when skipped)
 * and the flags of the final add. Entered by jsr, pops its own return
 * address. */
static void Sub_15033C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a4 + 0x04u);
    uint32_t a1 = a5 - 0x0842u;
    uint8_t flags;

    r->a[7] -= 4u;                                 /* 0x15033C movem.l d0/a1,-(a7) */
    wr32(m, r->a[7], a1);
    r->a[7] -= 4u;
    wr32(m, r->a[7], r->d[0]);

    flags = rd8(m, a0 + 0x10u);
    if ((flags & 0x20u) == 0u) {                   /* 0x150348 btst.b #5 ; bne */
        if (flags & 0x08u)                         /* 0x150350 btst.b #3 ; beq */
            a1 = a5 + 0x009Au;                     /* 0x150358 lea $9a(a5),a1 */
        a0 = 0x0000783Cu;                          /* 0x15035C lea $783c.l,a0 */
        r->d[0] = 0u;                              /* 0x150362 moveq #$0,d0 */
        r->d[0] = wset(r->d[0], rd16(m, a4 + 0x005Au)); /* 0x150364 move.w $5a(a4),d0 */
        r->d[0] = wset(r->d[0], (uint16_t)((uint16_t)r->d[0] - 0x0101u)); /* 0x150368 subi.w #$101 */
        r->d[1] = rd32(m, 0x0000783Cu + (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 4));
        r->d[0] = wset(r->d[0], rd16(m, a4 + 0x004Au)); /* 0x150370 move.w $4a(a4),d0 */
        push_long(m, r, a0);                       /* 0x150374 movem.l a0,-(a7) */
        push_long(m, r, 0x00015037Cu);             /* 0x150378 bsr.w $15039A */
        if (Sub_15039A(m, r) == 0)                 /* 0x15037C beq.w $150386 */
            r->d[1] = r->d[1] << 1;                /* 0x150384 asl.l #1,d1 */
        a0 = rd32(m, r->a[7]);                     /* 0x15037C movem.l (a7)+,a0 */
        r->a[7] += 4u;
        if ((rd8(m, a0 + 0x10u) & 0x80u) != 0u)    /* 0x150386 btst.b #7 ; beq */
            r->d[1] = r->d[1] << 1;                /* 0x15038E asl.l #1,d1 */
        wr32(m, a1 + 0x0062u, rd32(m, a1 + 0x0062u) + r->d[1]); /* 0x150390 add.l d1,$62(a1) */
    }

    r->d[0] = rd32(m, r->a[7]);                    /* 0x150394 movem.l (a7)+,d0/a1 */
    r->a[1] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    r->a[0] = a0;
    r->a[7] += 4u;                                 /* 0x150398 rts */
}

int Ea_157CE6(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0, d0, d1;

    push_long(m, r, 0x000157CEAu);                 /* 0x157CE6 bsr.w $157E1A */
    Ea_157E1A(m, r);

    a0 = rd32(m, a4 + 0x04u);                      /* 0x157CEA movea.l $4(a4),a0 */
    if (rd16(m, a0 + 0x10u) == 0u)                 /* 0x157CEE tst.w $10(a0) ; beq */
        goto L_DBA;

    d0 = wset(r->d[0], rd16(m, a0 + 0x10u));       /* 0x157CF6 move.w $10(a0),d0 */
    wr16(m, a4 + 0x0056u, (uint16_t)(rd16(m, a4 + 0x0056u) - 1u)); /* 0x157CFA subq.w #1,$56(a4) */
    if (rd16(m, a4 + 0x0056u) == 4u &&             /* 0x157CFE cmpi.w #4 ; bne */
        (d0 & 0x0200u) == 0u)                      /* 0x157D08 andi.w #$200 ; bne */
        wr16(m, a4 + 0x00BAu, 0xFFFFu);            /* 0x157D10 move.w #$ffff,$ba(a4) */

    d0 = wset(d0, rd16(m, a0 + 0x10u));            /* 0x157D16 move.w $10(a0),d0 */
    wr16(m, a0 + 0x10u, 0u);                       /* 0x157D1A move.w #$0,$10(a0) */
    if ((d0 & 0x1000u) != 0u)                      /* 0x157D20 andi.w #$1000 ; bne */
        goto L_DBA;

    if (rd16(m, a4 + 0x00BAu) != 0u) {             /* 0x157D28 tst.w $ba(a4) ; beq */
        wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x14u)); /* 0x157D30 */
        wr16(m, a5 - 0x60C4u, rd16(m, a0 + 0x16u)); /* 0x157D36 */
        wr16(m, a5 - 0x60C2u, 0x015Au);            /* 0x157D3C move.w #$15a */
        push_long(m, r, 0x000157D48u);             /* 0x157D42 jsr $393C.l */
        if (Ea_00393C(m, r) != 0) return -1;
    } else {
        wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x14u)); /* 0x157D4A */
        wr16(m, a5 - 0x60C4u, rd16(m, a0 + 0x16u)); /* 0x157D50 */
        wr16(m, a5 - 0x60C2u, 0x0159u);            /* 0x157D56 move.w #$159 */
        push_long(m, r, 0x000157D62u);             /* 0x157D5C jsr $393C.l */
        if (Ea_00393C(m, r) != 0) return -1;
    }

    wr16(m, a4 + 0x0096u, 0u);                     /* 0x157D62 move.w #$0,$96(a4) */

    /* 0x157D68 movem.l d0-d1/a0,-(a7): A0 first, then D1, then D0. */
    push_long(m, r, r->a[0]);
    push_long(m, r, r->d[1]);
    push_long(m, r, r->d[0]);
    push_long(m, r, 0x000157D72u);                 /* 0x157D6C jsr $150B26.l */
    Ea_150B26(m, r);
    if (r->d[0] != 0u)                             /* 0x157D72 bne.w $157DB2 */
        goto L_DB6;                                /* 0x157DB2 tst.w #3 (no effect) */

    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));     /* 0x157D76 move.w $4a(a4),d1 */
    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));     /* 0x157D7A move.w $46(a4),d0 */
    push_long(m, r, 0x000157D84u);                 /* 0x157D7E jsr $0BDE8C.l */
    Ea_0BDE8C(m, r);

    d1 = wset(r->d[1], 0x0003u);                   /* 0x157D84 move.w #$3,d1 */
    /* 0x157D88 lea $157da2(pc),a0 (word table of 8 entries) */
    d0 = wset(r->d[0],
              rd16(m, 0x000157DA2u +
                   (uint32_t)((int32_t)(int16_t)(uint16_t)r->d[0] * 2)));
    d1 = wset(d1, (uint16_t)(d1 + d0));            /* 0x157D92 add.w d0,d1 */
    push_word(m, r, (uint16_t)d1);                 /* 0x157D94 move.w d1,-(a7) */
    push_long(m, r, 0x000157D9Cu);                 /* 0x157D96 jsr $2F3A.l */
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                 /* 0x157D9C lea $2(a7),a7 */

L_DB6:
    r->d[0] = rd32(m, r->a[7]);                    /* 0x157DB6 movem.l (a7)+,d0-d1/a0 */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;

L_DBA:
    if (rd16(m, a4 + 0x0056u) != 0u)               /* 0x157DBA tst.w $56(a4) ; bne */
        goto L_E0E;

    d0 = wset(r->d[0], rd16(m, a4 + 0x0046u));     /* 0x157DC2 move.w $46(a4),d0 */
    d1 = wset(r->d[1], rd16(m, a4 + 0x004Au));     /* 0x157DC6 move.w $4a(a4),d1 */
    if (rd16(m, a4 + 0x00BAu) != 0u) {             /* 0x157DCA tst.w $ba(a4) ; beq */
        wr32(m, a4 + 0x001Cu, 0x00157E9Cu);        /* 0x157DD0 move.l #$157e9c,$1c(a4) */
        a0 = a4 + 0x0034u;                         /* 0x157DD8 lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, a0);                 /* 0x157DDC move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x157DE0 clr.w $44(a4) */
    } else {
        wr32(m, a4 + 0x001Cu, 0x00157ED6u);        /* 0x157DE6 move.l #$157ed6,$1c(a4) */
        a0 = a4 + 0x0034u;                         /* 0x157DEE lea $34(a4),a0 */
        wr32(m, a4 + 0x0020u, a0);                 /* 0x157DF2 move.l a0,$20(a4) */
        wr16(m, a4 + 0x0044u, 0u);                 /* 0x157DF6 clr.w $44(a4) */
    }

    push_long(m, r, 0x000157E00u);                 /* 0x157DFA jsr $15033C.l */
    Sub_15033C(m, r);
    push_long(m, r, 0x000157E06u);                 /* 0x157E00 jsr $0A6954.l */
    Ea_0A6954(m, r);
    wr32(m, a4 + 0x0004u, 0u);                     /* 0x157E06 move.l #$0,$4(a4) */

L_E0E:
    /* 0x157E0E jsr $14F2E0.l - visibility update for the object at A4.
     * The imported Ea_14F2E0 tests the screen box at A5-0x1BC4/A5-0x1BC6
     * (0x40643C/0x40643A), but the ROM's 0x14F3A0/0x14F3C0 read A5+0x1BC4/
     * A5+0x1BC6 (0x409BC4/0x409BC6, the live camera origin). Stage the real
     * origin in the two words the callee looks at and put the originals back
     * right after the call, so the +0x5E flags come out as the ROM computes
     * them; nothing else reads those two words. Remove this staging once
     * elvactr/src/ea_14F2E0.c uses the positive offsets. */
    {
        uint16_t sx = rd16(m, a5 - 0x1BC4u), sy = rd16(m, a5 - 0x1BC6u);

        wr16(m, a5 - 0x1BC4u, rd16(m, a5 + 0x1BC4u));
        wr16(m, a5 - 0x1BC6u, rd16(m, a5 + 0x1BC6u));
        push_long(m, r, 0x000157E14u);
        Ea_14F2E0(m, r);
        wr16(m, a5 - 0x1BC4u, sx);
        wr16(m, a5 - 0x1BC6u, sy);
    }
    Ea_003AAC(m, r);                               /* 0x157E14 jmp $3AAC.l */
    return 0;
}
