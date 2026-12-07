/* ROM 0x0A8A7A: "the player is next to this elevator panel and pressed the
 * call button" branch of the panel script.  It refreshes the actor's ground
 * box through 0x004466 (which also nudges A4+0x4A onto the surface), asks the
 * sector gate 0x0049F2 whether the actor stands inside the reachable strip,
 * and then checks the facing: for x >= the actor's own x the +x probe
 * 0x00443C/0x0BD620 must report a row, otherwise the -x probe
 * 0x004412/0x0BD5B6 must.  A row the actor's recorded limit A4+0xC4/A4+0xC6
 * no longer covers aborts, and the panel has a one-shot latch at A5-0x60B4.
 *
 * A live hit clears the A4+0x5E state bits, arms the A4+0xCC timer with 0x96,
 * picks one of the six script pointers at 0x0A8B8C (index = the A5-0x60CE
 * side * 2 plus the low bit of the 0x001338 PRNG result), stores it in
 * A4+0x1C with the A4+0x34 draw block in A4+0x20, clears A4+0x44 and, when the
 * picked script is 0x0A8FB6, sets state bit 5.  When bit 5 of the field
 * instead was already set with a different facing the plain "wrong button"
 * script 0x0A8DEA is installed.  Every exit ends in the shared tail jump
 * 0x003FE4 = jmp ([$18,a4]), the object's current step body. */
#include "ea_auto.h"
/* .w op on a data register: only the low word changes. */
static uint32_t wadd(uint32_t reg, uint32_t v)
{
    return set_word(reg, (uint16_t)(reg + v));
}

/* ext.l Dn: the low word, sign extended. */
static uint32_t sext16(uint32_t v)
{
    return (uint32_t)(int32_t)(int16_t)(uint16_t)v;
}

/* asr.w #n on the low word. */
static uint32_t asr16(uint32_t reg, unsigned n)
{
    return set_word(reg, (uint16_t)((int16_t)(uint16_t)reg >> n));
}

/* cmp2.w bounds at addr: carry (bcs) means "outside". */
static int cmp2_out_w(const f3mem_t *m, uint32_t addr, uint16_t v)
{
    return (int16_t)v < (int16_t)rd16(m, addr)
        || (int16_t)v > (int16_t)rd16(m, addr + 2u);
}
/* 0x0BD9F2: ground probe.  D1.w is indexed against the A5+0x99A/0x99E grid
 * width and D0.w against A5+0x998/0x99C, then the map base long at A5+0x988
 * selects the row list.  Returns D0.w = the surface value and A0 = the map
 * record; out of the grid it is D0.w = 0x7FFF, A0 = 0x0BD5AE.  D2-D4/A1-A2
 * are saved, and the A0 object list at 0x41B81C can override both. */
