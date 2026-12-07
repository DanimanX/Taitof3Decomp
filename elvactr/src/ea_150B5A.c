/* ROM 0x150B5A: controller-flag handler for the actor record at A4+4, run from
 * 0x15408C and 0x1565B2 once the object's script has played out. It spawns one
 * controller object (0x00393C) when the actor's flags say so, then makes the
 * on-screen actor queue the sound id that matches the map cell it stands on.
 *
 *   150B5A  A0 = [A4+4] ; tst.w $10(A0) ; beq.w 0x150C7A   (nothing to do)
 *   150B66  reject to 0x150C08 when bit0 of byte A0+0x11 is set, or when
 *           bit7 of byte A0+0x10 is clear
 *   150B7A  bit1 of byte A0+0x10 selects the staged id: set -> $159,
 *           clear -> $15A. Either way $14(A0)/$16(A0) go to A5-0x60C6/-0x60C4,
 *           the id to A5-0x60C2, and 0x00393C spawns that object.
 *   150BB6  save D0/D1/A0; gate 0x150B26 tests (A4+0x46,A4+0x4A) minus the map
 *           origin (A5+0x1BC4,A5+0x1BC6) against {-16,336}x{-16,239}
 *   150BC2  inside: D1 = $4A(A4), D0 = $46(A4), 0x0BDE8C yields the 4-bit map
 *           cell, the 8-word table at 0x150BEE (0 or 0xE0) is indexed by it,
 *           +3 gives the sound id, queued by 0x002F3A
 *   150C02  restore D0/D1/A0, then the shared tail 0x150C66: $96(A4) = 0 and,
 *           when $56(A4) is non-zero, $10(A0) = 0; rts.
 *
 * Only Work RAM changes (the staged spawn trio, $96(A4), $10(A0)); D0/D1/A0
 * come back from the 0x150BB6 frame and every other register is untouched. */
#include "ea_auto.h"

/* 0x150B26 gate: cmp2.w against the bound pair at `bounds` (two words, PC
 * relative). The compared word is sign-extended, the range is inclusive, and a
 * reversed pair (lo > hi) is read as [hi+1, lo-1]; C is set when the value is
 * outside, which is what bcs at 0x150B34/0x150B46 tests. */
static int ea_150b5a_outside(const f3mem_t *m, uint32_t bounds, uint16_t v)
{
    int16_t lo = (int16_t)rd16(m, bounds);
    int16_t hi = (int16_t)rd16(m, bounds + 2u);
    int16_t c = (int16_t)v;

    if (lo > hi)
        return !(c > hi || c < lo);
    return !(c >= lo && c <= hi);
}

/* 0x150B26: leaf bounds gate shared with the 0x150C10 sibling. Returns D0.w = 0
 * when the actor is inside the window, -1 when it is outside; the caller's
 * pushed return address is popped by the rts. */