static void ea_probe(const f3mem_t *m, f3regs_t *r, uint32_t ret)
{
    uint32_t a5 = r->a[5];
    uint32_t d1 = r->d[1];
    uint16_t x = (uint16_t)r->d[0];                       /* 0x0BD9F8 move.w d0,d2 */
    uint32_t d4 = set_word(r->d[4], (uint16_t)r->d[1]);   /* 0x0BD9FA move.w d1,d4 */
    uint32_t a0, a1, a2;
    uint16_t n;
    uint16_t cnt;

    r->a[7] -= 4u;                                        /* the jsr */
    wr32(m, r->a[7], ret);
    r->a[7] -= 20u;                                       /* 0x0BD9F2 movem.l */
    wr32(m, r->a[7] + 0u, r->d[2]);
    wr32(m, r->a[7] + 4u, r->d[3]);
    wr32(m, r->a[7] + 8u, r->d[4]);
    wr32(m, r->a[7] + 12u, r->a[1]);
    wr32(m, r->a[7] + 16u, r->a[2]);

    /* 0x0BD9FA..0x0BDA06: depth index, two rows per unit */
    d4 = wadd(d4, (uint32_t)(0u - rd16(m, a5 + 0x99Au)));  /* sub.w $99a(a5),d4 */
    d4 = asr16(d4, 1);
    a0 = 0x000BD5AEu;
    if ((uint16_t)d4 >= rd16(m, a5 + 0x99Eu)) {            /* bcc 0x0BD9BC */
        r->d[0] = set_word(r->d[0], 0x7FFFu);
    } else {
        d4 = set_word(d4, (uint16_t)r->d[0]);               /* 0x0BDA08 move.w d0,d4 */
        d4 = wadd(d4, (uint32_t)(0u - rd16(m, a5 + 0x998u))); /* sub.w $998(a5),d4 */
        d4 = asr16(d4, 2);                                  /* asr.w #2 */
        if ((uint16_t)d4 >= rd16(m, a5 + 0x99Cu)) {          /* bcc 0x0BD9BC */
            r->d[0] = set_word(r->d[0], 0x7FFFu);
        } else {
            /* 0x0BDA1A walk: the row table gives a word index, negated, and the
             * word it addresses is the offset of the row's cell list.  Both
             * indexed operands use brief extension word 0x4200/0x42FE: index
             * D4.w sign-extended with SCALE 2. */
            a0 = rd32(m, a5 + 0x988u);
            d4 = set_word(d4, rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2)));
            d4 = set_word(d4, (uint16_t)(0u - (uint16_t)d4));      /* neg.w d4 */
            /* 0x0BDA20 adda.w -$2(a0,d4.w*2),a0 adds the word it reads there */
            a0 = a0 + sext16(rd16(m, a0 + (uint32_t)((int32_t)(int16_t)(uint16_t)d4 * 2) - 2u));
            a0 -= 4u;                                              /* 0x0BDA24 subq.w #4,a0 */
            do {
                a0 += 4u;                                          /* 0x0BDA26 addq.w #4,a0 */
            } while ((int16_t)(uint16_t)d1 > (int16_t)rd16(m, a0)); /* cmp.w (a0),d1 ; bgt */
            r->d[0] = set_word(r->d[0], rd16(m, a0));              /* move.w (a0)+,d0 */
            a0 += 2u;
            a0 = a0 + sext16(rd16(m, a0));                         /* adda.w (a0),a0 */
        }
    }

    /* 0x0BDA30..0x0BDAD8: the D3 = 0xFF entry, so the record list at 0x41B81C
     * is scanned with the "swap the two windows" body at 0x0BDA8E. */
    a2 = 0x0041B81Cu;
    cnt = rd16(m, 0x0041B818u);                            /* 0x0BDA8E move.w $41b818.l,d3 */
    if ((cnt & 0x8000u) == 0u) {                           /* bmi 0x0BDADA */
        for (;;) {
            a1 = rd32(m, a2);                              /* 0x0BDA96 movea.l (a2)+,a1 */
            a2 += 4u;
            if (rd32(m, a1 + 0x24u) != 0u                     /* tst.l $24(a1) */
                && !cmp2_out_w(m, a1 + 0x24u, x)
                && (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a1 + 0x2Cu)
                && (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x2Cu)) {
                r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x2Cu));
                a0 = a1 + 0x24u;
            }
            if (!cmp2_out_w(m, a1 + 0x34u, x)
                && (int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a1 + 0x3Cu)
                && (int16_t)(uint16_t)d1 <= (int16_t)rd16(m, a1 + 0x3Cu)) {
                r->d[0] = set_word(r->d[0], rd16(m, a1 + 0x3Cu));
                a0 = a1 + 0x34u;
            }
            n = (uint16_t)(cnt - 1u);                      /* 0x0BDAD6 dbra d3 */
            if (n == 0xFFFFu)
                break;
            cnt = n;
        }
    }

    r->a[0] = a0;
    r->d[2] = rd32(m, r->a[7] + 0u);                       /* 0x0BDADA movem.l (a7)+ */
    r->d[3] = rd32(m, r->a[7] + 4u);
    r->d[4] = rd32(m, r->a[7] + 8u);
    r->a[1] = rd32(m, r->a[7] + 12u);
    r->a[2] = rd32(m, r->a[7] + 16u);
    r->a[7] += 24u;                                        /* movem + the rts */
}

/* CMP2.W: C set when the value is outside [lo,hi] (range reversed when
 * lo > hi); Z set when it equals either bound. */
static int cmp2_w_out(int16_t v, int16_t lo, int16_t hi)
{
    return (lo <= hi) ? !(v >= lo && v <= hi) : !(v > hi || v < lo);
}

/* bftst/bchg on the bitfield window at a4+0x5E, bit n counted from the MSB. */
static int bftst_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    return (rd8(m, a4 + 0x5Eu + (n >> 3)) >> (7u - (n & 7u))) & 1u;
}

static void bfset_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) | (0x80u >> (n & 7u))));
}

static void bfclr_5e(const f3mem_t *m, uint32_t a4, unsigned n)
{
    uint32_t a = a4 + 0x5Eu + (n >> 3);
    wr8(m, a, (uint8_t)(rd8(m, a) & ~(0x80u >> (n & 7u))));
}

/* ---- 0x0049F2: sector gate -------------------------------------------
 * D0.w = 0 inside the sector (and sets bit 1 of a4+0x5E), 1 when the actor
 * may move (D1.w = signed distance), -1 when the vertical test fails. */
static void h_49F2(const f3mem_t *m, uint32_t a4, uint32_t *d0io, uint32_t *d1io)
{
    uint32_t a5 = F3_A5;
    uint16_t v;

    /* 0x0049F2 move.w $4a(a4),d0 ; sub.w $1bc6(a5),d0 ; cmp2.w (8,0x11f) */
    v = (uint16_t)(rd16(m, a4 + 0x4Au) - rd16(m, a5 + 0x1BC6u));
    if (cmp2_w_out((int16_t)v, 8, 0x11F)) {
        *d0io = set_word(*d0io, 0xFFFFu);          /* 0x004A02 */
        return;
    }
    /* 0x004A08 move.w $46(a4),d0 ; add.w $52(a4),d0 ; sub.w $1bc4(a5),d0 */
    v = (uint16_t)(rd16(m, a4 + 0x46u) + rd16(m, a4 + 0x52u));
    v = (uint16_t)(v - rd16(m, a5 + 0x1BC4u));
    {
        int16_t d1 = (int16_t)((int16_t)v - 0x0147); /* 0x004A14 sub.w #$147 */

        if (d1 > 0) {
            *d0io = set_word(*d0io, 1u);           /* 0x004A26 */
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        d1 = (int16_t)((int16_t)v - (int16_t)0xFFF8); /* 0x004A1C sub.w #$fff8 */
        if (d1 >= 0) {
            bfset_5e(m, a4, 1);                    /* 0x004A2C */
            *d0io = set_word(*d0io, 0u);           /* 0x004A32 clr.w d0 */
            *d1io = set_word(*d1io, (uint16_t)d1);
            return;
        }
        *d0io = set_word(*d0io, 1u);               /* 0x004A24 neg.w d1 */
        *d1io = set_word(*d1io, (uint16_t)(0u - (uint16_t)d1));
    }
}

/* ---- 0x00471A: pick the nearer of the two row descriptors A5-0x842 and
 * A5+0x9A and return its key (D0.w = +0xBA) and limit (D1.w = +0x66), with
 * A0 on the winner (0 when neither is valid). */
static void h_471A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a4 = r->a[4];
    uint32_t a0 = a5 - 0x842u;
    uint32_t a1 = a5 + 0x9Au;
    uint16_t d0, d1;

    /* 0x004722 tst.w (a0) ; bge.b $472c */
    if ((int16_t)rd16(m, a0) < 0) {
        /* 0x004726 tst.w (a1) ; bge.b $4772 ; 0x00472A bra.b $4734 */
        if ((int16_t)rd16(m, a1) >= 0)
            goto L4772;
        goto L4734;
    }
    /* 0x00472C tst.w (a1) ; bge.b $477c */
    if ((int16_t)rd16(m, a1) >= 0)
        goto L477C;
    a0 = a1;                                       /* 0x004730 movea.l a1,a0 */
    goto L4772;

L4734:
    /* 0x004734 lea.l -$842(a5),a0 ; 0x004738 lea.l $9a(a5),a1 */
    a0 = a5 - 0x842u;
    a1 = a5 + 0x9Au;
    /* 0x00473C move.w $4a(a4),d0 ; 0x004740 move.w d0,d1 */
    d0 = rd16(m, a4 + 0x4Au);
    d1 = d0;
    /* 0x004742 sub.w $66(a0),d0 ; 0x004746 sub.w $66(a1),d1 */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0x66u));
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0x66u));
    /* 0x00474A cmp.w d0,d1 ; beq.b $4756 */
    if (d1 == d0)
        goto L4756;
    /* 0x00474E tst.w d0 ; beq.b $4772 */
    if (d0 == 0u)
        goto L4772;
    a0 = a1;                                       /* 0x004752 movea.l a1,a0 */
    goto L4772;