static void ea_150b5a_gate(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint16_t d0;

    /* 0x150B26 move.w $46(a4),d0 ; 0x150B2A sub.w $1bc4(a5),d0 ;
     * 0x150B2E cmp2.w $150b52(pc),d0 ; 0x150B34 bcs.w $150b4e */
    d0 = (uint16_t)(rd16(m, a4 + 0x0046u) - rd16(m, a5 + 0x1BC4u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (ea_150b5a_outside(m, 0x150B52u, d0)) {
        r->d[0] = 0xFFFFFFFFu;                         /* 0x150B4E moveq #-1 */
        r->a[7] += 4u;                                 /* 0x150B50 rts */
        return;
    }

    /* 0x150B38 move.w $4a(a4),d0 ; 0x150B3C sub.w $1bc6(a5),d0 ;
     * 0x150B40 cmp2.w $150b56(pc),d0 ; 0x150B46 bcs.w $150b4e */
    d0 = (uint16_t)(rd16(m, a4 + 0x004Au) - rd16(m, a5 + 0x1BC6u));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | d0;
    if (ea_150b5a_outside(m, 0x150B56u, d0))
        r->d[0] = 0xFFFFFFFFu;                         /* 0x150B4E moveq #-1 */
    else
        r->d[0] = 0u;                                  /* 0x150B4A moveq #0 */
    r->a[7] += 4u;                                     /* 0x150B4C rts */
}

int Ea_150B5A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t sp = r->a[7];
    uint32_t a5 = r->a[5];
    uint32_t a0, idx;
    uint16_t w;

    /* 0x150B5A movea.l $4(a4),a0 ; 0x150B5E tst.w $10(a0) */
    a0 = rd32(m, r->a[4] + 0x0004u);
    r->a[0] = a0;
    if (rd16(m, a0 + 0x0010u) == 0u)
        goto L_150C7A;                                 /* 0x150B62 beq.w */

    /* 0x150B66 btst.b #$0,$11(a0) ; 0x150B6C bne.w 0x150c08 */
    if ((rd8(m, a0 + 0x0011u) & 0x01u) != 0u)
        goto L_150C08;
    /* 0x150B70 btst.b #$7,$10(a0) ; 0x150B76 beq.w 0x150c08 */
    if ((rd8(m, a0 + 0x0010u) & 0x80u) == 0u)
        goto L_150C08;

    /* 0x150B7A btst.b #$1,$10(a0) ; 0x150B80 beq.w 0x150b9e */
    if ((rd8(m, a0 + 0x0010u) & 0x02u) != 0u) {
        /* 0x150B84 move.w $14(a0),-$60c6(a5) ; 0x150B8A $16(a0),-$60c4(a5) ;
         * 0x150B90 move.w #$159,-$60c2(a5) ; 0x150B96 jsr $393c.l */
        wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x0014u));
        wr16(m, a5 - 0x60C4u, rd16(m, a0 + 0x0016u));
        wr16(m, a5 - 0x60C2u, 0x0159u);
        push_long(m, r, 0x150B9Cu);
        if (Ea_00393C(m, r) != 0) return -1;
        /* 0x150B9C bra.b 0x150bb6 */
    } else {
        /* 0x150B9E move.w $14(a0),-$60c6(a5) ; 0x150BA4 $16(a0),-$60c4(a5) ;
         * 0x150BAA move.w #$15a,-$60c2(a5) ; 0x150BB0 jsr $393c.l */
        wr16(m, a5 - 0x60C6u, rd16(m, a0 + 0x0014u));
        wr16(m, a5 - 0x60C4u, rd16(m, a0 + 0x0016u));
        wr16(m, a5 - 0x60C2u, 0x015Au);
        push_long(m, r, 0x150BB6u);
        if (Ea_00393C(m, r) != 0) return -1;
    }

    /* 0x150BB6 movem.l d0-d1/a0,-(a7) */
    r->a[7] -= 12u;
    wr32(m, r->a[7] + 0u, r->d[0]);
    wr32(m, r->a[7] + 4u, r->d[1]);
    wr32(m, r->a[7] + 8u, r->a[0]);

    /* 0x150BBA jsr $150b26(pc) ; 0x150BBE bne.w 0x150bfe */
    push_long(m, r, 0x150BBEu);
    ea_150b5a_gate(m, r);
    if (r->d[0] != 0u)
        goto L_150BFE;

    /* 0x150BC2 move.w $4a(a4),d1 ; 0x150BC6 move.w $46(a4),d0 ;
     * 0x150BCA jsr $bde8c.l  -> D0 = 4-bit map cell (0 off the map) */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x004Au);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | rd16(m, r->a[4] + 0x0046u);
    push_long(m, r, 0x150BD0u);
    Ea_0BDE8C(m, r);

    /* 0x150BD0 move.w #$3,d1 ; 0x150BD4 lea.l $150bee(pc),a0 ;
     * 0x150BDA move.w (a0,d0.w*2),d0 -- brief extension word $0200: D0.w,
     * scale 1, no displacement, so the EA is A0 + sign-extended D0.w*2 */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | 0x0003u;
    r->a[0] = 0x150BEEu;
    idx = (uint32_t)(int32_t)(int16_t)(uint16_t)r->d[0] * 2u;
    w = rd16(m, r->a[0] + idx);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | w;
    /* 0x150BDE add.w d0,d1 ; 0x150BE0 move.w d1,-(a7) ; 0x150BE2 jsr $2f3a.l */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[1] + w);
    push_word(m, r, (uint16_t)r->d[1]);
    push_long(m, r, 0x150BE8u);
    Ea_002F3A(m, r);
    r->a[7] += 2u;                                     /* 0x150BE8 lea.l $2(a7),a7 */
    /* 0x150BEC bra.b 0x150c02 */

L_150BFE:
    /* 0x150BFE tst.w #$3: flags only, nothing reads them before 0x150C66 */
    /* 0x150C02 movem.l (a7)+,d0-d1/a0 */
    r->d[0] = rd32(m, r->a[7] + 0u);
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->a[0] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    /* 0x150C06 bra.b 0x150c66 */

L_150C08:
    /* 0x150C08 tst.w $3786(a5) ; 0x150C0C bra.w 0x150c66 (the word is only
     * read; the tail below sets the flags it needs itself) */
    (void)rd16(m, a5 + 0x3786u);

    /* 0x150C66 move.w #$0,$96(a4) ; 0x150C6C tst.w $56(a4) ;
     * 0x150C70 beq.w 0x150c7a ; 0x150C74 move.w #$0,$10(a0) */
    wr16(m, r->a[4] + 0x0096u, 0u);
    if (rd16(m, r->a[4] + 0x0056u) != 0u)
        wr16(m, r->a[0] + 0x0010u, 0u);

L_150C7A:
    r->a[7] = sp + 4u;                                 /* 0x150C7A rts */
    return 0;
}