L4756:
    /* 0x004756 move.w $46(a4),d0 ; 0x00475A move.w d0,d1 */
    d0 = rd16(m, a4 + 0x46u);
    d1 = d0;
    /* 0x00475C sub.w $ba(a0),d0 ; bge.b $4764 ; neg.w d0 */
    d0 = (uint16_t)(d0 - rd16(m, a0 + 0xBAu));
    if ((int16_t)d0 < 0)
        d0 = (uint16_t)(0u - d0);
    /* 0x004764 sub.w $ba(a1),d1 ; bge.b $476c ; neg.w d1 */
    d1 = (uint16_t)(d1 - rd16(m, a1 + 0xBAu));
    if ((int16_t)d1 < 0)
        d1 = (uint16_t)(0u - d1);
    /* 0x00476C cmp.w d0,d1 ; bge.b $4772 */
    if ((int16_t)d1 < (int16_t)d0)
        a0 = a1;                                   /* 0x004770 movea.l a1,a0 */

L4772:
    /* 0x004772 move.w $ba(a0),d0 ; 0x004776 move.w $66(a0),d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a0 + 0xBAu));
    r->d[1] = set_word(r->d[1], rd16(m, a0 + 0x66u));
    r->a[0] = a0;
    return;

L477C:
    /* 0x00477C move.w $1bc4(a5),d0 ; 0x004784 addi.w #$a0,d0 ; ... a0 = 0 */
    r->d[0] = set_word(r->d[0], (uint16_t)(rd16(m, a5 + 0x1BC4u) + 0x00A0u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 + 0x1BC6u) + 0x0078u));
    r->a[0] = 0u;
}

/* ---- 0x0BD5B6 / 0x0BD5D8: pick the row of the strip table A5+0x98C (or
 * A5+0x984 for the swapped entry) that covers (D0.w = depth, D1.w =
 * position).  Returns D0.w = the row key and A0 = the row record, or
 * D0.w = 0x8000 with A0 = 0x0BD5AE when the point is outside the grid. */
static uint16_t probe_B5B6(const f3mem_t *m, f3regs_t *r, uint16_t depth,
                           uint16_t pos, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t a0;
    uint16_t key;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD5B6 move.w d2,-(a7) */
    /* 0x0BD5B8 sub.w $99a(a5),d0 ; asr.w #1,d0 ; 0x0BD5BE cmp.w $99e(a5),d0 */
    idx = (uint16_t)((int16_t)(uint16_t)(depth - rd16(m, a5 + 0x99Au)) >> 1);
    if (idx >= rd16(m, a5 + 0x99Eu))
        goto err;                                  /* 0x0BD5C2 bcc.b $bd612 */
    /* 0x0BD5C4 sub.w $998(a5),d2 ; asr.w #2,d2 ; 0x0BD5CC cmp.w $99c(a5),d2 */
    {
        uint16_t x = (uint16_t)((int16_t)(uint16_t)(pos - rd16(m, a5 + 0x998u)) >> 2);

        if (x >= rd16(m, a5 + 0x99Cu))
            goto err;                              /* 0x0BD5D0 bcc.b $bd612 */
    }
    a0 = rd32(m, a5 + 0x98Cu);                     /* 0x0BD5D2 movea.l $98c(a5),a0 */
    goto walk;                                     /* 0x0BD5D6 bra.b $bd5f8 */

err:
    key = 0x8000u;                                 /* 0x0BD612 move.w #$8000,d0 */
    a0 = 0x000BD5AEu;                              /* 0x0BD616 */
    goto out;

walk:
    /* 0x0BD5F8 move.w (a0,d0.w*2),d0 ; 0x0BD5FC neg.w d0 ;
     * 0x0BD5FE adda.w -$2(a0,d0.w),a0 ; 0x0BD602 subq.w #$4,a0 */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;
    /* 0x0BD604 addq.w #$4,a0 ; 0x0BD606 cmp.w (a0),d1 ; blt.b $bd604 */
    do {
        a0 += 4u;
    } while ((int16_t)pos < (int16_t)rd16(m, a0));
    /* 0x0BD60A move.w (a0)+,d0 ; 0x0BD60C adda.w (a0),a0 */
    key = rd16(m, a0);
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0);

out:
    /* 0x0BD60E move.w (a7)+,d2 */
    r->a[7] += 2u;
    *a0p = a0;
    return key;
}

/* ---- 0x0BD620 / 0x0BD642: the same probe against A5+0x990 / A5+0x988, with
 * the "keep going while the position is above" loop and 0x7FFF for a miss. */
static uint16_t probe_B620(const f3mem_t *m, f3regs_t *r, uint16_t depth,
                           uint16_t pos, uint32_t *a0p)
{
    uint32_t a5 = r->a[5];
    uint16_t idx;
    uint32_t a0;
    uint16_t key;

    push_word(m, r, (uint16_t)r->d[2]);            /* 0x0BD620 move.w d2,-(a7) */
    /* 0x0BD622 sub.w $99a(a5),d0 ; asr.w #1,d0 ; cmp.w $99e(a5),d0 ; bcc */
    idx = (uint16_t)((int16_t)(uint16_t)(depth - rd16(m, a5 + 0x99Au)) >> 1);
    if (idx >= rd16(m, a5 + 0x99Eu))
        goto err;
    /* 0x0BD62E sub.w $998(a5),d2 ; asr.w #2,d2 ; cmp.w $99c(a5),d2 ; bcc */
    {
        uint16_t x = (uint16_t)((int16_t)(uint16_t)(pos - rd16(m, a5 + 0x998u)) >> 2);

        if (x >= rd16(m, a5 + 0x99Cu))
            goto err;
    }
    a0 = rd32(m, a5 + 0x990u);                     /* 0x0BD63C movea.l $990(a5),a0 */
    goto walk;

err:
    key = 0x7FFFu;                                 /* 0x0BD67C move.w #$7fff,d0 */
    a0 = 0x000BD5AEu;                              /* 0x0BD680 */
    goto out;

walk:
    /* 0x0BD662 move.w (a0,d0.w*2),d0 ; neg.w d0 ; adda.w -$2(a0,d0.w),a0 ;
     * subq.w #$4,a0 */
    key = rd16(m, a0 + (uint32_t)(int32_t)(int16_t)idx * 2u);
    key = (uint16_t)(0u - key);
    a0 += (uint32_t)(int32_t)(int16_t)
          rd16(m, a0 + (uint32_t)(int32_t)(int16_t)key * 2u - 2u);
    a0 -= 4u;
    /* 0x0BD66E addq.w #$4,a0 ; 0x0BD670 cmp.w (a0),d1 ; bgt.b $bd66e */
    do {
        a0 += 4u;
    } while ((int16_t)pos > (int16_t)rd16(m, a0));
    key = rd16(m, a0);                             /* 0x0BD674 move.w (a0)+,d0 */
    a0 += 2u;
    a0 += (uint32_t)(int32_t)(int16_t)rd16(m, a0); /* 0x0BD676 adda.w (a0),a0 */

out:
    r->a[7] += 2u;                                 /* 0x0BD678 move.w (a7)+,d2 */
    *a0p = a0;
    return key;
}

/* ---- 0x004412: probe the row under (x, y-2) with 0x0BD5B6 and compare it
 * with the caller's D0.w.  D0-D2 are saved and restored; A0 is the row.
 * Returns 1 when Z survives (D0 > row), i.e. the caller's `bne` is not taken. */
static int h_4412(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];               /* 0x004416 move.w d0,d2 */
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004418 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x00441C subq.w #2 */
    uint32_t a0;
    uint16_t d0;
    int z;

    push_movem(m, r, 0x0007u);                     /* 0x004412 movem.l d0-d2 */
    /* 0x004422 exg.l d1,d0: the probe takes D0.w = depth, D1.w = position */
    d0 = probe_B5B6(m, r, y, x, &a0);
    /* 0x00442A cmp.w d0,d2 ; 0x00442C ble.b $4432 -> d1 = 0xffff (Z clear),
     * else 0x00442E clr.w d1 (Z set). */
    z = ((int16_t)d2 > (int16_t)d0);
    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x004436 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    return z;
}

/* ---- 0x00443C: the same with 0x0BD620, `bge` selecting the 0xffff answer.
 * Z set (the caller continues) when D0 < row. */
static int h_443C(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint16_t d2 = (uint16_t)r->d[0];               /* 0x004440 move.w d0,d2 */
    uint16_t x = rd16(m, a4 + 0x46u);              /* 0x004442 */
    uint16_t y = (uint16_t)(rd16(m, a4 + 0x4Au) - 2u); /* 0x004446 subq.w #2 */
    uint32_t a0;
    uint16_t d0;
    int z;

    push_movem(m, r, 0x0007u);                     /* 0x00443C movem.l d0-d2 */
    d0 = probe_B620(m, r, y, x, &a0);              /* 0x00444E jsr $bd620 */
    /* 0x004454 cmp.w d0,d2 ; 0x004456 bge.b $445c -> d1 = 0xffff (Z clear),
     * else 0x004458 clr.w d1 (Z set). */
    z = ((int16_t)d2 < (int16_t)d0);
    r->a[0] = a0;
    r->d[0] = rd32(m, r->a[7] + 0u);               /* 0x004460 movem.l (a7)+ */
    r->d[1] = rd32(m, r->a[7] + 4u);
    r->d[2] = rd32(m, r->a[7] + 8u);
    r->a[7] += 12u;
    return z;
}

/* ---- 0x00456E / 0x004590: hand (x, y-0x28..y-2) to the 0x0BDB38 / 0x0BDD0E
 * range lookup, then pop the answer key into D0.w and the answer record
 * pointer (the two remaining pushed words) into A0. */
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
}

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
}

/* ---- 0x004466: refresh the actor's ground box.  Probe 8 units above the
 * actor, store the surface at A4+0xBE and the hit record's four words at
 * A4+0xC0..0xC6, then walk A4+0x4A by +0x18000 / -0x10000 (long) until it
 * reaches the surface, and widen the A4+0xC0 / A4+0xC2 limits with the
 * 0x0BDB38 / 0x0BDD0E answers around the new position. */
static void h_4466(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];

    /* 0x004466 move.w $46(a4),d0 ; 0x00446A move.w $4a(a4),d1 ;
     * 0x00446E addi.w #$0,d0 ; 0x004472 addi.w #$fff8,d1 */
    r->d[0] = set_word(r->d[0], rd16(m, a4 + 0x46u));
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a4 + 0x4Au) - 8u));
    /* 0x004476 jsr $bd9f2 */
    ea_probe(m, r, 0x00447Cu);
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
    h_456E(m, r);
    /* 0x0044B8 cmp.w $c0(a4),d0 ; ble.b $44c2 */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC0u))
        wr16(m, a4 + 0xC0u, (uint16_t)r->d[0]);    /* 0x0044BE */
    /* 0x0044C2 bsr.w $4590 */
    h_4590(m, r);
    /* 0x0044C6 cmp.w $c2(a4),d0 ; bge.b $44d0 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC2u))
        wr16(m, a4 + 0xC2u, (uint16_t)r->d[0]);    /* 0x0044CC */
    /* 0x0044D0 movem.l (a7)+,d0 ; 0x0044D4 rts */
    r->d[0] = rd32(m, r->a[7]);
    r->a[7] += 4u;
}

/* ---- 0x003FE4: jmp ([$18,a4]) -- tail call through the object's current
 * step body.  Only the wounded/hit branch 0x0A8BA4 is decompiled; the return
 * address of our own caller stays on the stack for it to pop. */
static int tail_3FE4(const f3mem_t *m, f3regs_t *r)
{
    uint32_t fn = rd32(m, r->a[4] + 0x18u);

    if (fn == 0x000A8BA4u)
        return Ea_0A8BA4(m, r);
    return -1;
}

int Ea_0A8A7A(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4];
    uint32_t a5 = r->a[5];

    /* 0x0A8A7A jsr $4466.w */
    h_4466(m, r);
    /* 0x0A8A7E jsr $49f2.w ; 0x0A8A82 tst.w d0 ; bne.w $a8b88 */
    h_49F2(m, a4, &r->d[0], &r->d[1]);
    if ((uint16_t)r->d[0] != 0u)
        goto L8B88;
    /* 0x0A8A88 cmpi.w #$20,d1 ; blt.w ; 0x0A8A90 cmpi.w #$12c,d1 ; bgt.w */
    if ((int16_t)(uint16_t)r->d[1] < 0x0020)
        goto L8B88;
    if ((int16_t)(uint16_t)r->d[1] > 0x012C)
        goto L8B88;
    /* 0x0A8A98 tst.w $cc(a4) ; bne.w $a8b88 */
    if (rd16(m, a4 + 0xCCu) != 0u)
        goto L8B88;
    /* 0x0A8AA0 jsr $471a.w */
    h_471A(m, r);
    /* 0x0A8AA4 sub.w $4a(a4),d1 ; bge.b $a8aac ; neg.w d1 */
    {
        uint16_t t = (uint16_t)((uint16_t)r->d[1] - rd16(m, a4 + 0x4Au));

        if ((int16_t)t < 0)
            t = (uint16_t)(0u - t);
        r->d[1] = set_word(r->d[1], t);
    }
    /* 0x0A8AAC cmpi.w #$10,d1 ; bgt.w $a8b88 */
    if ((int16_t)(uint16_t)r->d[1] > 0x0010)
        goto L8B88;

    /* 0x0A8AB4 clr.w d2 */
    r->d[2] = set_word(r->d[2], 0u);
    /* 0x0A8AB6 cmp.w $46(a4),d0 ; blt.b $a8ad8 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0x46u))
        goto L8AD8;

    /* 0x0A8ABC bchg.b #$0,d2 ; 0x0A8AC0 jsr $443c.w ; 0x0A8AC4 bne.w */
    r->d[2] ^= 1u;
    if (!h_443C(m, r))
        goto L8B88;
    /* 0x0A8AC8 tst.w $c6(a4) ; bge.b $a8aee */
    if ((int16_t)rd16(m, a4 + 0xC6u) >= 0)
        goto L8AEE;
    /* 0x0A8ACE cmp.w $c2(a4),d0 ; bgt.w $a8b88 ; 0x0A8AD6 bra.b $a8aee */
    if ((int16_t)(uint16_t)r->d[0] > (int16_t)rd16(m, a4 + 0xC2u))
        goto L8B88;
    goto L8AEE;

L8AD8:
    /* 0x0A8AD8 jsr $4412.w ; 0x0A8ADC bne.w $a8b88 */
    if (!h_4412(m, r))
        goto L8B88;
    /* 0x0A8AE0 tst.w $c4(a4) ; bge.b $a8aee */
    if ((int16_t)rd16(m, a4 + 0xC4u) >= 0)
        goto L8AEE;
    /* 0x0A8AE6 cmp.w $c0(a4),d0 ; blt.w $a8b88 */
    if ((int16_t)(uint16_t)r->d[0] < (int16_t)rd16(m, a4 + 0xC0u))
        goto L8B88;

L8AEE:
    /* 0x0A8AEE cmpi.w #$1,-$60b4(a5) ; bge.w $a8b88 */
    if ((int16_t)rd16(m, a5 - 0x60B4u) >= 1)
        goto L8B88;
    /* 0x0A8AF8 bftst $5e(a4){14:1} ; bne.b $a8b0a */
    if (bftst_5e(m, a4, 14u)) {
        /* 0x0A8B0A cmp.w $ac(a4),d2 ; bne.b $a8b74 */
        if ((uint16_t)r->d[2] != rd16(m, a4 + 0xACu))
            goto L8B74;
    } else {
        /* 0x0A8B00 cmp.w $ac(a4),d2 ; bne.w $a8b88 ; 0x0A8B08 bra.b $a8b10 */
        if ((uint16_t)r->d[2] != rd16(m, a4 + 0xACu))
            goto L8B88;
    }

    /* 0x0A8B10 addq.w #$1,-$60b4(a5) */
    wr16(m, a5 - 0x60B4u, (uint16_t)(rd16(m, a5 - 0x60B4u) + 1u));
    /* 0x0A8B14 bfclr {6:1} ; 0x0A8B1A bfclr {7:1} ; 0x0A8B20 bfclr {2:1} ;
     * 0x0A8B26 bfset {13:1} ; 0x0A8B2C bfclr {5:1} */
    bfclr_5e(m, a4, 6u);
    bfclr_5e(m, a4, 7u);
    bfclr_5e(m, a4, 2u);
    bfset_5e(m, a4, 13u);
    bfclr_5e(m, a4, 5u);
    /* 0x0A8B32 move.w #$96,$cc(a4) */
    wr16(m, a4 + 0xCCu, 0x0096u);
    /* 0x0A8B38 move.w -$60ce(a5),d1 ; 0x0A8B3C lsl.w #$1,d1 */
    r->d[1] = set_word(r->d[1], (uint16_t)(rd16(m, a5 - 0x60CEu) << 1));
    /* 0x0A8B3E jsr $1338.l */
    push_long(m, r, 0x0A8B44u);
    (void)Ea_001338(m, r);
    /* 0x0A8B44 andi.w #$1,d0 ; 0x0A8B48 add.w d1,d0 ;
     * 0x0A8B4A move.l $a8b8c(pc,d0.w),d0 (scale 4) */
    {
        uint16_t idx = (uint16_t)(((uint16_t)r->d[0] & 1u) + (uint16_t)r->d[1]);

        r->d[0] = rd32(m, 0x0A8B8Cu + (uint32_t)(int32_t)(int16_t)idx * 4u);
    }
    /* 0x0A8B52 move.l d0,$1c(a4) ; 0x0A8B56 lea.l $34(a4),a0 ;
     * 0x0A8B5A move.l a0,$20(a4) ; 0x0A8B5E clr.w $44(a4) */
    wr32(m, a4 + 0x1Cu, r->d[0]);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);
    /* 0x0A8B62 cmpi.l #$a8fb6,d0 ; bne.b $a8b88 */
    if (r->d[0] != 0x000A8FB6u)
        goto L8B88;
    /* 0x0A8B6A bfset $5e(a4){5:1} ; 0x0A8B70 jmp $3fe4.w */
    bfset_5e(m, a4, 5u);
    return tail_3FE4(m, r);

L8B74:
    /* 0x0A8B74 move.l #$a8dea,$1c(a4) ; 0x0A8B7C lea.l $34(a4),a0 ;
     * 0x0A8B80 move.l a0,$20(a4) ; 0x0A8B84 clr.w $44(a4) */
    wr32(m, a4 + 0x1Cu, 0x000A8DEAu);
    r->a[0] = a4 + 0x34u;
    wr32(m, a4 + 0x20u, r->a[0]);
    wr16(m, a4 + 0x44u, 0u);

L8B88:
    /* 0x0A8B88 jmp $3fe4.w */
    return tail_3FE4(m, r);
}
